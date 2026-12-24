/**
 * @file Figure.cpp
 * @brief The figure's parts (suit or clothes, rifle, hammer and shield, baton), walk cycle, blows and arm IK.
 * @author Rene Weller
 */
#include "Figure.h"
#include "Ledger.h"

#include "MeshBuilder.h"
#include "Rig.h"

#include <raymath.h>

#include <cmath>
#include <deque>
#include <functional>

namespace spaceopera
{

namespace
{

constexpr float HipHeight = 0.967f;   ///< pelvis origin above the ground at rest
constexpr float Thigh = 0.42f;        ///< hip to knee
constexpr float Shin = 0.40f;         ///< knee to ankle
constexpr float UpperArm = 0.31f;     ///< shoulder to elbow
constexpr float Forearm = 0.29f;      ///< elbow to wrist
constexpr float Stride = 2.0f;        ///< metres a full walk cycle
constexpr float RunSpeed = 4.2f;      ///< full stride amplitude at this speed

/** @brief The clips a skinned figure plays. */
enum ClipE
{
    C_IDLE,
    C_WALK,
    C_JOG,
    C_SPRINT,
    C_JUMP,
    C_DEATH,
    C_AIM,
    C_SHOOT,
    C_READY,
    C_BLOW_A,
    C_BLOW_B,
    C_BLOW_C,
    C_BLOCK,
    C_CHAIR,
    C_CROUCH,
    C_CAST,
    C_HIT,
    C_KNOCK,
    C_ROLL,
    C_RISE,
    C_KNEEL,
    C_CHARM,
    C_COUNT
};
const char *const ClipNames[C_COUNT] = { "Idle_Loop",
                                         "Walk_Loop",
                                         "Jog_Fwd_Loop",
                                         "Sprint_Loop",
                                         "Jump_Loop",
                                         "Death01",
                                         "Pistol_Aim_Neutral",
                                         "Pistol_Shoot",
                                         "Sword_Idle",
                                         "Sword_Regular_A",
                                         "Sword_Regular_B",
                                         "Sword_Regular_C",
                                         "Sword_Block",
                                         "Sitting_Idle_Loop",
                                         "Crouch_Idle_Loop",
                                         "Spell_Simple_Shoot",
                                         "Hit_Chest",
                                         "Hit_Knockback",
                                         "Roll",
                                         "LayToIdle",
                                         "Fixing_Kneeling",
                                         "Spell_Simple_Idle_Loop" };
/** @brief The body's bone for each of the figure's (the weapon rides on the right forearm). */
const char *const BodyBones[(int)BoneE::COUNT] = { "pelvis",     "spine_03",   "Head",       "lowerarm_r", "upperarm_l",
                                                   "lowerarm_l", "upperarm_r", "lowerarm_r", "thigh_l",    "calf_l",
                                                   "foot_l",     "thigh_r",    "calf_r",     "foot_r" };

/** @brief Skin matrices handed out this frame (they must live until drawn; a deque keeps them in place). */
std::function<float( float, float )> g_ground;   ///< the floor's height (feet on steps)
std::deque<std::vector<Matrix>>      g_bonePool;
size_t                               g_boneUsed = 0;

/** @brief How far the run has gone from a walk into a jog (x) and from a jog into a sprint (y), by the speed. */
Vector2 gaits( float speed )
{
    return { Clamp( ( speed - 1.8f ) / 3.2f, 0.0f, 1.0f ), Clamp( ( speed - 5.4f ) / 1.4f, 0.0f, 1.0f ) };
}

std::vector<Matrix> &nextBones()
{
    if ( g_boneUsed == g_bonePool.size() ) g_bonePool.emplace_back();
    return g_bonePool[g_boneUsed++];
}

const Vector4 Status = { 0.2f, 2.0f, 0.4f, 0.0f };   ///< the backpack's green
const Vector4 Alert = { 2.5f, 0.3f, 0.1f, 0.0f };    ///< one red light
const Vector4 Lens = { 6.0f, 5.5f, 4.6f, 0.0f };     ///< the lamp's lens
const Vector4 Cell = { 0.3f, 1.6f, 3.0f, 0.0f };     ///< the rifle's energy cell
const Vector4 Bolt = { 3.0f, 1.1f, 0.25f, 0.0f };    ///< the hammer's bolt chamber
const Vector4 Shock = { 0.8f, 1.6f, 4.0f, 0.0f };    ///< the baton's tip

/** @brief Smoothstep from 0 at a to 1 at b. */
float ease( float a, float b, float t )
{
    float x = Clamp( ( t - a ) / ( b - a ), 0.0f, 1.0f );
    return x * x * ( 3.0f - 2.0f * x );
}

/** @brief A frame at p whose z axis points along d and whose y axis lies as near `up` as d allows. */
Matrix along( Vector3 d, Vector3 up, Vector3 p )
{
    Vector3 z = Vector3Normalize( d );
    Vector3 x = Vector3CrossProduct( up, z );
    if ( Vector3Length( x ) < 1e-3f ) x = Vector3CrossProduct( { 1.0f, 0.0f, 0.0f }, z );
    x = Vector3Normalize( x );
    return frame( x, Vector3CrossProduct( z, x ), z, p );
}

}   // namespace

void Figure::build( const FigureSurfaces &s )
{
    // Built again when the gear changes: the old parts go first.
    for ( Part &part : m_parts ) Ledger::book().free( part.m_mesh );
    m_parts.clear();
    m_look = s;
    if ( m_body.m_model ) calibrate();
    // Each part is its own small mesh in its bone's frame.
    auto add = [&]( BoneE bone, int surface, Vector4 glow, const std::function<void( MeshBuilder & )> &shape,
                    bool visor = false )
    {
        MeshBuilder b;
        shape( b );
        for ( Mesh m : b.build() ) m_parts.push_back( { m, surface, bone, glow, visor } );
    };
    const Vector4 own = { -1.0f, 0.0f, 0.0f, 0.0f };
    auto          rbox = [&]( BoneE bone, int surface, Vector3 at, Vector3 half, float r, Vector3 rot = { 0, 0, 0 },
                              Vector4 glow = { -1.0f, 0.0f, 0.0f, 0.0f } )
    { add( bone, surface, glow, [&]( MeshBuilder &b ) { b.roundedBox( place( at, rot ), half, r, 3 ); } ); };

    if ( !s.m_suit )
    {
        // Clothes: a padded thermal suit and a hood (the face in its shadow), soft boots; nothing in the hands.
        rbox( BoneE::PELVIS, s.m_armor, { 0.0f, 0.0f, 0.0f }, { 0.16f, 0.11f, 0.12f }, 0.07f );
        rbox( BoneE::SPINE, s.m_armor, { 0.0f, 0.3f, 0.0f }, { 0.2f, 0.22f, 0.13f }, 0.1f );
        rbox( BoneE::SPINE, s.m_dark, { 0.0f, 0.5f, 0.0f }, { 0.13f, 0.05f, 0.11f }, 0.04f );
        if ( s.m_skin >= 0 )
        {
            // No hood: face and hair.
            rbox( BoneE::HEAD, s.m_skin, { 0.0f, 0.13f, 0.02f }, { 0.088f, 0.112f, 0.1f }, 0.072f );
            rbox( BoneE::HEAD, s.m_hair, { 0.0f, 0.21f, -0.012f }, { 0.095f, 0.055f, 0.11f }, 0.05f );
            rbox( BoneE::HEAD, s.m_hair, { 0.0f, 0.13f, -0.07f }, { 0.093f, 0.1f, 0.05f }, 0.04f );
        }
        else
        {
            rbox( BoneE::HEAD, s.m_armor, { 0.0f, 0.13f, -0.01f }, { 0.13f, 0.16f, 0.15f }, 0.11f );
            rbox( BoneE::HEAD, s.m_dark, { 0.0f, 0.11f, 0.1f }, { 0.085f, 0.1f, 0.06f }, 0.05f );
        }
        for ( BoneE upper : { BoneE::UPPER_L, BoneE::UPPER_R } )
            rbox( upper, s.m_armor, { 0.0f, -0.15f, 0.0f }, { 0.06f, 0.16f, 0.06f }, 0.05f );
        for ( BoneE fore : { BoneE::FORE_L, BoneE::FORE_R } )
        {
            rbox( fore, s.m_armor, { 0.0f, -0.13f, 0.0f }, { 0.055f, 0.14f, 0.055f }, 0.045f );
            rbox( fore, s.m_dark, { 0.0f, -0.31f, 0.0f }, { 0.04f, 0.05f, 0.035f }, 0.025f );
        }
        for ( BoneE thigh : { BoneE::THIGH_L, BoneE::THIGH_R } )
            rbox( thigh, s.m_armor, { 0.0f, -0.2f, 0.0f }, { 0.08f, 0.2f, 0.085f }, 0.06f );
        for ( BoneE shin : { BoneE::SHIN_L, BoneE::SHIN_R } )
            rbox( shin, s.m_armor, { 0.0f, -0.18f, 0.0f }, { 0.065f, 0.2f, 0.07f }, 0.05f );
        for ( BoneE foot : { BoneE::FOOT_L, BoneE::FOOT_R } )
            rbox( foot, s.m_dark, { 0.0f, -0.05f, 0.04f }, { 0.065f, 0.05f, 0.12f }, 0.03f );
        return;
    }

    // Pelvis.
    rbox( BoneE::PELVIS, s.m_armor, { 0.0f, 0.0f, 0.0f }, { 0.17f, 0.1f, 0.13f }, 0.05f );
    rbox( BoneE::PELVIS, s.m_metal, { 0.0f, 0.09f, 0.0f }, { 0.18f, 0.03f, 0.14f }, 0.02f );
    rbox( BoneE::PELVIS, s.m_dark, { 0.0f, -0.07f, 0.11f }, { 0.08f, 0.07f, 0.03f }, 0.02f );
    for ( float side : { -1.0f, 1.0f } )
        rbox( BoneE::PELVIS, s.m_armor, { side * 0.19f, -0.06f, 0.0f }, { 0.035f, 0.1f, 0.1f }, 0.02f,
              { 0.0f, 0.0f, side * 0.15f } );

    // Chest, backpack, shoulders, lamp.
    rbox( BoneE::SPINE, s.m_metal, { 0.0f, 0.09f, 0.0f }, { 0.14f, 0.1f, 0.11f }, 0.04f );
    rbox( BoneE::SPINE, s.m_armor, { 0.0f, 0.33f, 0.0f }, { 0.24f, 0.17f, 0.16f }, 0.07f );
    rbox( BoneE::SPINE, s.m_armor, { 0.0f, 0.35f, 0.15f }, { 0.18f, 0.12f, 0.04f }, 0.03f );
    rbox( BoneE::SPINE, s.m_dark, { 0.0f, 0.35f, 0.19f }, { 0.03f, 0.1f, 0.015f }, 0.01f );
    rbox( BoneE::SPINE, s.m_armor, { 0.0f, 0.33f, -0.24f }, { 0.19f, 0.22f, 0.09f }, 0.04f );
    for ( float side : { -1.0f, 1.0f } )
    {
        add( BoneE::SPINE, s.m_metal, own,
             [&]( MeshBuilder &b ) { b.cylinder( place( { side * 0.11f, 0.12f, -0.33f } ), 0.045f, 0.42f, 12 ); } );
        rbox( BoneE::SPINE, s.m_armor, { side * 0.33f, 0.47f, 0.0f }, { 0.11f, 0.075f, 0.14f }, 0.04f,
              { 0.0f, 0.0f, -side * 0.3f } );
    }
    // The suit's weight: an exoskeleton's frame and heavy pauldrons, a plated chest, or little but padding.
    if ( s.m_heft >= 1 ) rbox( BoneE::SPINE, s.m_armor, { 0.0f, 0.36f, 0.17f }, { 0.2f, 0.14f, 0.045f }, 0.03f );
    if ( s.m_heft >= 2 )
    {
        for ( float side : { -1.0f, 1.0f } )
        {
            rbox( BoneE::SPINE, s.m_dark, { side * 0.36f, 0.53f, 0.0f }, { 0.13f, 0.05f, 0.16f }, 0.03f,
                  { 0.0f, 0.0f, -side * 0.35f } );
            add( BoneE::SPINE, s.m_metal, own,
                 [&]( MeshBuilder &b ) { b.cylinder( place( { side * 0.2f, 0.1f, -0.2f } ), 0.025f, 0.5f, 8 ); } );
        }
        rbox( BoneE::SPINE, s.m_metal, { 0.0f, 0.64f, -0.18f }, { 0.16f, 0.05f, 0.06f }, 0.02f );
    }
    if ( s.m_trim.x >= 0.0f )
        rbox( BoneE::SPINE, s.m_glow, { 0.0f, 0.44f, 0.215f }, { 0.14f, 0.006f, 0.006f }, 0.003f, { 0, 0, 0 },
              s.m_trim );
    rbox( BoneE::SPINE, s.m_glow, { 0.13f, 0.47f, -0.335f }, { 0.02f, 0.012f, 0.006f }, 0.004f, { 0, 0, 0 }, Status );
    rbox( BoneE::SPINE, s.m_glow, { 0.07f, 0.47f, -0.335f }, { 0.02f, 0.012f, 0.006f }, 0.004f, { 0, 0, 0 }, Status );
    rbox( BoneE::SPINE, s.m_glow, { -0.13f, 0.47f, -0.335f }, { 0.012f, 0.012f, 0.006f }, 0.004f, { 0, 0, 0 }, Alert );
    add( BoneE::SPINE, s.m_metal, own,
         [&]( MeshBuilder &b )
         {
             b.lathe( place( { 0.0f, 0.49f, 0.0f } ),
                      { { 0.0f, 0.0f },
                        { 0.1f, 0.0f },
                        { 0.1f, 0.0f },
                        { 0.13f, 0.02f },
                        { 0.13f, 0.05f },
                        { 0.1f, 0.07f },
                        { 0.0f, 0.07f } },
                      16 );
         } );
    add( BoneE::SPINE, s.m_metal, own, [&]( MeshBuilder &b )
         { b.cylinder( place( { -0.33f, 0.57f, 0.03f }, { PI * 0.5f, 0.0f, 0.0f } ), 0.05f, 0.13f, 14 ); } );
    add( BoneE::SPINE, s.m_glow, Lens, [&]( MeshBuilder &b )
         { b.cylinder( place( { -0.33f, 0.57f, 0.16f }, { PI * 0.5f, 0.0f, 0.0f } ), 0.04f, 0.012f, 14 ); } );

    if ( s.m_helmet )
    {
        // Helmet.
        rbox( BoneE::HEAD, s.m_armor, { 0.0f, 0.14f, 0.0f }, { 0.13f, 0.15f, 0.15f }, 0.09f );
        rbox( BoneE::HEAD, s.m_dark, { 0.0f, 0.11f, 0.12f }, { 0.11f, 0.09f, 0.05f }, 0.04f );
        add(
            BoneE::HEAD, s.m_glow, s.m_visor, [&]( MeshBuilder &b )
            { b.roundedBox( place( { 0.0f, 0.15f, 0.168f } ), { 0.095f, 0.016f, 0.012f }, 0.008f, 3 ); }, true );
        rbox( BoneE::HEAD, s.m_armor, { 0.0f, 0.29f, -0.01f }, { 0.025f, 0.03f, 0.13f }, 0.015f );
        for ( float side : { -1.0f, 1.0f } )
            rbox( BoneE::HEAD, s.m_metal, { side * 0.14f, 0.13f, 0.0f }, { 0.02f, 0.05f, 0.05f }, 0.015f );
        rbox( BoneE::HEAD, s.m_metal, { 0.1f, 0.33f, -0.08f }, { 0.006f, 0.08f, 0.006f }, 0.003f );
    }
    else
    {
        // Bare-headed where there is air: the face, the hair, the suit's neck ring below.
        rbox( BoneE::HEAD, s.m_metal, { 0.0f, 0.0f, 0.0f }, { 0.11f, 0.03f, 0.11f }, 0.025f );
        rbox( BoneE::HEAD, s.m_skin, { 0.0f, 0.13f, 0.02f }, { 0.09f, 0.115f, 0.105f }, 0.075f );
        rbox( BoneE::HEAD, s.m_hair, { 0.0f, 0.21f, -0.012f }, { 0.097f, 0.055f, 0.113f }, 0.05f );
        rbox( BoneE::HEAD, s.m_hair, { 0.0f, 0.14f, -0.07f }, { 0.095f, 0.09f, 0.05f }, 0.04f );
        for ( float side : { -1.0f, 1.0f } )
            rbox( BoneE::HEAD, s.m_dark, { side * 0.034f, 0.14f, 0.122f }, { 0.013f, 0.007f, 0.004f }, 0.003f );
    }

    // The weapon, along its bone's +z from the grip; its family decides its shape, its tier adds metal and light.
    auto barrel = [&]( float z, float r, float len )
    {
        add( BoneE::WEAPON, s.m_metal, own, [&]( MeshBuilder &b )
             { b.cylinder( place( { 0.0f, 0.015f, z }, { PI * 0.5f, 0.0f, 0.0f } ), r, len, 10 ); } );
    };
    switch ( s.m_weapon )
    {
    case WeaponE::RIFLE:
    {
        // The receiver, the grip and the stock all guns share.
        float body = s.m_shape == 1 ? 0.16f : ( s.m_shape == 4 ? 0.2f : 0.22f );
        rbox( BoneE::WEAPON, s.m_dark, { 0.0f, 0.0f, 0.0f }, { 0.04f, 0.065f, body }, 0.015f );
        rbox( BoneE::WEAPON, s.m_dark, { 0.0f, -0.1f, -0.08f }, { 0.022f, 0.06f, 0.03f }, 0.01f, { 0.3f, 0.0f, 0.0f } );
        if ( s.m_shape != 1 ) rbox( BoneE::WEAPON, s.m_dark, { 0.0f, -0.02f, -0.3f }, { 0.03f, 0.055f, 0.1f }, 0.015f );
        switch ( s.m_shape )
        {
        case 1:   // the carbine: short, a long magazine, a folding stock
            barrel( 0.24f, 0.014f, 0.14f );
            rbox( BoneE::WEAPON, s.m_metal, { 0.0f, -0.12f, 0.06f }, { 0.022f, 0.08f, 0.03f }, 0.01f,
                  { 0.25f, 0.0f, 0.0f } );
            rbox( BoneE::WEAPON, s.m_metal, { 0.0f, 0.0f, -0.25f }, { 0.012f, 0.04f, 0.1f }, 0.006f );
            break;
        case 2:   // the scattergun: a wide barrel, a drum below
            add( BoneE::WEAPON, s.m_metal, own, [&]( MeshBuilder &b )
                 { b.cylinder( place( { 0.0f, 0.02f, 0.38f }, { PI * 0.5f, 0.0f, 0.0f } ), 0.038f, 0.24f, 12 ); } );
            add( BoneE::WEAPON, s.m_dark, own, [&]( MeshBuilder &b )
                 { b.cylinder( place( { 0.0f, -0.09f, 0.08f }, { 0.0f, 0.0f, PI * 0.5f } ), 0.06f, 0.05f, 14 ); } );
            break;
        case 3:   // the rail: very long, coils along it
            barrel( 0.5f, 0.016f, 0.42f );
            for ( int k = 0; k < 4; ++k )
                add( BoneE::WEAPON, s.m_metal, own,
                     [&]( MeshBuilder &b )
                     {
                         b.cylinder( place( { 0.0f, 0.015f, 0.28f + k * 0.11f }, { PI * 0.5f, 0.0f, 0.0f } ), 0.032f,
                                     0.03f, 12 );
                     } );
            rbox( BoneE::WEAPON, s.m_glow, { 0.0f, 0.06f, 0.4f }, { 0.006f, 0.006f, 0.22f }, 0.003f, { 0, 0, 0 },
                  Cell );
            break;
        case 4:   // the plasma thrower: a bulky glowing chamber, a short muzzle
            rbox( BoneE::WEAPON, s.m_metal, { 0.0f, 0.03f, 0.2f }, { 0.055f, 0.06f, 0.09f }, 0.03f );
            rbox( BoneE::WEAPON, s.m_glow, { 0.0f, 0.03f, 0.2f }, { 0.058f, 0.025f, 0.05f }, 0.012f, { 0, 0, 0 },
                  Bolt );
            barrel( 0.34f, 0.026f, 0.1f );
            break;
        case 5:   // the arc projector: two prongs and the light between them
            for ( float side : { -1.0f, 1.0f } )
                rbox( BoneE::WEAPON, s.m_metal, { side * 0.03f, 0.015f, 0.34f }, { 0.008f, 0.012f, 0.13f }, 0.005f,
                      { 0.0f, side * 0.12f, 0.0f } );
            rbox( BoneE::WEAPON, s.m_glow, { 0.0f, 0.015f, 0.42f }, { 0.012f, 0.012f, 0.05f }, 0.01f, { 0, 0, 0 },
                  Shock );
            break;
        default:   // the Gauss rifle
            rbox( BoneE::WEAPON, s.m_metal, { 0.0f, 0.015f, 0.32f }, { 0.032f, 0.035f, 0.12f }, 0.012f );
            barrel( 0.42f, 0.016f, 0.2f );
            rbox( BoneE::WEAPON, s.m_metal, { 0.0f, -0.1f, 0.07f }, { 0.025f, 0.06f, 0.035f }, 0.01f );
            break;
        }
        rbox( BoneE::WEAPON, s.m_glow, { 0.041f, 0.02f, 0.02f }, { 0.004f, 0.012f, 0.13f }, 0.002f, { 0, 0, 0 }, Cell );
        rbox( BoneE::WEAPON, s.m_dark, { 0.0f, 0.085f, 0.0f }, { 0.018f, 0.022f, 0.06f }, 0.008f );
        if ( s.m_tier >= 2 )   // a scope, and on the third tier a second cell
            rbox( BoneE::WEAPON, s.m_metal, { 0.0f, 0.11f, 0.02f }, { 0.014f, 0.014f, 0.07f }, 0.007f );
        if ( s.m_tier >= 3 )
            rbox( BoneE::WEAPON, s.m_glow, { -0.041f, 0.02f, 0.02f }, { 0.004f, 0.012f, 0.13f }, 0.002f, { 0, 0, 0 },
                  Cell );
        if ( s.m_trim.x >= 0.0f )
            rbox( BoneE::WEAPON, s.m_glow, { 0.0f, -0.066f, 0.0f }, { 0.03f, 0.003f, 0.16f }, 0.002f, { 0, 0, 0 },
                  s.m_trim );
        break;
    }
    case WeaponE::HAMMER:
    {
        // A long haft; the head by the family.
        add( BoneE::WEAPON, s.m_metal, own,
             [&]( MeshBuilder &b )
             {
                 b.cylinder( place( { 0.0f, 0.0f, -0.18f }, { PI * 0.5f, 0.0f, 0.0f } ), 0.026f,
                             s.m_shape == 5 ? 1.15f : 1.0f, 10 );
             } );
        rbox( BoneE::WEAPON, s.m_dark, { 0.0f, 0.0f, -0.02f }, { 0.034f, 0.034f, 0.12f }, 0.012f );
        switch ( s.m_shape )
        {
        case 1:   // the axe: a wide blade on one side, its edge glowing
            rbox( BoneE::WEAPON, s.m_metal, { 0.0f, 0.13f, 0.82f }, { 0.018f, 0.13f, 0.14f }, 0.01f );
            rbox( BoneE::WEAPON, s.m_glow, { 0.0f, 0.255f, 0.82f }, { 0.02f, 0.008f, 0.13f }, 0.004f, { 0, 0, 0 },
                  Bolt );
            rbox( BoneE::WEAPON, s.m_dark, { 0.0f, 0.0f, 0.82f }, { 0.04f, 0.05f, 0.06f }, 0.015f );
            break;
        case 2:   // the pick: a long spike both ways
            rbox( BoneE::WEAPON, s.m_dark, { 0.0f, 0.0f, 0.84f }, { 0.04f, 0.05f, 0.06f }, 0.015f );
            rbox( BoneE::WEAPON, s.m_metal, { 0.0f, 0.0f, 0.84f }, { 0.022f, 0.3f, 0.026f }, 0.012f );
            break;
        case 3:   // the shock maul: a round head in coils
            add( BoneE::WEAPON, s.m_dark, own, [&]( MeshBuilder &b )
                 { b.cylinder( place( { 0.0f, 0.0f, 0.86f }, { PI * 0.5f, 0.0f, 0.0f } ), 0.11f, 0.22f, 14 ); } );
            for ( float z : { 0.8f, 0.92f } )
                add( BoneE::WEAPON, s.m_glow, Shock, [&]( MeshBuilder &b )
                     { b.cylinder( place( { 0.0f, 0.0f, z }, { PI * 0.5f, 0.0f, 0.0f } ), 0.118f, 0.02f, 14 ); } );
            break;
        case 4:   // the bolt breaker: a block with pistons
            rbox( BoneE::WEAPON, s.m_dark, { 0.0f, 0.0f, 0.86f }, { 0.13f, 0.16f, 0.13f }, 0.02f );
            for ( float side : { -1.0f, 1.0f } )
                add( BoneE::WEAPON, s.m_metal, own,
                     [&]( MeshBuilder &b )
                     {
                         b.cylinder( place( { side * 0.15f, 0.0f, 0.86f }, { 0.0f, 0.0f, PI * 0.5f } ), 0.04f, 0.06f,
                                     10 );
                     } );
            rbox( BoneE::WEAPON, s.m_glow, { 0.0f, 0.0f, 0.99f }, { 0.08f, 0.08f, 0.01f }, 0.006f, { 0, 0, 0 }, Bolt );
            break;
        case 5:   // the drill lance: a spiral cone at the end
            add( BoneE::WEAPON, s.m_metal, own,
                 [&]( MeshBuilder &b )
                 {
                     b.lathe( place( { 0.0f, 0.0f, 0.86f }, { PI * 0.5f, 0.0f, 0.0f } ),
                              { { 0.0f, 0.0f }, { 0.08f, 0.0f }, { 0.06f, 0.1f }, { 0.04f, 0.2f }, { 0.0f, 0.32f } },
                              10 );
                 } );
            rbox( BoneE::WEAPON, s.m_glow, { 0.0f, 0.0f, 0.84f }, { 0.085f, 0.012f, 0.012f }, 0.006f, { 0, 0, 0 },
                  Bolt );
            break;
        default:   // the ram hammer: a heavy head with the bolt chamber glowing in its back
            rbox( BoneE::WEAPON, s.m_dark, { 0.0f, 0.0f, 0.86f }, { 0.1f, 0.19f, 0.1f }, 0.025f );
            rbox( BoneE::WEAPON, s.m_metal, { 0.0f, 0.2f, 0.86f }, { 0.115f, 0.03f, 0.115f }, 0.012f );
            rbox( BoneE::WEAPON, s.m_metal, { 0.0f, -0.2f, 0.86f }, { 0.115f, 0.03f, 0.115f }, 0.012f );
            rbox( BoneE::WEAPON, s.m_glow, { 0.0f, 0.0f, 0.86f }, { 0.104f, 0.05f, 0.06f }, 0.01f, { 0, 0, 0 }, Bolt );
            break;
        }
        if ( s.m_tier >= 2 )   // bands on the haft
            for ( float z : { 0.2f, 0.45f } )
                add( BoneE::WEAPON, s.m_metal, own, [&]( MeshBuilder &b )
                     { b.cylinder( place( { 0.0f, 0.0f, z }, { PI * 0.5f, 0.0f, 0.0f } ), 0.032f, 0.03f, 10 ); } );
        if ( s.m_trim.x >= 0.0f )
            add( BoneE::WEAPON, s.m_glow, s.m_trim, [&]( MeshBuilder &b )
                 { b.cylinder( place( { 0.0f, 0.0f, 0.62f }, { PI * 0.5f, 0.0f, 0.0f } ), 0.03f, 0.05f, 10 ); } );
        break;
    }
    case WeaponE::BATON:
        add( BoneE::WEAPON, s.m_dark, own, [&]( MeshBuilder &b )
             { b.cylinder( place( { 0.0f, 0.0f, -0.1f }, { PI * 0.5f, 0.0f, 0.0f } ), 0.022f, 0.62f, 10 ); } );
        rbox( BoneE::WEAPON, s.m_metal, { 0.0f, 0.0f, 0.0f }, { 0.03f, 0.03f, 0.08f }, 0.01f );
        rbox( BoneE::WEAPON, s.m_glow, { 0.0f, 0.0f, 0.52f }, { 0.03f, 0.03f, 0.07f }, 0.012f, { 0, 0, 0 }, Shock );
        break;
    default: break;
    }

    // Arms (Dorra's left forearm carries the shield: plates of her old mining suit).
    for ( BoneE upper : { BoneE::UPPER_L, BoneE::UPPER_R } )
    {
        rbox( upper, s.m_armor, { 0.0f, -0.15f, 0.0f }, { 0.065f, 0.14f, 0.065f }, 0.03f );
        rbox( upper, s.m_metal, { 0.0f, -0.3f, 0.0f }, { 0.055f, 0.04f, 0.055f }, 0.03f );
    }
    for ( BoneE fore : { BoneE::FORE_L, BoneE::FORE_R } )
    {
        rbox( fore, s.m_armor, { 0.0f, -0.13f, 0.0f }, { 0.07f, 0.13f, 0.07f }, 0.03f );
        rbox( fore, s.m_dark, { 0.0f, -0.2f, 0.0f }, { 0.08f, 0.05f, 0.08f }, 0.025f );
        rbox( fore, s.m_metal, { 0.0f, -0.33f, 0.0f }, { 0.045f, 0.055f, 0.05f }, 0.02f );
    }
    if ( s.m_weapon == WeaponE::HAMMER )
    {
        size_t shield = m_parts.size();
        rbox( BoneE::FORE_L, s.m_armor, { 0.0f, -0.17f, 0.11f }, { 0.25f, 0.3f, 0.025f }, 0.03f );
        rbox( BoneE::FORE_L, s.m_dark, { 0.0f, -0.17f, 0.14f }, { 0.2f, 0.025f, 0.012f }, 0.008f );
        rbox( BoneE::FORE_L, s.m_metal, { 0.0f, -0.17f, 0.088f }, { 0.26f, 0.31f, 0.012f }, 0.01f );
        for ( size_t i = shield; i < m_parts.size(); ++i ) m_parts[i].m_gear = true;
    }

    // Legs.
    for ( BoneE thigh : { BoneE::THIGH_L, BoneE::THIGH_R } )
    {
        rbox( thigh, s.m_armor, { 0.0f, -0.2f, 0.01f }, { 0.09f, 0.19f, 0.1f }, 0.04f );
        rbox( thigh, s.m_dark, { 0.0f, -0.18f, 0.1f }, { 0.06f, 0.12f, 0.025f }, 0.015f );
    }
    for ( BoneE shin : { BoneE::SHIN_L, BoneE::SHIN_R } )
    {
        rbox( shin, s.m_metal, { 0.0f, 0.0f, 0.0f }, { 0.07f, 0.06f, 0.07f }, 0.04f );
        rbox( shin, s.m_armor, { 0.0f, 0.0f, 0.08f }, { 0.07f, 0.075f, 0.035f }, 0.025f );
        rbox( shin, s.m_armor, { 0.0f, -0.2f, 0.0f }, { 0.08f, 0.18f, 0.085f }, 0.035f );
    }
    for ( BoneE foot : { BoneE::FOOT_L, BoneE::FOOT_R } )
    {
        rbox( foot, s.m_armor, { 0.0f, -0.045f, 0.05f }, { 0.08f, 0.055f, 0.15f }, 0.03f );
        rbox( foot, s.m_metal, { 0.0f, -0.095f, 0.05f }, { 0.085f, 0.012f, 0.155f }, 0.008f );
    }
}

Vector3 Figure::forward() const
{
    return { sinf( m_yaw ), 0.0f, cosf( m_yaw ) };
}

void Figure::update( float dt, Vector2 wanted, float time )
{
    m_time = time;
    // Accelerate towards the wanted velocity, turn towards where we go.
    Vector2 dv = Vector2Subtract( wanted, m_vel );
    float   step = 18.0f * dt;
    if ( Vector2Length( dv ) > step ) dv = Vector2Scale( Vector2Normalize( dv ), step );
    m_vel = Vector2Add( m_vel, dv );
    float speed = Vector2Length( m_vel );
    if ( Vector2Length( wanted ) > 0.1f )
    {
        float target = atan2f( wanted.x, wanted.y );
        float d = angleTo( m_yaw, target );
        float turn = 11.0f * dt;
        m_yaw += Clamp( d, -turn, turn );
    }
    m_phase = fmodf( m_phase + speed * dt * 2.0f * PI / Stride, 2.0f * PI );
    m_recoil = fmaxf( 0.0f, m_recoil - dt * 7.0f );
}

void Figure::animate( float dt, Vector3 pos, Vector2 vel, float yaw, bool air, float down, float time )
{
    m_pos = pos;
    m_vel = vel;
    m_yaw = yaw;
    m_air = air;
    m_down = down;
    m_time = time;
    FigurePose p = own();
    step( p, dt );
    m_phase = p.m_phase;
    m_lead = p.m_lead;
    m_back = p.m_back;
    m_motion = p.m_motion;
    m_recoil = fmaxf( 0.0f, m_recoil - dt * 7.0f );
}

void FigureMotion::follow( float dt, float yaw, Vector2 vel )
{
    if ( dt <= 0.0f ) return;
    if ( !m_on ) m_on = true, m_yaw = yaw, m_vel = vel;
    m_turn += ( Clamp( angleTo( m_yaw, yaw ) / dt, -12.0f, 12.0f ) - m_turn ) * fminf( 1.0f, 12.0f * dt );
    // It leans into its speeding up, against its slowing down, into its bends; in its own frame: x left, y ahead.
    Vector2 push = Vector2Scale( Vector2Subtract( vel, m_vel ), 1.0f / dt );
    if ( Vector2Length( push ) > 25.0f ) push = Vector2Scale( Vector2Normalize( push ), 25.0f );
    float   s = sinf( yaw ), c = cosf( yaw );
    Vector2 own = { push.x * c - push.y * s, push.x * s + push.y * c };
    float   ahead = vel.x * s + vel.y * c;
    Vector2 want = { Clamp( 0.011f * own.x, -0.2f, 0.2f ), Clamp( 0.011f * own.y + 0.012f * ahead, -0.2f, 0.24f ) };
    m_lean = Vector2Lerp( m_lean, want, fminf( 1.0f, 9.0f * dt ) );
    m_yaw = yaw;
    m_vel = vel;
}

void Figure::step( FigurePose &p, float dt ) const
{
    // The legs go where the body goes, whichever way it faces: ahead and to the sides as they are, more than a right
    // angle away backwards (the cycle runs back; a little further to change over than to change back).
    float speed = Vector2Length( p.m_vel ), want = 0.0f;
    if ( speed > 0.3f && !p.m_air )
    {
        float way = angleTo( p.m_yaw, atan2f( p.m_vel.x, p.m_vel.y ) );
        if ( ( fabsf( way ) > ( p.m_back ? 1.35f : 1.8f ) ) != p.m_back )
        {
            p.m_back = !p.m_back;
            p.m_lead = angleTo( PI, p.m_lead );   // the same line, walked the other way
        }
        want = p.m_back ? angleTo( PI, way ) : way;
    }
    p.m_lead += Clamp( angleTo( p.m_lead, want ), -9.0f * dt, 9.0f * dt );
    if ( p.m_back ) speed = -speed;
    // As long as the clips' cycles (a walk's short steps, a jog's long ones).
    Vector2 run = gaits( fabsf( speed ) );
    float   stride = Lerp( Lerp( m_cycle[0], m_cycle[1], run.x ), m_cycle[2], run.y );
    if ( !p.m_air ) p.m_phase = fmodf( p.m_phase + speed * dt * 2.0f * PI / stride + 2.0f * PI, 2.0f * PI );
    if ( dt <= 0.0f ) return;
    // What the body carries on: the lean, the turn, the small steps of a turn where it stands.
    FigureMotion &m = p.m_motion;
    const bool    first = !m.m_on;
    m.follow( dt, p.m_yaw, p.m_vel );
    if ( first ) m.m_ready = p.m_alert;
    m.m_step = fmodf( m.m_step + fabsf( m.m_turn ) * dt * 4.0f, 2.0f * PI );
    // The weapon comes up at once and sinks slowly; a shot or a blow never waits for it.
    const float up = p.m_recoil > 0.01f || p.m_swing >= 0 ? 1.0f : p.m_alert;
    m.m_ready = Clamp( m.m_ready + Clamp( up - m.m_ready, -1.5f * dt, ( p.m_recoil > 0.01f ? 20.0f : 6.0f ) * dt ),
                       0.0f, 1.0f );
    // Off the ground into the leap's pose and out of it; the knees give the more the longer it fell.
    m.m_dip = fmaxf( 0.0f, m.m_dip - 2.8f * dt );
    if ( p.m_air )
        m.m_airT += dt;
    else
    {
        if ( m.m_airT > 0.12f ) m.m_dip = 1.0f, m.m_dipBy = Clamp( 1.3f * m.m_airT, 0.3f, 1.0f );
        m.m_airT = 0.0f;
    }
    m.m_air = Clamp( m.m_air + ( p.m_air ? 9.0f : -8.0f ) * dt, 0.0f, 1.0f );
    // The head: to what it watches, as far as a neck goes; else about, now and then.
    float look = p.m_lookAt;
    if ( fabsf( look ) > PI )
        look = 0.85f * sinf( 0.41f * p.m_time + 2.1f * p.m_who ) *
               ease( -0.1f, 0.5f, sinf( 0.23f * p.m_time + 1.3f * p.m_who ) );
    else if ( fabsf( look ) > 2.2f )
        look = 0.0f;   // behind it
    m.m_look += ( Clamp( look, -1.15f, 1.15f ) - m.m_look ) * fminf( 1.0f, 5.0f * dt );
    // One blow after the other, each another.
    if ( p.m_swingT >= 0.0f && p.m_swing >= 0 && m.m_swingT < 0.0f ) ++m.m_blows;
    m.m_swingT = p.m_swing >= 0 ? p.m_swingT : -1.0f;
}

float Figure::slide( float way, float speed )
{
    if ( !m_body.m_model ) return 0.0f;
    std::function<float( float, float )> ground;
    std::swap( ground, g_ground );
    const float dt = 1.0f / 60.0f;
    FigurePose  p;
    p.m_vel = { speed * sinf( way ), speed * cosf( way ) };
    // The balls of the feet (the ankle goes on over a foot that stands: it rolls).
    int feet[2] = { m_body.m_model->bone( "ball_l" ), m_body.m_model->bone( "ball_r" ) };
    if ( feet[0] < 0 || feet[1] < 0 ) feet[0] = m_map[(int)BoneE::FOOT_L], feet[1] = m_map[(int)BoneE::FOOT_R];
    std::vector<Vector3> track[2];
    for ( int i = 0; i < 240; ++i )
    {
        p.m_pos.x += p.m_vel.x * dt, p.m_pos.z += p.m_vel.y * dt;
        p.m_time += dt;
        step( p, dt );
        solveSkin( p );
        if ( i >= 60 )
            for ( int k = 0; k < 2; ++k )
                track[k].push_back( Vector3Transform( m_skinPose[feet[k]].translation, m_place ) );
    }
    // A foot stands while its ball is within 1.5 cm of its lowest: how far it goes meanwhile.
    float sum = 0.0f;
    int   steps = 0;
    for ( const auto &t : track )
    {
        float low = 1e9f, run = 0.0f;
        int   held = 0;
        for ( Vector3 q : t ) low = fminf( low, q.y );
        for ( size_t i = 1; i < t.size(); ++i )
        {
            bool stands = t[i].y < low + 0.015f && t[i - 1].y < low + 0.015f;
            if ( stands ) run += hypotf( t[i].x - t[i - 1].x, t[i].z - t[i - 1].z ), ++held;
            if ( !stands || i + 1 == t.size() )
            {
                if ( held > 3 ) sum += run, ++steps;
                run = 0.0f, held = 0;
            }
        }
    }
    std::swap( ground, g_ground );
    return steps ? 100.0f * sum / steps : 0.0f;
}

Vector2 Figure::gait( float speed )
{
    return gaits( speed );
}

FigurePose Figure::own() const
{
    FigurePose p;
    p.m_pos = m_pos;
    p.m_yaw = m_yaw;
    p.m_vel = m_vel;
    p.m_phase = m_phase;
    p.m_lead = m_lead;
    p.m_back = m_back;
    p.m_time = m_time;
    p.m_air = m_air;
    p.m_down = m_down;
    p.m_recoil = m_recoil;
    p.m_swing = m_swing;
    p.m_swingT = m_swingT;
    p.m_block = m_block;
    p.m_hit = m_hit;
    p.m_knock = m_knock;
    p.m_roll = m_roll;
    p.m_alert = m_alert;
    p.m_lookAt = m_lookAt;
    p.m_hitFrom = m_hitFrom;
    p.m_motion = m_motion;
    return p;
}

Matrix Figure::weaponFrame( const FigurePose &p, float amp, float bob, float ph ) const
{
    // Root space: x to the figure's left, y up, z ahead.
    Vector3 shoulder = { -0.27f, 1.45f + bob, 0.02f };
    float   sway = 0.03f * amp * sinf( 2.0f * ph );
    Vector3 carryAt = { -0.3f, 0.98f + bob + sway, 0.22f };
    Vector3 carryDir = { -0.1f, 0.95f, 0.3f };
    Vector3 carryUp = { 0.0f, 0.0f, 1.0f };
    if ( m_look.m_weapon == WeaponE::BATON ) carryDir = { -0.15f, -0.4f, 0.9f };
    if ( p.m_swing < 0 ) return along( carryDir, carryUp, carryAt );

    // A blow: windup to 0.35, the strike through 0.5 (the hit), follow-through, back to the carry from 0.7.
    float   t = p.m_swingT;
    Vector3 at, dir, up;
    if ( p.m_swing == 2 )
    {
        // Overhead: from behind the head down to the floor in front.
        float a = t < 0.35f  ? Lerp( 0.3f, -0.7f, ease( 0.0f, 0.35f, t ) )
                  : t < 0.5f ? Lerp( -0.7f, 2.3f, ease( 0.35f, 0.5f, t ) )
                  : t < 0.7f ? 2.3f
                             : Lerp( 2.3f, 0.4f, ease( 0.7f, 1.0f, t ) );
        dir = Vector3Normalize( { 0.12f, cosf( a ), sinf( a ) } );
        at = Vector3Add( Vector3Add( shoulder, { 0.15f, 0.05f, 0.0f } ), Vector3Scale( dir, 0.5f ) );
        up = { 0.0f, -sinf( a ), cosf( a ) };
    }
    else
    {
        // Forehand from the right to the left, backhand the other way.
        bool  fore = p.m_swing == 0;
        float a0 = fore ? -1.2f : 0.6f, a1 = fore ? -2.0f : 1.4f, a2 = fore ? 1.1f : -1.0f, a3 = fore ? 0.6f : -0.8f;
        float a = t < 0.35f  ? Lerp( a0, a1, ease( 0.0f, 0.35f, t ) )
                  : t < 0.6f ? Lerp( a1, a2, ease( 0.35f, 0.6f, t ) )
                             : Lerp( a2, a3, ease( 0.6f, 1.0f, t ) );
        dir = { sinf( a ), -0.05f, cosf( a ) };
        at = Vector3Add( shoulder, { sinf( a ) * 0.5f, fore ? -0.2f : -0.3f, cosf( a ) * 0.5f } );
        up = { cosf( a ), 0.0f, -sinf( a ) };
    }
    float w = ease( 0.0f, 0.2f, t ) * ( 1.0f - ease( 0.75f, 1.0f, t ) );
    at = Vector3Lerp( carryAt, at, w );
    dir = Vector3Lerp( Vector3Normalize( carryDir ), dir, w );
    up = Vector3Lerp( carryUp, up, w );
    return along( dir, up, at );
}

void Figure::solve( const FigurePose &p )
{
    float speed = p.m_air ? 0.0f : Vector2Length( p.m_vel );
    float amp = Clamp( speed / RunSpeed, 0.0f, 1.0f ) * ( 1.0f - p.m_sit ) * ( 1.0f - p.m_chair );
    float ph = p.m_phase;
    float breath = 0.006f * sinf( p.m_time * 1.8f ) * ( 1.0f - amp );
    float bob = 0.03f * amp * cosf( 2.0f * ph ) + breath;
    float twist = 0.1f * amp * sinf( ph );
    float lean = 0.15f * amp + 0.03f * p.m_recoil + ( p.m_air ? 0.1f : 0.0f );
    bool  rifle = m_look.m_weapon == WeaponE::RIFLE && m_look.m_suit;
    bool  hand = m_look.m_weapon == WeaponE::HAMMER || m_look.m_weapon == WeaponE::BATON;
    // A slam crouches and leans into the floor; a raised shield hunches.
    float slam = p.m_swing == 2 ? ease( 0.3f, 0.5f, p.m_swingT ) * ( 1.0f - ease( 0.7f, 1.0f, p.m_swingT ) ) : 0.0f;
    bob -= 0.2f * slam + 0.05f * p.m_block;
    lean += 0.45f * slam + 0.12f * p.m_block;

    // Falling over (dead): the whole figure tips backwards about its feet. Then the figure's own proportions.
    Vector3 sc = m_look.m_scale;
    Matrix  root = MatrixMultiply(
        MatrixMultiply( MatrixMultiply( MatrixScale( sc.x, sc.y, sc.z ), MatrixRotateX( -1.35f * p.m_down ) ),
                        MatrixRotateY( p.m_yaw ) ),
        MatrixTranslate( p.m_pos.x, p.m_pos.y, p.m_pos.z ) );
    float  hip = Lerp( Lerp( HipHeight + bob, 0.13f, p.m_sit ), ( p.m_seat + 0.08f ) / sc.y, p.m_chair );
    Matrix pelvis =
        MatrixMultiply( MatrixMultiply( MatrixRotateY( twist ), MatrixTranslate( 0.0f, hip, 0.0f ) ), root );
    // The chest turns to the right for the rifle stance and against the hips' swing; a blow turns it with the swing.
    float swingTurn = 0.0f;
    if ( p.m_swing == 0 || p.m_swing == 1 )
    {
        float t = p.m_swingT, s = p.m_swing == 0 ? 1.0f : -1.0f;
        swingTurn = s * ( t < 0.35f ? -0.5f * ease( 0.0f, 0.35f, t )
                                    : -0.5f + 1.0f * ease( 0.35f, 0.6f, t ) - 0.5f * ease( 0.6f, 1.0f, t ) );
    }
    float  chestYaw = ( rifle ? -0.35f : -0.1f ) - twist * 1.6f + swingTurn;
    Matrix spine = MatrixMultiply(
        MatrixMultiply( MatrixRotateY( chestYaw ), MatrixRotateX( lean + 0.35f * p.m_sit + 0.15f * p.m_chair ) ),
        MatrixMultiply( MatrixTranslate( 0.0f, 0.1f, 0.0f ), pelvis ) );
    Matrix head = MatrixMultiply( MatrixMultiply( MatrixRotateY( ( rifle ? 0.3f : 0.1f ) + twist * 1.6f -
                                                                 swingTurn * 0.7f + 0.05f * sinf( p.m_time * 0.7f ) ),
                                                  MatrixRotateX( -lean * 0.7f + 0.25f * p.m_sit - 0.12f * p.m_chair ) ),
                                  MatrixMultiply( MatrixTranslate( 0.0f, 0.56f, 0.0f ), spine ) );
    Matrix weapon;
    if ( rifle )
    {
        // The rifle stays aimed forward: it follows the root, the bob and a little sway, not the chest.
        float  sway = 0.02f * amp * sinf( 2.0f * ph ) + 0.008f * sinf( p.m_time * 1.3f );
        Matrix aim = MatrixMultiply( MatrixTranslate( 0.0f, HipHeight + bob + 0.1f, 0.0f ), root );
        weapon = MatrixMultiply(
            MatrixMultiply( MatrixRotateX( sway - 0.12f * p.m_recoil ), MatrixRotateY( 0.015f * amp * sinf( ph ) ) ),
            MatrixMultiply( MatrixTranslate( -0.06f, 0.24f, 0.24f - 0.05f * p.m_recoil ), aim ) );
    }
    else
        weapon = MatrixMultiply( weaponFrame( p, amp, bob, ph ), root );
    m_bones[(int)BoneE::PELVIS] = pelvis;
    m_bones[(int)BoneE::SPINE] = spine;
    m_bones[(int)BoneE::HEAD] = head;
    m_bones[(int)BoneE::WEAPON] = weapon;

    // Arms: the hands hold the rifle, the hammer or the baton; the shield comes up in front; empty hands swing,
    // or hold the knees.
    Vector3 fwd = { sinf( p.m_yaw ), 0.0f, cosf( p.m_yaw ) };
    Vector3 left = { fwd.z, 0.0f, -fwd.x };   // +x of the root
    Vector3 down = { 0.0f, -1.0f, 0.0f };
    Vector3 shoulderL = Vector3Transform( { 0.29f, 0.44f, 0.0f }, spine );
    Vector3 shoulderR = Vector3Transform( { -0.29f, 0.44f, 0.0f }, spine );
    auto    local = [&]( Vector3 v ) { return Vector3Transform( v, root ); };
    float   armSwing = 0.12f * amp * sinf( ph );
    Vector3 wristR, wristL;
    if ( rifle )
    {
        wristR = Vector3Transform( { 0.0f, -0.06f, -0.1f }, weapon );
        wristL = Vector3Transform( { 0.0f, -0.05f, 0.2f }, weapon );
    }
    else if ( hand )
    {
        wristR = Vector3Transform( { 0.0f, 0.0f, -0.06f }, weapon );
        Vector3 rest = { 0.3f, 0.98f + bob, 0.16f - armSwing };
        Vector3 guard = { 0.06f, 1.36f + bob, 0.44f };
        wristL = local( Vector3Lerp( rest, guard, p.m_block ) );
    }
    else
    {
        wristR = local( { -0.3f, 0.92f + bob, 0.05f + armSwing } );
        wristL = local( { 0.3f, 0.92f + bob, 0.05f - armSwing } );
    }
    if ( p.m_sit > 0.01f )
    {
        wristR = Vector3Lerp( wristR, local( { -0.07f, 0.44f, 0.34f } ), p.m_sit );
        wristL = Vector3Lerp( wristL, local( { 0.07f, 0.44f, 0.34f } ), p.m_sit );
    }
    if ( p.m_chair > 0.01f )
    {
        // Forearms on the table (or the counter), one hand a little forward.
        float y = ( p.m_seat + 0.33f ) / sc.y, nod = 0.03f * sinf( p.m_time * 0.9f );
        wristR = Vector3Lerp( wristR, local( { -0.15f, y, 0.4f + nod } ), p.m_chair );
        wristL = Vector3Lerp( wristL, local( { 0.17f, y, 0.33f } ), p.m_chair );
    }
    float   ua = UpperArm * sc.y, fa = Forearm * sc.y;
    Vector3 poleR = Vector3Add( Vector3Add( Vector3Scale( left, -1.0f ), down ), Vector3Scale( fwd, -0.3f ) );
    Vector3 poleL = Vector3Add( Vector3Add( Vector3Scale( left, 0.6f ), down ), Vector3Scale( fwd, -0.2f ) );
    if ( p.m_block > 0.01f ) poleL = Vector3Lerp( poleL, Vector3Add( Vector3Scale( left, 1.0f ), down ), p.m_block );
    twoBone( shoulderR, wristR, ua, fa, poleR, fwd, m_bones[(int)BoneE::UPPER_R], m_bones[(int)BoneE::FORE_R] );
    twoBone( shoulderL, wristL, ua, fa, poleL, fwd, m_bones[(int)BoneE::UPPER_L], m_bones[(int)BoneE::FORE_L] );
    Matrix armScale = MatrixScale( sc.x, sc.y, sc.z );
    for ( BoneE b : { BoneE::UPPER_R, BoneE::FORE_R, BoneE::UPPER_L, BoneE::FORE_L } )
        m_bones[(int)b] = MatrixMultiply( armScale, m_bones[(int)b] );

    // Legs: hips swing, knees bend in the swing, boots stay flat; sitting, the knees are drawn up.
    float a = 0.5f * amp;
    for ( int side = 0; side < 2; ++side )
    {
        float ph2 = ph + ( side ? PI : 0.0f );
        float s = a * sinf( ph2 );
        float k = 0.06f + amp * 1.05f * powf( fmaxf( 0.0f, cosf( ph2 ) ), 1.5f );
        if ( p.m_air )
        {
            // In the air: one knee drawn up, the other leg trailing.
            s = side ? -0.15f : 0.45f;
            k = side ? 0.5f : 0.95f;
        }
        if ( slam > 0.0f )
        {
            s = Lerp( s, side ? -0.3f : 0.5f, slam );
            k = Lerp( k, side ? 0.4f : 0.9f, slam );
        }
        s = Lerp( Lerp( s, 2.6f, p.m_sit ), 1.5f, p.m_chair );
        k = Lerp( Lerp( k, 2.1f, p.m_sit ), 1.45f + ( side ? 0.15f : 0.0f ), p.m_chair );
        float  x = side ? -0.11f : 0.11f;
        Matrix thigh =
            MatrixMultiply( MatrixMultiply( MatrixRotateX( -s ), MatrixTranslate( x, -0.04f, 0.0f ) ), pelvis );
        Matrix shin =
            MatrixMultiply( MatrixMultiply( MatrixRotateX( k ), MatrixTranslate( 0.0f, -Thigh, 0.0f ) ), thigh );
        Matrix foot =
            MatrixMultiply( MatrixMultiply( MatrixRotateX( s - k ), MatrixTranslate( 0.0f, -Shin, 0.0f ) ), shin );
        m_bones[(int)( side ? BoneE::THIGH_R : BoneE::THIGH_L )] = thigh;
        m_bones[(int)( side ? BoneE::SHIN_R : BoneE::SHIN_L )] = shin;
        m_bones[(int)( side ? BoneE::FOOT_R : BoneE::FOOT_L )] = foot;
    }

    finish( p );
}

void Figure::finish( const FigurePose &p )
{
    Vector3 fwd = { sinf( p.m_yaw ), 0.0f, cosf( p.m_yaw ) };
    bool    rifle = m_look.m_weapon == WeaponE::RIFLE && m_look.m_suit;
    m_lampPos = Vector3Transform( { -0.33f, 0.57f, 0.2f }, m_bones[(int)BoneE::SPINE] );
    m_lampDir = Vector3Normalize(
        Vector3Add( Vector3Scale( fwd, cosf( 24.0f * DEG2RAD ) ), { 0.0f, -sinf( 24.0f * DEG2RAD ), 0.0f } ) );
    m_muzzle = Vector3Transform( rifle ? Vector3{ 0.0f, 0.015f, 0.64f } : Vector3{ 0.0f, 0.0f, 0.86f },
                                 m_bones[(int)BoneE::WEAPON] );
}

void Figure::frame()
{
    g_boneUsed = 0;
}

void Figure::ground( std::function<float( float, float )> ground )
{
    g_ground = std::move( ground );
}

void Figure::body( const FigureBody &body )
{
    m_body = body;
    if ( m_body.m_model ) calibrate();
}

void Figure::calibrate()
{
    const SkinModel &m = *m_body.m_model;
    m_clips.assign( C_COUNT, m.clip( ClipNames[C_IDLE] ) );
    for ( int c = 0; c < C_COUNT; ++c )
        if ( m.clip( ClipNames[c] ) >= 0 ) m_clips[c] = m.clip( ClipNames[c] );
    for ( int b = 0; b < (int)BoneE::COUNT; ++b ) m_map[b] = m.bone( BodyBones[b] );
    m_handL = m.bone( "hand_l" );
    m_handR = m.bone( "hand_r" );
    m_knuckleL = m.bone( "middle_01_l" );
    m_knuckleR = m.bone( "middle_01_r" );
    m_spine = m.bone( "spine_01" );
    m_neck = m.bone( "neck_01" );
    for ( int b = 0; b < (int)BoneE::COUNT; ++b )
        if ( m_map[b] < 0 || m_clips[C_IDLE] < 0 )
        {
            m_body.m_model = nullptr;   // not the rig the figure knows: the boxes alone
            return;
        }
    // The body as tall as the boxes: its hips where theirs are.
    std::vector<Transform> rest;
    m.sample( m_clips[C_IDLE], 0.0f, rest );
    m_bodyScale = m_body.m_ownSize ? 1.0f : HipHeight / fmaxf( rest[m_map[(int)BoneE::PELVIS]].translation.y, 0.1f );
    Vector3 sc = m_body.m_ownSize ? Vector3{ 1.0f, 1.0f, 1.0f } : m_look.m_scale;
    Matrix  place = MatrixScale( m_bodyScale * sc.x, m_bodyScale * sc.y, m_bodyScale * sc.z );
    // The boxes standing with empty hands (arms hanging, as in the body's first idle frame): each bone's offset.
    WeaponE    weapon = m_look.m_weapon;
    FigurePose still;
    m_look.m_weapon = WeaponE::NONE;
    solve( still );
    m_look.m_weapon = weapon;
    // The limbs' boxes turn about the body's joints (else a box hangs on a lever where the two stances differ), and
    // the arms' and legs' boxes lie along the body's bones; the feet keep their flat soles.
    const char *const child[(int)BoneE::COUNT] = { nullptr,  nullptr,      nullptr,  nullptr,  "lowerarm_l",
                                                   "hand_l", "lowerarm_r", "hand_r", "calf_l", "foot_l",
                                                   "",       "calf_r",     "foot_r", "" };
    for ( int b = 0; b < (int)BoneE::COUNT; ++b )
    {
        Matrix box = m_bones[b];
        if ( child[b] )
        {
            Vector3 boxJoint = Vector3Transform( { 0.0f, 0.0f, 0.0f }, box );
            Vector3 joint = Vector3Transform( rest[m_map[b]].translation, place );
            Matrix  turn = MatrixIdentity();
            int     c = m.bone( child[b] );
            if ( c >= 0 )
            {
                Vector3 boxAxis =
                    Vector3Normalize( Vector3Subtract( Vector3Transform( { 0.0f, -1.0f, 0.0f }, box ), boxJoint ) );
                Vector3 axis =
                    Vector3Normalize( Vector3Subtract( Vector3Transform( rest[c].translation, place ), joint ) );
                turn = QuaternionToMatrix( QuaternionFromVector3ToVector3( boxAxis, axis ) );
            }
            box = MatrixMultiply(
                MatrixMultiply( MatrixMultiply( box, MatrixTranslate( -boxJoint.x, -boxJoint.y, -boxJoint.z ) ), turn ),
                MatrixTranslate( joint.x, joint.y, joint.z ) );
        }
        m_offset[b] =
            MatrixMultiply( box, MatrixInvert( MatrixMultiply( SkinModel::matrix( rest[m_map[b]] ), place ) ) );
    }
    // How far a cycle (both steps) carries the body: the planted foot slides back under the hips as fast as the body
    // goes, so the walk cycles of all figures keep their feet still.
    auto cycleOf = [&]( int c )
    {
        const int              n = 64;
        std::vector<Transform> f;
        std::vector<Vector2>   foot( n + 1 );   // height, ahead of the hips
        // (By the ball of the foot where the body has one: the ankle rolls on over it.)
        int         ball = m.bone( "ball_l" ), hips = m_map[(int)BoneE::PELVIS];
        int         ankle = ball >= 0 ? ball : m_map[(int)BoneE::FOOT_L];
        const float stands = ball >= 0 ? 0.015f : 0.06f;
        float       length = m.length( m_clips[c] ), low = 1e9f;
        for ( int i = 0; i <= n; ++i )
        {
            m.sample( m_clips[c], length * i / n, f );
            foot[i] = { f[ankle].translation.y, f[ankle].translation.z - f[hips].translation.z };
            low = fminf( low, foot[i].x );
        }
        float slide = 0.0f, time = 0.0f;
        for ( int i = 0; i < n; ++i )
            if ( foot[i].x < low + stands && foot[i + 1].x < low + stands )
                slide += foot[i].y - foot[i + 1].y, time += length / n;
        return time > 0.0f ? slide / time * length * m_bodyScale * sc.z : Stride;   // as large as it is drawn
    };
    m_cycle[0] = cycleOf( C_WALK );
    m_cycle[1] = cycleOf( C_JOG );
    m_cycle[2] = cycleOf( C_SPRINT );
    // The weapon held as the boxes hold it, against the forearm.
    solve( still );
    Matrix grip = MatrixMultiply( m_bones[(int)BoneE::WEAPON], MatrixInvert( m_bones[(int)BoneE::FORE_R] ) );
    m_grip = MatrixMultiply( grip, m_offset[(int)BoneE::FORE_R] );
}

void Figure::fallen( const FigurePose &p, std::vector<Transform> &out ) const
{
    const SkinModel &m = *m_body.m_model;
    auto             at = [&]( int c, float t, std::vector<Transform> &to ) { m.sample( m_clips[c], t, to ); };
    const float      rise = m.length( m_clips[C_RISE] ), t = p.m_down;
    if ( p.m_rise )
        at( C_RISE, ( 1.0f - t ) * rise, out );
    else if ( p.m_fall == FallE::SLUMP )
        at( C_RISE, ( 1.0f - ease( 0.0f, 0.9f, t ) * ( 0.6f + 0.4f * t ) ) * rise, out );   // getting up, backwards
    else if ( p.m_fall == FallE::FACE )
    {
        // To its knees, over them, on its face: lying on its back turned about its hips.
        static thread_local std::vector<Transform> flat;
        const int                                  hip = m_map[(int)BoneE::PELVIS];
        at( C_KNEEL, 0.3f * m.length( m_clips[C_KNEEL] ), out );
        at( C_IDLE, 0.0f, flat );
        SkinModel::mix( out, flat, 1.0f - ease( 0.0f, 0.38f, t ) );
        const float pitch = 1.45f * powf( Clamp( ( t - 0.3f ) / 0.42f, 0.0f, 1.0f ), 1.8f );
        const Vector3    knee = out[m_map[(int)BoneE::SHIN_R]].translation;
        const Quaternion over = QuaternionFromAxisAngle( { 1.0f, 0.0f, 0.0f }, pitch );
        for ( Transform &b : out )
        {
            b.translation = Vector3Add( knee, Vector3RotateByQuaternion( Vector3Subtract( b.translation, knee ), over ) );
            b.rotation = QuaternionMultiply( over, b.rotation );
        }
        const float lies = ease( 0.6f, 0.82f, t );
        if ( lies > 0.0f )
        {
            at( C_DEATH, m.length( m_clips[C_DEATH] ), flat );
            const Quaternion belly = QuaternionFromAxisAngle( { 1.0f, 0.0f, 0.0f }, PI );
            const Vector3    from = flat[hip].translation, to = { out[hip].translation.x, 0.0f, out[hip].translation.z };
            const float      thick = 0.2f / m_bodyScale;
            for ( Transform &b : flat )
            {
                b.translation = Vector3RotateByQuaternion( Vector3Subtract( b.translation, from ), belly );
                b.translation = { to.x + b.translation.x, fmaxf( b.translation.y + thick - from.y * 0.5f, 0.05f ),
                                  to.z + b.translation.z };
                b.rotation = QuaternionMultiply( belly, b.rotation );
            }
            SkinModel::mix( out, flat, lies );
        }
    }
    else
        at( C_DEATH, t * m.length( m_clips[C_DEATH] ), out );
}

void Figure::solveSkin( const FigurePose &p )
{
    const SkinModel                           &m = *m_body.m_model;
    static thread_local std::vector<Transform> other, jog;
    auto  at = [&]( int c, float t, std::vector<Transform> &out ) { m.sample( m_clips[c], t, out ); };
    auto  len = [&]( int c ) { return m.length( m_clips[c] ); };
    const FigureMotion &motion = p.m_motion;
    const bool          live = motion.m_on;   // carried on by step: it leans, looks about, lands
    const float         ready = live ? ease( 0.0f, 1.0f, motion.m_ready ) : 1.0f;
    const float         air = live ? ease( 0.0f, 1.0f, motion.m_air ) : ( p.m_air ? 1.0f : 0.0f );
    float speed = p.m_air && !live ? 0.0f : Vector2Length( p.m_vel );
    float cycle = p.m_phase / ( 2.0f * PI );
    // The legs: standing, walking into a jog with the speed (the walk cycle's phase picks the frame), in the air,
    // on a chair, huddled on the floor.
    at( C_IDLE, p.m_time, m_skinPose );
    float walk = Clamp( speed / 0.9f, 0.0f, 1.0f ) * ( 1.0f - p.m_chair ) * ( 1.0f - p.m_sit );
    if ( walk > 0.0f )
    {
        at( C_WALK, cycle * len( C_WALK ), other );
        Vector2 run = gaits( speed );
        if ( run.x > 0.0f )
        {
            at( C_JOG, cycle * len( C_JOG ), jog );
            SkinModel::mix( other, jog, run.x );
        }
        if ( run.y > 0.0f )
        {
            at( C_SPRINT, cycle * len( C_SPRINT ), jog );
            SkinModel::mix( other, jog, run.y );
        }
        SkinModel::mix( m_skinPose, other, walk );
        // Sideways and at a slant (the clips only go ahead): the hips turn half the way there, the chest stays, and
        // each foot swings along the line one goes on, as far as it swung ahead. So a foot that stands stays where it
        // is on the floor.
        float lead = p.m_lead * walk;
        if ( fabsf( lead ) > 0.02f && m_spine >= 0 )
        {
            const int hip = m_map[(int)BoneE::PELVIS];
            const int thigh[2] = { m_map[(int)BoneE::THIGH_L], m_map[(int)BoneE::THIGH_R] };
            const int shin[2] = { m_map[(int)BoneE::SHIN_L], m_map[(int)BoneE::SHIN_R] };
            const int foot[2] = { m_map[(int)BoneE::FOOT_L], m_map[(int)BoneE::FOOT_R] };
            Vector3   swing[2];
            for ( int i = 0; i < 2; ++i )
                swing[i] = Vector3Subtract( m_skinPose[foot[i]].translation, m_skinPose[thigh[i]].translation );
            float      hips = Clamp( lead * 0.55f, -0.8f, 0.8f );
            Quaternion q = QuaternionFromAxisAngle( { 0.0f, 1.0f, 0.0f }, hips );
            m.turn( m_skinPose, hip, q, m_skinPose[hip].translation );
            m.turn( m_skinPose, m_spine, QuaternionInvert( q ), m_skinPose[m_spine].translation );
            for ( int i = 0; i < 2; ++i )
            {
                Vector3 a = m_skinPose[thigh[i]].translation;
                Vector3 goal = { a.x + swing[i].x * cosf( hips ) + swing[i].z * sinf( lead ), a.y + swing[i].y,
                                 a.z - swing[i].x * sinf( hips ) + swing[i].z * cosf( lead ) };
                m.reach( m_skinPose, thigh[i], shin[i], foot[i], goal );
            }
        }
    }
    if ( live && air < 1.0f && p.m_chair <= 0.0f && p.m_sit <= 0.0f && p.m_roll <= 0.0f && p.m_down <= 0.0f )
    {
        // Its weight goes from one leg to the other while it stands; the knees give as it lands; turning where it
        // stands it lifts its feet, one after the other. The feet stay where they are else.
        const float still = 1.0f - walk, unit = 1.0f / m_bodyScale;
        const float down = motion.m_dip > 0.72f ? ease( 1.0f, 0.72f, motion.m_dip ) : ease( 0.0f, 0.72f, motion.m_dip );
        const float sway = 0.028f * still * sinf( 0.47f * p.m_time + 1.7f * p.m_who );
        const float dip = 0.2f * motion.m_dipBy * down + 0.012f * still * fabsf( sinf( 0.47f * p.m_time + 1.7f * p.m_who ) );
        const float turning = still * Clamp( fabsf( motion.m_turn ) / 2.2f, 0.0f, 1.0f );
        const int   thigh[2] = { m_map[(int)BoneE::THIGH_L], m_map[(int)BoneE::THIGH_R] };
        const int   shin[2] = { m_map[(int)BoneE::SHIN_L], m_map[(int)BoneE::SHIN_R] };
        const int   foot[2] = { m_map[(int)BoneE::FOOT_L], m_map[(int)BoneE::FOOT_R] };
        Vector3     goal[2];
        for ( int i = 0; i < 2; ++i )
        {
            goal[i] = m_skinPose[foot[i]].translation;
            goal[i].y += 0.1f * unit * turning * fmaxf( 0.0f, sinf( motion.m_step + ( i ? PI : 0.0f ) ) );
        }
        for ( Transform &t : m_skinPose )
            t.translation = Vector3Add( t.translation, { sway * unit, -dip * unit, 0.0f } );
        for ( int i = 0; i < 2; ++i ) m.reach( m_skinPose, thigh[i], shin[i], foot[i], goal[i], { 0.0f, 0.0f, 1.0f } );
    }
    if ( air > 0.0f )
    {
        at( C_JUMP, p.m_time, other );
        SkinModel::mix( m_skinPose, other, air );
    }
    if ( p.m_chair > 0.0f )
    {
        at( C_CHAIR, p.m_time, other );
        SkinModel::mix( m_skinPose, other, p.m_chair );
    }
    if ( p.m_sit > 0.0f )
    {
        at( C_CROUCH, p.m_time, other );
        SkinModel::mix( m_skinPose, other, p.m_sit );
    }
    // A dodge roll takes the whole body; a heavy blow throws it back.
    if ( p.m_roll > 0.0f )
    {
        at( C_ROLL, p.m_roll * len( C_ROLL ), other );
        SkinModel::mix( m_skinPose, other, 1.0f );
    }
    if ( p.m_knock > 0.0f )
    {
        at( C_KNOCK, ( 1.0f - p.m_knock ) * len( C_KNOCK ), other );
        SkinModel::mix( m_skinPose, other, Clamp( p.m_knock * 3.0f, 0.0f, 1.0f ) );
    }
    // The arms: the rifle aimed and its kick; the hammer or the baton ready, the blows, the shield up; empty hands
    // cast (Ione's swarm) or swing as they walk.
    float upright = ( 1.0f - p.m_chair ) * ( 1.0f - p.m_sit ) * ( 1.0f - p.m_down ) *
                    ( p.m_roll > 0.0f ? 0.0f : 1.0f ) * ( 1.0f - Clamp( p.m_knock * 3.0f, 0.0f, 1.0f ) );
    bool  hand = m_look.m_weapon == WeaponE::HAMMER || m_look.m_weapon == WeaponE::BATON;
    if ( m_look.m_suit && m_look.m_weapon == WeaponE::RIFLE )
    {
        at( C_AIM, 0.0f, other );
        m.layer( m_skinPose, other, upright, 0.3f );
        if ( p.m_recoil > 0.0f )
        {
            at( C_SHOOT, ( 1.0f - p.m_recoil ) * fminf( len( C_SHOOT ), 0.35f ), other );
            m.layer( m_skinPose, other, upright, 0.3f );
        }
    }
    else if ( m_look.m_suit && hand )
    {
        at( C_READY, p.m_time, other );
        m.layer( m_skinPose, other, upright * ( 1.0f - 0.5f * walk ) * ready, 0.6f );
    }
    else if ( m_look.m_suit && live && m_body.m_ownSize && ready > 0.0f && p.m_recoil <= 0.0f )
    {
        // Empty hands of a hero in a fight: raised, the swarm at their fingertips.
        at( C_CHARM, p.m_time, other );
        m.layer( m_skinPose, other, 0.75f * upright * ready * ( 1.0f - 0.4f * walk ), 0.6f );
    }
    else if ( m_look.m_suit && p.m_recoil > 0.0f )
    {
        at( C_CAST, ( 1.0f - p.m_recoil ) * fminf( len( C_CAST ), 0.5f ), other );
        m.layer( m_skinPose, other, upright, 0.5f );
    }
    if ( hand && p.m_swing >= 0 )
    {
        // The game's blow lands at half its time, the clip's at a little less than half of its own.
        int   c = p.m_swing == 0 ? C_BLOW_A : ( p.m_swing == 1 ? C_BLOW_B : C_BLOW_C );
        float t = p.m_swingT, at45 = t < 0.5f ? t * 0.9f : 0.45f + ( t - 0.5f ) * 1.1f;
        at( c, at45 * len( c ), other );
        m.layer( m_skinPose, other, upright * ease( 0.0f, 0.08f, t ) * ( 1.0f - ease( 0.88f, 1.0f, t ) ), 1.0f );
    }
    bool shield = m_look.m_weapon == WeaponE::HAMMER;   // the hammer's arm carries a shield on the other
    if ( p.m_block > 0.0f && !shield )
    {
        at( C_BLOCK, len( C_BLOCK ) * 0.5f, other );
        m.layer( m_skinPose, other, upright * p.m_block, 1.0f );
    }
    // A hit: the chest flinches.
    if ( p.m_hit > 0.0f )
    {
        at( C_HIT, ( 1.0f - p.m_hit ) * fminf( len( C_HIT ), 0.5f ), other );
        m.layer( m_skinPose, other, upright * p.m_hit * 0.8f, 1.0f );
    }
    if ( live && upright > 0.0f && m_spine >= 0 )
    {
        // The chest tips: into the way it goes, away from what hit it, into its own blow, back from its own shot.
        Vector2 tip = motion.m_lean;
        if ( p.m_hit > 0.0f )
            tip = Vector2Subtract( tip, Vector2Scale( { sinf( p.m_hitFrom ), cosf( p.m_hitFrom ) }, 0.32f * p.m_hit ) );
        if ( p.m_swing >= 0 ) tip.y += 0.16f * sinf( PI * Clamp( p.m_swingT * 1.25f - 0.15f, 0.0f, 1.0f ) );
        tip.y -= 0.06f * p.m_recoil;
        float far = Vector2Length( tip ) * upright;
        if ( far > 0.004f )
        {
            Vector3 axis = Vector3Normalize( { tip.y, 0.0f, -tip.x } );
            m.turn( m_skinPose, m_spine, QuaternionFromAxisAngle( axis, fminf( far, 0.45f ) ),
                    m_skinPose[m_spine].translation );
            // The eyes stay on the way.
            int neck = m_neck >= 0 ? m_neck : m.head();
            m.turn( m_skinPose, neck, QuaternionFromAxisAngle( axis, -0.6f * fminf( far, 0.45f ) ),
                    m_skinPose[neck].translation );
        }
    }
    if ( p.m_down > 0.0f )
    {
        fallen( p, other );
        SkinModel::mix( m_skinPose, other, Clamp( p.m_down * 5.0f, 0.0f, 1.0f ) );
    }

    // Where the body stands (on a chair its hips on the seat).
    Vector3 sc = m_body.m_ownSize ? Vector3{ 1.0f, 1.0f, 1.0f } : m_look.m_scale;
    float   k = m_bodyScale, y = p.m_pos.y;
    if ( p.m_chair > 0.0f ) y = Lerp( y, p.m_seat + 0.1f - m.hipHeight( m_clips[C_CHAIR] ) * k * sc.y, p.m_chair );
    m_place = MatrixMultiply( MatrixMultiply( MatrixScale( k * sc.x, k * sc.y, k * sc.z ), MatrixRotateY( p.m_yaw ) ),
                              MatrixTranslate( p.m_pos.x, y, p.m_pos.z ) );
    Matrix toBody = MatrixInvert( m_place );
    // Feet on steps and edges: the body sinks to the lower floor, the leg on the higher one bends.
    if ( g_ground && !p.m_air && p.m_down <= 0.0f && p.m_chair <= 0.0f && p.m_roll <= 0.0f )
    {
        const BoneE thighs[2] = { BoneE::THIGH_L, BoneE::THIGH_R }, shins[2] = { BoneE::SHIN_L, BoneE::SHIN_R },
                    feet[2] = { BoneE::FOOT_L, BoneE::FOOT_R };
        float       rise[2] = { 0.0f, 0.0f };
        for ( int i = 0; i < 2; ++i )
        {
            Vector3 foot = Vector3Transform( m_skinPose[m_map[(int)feet[i]]].translation, m_place );
            float   g = g_ground( foot.x, foot.z );
            if ( g > -100.0f && fabsf( g - p.m_pos.y ) < 0.6f ) rise[i] = g - p.m_pos.y;
        }
        if ( fabsf( rise[0] ) > 0.03f || fabsf( rise[1] ) > 0.03f )
        {
            float   sink = fminf( 0.0f, fminf( rise[0], rise[1] ) );
            Vector3 down = Vector3Subtract( Vector3Transform( { 0.0f, sink, 0.0f }, toBody ),
                                            Vector3Transform( { 0.0f, 0.0f, 0.0f }, toBody ) );
            for ( Transform &t : m_skinPose ) t.translation = Vector3Add( t.translation, down );
            for ( int i = 0; i < 2; ++i )
            {
                float lift = rise[i] - sink;
                if ( lift < 0.03f ) continue;
                Vector3 foot = Vector3Transform( m_skinPose[m_map[(int)feet[i]]].translation, m_place );
                Vector3 goal = Vector3Transform( { foot.x, foot.y + lift, foot.z }, toBody );
                m.reach( m_skinPose, m_map[(int)thighs[i]], m_map[(int)shins[i]], m_map[(int)feet[i]], goal );
            }
        }
    }
    // The shield up: the left forearm upright in front of the chest, the elbow down and out, the plate turned to face
    // ahead (the clips block with a sword in the right hand).
    float raise = shield && m_handL >= 0 ? p.m_block * Clamp( ( upright - 0.5f ) * 2.0f, 0.0f, 1.0f ) : 0.0f;
    if ( raise > 0.0f )
    {
        // The hand ahead and in, at shoulder height, at three quarters of the arm's reach (so the elbow bends).
        int     upper = m_map[(int)BoneE::UPPER_L], fore = m_map[(int)BoneE::FORE_L];
        Vector3 shoulder = m_skinPose[upper].translation;
        float   out = shoulder.x > 0.0f ? 1.0f : -1.0f;
        float   reachLen = Vector3Distance( shoulder, m_skinPose[fore].translation ) +
                           Vector3Distance( m_skinPose[fore].translation, m_skinPose[m_handL].translation );
        Vector3 goal = Vector3Add(
            shoulder, Vector3Scale( Vector3Normalize( { -0.42f * out, -0.06f, 0.9f } ), 0.74f * reachLen ) );
        m.reach( m_skinPose, upper, fore, m_handL, Vector3Lerp( m_skinPose[m_handL].translation, goal, raise ),
                 { 0.6f * out, -1.0f, 0.0f } );
        // Turn the forearm about itself until the plate (its part's +z) faces ahead.
        Vector3 elbow = m_skinPose[fore].translation, axis = Vector3Subtract( m_skinPose[m_handL].translation, elbow );
        if ( Vector3Length( axis ) > 1e-4f )
        {
            axis = Vector3Normalize( axis );
            Matrix  frame = MatrixMultiply( m_offset[(int)BoneE::FORE_L], SkinModel::matrix( m_skinPose[fore] ) );
            Vector3 face = Vector3Subtract( Vector3Transform( { 0.0f, 0.0f, 1.0f }, frame ),
                                            Vector3Transform( { 0.0f, 0.0f, 0.0f }, frame ) );
            Vector3 ahead = { 0.0f, 0.0f, 1.0f };
            face = Vector3Subtract( face, Vector3Scale( axis, Vector3DotProduct( face, axis ) ) );
            ahead = Vector3Subtract( ahead, Vector3Scale( axis, Vector3DotProduct( ahead, axis ) ) );
            if ( Vector3Length( face ) > 1e-4f && Vector3Length( ahead ) > 1e-4f )
            {
                face = Vector3Normalize( face ), ahead = Vector3Normalize( ahead );
                float angle = atan2f( Vector3DotProduct( Vector3CrossProduct( face, ahead ), axis ),
                                      Vector3DotProduct( face, ahead ) );
                m.turn( m_skinPose, fore, QuaternionFromAxisAngle( axis, angle * raise ), elbow );
            }
        }
    }
    // The rifle shouldered and aimed along the heading (the clips hold a pistol): the chest turns its left shoulder
    // forward, the head looks on ahead, the butt sits in front of the right shoulder, both hands take the gun.
    bool   shouldered = m_look.m_suit && m_look.m_weapon == WeaponE::RIFLE && upright > 0.5f && m_handL >= 0 &&
                        m_handR >= 0 && m_spine >= 0;
    Matrix rifle = {};
    if ( shouldered )
    {
        const float unit = 1.0f / m_bodyScale;   // a metre in the body's space
        // The shoulders' line at a fixed angle (the clip's chest and the stride's twist taken out).
        Vector3 across = Vector3Subtract( m_skinPose[m_map[(int)BoneE::UPPER_L]].translation,
                                          m_skinPose[m_map[(int)BoneE::UPPER_R]].translation );
        const float ease1 = 1.0f - ready;   // at ease: the gun low across the body; running so: up across the chest
        float   now = atan2f( -across.z, across.x ), want = Lerp( -0.5f, -0.12f, ease1 );
        m.turn( m_skinPose, m_spine, QuaternionFromAxisAngle( { 0.0f, 1.0f, 0.0f }, want - now ),
                m_skinPose[m_spine].translation );
        int neck = m_neck >= 0 ? m_neck : m.head();
        m.turn( m_skinPose, neck, QuaternionFromAxisAngle( { 0.0f, 1.0f, 0.0f }, Lerp( 0.4f, 0.08f, ease1 ) ),
                m_skinPose[neck].translation );
        // The barrel a little low while running, up with the kick; the gun rides back with it.
        float   amp = Clamp( speed / 4.2f, 0.0f, 1.0f );
        float   tilt = 0.07f + 0.025f * amp * sinf( 2.0f * p.m_phase ) - 0.14f * p.m_recoil;
        Vector3 dir = { 0.0f, -sinf( tilt ), cosf( tilt ) };
        Vector3 shoulder = m_skinPose[m_map[(int)BoneE::UPPER_R]].translation;
        float   inward = shoulder.x < 0.0f ? 1.0f : -1.0f;
        Vector3 seat = { 0.035f * inward, -0.045f, 0.07f };
        if ( ease1 > 0.0f )
        {
            const float port = Clamp( ( speed - 1.6f ) / 1.6f, 0.0f, 1.0f );
            const float nod = 0.02f * amp * sinf( 2.0f * p.m_phase ), up = Lerp( -0.5f, 0.55f, port ) + nod,
                        over = Lerp( 0.72f, 0.95f, port );
            seat = Vector3Lerp( seat, Vector3Lerp( { 0.02f * inward, -0.17f, -0.02f }, { 0.0f, -0.36f, 0.13f }, port ), ease1 );
            dir = Vector3Normalize( Vector3Lerp( dir, { inward * sinf( over ) * cosf( up ), sinf( up ), cosf( over ) * cosf( up ) },
                                                 ease1 ) );
        }
        Vector3 butt = Vector3Add( shoulder, Vector3Scale( seat, unit ) );
        Vector3 origin = Vector3Add( butt, Vector3Scale( dir, ( 0.4f - 0.04f * p.m_recoil ) * unit ) );
        Vector3 gunAt = Vector3Transform( origin, m_place );
        Vector3 aim =
            Vector3Normalize( Vector3Subtract( Vector3Transform( Vector3Add( origin, dir ), m_place ), gunAt ) );
        Vector3 size = m_body.m_ownSize ? Vector3{ 1.0f, 1.0f, 1.0f } : m_look.m_scale;
        rifle = MatrixMultiply( MatrixScale( size.x, size.y, size.z ), along( aim, { 0.0f, 1.0f, 0.0f }, gunAt ) );
        // The right wrist behind the grip, the left under the fore end; each hand then points along the gun.
        auto onGun = [&]( Vector3 v ) { return Vector3Transform( Vector3Transform( v, rifle ), toBody ); };
        // The elbows down and a little out (the right one would stick out behind, as a pistol is held).
        m.reach( m_skinPose, m_map[(int)BoneE::UPPER_R], m_map[(int)BoneE::FORE_R], m_handR,
                 onGun( { 0.0f, -0.075f, -0.17f } ), { -0.45f * inward, -1.0f, 0.0f } );
        m.reach( m_skinPose, m_map[(int)BoneE::UPPER_L], m_map[(int)BoneE::FORE_L], m_handL,
                 onGun( { 0.03f, -0.085f, 0.19f } ), { 0.3f * inward, -1.0f, 0.0f } );
        auto point = [&]( int hand, int knuckle, Vector3 v )
        {
            if ( knuckle < 0 ) return;
            Vector3 wrist = m_skinPose[hand].translation;
            Vector3 pointing = Vector3Subtract( m_skinPose[knuckle].translation, wrist );
            Vector3 to = Vector3Subtract( onGun( v ), onGun( { 0.0f, 0.0f, 0.0f } ) );
            if ( Vector3Length( pointing ) < 1e-4f ) return;
            m.turn( m_skinPose, hand,
                    QuaternionFromVector3ToVector3( Vector3Normalize( pointing ), Vector3Normalize( to ) ), wrist );
        };
        point( m_handR, m_knuckleR, { 0.0f, -0.3f, 1.0f } );
        point( m_handL, m_knuckleL, { -0.35f, 0.25f, 1.0f } );
    }
    // The head to what it watches, half by the neck, half by itself.
    if ( live && fabsf( motion.m_look ) > 0.01f && upright > 0.0f )
        for ( int b : { m_neck >= 0 ? m_neck : m.head(), m.head() } )
            m.turn( m_skinPose, b, QuaternionFromAxisAngle( { 0.0f, 1.0f, 0.0f }, 0.5f * motion.m_look * upright ),
                    m_skinPose[b].translation );
    for ( int b = 0; b < (int)BoneE::COUNT; ++b )
        m_bones[b] =
            MatrixMultiply( MatrixMultiply( m_offset[b], SkinModel::matrix( m_skinPose[m_map[b]] ) ), m_place );
    m_bones[(int)BoneE::WEAPON] =
        shouldered
            ? rifle
            : MatrixMultiply( MatrixMultiply( m_grip, SkinModel::matrix( m_skinPose[m_map[(int)BoneE::FORE_R]] ) ),
                              m_place );
    finish( p );
}

void Figure::pose( std::vector<Drawable> &out )
{
    pose( own(), { -1.0f, 0.0f, 0.0f, 0.0f }, out );
}

void Figure::pose( const FigurePose &p, Vector4 glow, std::vector<Drawable> &out )
{
    if ( m_body.m_model )
        solveSkin( p );
    else
        solve( p );
    m_root = MatrixMultiply( MatrixRotateY( p.m_yaw ), MatrixTranslate( p.m_pos.x, p.m_pos.y, p.m_pos.z ) );
    m_lit = 1.0f - 0.95f * Clamp( p.m_down * 1.5f, 0.0f, 1.0f );   // the gear's lamps die with their bearer
    emit( glow, true, out );
}

void Figure::emit( Vector4 glow, bool body, std::vector<Drawable> &out )
{
    const bool skinned = m_body.m_model != nullptr;
    // On a body the clothes are the shader's and a bare head is the body's own: those boxes stay away.
    for ( const Part &part : m_parts )
    {
        if ( m_gear )
        {
            // Under its own gear: of the boxes only the weapon and the shield (and a frame's plates if it keeps them).
            const bool weapon = part.m_bone == BoneE::WEAPON;
            if ( weapon && !m_gear->m_weapon ) continue;
            if ( part.m_gear && !m_gear->m_shield ) continue;
            if ( !weapon && !part.m_gear && !m_gear->m_plates ) continue;
        }
        if ( skinned && m_body.m_dressed && part.m_bone != BoneE::WEAPON && !part.m_gear &&
             !( m_body.m_helmet && part.m_bone == BoneE::HEAD ) )
            continue;
        if ( skinned && !m_look.m_suit ) continue;
        if ( skinned && !m_look.m_helmet && part.m_bone == BoneE::HEAD && part.m_surface != m_look.m_metal ) continue;
        Drawable d;
        d.m_mesh = part.m_mesh;
        d.m_surface = part.m_surface;
        d.m_transform = m_bones[(int)part.m_bone];
        d.m_emissive = part.m_visor && glow.x >= 0.0f ? glow : part.m_emissive;
        d.m_spotShadow = false;   // the lamp sits on the figure: no shadow of itself
        out.push_back( d );
    }
    if ( m_gear ) emitGear( out );
    if ( !skinned || !body || !m_body.m_shown ) return;
    // The body under the plates: skinned meshes on their bones, rigid ones (eyes) and the hair on the head.
    const SkinModel     &m = *m_body.m_model;
    std::vector<Matrix> &bones = nextBones();
    m.skin( m_skinPose, bones );
    Matrix head = MatrixMultiply( bones[m.head()], m_place );
    float  neck = m.m_body.bindPose[m.head()].translation.y - 0.07f;
    for ( int i = 0; i < m.m_body.meshCount && i < (int)m_body.m_surfaces.size(); ++i )
    {
        Drawable d;
        d.m_mesh = m.m_body.meshes[i];
        d.m_surface = m_body.m_surfaces[i];
        d.m_transform = m_place;
        if ( m.m_skinned[i] )
        {
            d.m_bones = bones.data();
            d.m_boneCount = (int)bones.size();
        }
        else
            d.m_transform = head;
        d.m_tint = { m_body.m_cloth.x, m_body.m_cloth.y, m_body.m_cloth.z, neck };
        d.m_spotShadow = false;
        out.push_back( d );
    }
    if ( ( m_look.m_suit && m_look.m_helmet ) || m_body.m_dressed ) return;
    for ( auto [k, surface] :
          { std::pair{ m_body.m_hair, m_body.m_hairSurface }, std::pair{ m_body.m_brows, m_body.m_browSurface } } )
    {
        if ( k < 0 || k >= (int)m.m_hair.size() || surface < 0 ) continue;
        for ( int i = 0; i < m.m_hair[k].meshCount; ++i )
        {
            Drawable d;
            d.m_mesh = m.m_hair[k].meshes[i];
            d.m_surface = surface;
            d.m_transform = head;
            d.m_spotShadow = false;
            out.push_back( d );
        }
    }
}

void Figure::emitGear( std::vector<Drawable> &out )
{
    for ( const FigurePiece &piece : m_gear->m_pieces )
    {
        Drawable d;
        d.m_mesh = piece.m_mesh;
        d.m_surface = piece.m_surface;
        d.m_transform = m_bones[(int)piece.m_bone];
        d.m_tint = piece.m_tint;
        d.m_emissive = piece.m_emissive;
        if ( d.m_emissive.x > 0.0f )
        {
            d.m_emissive.x *= m_lit;
            d.m_emissive.y *= m_lit;
            d.m_emissive.z *= m_lit;
        }
        d.m_spotShadow = false;
        out.push_back( d );
    }
    if ( m_gear->m_drapes.empty() ) return;
    // The drapes' skin: from the figure as it stands (each bone at its joint, unturned) to the solved bones. They are
    // made in the figure's own space and drawn where it stands, so that the renderer knows where they are.
    const Vector3        joint[(int)DrapeBoneE::COUNT] = { { 0.0f, HipHeight, 0.0f },
                                                           { 0.0f, HipHeight + 0.1f, 0.0f },
                                                           { 0.11f, HipHeight - 0.04f, 0.0f },
                                                           { -0.11f, HipHeight - 0.04f, 0.0f },
                                                           { 0.11f, HipHeight - 0.04f - Thigh, 0.0f },
                                                           { -0.11f, HipHeight - 0.04f - Thigh, 0.0f } };
    const BoneE          bone[(int)DrapeBoneE::COUNT] = { BoneE::PELVIS,  BoneE::SPINE,  BoneE::THIGH_L,
                                                          BoneE::THIGH_R, BoneE::SHIN_L, BoneE::SHIN_R };
    std::vector<Matrix> &skin = nextBones();
    skin.resize( (int)DrapeBoneE::COUNT );
    const Matrix back = MatrixInvert( m_root );
    for ( int k = 0; k < (int)DrapeBoneE::COUNT; ++k )
        skin[k] = MatrixMultiply(
            MatrixMultiply( MatrixTranslate( -joint[k].x, -joint[k].y, -joint[k].z ), m_bones[(int)bone[k]] ), back );
    for ( const FigureDrape &drape : m_gear->m_drapes )
    {
        Drawable d;
        d.m_mesh = drape.m_mesh;
        d.m_surface = drape.m_surface;
        d.m_transform = m_root;
        d.m_tint = drape.m_tint;
        d.m_bones = skin.data();
        d.m_boneCount = (int)skin.size();
        d.m_spotShadow = false;
        out.push_back( d );
    }
}

}   // namespace spaceopera
