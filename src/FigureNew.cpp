/**
 * @file FigureNew.cpp
 * @brief The looks of the newcomers among the foes (GameFoes4.cpp). Each is to be told apart from above and from afar
 *        by one large thing: the driver by the loop aerial over their head, the pledged by collar and tool in their own
 *        clothes, the medic by the surgeon's lamp on its arm, the loader by the fork, the sealer by the two foam tanks.
 * @author Rene Weller
 */
#include "FigureNew.h"

#include <raymath.h>

#include <cmath>

namespace spaceopera
{

namespace
{

using V = Vector3;

const Vector4 Amber = { 4.6f, 2.4f, 0.4f, 0.0f };   ///< the driver's visor, a warning lamp
const Vector4 Red = { 5.0f, 0.35f, 0.2f, 0.0f };    ///< a collar shut
const Vector4 Green = { 0.5f, 4.2f, 1.6f, 0.0f };   ///< what the medic carries
const Vector4 White = { 5.0f, 5.2f, 5.0f, 0.0f };   ///< the surgeon's lamp
const Vector4 Cell = { 0.5f, 2.6f, 5.0f, 0.0f };    ///< a power cell

const Color Coat = { 58, 48, 44, 255 };
const Color Leather = { 96, 66, 42, 255 };
const Color Linen = { 186, 188, 178, 255 };
const Color Rubber = { 74, 96, 88, 255 };   ///< the medic's apron
const Color Signal = { 226, 164, 34, 255 };   ///< a loader's yellow
const Color Orange = { 214, 92, 30, 255 };
const Color Cream = { 226, 214, 184, 255 };   ///< foam, gone hard
const Color Stripe = { 26, 25, 24, 255 };

/** @brief A closed ring of tube. */
std::vector<V> loop( V middle, V a, V b, int n = 18 )
{
    std::vector<V> p;
    for ( int i = 0; i <= n; ++i )
    {
        const float t = 2.0f * PI * i / n;
        p.push_back( Vector3Add( middle, Vector3Add( Vector3Scale( a, cosf( t ) ), Vector3Scale( b, sinf( t ) ) ) ) );
    }
    return p;
}

/** @brief Sleeves over the forearms and gloves. */
void sleeves( GearKit &kit, Color c )
{
    for ( BoneE fore : { BoneE::FORE_L, BoneE::FORE_R } )
    {
        kit.turned( fore, GearE::CLOTH, c, { 0.0f, -0.27f, 0.0f }, {},
                    { { 0.06f, 0.0f }, { 0.05f, 0.02f }, { 0.058f, 0.2f }, { 0.058f, 0.29f } }, 10 );
        kit.box( fore, GearE::DARK, WHITE, { 0.0f, -0.31f, 0.0f }, { 0.043f, 0.052f, 0.038f }, 0.022f );
    }
}

/** @brief Boots with thick soles. */
void boots( GearKit &kit )
{
    for ( BoneE foot : { BoneE::FOOT_L, BoneE::FOOT_R } )
    {
        kit.box( foot, GearE::DARK, WHITE, { 0.0f, -0.05f, 0.045f }, { 0.066f, 0.045f, 0.145f }, 0.02f );
        kit.box( foot, GearE::DARK, WHITE, { 0.0f, 0.05f, -0.01f }, { 0.062f, 0.075f, 0.066f }, 0.025f );
    }
}

/** @brief The driver: a long dark coat, a blind iron helmet with one amber slit, on the back the sender that holds the
 *         collars, its loop aerial over the head; a goad as long as a man in the hand. */
void driver( GearKit &kit )
{
    const BoneE sp = BoneE::SPINE, hd = BoneE::HEAD, w = BoneE::WEAPON;
    kit.drape( Coat, { { 1.52f, 0.18f, 0.13f },
                       { 1.45f, 0.25f, 0.18f },
                       { 1.30f, 0.255f, 0.2f, 0.01f },
                       { 1.08f, 0.225f, 0.175f },
                       { 0.92f, 0.26f, 0.205f },
                       { 0.70f, 0.29f, 0.24f },
                       { 0.36f, 0.35f, 0.3f } } );
    sleeves( kit, Coat );
    boots( kit );
    // A broad belt, a mantle over the shoulders, its rim in dull yellow.
    kit.turned( BoneE::PELVIS, GearE::CLOTH, Leather, { 0.0f, 0.08f, 0.0f }, {},
                { { 1.0f, 0.0f }, { 1.03f, 0.05f }, { 1.0f, 0.1f } }, 20, { 0.235f, 0.185f } );
    kit.box( BoneE::PELVIS, GearE::BRASS, WHITE, { 0.0f, 0.13f, 0.19f }, { 0.045f, 0.038f, 0.012f }, 0.008f );
    kit.turned( sp, GearE::CLOTH, Coat, { 0.0f, 0.3f, -0.01f }, {},
                { { 0.345f, 0.0f }, { 0.3f, 0.1f }, { 0.16f, 0.21f } }, 22, { 1.05f, 0.74f } );
    kit.turned( sp, GearE::BRASS, WHITE, { 0.0f, 0.295f, -0.01f }, {}, { { 0.35f, 0.0f }, { 0.35f, 0.022f } }, 22,
                { 1.05f, 0.74f } );
    // The helmet: blind iron, one slit all round the front.
    kit.turned( hd, GearE::DARK, WHITE, { 0.0f, -0.03f, 0.0f }, {},
                { { 0.112f, 0.0f }, { 0.13f, 0.05f }, { 0.135f, 0.17f }, { 0.115f, 0.26f }, { 0.0f, 0.3f } }, 20,
                { 1.0f, 1.12f } );
    kit.on( hd, GearE::GLOW, WHITE, Amber )
        .lathe( MatrixMultiply( MatrixScale( 1.0f, 1.0f, 1.12f ), MatrixTranslate( 0.0f, 0.105f, 0.0f ) ),
                { { 0.138f, 0.0f }, { 0.1385f, 0.028f } }, 18, PI * 0.5f - 1.05f, PI * 0.5f + 1.05f );
    kit.box( hd, GearE::METAL, WHITE, { 0.0f, 0.2f, 0.02f }, { 0.014f, 0.085f, 0.15f }, 0.01f );
    // The sender: a box on the back, two masts, the loop over the head with its lamps.
    kit.box( sp, GearE::RUST, WHITE, { 0.0f, 0.24f, -0.25f }, { 0.17f, 0.22f, 0.09f }, 0.02f );
    kit.box( sp, GearE::DARK, WHITE, { 0.0f, 0.13f, -0.345f }, { 0.13f, 0.07f, 0.012f }, 0.008f );
    for ( int i = -1; i <= 1; ++i ) kit.lamp( sp, Red, { i * 0.08f, 0.36f, -0.343f }, { 0.018f, 0.018f, 0.008f } );
    for ( float x : { -0.13f, 0.13f } )
        kit.tube( sp, GearE::METAL, WHITE, { { x, 0.42f, -0.26f }, { x * 1.25f, 0.85f, -0.24f }, { x * 1.5f, 1.02f, -0.12f } },
                  0.016f, 6 );
    kit.tube( sp, GearE::BRASS, WHITE, loop( { 0.0f, 1.03f, 0.02f }, { 0.3f, 0.0f, 0.0f }, { 0.0f, 0.05f, 0.3f }, 26 ),
              0.02f, 7 );
    for ( int i = 0; i < 4; ++i )
    {
        const float a = PI * 0.25f + i * PI * 0.5f;
        kit.lamp( sp, Red, { cosf( a ) * 0.3f, 1.035f + 0.05f * sinf( a ), 0.02f + sinf( a ) * 0.3f },
                  { 0.028f, 0.028f, 0.028f } );
    }
    // The goad: a long haft, two prongs, the spark between them.
    kit.tube( w, GearE::DARK, WHITE, { { 0, 0, -0.62f }, { 0, 0, 0.82f } }, 0.02f, 8 );
    for ( float z : { -0.6f, -0.12f, 0.12f, 0.78f } )
        kit.turned( w, GearE::BRASS, WHITE, { 0, 0, z }, { PI * 0.5f, 0, 0 }, { { 0.027f, 0.0f }, { 0.027f, 0.05f } }, 8 );
    for ( float x : { -1.0f, 1.0f } )
        kit.tube( w, GearE::METAL, WHITE,
                  { { 0, 0, 0.8f }, { x * 0.07f, 0, 0.88f }, { x * 0.07f, 0, 1.0f }, { x * 0.035f, 0, 1.08f } }, 0.013f, 6 );
    kit.lamp( w, Cell, { 0, 0, 0.94f }, { 0.03f, 0.02f, 0.03f } );
}

/** @brief One of the pledged: their own clothes, the collar, the number on the back, what they were handed. */
void pledged( GearKit &kit, int variant, bool freed )
{
    const BoneE sp = BoneE::SPINE, w = BoneE::WEAPON;
    // The number of the debt, a pale patch across the shoulders.
    kit.box( sp, GearE::CLOTH, { 214, 206, 182, 255 }, { 0.0f, 0.34f, -0.165f }, { 0.13f, 0.085f, 0.01f }, 0.006f );
    for ( int i = 0; i < 4; ++i )
        kit.box( sp, GearE::CLOTH, Stripe, { -0.082f + i * 0.055f, 0.34f, -0.177f },
                 { ( i + variant ) % 3 == 0 ? 0.008f : 0.019f, 0.05f, 0.003f }, 0.002f );
    if ( freed )
    {
        // The collar sprung open, hung on the chest: no light in it any more.
        kit.tube( sp, GearE::METAL, WHITE,
                  { { 0.12f, 0.47f, -0.05f }, { 0.13f, 0.42f, 0.09f }, { 0.06f, 0.33f, 0.18f } }, 0.026f, 8 );
        kit.tube( sp, GearE::METAL, WHITE,
                  { { -0.12f, 0.47f, -0.05f }, { -0.13f, 0.42f, 0.09f }, { -0.05f, 0.31f, 0.18f } }, 0.026f, 8 );
        return;
    }
    kit.tube( sp, GearE::METAL, WHITE, loop( { 0.0f, 0.47f, 0.0f }, { 0.118f, 0.0f, 0.0f }, { 0.0f, 0.02f, 0.118f }, 20 ),
              0.032f, 8 );
    kit.box( sp, GearE::DARK, WHITE, { 0.0f, 0.455f, 0.128f }, { 0.045f, 0.04f, 0.026f }, 0.012f );
    kit.lamp( sp, Red, { 0.0f, 0.458f, 0.156f }, { 0.03f, 0.018f, 0.008f } );
    kit.box( sp, GearE::DARK, WHITE, { 0.0f, 0.475f, -0.135f }, { 0.055f, 0.045f, 0.03f }, 0.012f );
    kit.lamp( sp, Red, { 0.0f, 0.5f, -0.166f }, { 0.036f, 0.014f, 0.006f } );
    kit.tube( sp, GearE::METAL, WHITE, { { 0.045f, 0.5f, -0.14f }, { 0.06f, 0.72f, -0.17f } }, 0.006f, 5 );
    if ( variant == 0 )
    {
        // A pipe wrench.
        kit.tube( w, GearE::RUST, WHITE, { { 0, 0, -0.1f }, { 0, 0, 0.46f } }, 0.022f, 8 );
        kit.box( w, GearE::METAL, WHITE, { 0.0f, 0.02f, 0.52f }, { 0.024f, 0.055f, 0.06f }, 0.01f );
        kit.box( w, GearE::METAL, WHITE, { 0.0f, 0.075f, 0.6f }, { 0.022f, 0.022f, 0.05f }, 0.008f );
        kit.box( w, GearE::METAL, WHITE, { 0.0f, -0.02f, 0.6f }, { 0.022f, 0.018f, 0.045f }, 0.008f );
    }
    else if ( variant == 1 )
    {
        // A crowbar, bent at its end.
        kit.tube( w, GearE::METAL, WHITE,
                  { { 0, 0, -0.14f }, { 0, 0, 0.56f }, { 0, 0.03f, 0.64f }, { 0, 0.1f, 0.68f } }, 0.017f, 7 );
        kit.tube( w, GearE::CLOTH, { 170, 40, 34, 255 }, { { 0, 0, -0.08f }, { 0, 0, 0.12f } }, 0.023f, 8 );
    }
    else
    {
        // A slag shovel.
        kit.tube( w, GearE::CLOTH, Leather, { { 0, 0, -0.36f }, { 0, 0, 0.5f } }, 0.018f, 8 );
        kit.box( w, GearE::RUST, WHITE, { 0.0f, 0.01f, 0.66f }, { 0.105f, 0.012f, 0.15f }, 0.01f, { -0.1f, 0.0f, 0.0f } );
        kit.box( w, GearE::METAL, WHITE, { 0.0f, 0.025f, 0.81f }, { 0.1f, 0.008f, 0.012f }, 0.004f );
    }
}

/** @brief The medic: a pale coat over work clothes, two tanks on the back, the surgeon's lamp on its arm over the head,
 *         an injector in both hands. */
void medic( GearKit &kit )
{
    const BoneE sp = BoneE::SPINE, hd = BoneE::HEAD, w = BoneE::WEAPON;
    // A short jacket, a rubber apron before it to the knees, two tails behind (a closed skirt was a white disc from above).
    kit.drape( Linen, { { 1.52f, 0.17f, 0.125f },
                        { 1.45f, 0.24f, 0.175f },
                        { 1.30f, 0.25f, 0.195f, 0.01f },
                        { 1.08f, 0.22f, 0.17f },
                        { 0.86f, 0.225f, 0.178f } } );
    kit.drape( Rubber, { { 1.34f, 0.215f, 0.212f }, { 1.08f, 0.232f, 0.186f }, { 0.86f, 0.236f, 0.192f }, { 0.52f, 0.236f, 0.2f } },
               -0.95f, 0.95f );
    for ( float side : { -1.0f, 1.0f } )
        kit.drape( Linen, { { 0.94f, 0.228f, 0.182f }, { 0.76f, 0.234f, 0.19f }, { 0.58f, 0.236f, 0.196f } },
                   PI + side * 0.5f - 0.42f, PI + side * 0.5f + 0.42f );
    sleeves( kit, Linen );
    boots( kit );
    // Dark bands at the hem of the chest, a broad green one at the arm: a medic's sign without words.
    kit.turned( BoneE::PELVIS, GearE::DARK, WHITE, { 0.0f, 0.1f, 0.0f }, {},
                { { 1.0f, 0.0f }, { 1.02f, 0.03f }, { 1.0f, 0.06f } }, 20, { 0.23f, 0.182f } );
    for ( BoneE upper : { BoneE::UPPER_L, BoneE::UPPER_R } )
        kit.turned( upper, GearE::CLOTH, { 26, 150, 84, 255 }, { 0.0f, -0.2f, 0.0f }, {},
                    { { 0.076f, 0.0f }, { 0.078f, 0.085f } }, 14 );
    for ( float x : { -0.12f, 0.12f } )   // pouches
        kit.box( BoneE::PELVIS, GearE::CLOTH, Leather, { x, 0.05f, 0.19f }, { 0.06f, 0.06f, 0.035f }, 0.018f );
    // The head: a smooth white cap, a mask with two filters, a green visor.
    kit.turned( hd, GearE::CLOTH, Linen, { 0.0f, 0.09f, -0.005f }, {},
                { { 0.122f, 0.0f }, { 0.128f, 0.06f }, { 0.1f, 0.145f }, { 0.0f, 0.175f } }, 20, { 1.0f, 1.12f } );
    kit.box( hd, GearE::DARK, WHITE, { 0.0f, 0.03f, 0.105f }, { 0.06f, 0.055f, 0.045f }, 0.03f );
    for ( float x : { -0.062f, 0.062f } )
        kit.turned( hd, GearE::METAL, WHITE, { x, 0.015f, 0.13f }, { PI * 0.5f, x * 7.0f, 0.0f },
                    { { 0.032f, 0.0f }, { 0.032f, 0.03f }, { 0.0f, 0.034f } }, 12 );
    kit.lamp( hd, Green, { 0.0f, 0.125f, 0.13f }, { 0.085f, 0.022f, 0.014f } );
    // Two tanks, their gauges lit, and the lamp's arm.
    kit.box( sp, GearE::METAL, WHITE, { 0.0f, 0.25f, -0.2f }, { 0.18f, 0.19f, 0.03f }, 0.012f );
    for ( float x : { -0.095f, 0.095f } )
    {
        kit.turned( sp, GearE::CLOTH, Linen, { x, 0.03f, -0.3f }, {},
                    { { 0.0f, 0.0f }, { 0.07f, 0.02f }, { 0.082f, 0.07f }, { 0.082f, 0.38f }, { 0.06f, 0.45f }, { 0.0f, 0.47f } },
                    14 );
        kit.lamp( sp, Green, { x, 0.24f, -0.382f }, { 0.018f, 0.14f, 0.008f } );
    }
    kit.tube( sp, GearE::METAL, WHITE,
              { { 0.2f, 0.36f, -0.22f }, { 0.25f, 0.8f, -0.24f }, { 0.16f, 1.12f, -0.05f }, { 0.0f, 1.16f, 0.2f } },
              0.018f, 7 );
    kit.turned( sp, GearE::METAL, WHITE, { 0.0f, 1.1f, 0.24f }, { 0.3f, 0.0f, 0.0f },
                { { 0.17f, 0.0f }, { 0.15f, 0.05f }, { 0.0f, 0.08f } }, 20 );
    for ( int i = 0; i < 6; ++i )
    {
        const float a = i * PI / 3.0f;
        kit.lamp( sp, White, { cosf( a ) * 0.1f, 1.096f + 0.03f * -sinf( a ), 0.24f + sinf( a ) * 0.1f },
                  { 0.032f, 0.008f, 0.032f }, { 0.3f, 0.0f, 0.0f } );
    }
    // The injector: a body with a green vial on it, three needles.
    kit.box( w, GearE::METAL, WHITE, { 0.0f, 0.0f, 0.06f }, { 0.034f, 0.05f, 0.2f }, 0.014f );
    kit.box( w, GearE::DARK, WHITE, { 0.0f, -0.1f, -0.06f }, { 0.022f, 0.06f, 0.03f }, 0.01f, { 0.3f, 0, 0 } );
    kit.turned( w, GearE::CLOTH, Linen, { 0.0f, 0.075f, -0.06f }, { PI * 0.5f, 0, 0 },
                { { 0.0f, 0.0f }, { 0.036f, 0.01f }, { 0.036f, 0.23f }, { 0.0f, 0.24f } }, 12 );
    kit.lamp( w, Green, { 0.0f, 0.075f, 0.06f }, { 0.038f, 0.038f, 0.09f } );
    for ( int i = -1; i <= 1; ++i )
        kit.tube( w, GearE::METAL, WHITE, { { i * 0.018f, 0, 0.24f }, { i * 0.028f, 0, 0.48f } }, 0.007f, 5 );
}

/** @brief The loader: a frame of yellow beams round a man, the fork over his head, claws for hands, a power cell in a
 *         cage at his back (that is where it can be hurt). */
void loader( GearKit &kit )
{
    const BoneE sp = BoneE::SPINE, pe = BoneE::PELVIS;
    auto        beam = [&]( BoneE b, V at, V half, bool stripes = false )
    {
        kit.box( b, GearE::CLOTH, Signal, at, half, 0.012f );
        if ( !stripes ) return;
        const float step = 0.13f;
        for ( float y = at.y - half.y + 0.07f; y < at.y + half.y - 0.04f; y += step )
            kit.box( b, GearE::CLOTH, Stripe, { at.x, y, at.z }, { half.x + 0.003f, 0.025f, half.z + 0.003f }, 0.004f );
    };
    // The back: a block, the caged cell, the masts from the hips to over the head, the fork forward from them.
    kit.box( sp, GearE::DARK, WHITE, { 0.0f, 0.22f, -0.2f }, { 0.2f, 0.27f, 0.07f }, 0.02f );
    kit.lamp( sp, Cell, { 0.0f, 0.24f, -0.35f }, { 0.115f, 0.17f, 0.07f } );
    for ( float x : { -0.15f, 0.15f } )
        kit.tube( sp, GearE::METAL, WHITE,
                  { { x, 0.0f, -0.24f }, { x, 0.0f, -0.45f }, { x, 0.48f, -0.45f }, { x, 0.48f, -0.24f } }, 0.016f, 6 );
    for ( float y : { 0.08f, 0.24f, 0.4f } )
        kit.tube( sp, GearE::METAL, WHITE, { { -0.15f, y, -0.45f }, { 0.15f, y, -0.45f } }, 0.012f, 6 );
    for ( float x : { -0.27f, 0.27f } )
    {
        beam( sp, { x, 0.42f, -0.24f }, { 0.036f, 0.56f, 0.04f }, true );
        kit.box( sp, GearE::METAL, WHITE, { x * 0.8f, 1.0f, 0.2f }, { 0.05f, 0.018f, 0.48f }, 0.008f );
        kit.box( sp, GearE::METAL, WHITE, { x * 0.8f, 1.02f, 0.68f }, { 0.05f, 0.032f, 0.02f }, 0.008f );
        kit.tube( sp, GearE::METAL, WHITE, { { x, 0.72f, -0.22f }, { x * 0.8f, 0.98f, 0.12f } }, 0.022f, 7 );   // rams
        kit.box( sp, GearE::CLOTH, Signal, { x * 1.22f, 0.47f, 0.0f }, { 0.1f, 0.085f, 0.16f }, 0.03f );
        kit.box( sp, GearE::CLOTH, Stripe, { x * 1.22f, 0.5f, 0.0f }, { 0.104f, 0.02f, 0.164f }, 0.01f );
        kit.lamp( sp, Amber, { x * 1.22f, 0.585f, 0.0f }, { 0.03f, 0.028f, 0.03f } );
    }
    kit.box( sp, GearE::CLOTH, Signal, { 0.0f, 0.97f, -0.24f }, { 0.3f, 0.035f, 0.045f }, 0.012f );
    // The cage before the man: a bar across the chest, a rail round the head.
    kit.box( sp, GearE::CLOTH, Signal, { 0.0f, 0.2f, 0.21f }, { 0.25f, 0.04f, 0.028f }, 0.012f );
    for ( float x : { -0.25f, 0.25f } )
        kit.tube( sp, GearE::CLOTH, Signal, { { x, 0.2f, 0.2f }, { x * 1.05f, 0.24f, 0.0f }, { x, 0.24f, -0.2f } }, 0.024f, 6 );
    kit.tube( sp, GearE::METAL, WHITE,
              { { -0.27f, 0.62f, -0.22f }, { -0.25f, 0.76f, 0.1f }, { -0.12f, 0.8f, 0.24f }, { 0.12f, 0.8f, 0.24f },
                { 0.25f, 0.76f, 0.1f }, { 0.27f, 0.62f, -0.22f } },
              0.018f, 7 );
    kit.lamp( sp, White, { 0.0f, 0.8f, 0.262f }, { 0.06f, 0.022f, 0.012f } );
    // A hard hat.
    kit.turned( BoneE::HEAD, GearE::CLOTH, Signal, { 0.0f, 0.16f, 0.0f }, {},
                { { 0.165f, 0.0f }, { 0.13f, 0.025f }, { 0.112f, 0.1f }, { 0.0f, 0.13f } }, 18 );
    // Hips and legs.
    kit.box( pe, GearE::DARK, WHITE, { 0.0f, 0.06f, -0.16f }, { 0.19f, 0.085f, 0.055f }, 0.02f );
    for ( float side : { 1.0f, -1.0f } )
    {
        const BoneE thigh = side > 0 ? BoneE::THIGH_L : BoneE::THIGH_R, shin = side > 0 ? BoneE::SHIN_L : BoneE::SHIN_R;
        const BoneE foot = side > 0 ? BoneE::FOOT_L : BoneE::FOOT_R;
        const BoneE upper = side > 0 ? BoneE::UPPER_L : BoneE::UPPER_R, fore = side > 0 ? BoneE::FORE_L : BoneE::FORE_R;
        beam( thigh, { side * 0.125f, -0.2f, 0.0f }, { 0.03f, 0.22f, 0.045f } );
        beam( shin, { side * 0.115f, -0.18f, 0.0f }, { 0.03f, 0.22f, 0.05f }, true );
        kit.turned( thigh, GearE::METAL, WHITE, { side * 0.08f, -0.42f, 0.0f }, { 0.0f, 0.0f, -side * PI * 0.5f },
                    { { 0.0f, 0.0f }, { 0.065f, 0.0f }, { 0.065f, 0.09f }, { 0.0f, 0.09f } }, 14 );
        kit.box( foot, GearE::METAL, WHITE, { side * 0.02f, -0.055f, 0.05f }, { 0.12f, 0.045f, 0.2f }, 0.018f );
        kit.box( foot, GearE::CLOTH, Signal, { side * 0.02f, 0.0f, 0.06f }, { 0.1f, 0.03f, 0.14f }, 0.018f );
        // The arms: a beam outside, a ram, the claw round the hand.
        beam( upper, { side * 0.09f, -0.14f, 0.0f }, { 0.03f, 0.17f, 0.045f } );
        kit.box( fore, GearE::CLOTH, Signal, { side * 0.02f, -0.14f, 0.0f }, { 0.085f, 0.13f, 0.08f }, 0.025f );
        kit.box( fore, GearE::CLOTH, Stripe, { side * 0.02f, -0.12f, 0.0f }, { 0.088f, 0.028f, 0.083f }, 0.01f );
        kit.box( fore, GearE::DARK, WHITE, { side * 0.02f, -0.3f, 0.0f }, { 0.075f, 0.05f, 0.075f }, 0.02f );
        for ( int i = 0; i < 3; ++i )
        {
            const float a = i * PI * 2.0f / 3.0f + ( side > 0 ? 0.0f : PI );
            const V     out = { cosf( a ), 0.0f, sinf( a ) };
            kit.tube( fore, GearE::METAL, WHITE,
                      { { side * 0.02f + out.x * 0.06f, -0.33f, out.z * 0.06f },
                        { side * 0.02f + out.x * 0.12f, -0.43f, out.z * 0.12f },
                        { side * 0.02f + out.x * 0.045f, -0.54f, out.z * 0.045f } },
                      0.024f, 6 );
        }
    }
}

/** @brief The sealer: an orange suit grown over with drops of foam, two fat tanks on the back, a hose to the lance. */
void sealer( GearKit &kit )
{
    const BoneE sp = BoneE::SPINE, hd = BoneE::HEAD, w = BoneE::WEAPON;
    boots( kit );
    sleeves( kit, Orange );
    // An apron of rubber.
    kit.drape( { 62, 60, 58, 255 }, { { 1.28f, 0.2f, 0.185f }, { 1.05f, 0.215f, 0.19f }, { 0.9f, 0.24f, 0.21f }, { 0.55f, 0.25f, 0.24f } },
               -1.0f, 1.0f );
    kit.turned( BoneE::PELVIS, GearE::CLOTH, Orange, { 0.0f, 0.06f, 0.0f }, {},
                { { 1.0f, 0.0f }, { 1.04f, 0.045f }, { 1.0f, 0.09f } }, 20, { 0.215f, 0.17f } );
    // The hood and its round window.
    kit.turned( hd, GearE::CLOTH, Orange, { 0.0f, -0.06f, -0.005f }, {},
                { { 0.15f, 0.0f }, { 0.142f, 0.08f }, { 0.148f, 0.18f }, { 0.115f, 0.28f }, { 0.0f, 0.315f } }, 20,
                { 1.0f, 1.08f } );
    kit.turned( hd, GearE::DARK, WHITE, { 0.0f, 0.105f, 0.105f }, { PI * 0.5f, 0.0f, 0.0f },
                { { 0.0f, 0.0f }, { 0.1f, 0.0f }, { 0.1f, 0.045f }, { 0.082f, 0.05f } }, 18 );
    kit.on( hd, GearE::GLOW, WHITE, { 1.5f, 1.1f, 0.5f, 0.0f } )
        .cylinder( MatrixMultiply( MatrixRotateX( PI * 0.5f ), MatrixTranslate( 0.0f, 0.105f, 0.14f ) ), 0.08f, 0.012f, 18 );
    kit.turned( hd, GearE::METAL, WHITE, { 0.075f, -0.01f, 0.1f }, { PI * 0.5f, 0.5f, 0.0f },
                { { 0.0f, 0.0f }, { 0.042f, 0.0f }, { 0.042f, 0.06f }, { 0.0f, 0.065f } }, 12 );
    // The tanks: as high as the head, cream with a red band; the hose over the shoulder to the lance.
    for ( float x : { -0.155f, 0.155f } )
    {
        kit.turned( sp, GearE::CLOTH, Cream, { x, -0.06f, -0.31f }, {},
                    { { 0.0f, 0.0f }, { 0.11f, 0.03f }, { 0.14f, 0.1f }, { 0.14f, 0.56f }, { 0.1f, 0.67f }, { 0.0f, 0.71f } }, 18 );
        kit.turned( sp, GearE::CLOTH, { 178, 34, 28, 255 }, { x, 0.32f, -0.31f }, {}, { { 0.143f, 0.0f }, { 0.143f, 0.07f } }, 18 );
        kit.turned( sp, GearE::BRASS, WHITE, { x, 0.64f, -0.31f }, {}, { { 0.035f, 0.0f }, { 0.035f, 0.06f }, { 0.0f, 0.065f } }, 10 );
        kit.lamp( sp, Amber, { x, 0.17f, -0.452f }, { 0.02f, 0.08f, 0.008f } );
    }
    kit.box( sp, GearE::METAL, WHITE, { 0.0f, 0.22f, -0.19f }, { 0.22f, 0.2f, 0.028f }, 0.012f );
    kit.tube( sp, GearE::DARK, WHITE,
              { { -0.155f, 0.68f, -0.31f }, { -0.27f, 0.66f, -0.16f }, { -0.33f, 0.46f, 0.05f }, { -0.27f, 0.2f, 0.2f } }, 0.03f, 8 );
    // The lance: a pump body, a fat pipe, the nozzle's funnel, foam hardened at its lip.
    kit.box( w, GearE::METAL, WHITE, { 0.0f, 0.0f, 0.02f }, { 0.045f, 0.06f, 0.17f }, 0.018f );
    kit.box( w, GearE::DARK, WHITE, { 0.0f, -0.1f, -0.08f }, { 0.022f, 0.06f, 0.03f }, 0.01f, { 0.3f, 0, 0 } );
    kit.turned( w, GearE::CLOTH, Orange, { 0.0f, 0.02f, 0.18f }, { PI * 0.5f, 0, 0 },
                { { 0.042f, 0.0f }, { 0.042f, 0.34f }, { 0.05f, 0.35f }, { 0.095f, 0.5f }, { 0.08f, 0.5f } }, 14 );
    kit.on( w, GearE::CLOTH, Cream ).blob( MatrixTranslate( 0.0f, -0.01f, 0.67f ), { 0.075f, 0.07f, 0.045f }, 0.35f, 5u, 6 );
    // What has dripped on them and set.
    kit.on( sp, GearE::CLOTH, Cream ).blob( MatrixTranslate( 0.25f, 0.5f, 0.02f ), { 0.1f, 0.05f, 0.09f }, 0.4f, 9u, 6 );
    kit.on( sp, GearE::CLOTH, Cream ).blob( MatrixTranslate( -0.08f, 0.2f, 0.17f ), { 0.07f, 0.09f, 0.03f }, 0.4f, 13u, 6 );
    kit.on( BoneE::SHIN_L, GearE::CLOTH, Cream ).blob( MatrixTranslate( 0.02f, -0.24f, 0.05f ), { 0.06f, 0.09f, 0.04f }, 0.4f, 21u, 6 );
    kit.on( BoneE::FOOT_R, GearE::CLOTH, Cream ).blob( MatrixTranslate( 0.0f, 0.02f, 0.08f ), { 0.07f, 0.04f, 0.09f }, 0.4f, 25u, 6 );
}

/** @brief The spotter: a long grey-green cape, a mast on the back with a red lamp higher than anyone's head, a
 *         rangefinder as wide as the arms reach before the eyes. */
void spotter( GearKit &kit )
{
    const BoneE sp = BoneE::SPINE, hd = BoneE::HEAD, w = BoneE::WEAPON;
    const Color cape = { 92, 98, 80, 255 }, strap = { 62, 50, 38, 255 };
    boots( kit );
    sleeves( kit, cape );
    kit.drape( cape, { { 1.5f, 0.17f, 0.13f }, { 1.42f, 0.27f, 0.19f }, { 1.24f, 0.275f, 0.21f, 0.01f }, { 1.0f, 0.25f, 0.2f }, { 0.74f, 0.3f, 0.26f } } );
    kit.turned( BoneE::PELVIS, GearE::CLOTH, strap, { 0.0f, 0.07f, 0.0f }, {},
                { { 1.0f, 0.0f }, { 1.03f, 0.045f }, { 1.0f, 0.09f } }, 20, { 0.225f, 0.18f } );
    for ( float x : { -0.15f, 0.0f, 0.15f } )
        kit.box( BoneE::PELVIS, GearE::CLOTH, strap, { x, 0.02f, 0.2f }, { 0.055f, 0.065f, 0.035f }, 0.02f );
    // The cap, ear cups, the visor pushed up.
    kit.turned( hd, GearE::CLOTH, cape, { 0.0f, 0.12f, -0.005f }, {}, { { 0.13f, 0.0f }, { 0.128f, 0.06f }, { 0.1f, 0.13f }, { 0.0f, 0.16f } }, 18,
                { 1.0f, 1.1f } );
    for ( float x : { -0.125f, 0.125f } )
        kit.turned( hd, GearE::DARK, WHITE, { x, 0.08f, 0.0f }, { 0.0f, 0.0f, x > 0 ? -PI * 0.5f : PI * 0.5f },
                    { { 0.0f, -0.01f }, { 0.062f, 0.0f }, { 0.055f, 0.045f }, { 0.0f, 0.05f } }, 14 );
    kit.box( hd, GearE::DARK, WHITE, { 0.0f, 0.18f, 0.125f }, { 0.095f, 0.03f, 0.03f }, 0.015f, { -0.4f, 0.0f, 0.0f } );
    // The mast: a box at the back, a rod in three lengths, stays, the lamp in its hood at the top.
    kit.box( sp, GearE::DARK, WHITE, { 0.0f, 0.22f, -0.24f }, { 0.15f, 0.19f, 0.075f }, 0.02f );
    kit.lamp( sp, Red, { 0.09f, 0.33f, -0.318f }, { 0.018f, 0.018f, 0.006f } );
    kit.lamp( sp, Amber, { 0.04f, 0.33f, -0.318f }, { 0.018f, 0.018f, 0.006f } );
    kit.tube( sp, GearE::METAL, WHITE, { { 0.0f, 0.3f, -0.25f }, { 0.0f, 0.78f, -0.2f } }, 0.026f, 8 );
    kit.tube( sp, GearE::METAL, WHITE, { { 0.0f, 0.76f, -0.2f }, { 0.0f, 1.1f, -0.15f } }, 0.018f, 8 );
    kit.tube( sp, GearE::METAL, WHITE, { { 0.0f, 1.08f, -0.15f }, { 0.0f, 1.28f, -0.12f } }, 0.012f, 6 );
    for ( float x : { -0.14f, 0.14f } ) kit.tube( sp, GearE::DARK, WHITE, { { x, 0.4f, -0.24f }, { 0.0f, 0.98f, -0.17f } }, 0.006f, 5 );
    for ( float y : { 0.9f, 1.02f, 1.14f } )
        kit.tube( sp, GearE::METAL, WHITE, { { -0.2f + 0.5f * ( y - 0.9f ), y, -0.16f }, { 0.2f - 0.5f * ( y - 0.9f ), y, -0.16f } }, 0.007f, 5 );
    kit.box( sp, GearE::DARK, WHITE, { 0.0f, 1.32f, -0.13f }, { 0.06f, 0.055f, 0.06f }, 0.015f );
    kit.lamp( sp, { 7.0f, 0.6f, 0.3f, 0.0f }, { 0.0f, 1.32f, -0.066f }, { 0.036f, 0.034f, 0.012f } );
    // The rangefinder.
    kit.turned( w, GearE::CLOTH, cape, { 0.5f, 0.05f, 0.12f }, { 0.0f, 0.0f, PI * 0.5f },
                { { 0.0f, 0.0f }, { 0.05f, 0.0f }, { 0.05f, 1.0f }, { 0.0f, 1.0f } }, 14 );
    for ( float x : { -0.5f, 0.5f } )
    {
        kit.box( w, GearE::DARK, WHITE, { x, 0.05f, 0.12f }, { 0.055f, 0.066f, 0.066f }, 0.02f );
        kit.lamp( w, { 2.4f, 0.5f, 0.3f, 0.0f }, { x, 0.05f, 0.188f }, { 0.032f, 0.034f, 0.006f } );
    }
    kit.box( w, GearE::DARK, WHITE, { 0.0f, 0.05f, 0.05f }, { 0.085f, 0.055f, 0.09f }, 0.02f );
    for ( float x : { -0.035f, 0.035f } )
        kit.turned( w, GearE::DARK, WHITE, { x, 0.06f, -0.03f }, { -PI * 0.5f, 0.0f, 0.0f }, { { 0.024f, 0.0f }, { 0.03f, 0.05f }, { 0.0f, 0.05f } }, 10 );
    kit.tube( w, GearE::METAL, WHITE, { { 0.0f, -0.03f, 0.0f }, { 0.0f, -0.03f, 0.34f } }, 0.017f, 7 );   // the sidearm under it
}

/** @brief The dome setter: a quilted pale blue suit, a round glass helmet, three posts with blue tips in a quiver. */
void domer( GearKit &kit )
{
    const BoneE sp = BoneE::SPINE, hd = BoneE::HEAD, w = BoneE::WEAPON;
    const Color pale = { 150, 170, 186, 255 }, dark = { 58, 70, 84, 255 };
    const Vector4 blue = { 1.2f, 3.2f, 6.2f, 0.0f };
    boots( kit );
    sleeves( kit, pale );
    for ( int i = 0; i < 5; ++i )   // quilted: roll upon roll
        kit.turned( sp, GearE::CLOTH, i % 2 ? dark : pale, { 0.0f, -0.02f + i * 0.095f, 0.0f }, {},
                    { { 0.93f, 0.0f }, { 1.04f, 0.048f }, { 0.93f, 0.096f } }, 20, { 0.225f + 0.008f * i, 0.175f } );
    for ( float x : { -0.25f, 0.25f } )
        kit.turned( sp, GearE::CLOTH, pale, { x, 0.4f, 0.0f }, { 0.0f, 0.0f, x > 0 ? -0.5f : 0.5f },
                    { { 0.125f, 0.0f }, { 0.13f, 0.05f }, { 0.09f, 0.12f }, { 0.0f, 0.14f } }, 16 );
    kit.turned( BoneE::PELVIS, GearE::CLOTH, dark, { 0.0f, 0.05f, 0.0f }, {}, { { 1.0f, 0.0f }, { 1.04f, 0.05f }, { 1.0f, 0.1f } }, 20, { 0.225f, 0.18f } );
    for ( float x : { -1.0f, 1.0f } )
        kit.tube( BoneE::PELVIS, GearE::DARK, WHITE, loop( { x * 0.25f, -0.02f, 0.0f }, { 0.02f, 0.13f, 0.0f }, { 0.0f, 0.0f, 0.13f }, 18 ), 0.026f, 7 );
    // The helmet: a ball of dark glass in a pale collar, one blue line across it.
    kit.turned( hd, GearE::CLOTH, pale, { 0.0f, -0.07f, 0.0f }, {}, { { 0.17f, 0.0f }, { 0.18f, 0.03f }, { 0.165f, 0.075f } }, 20 );
    kit.turned( hd, GearE::DARK, WHITE, { 0.0f, -0.02f, 0.0f }, {},
                { { 0.14f, 0.0f }, { 0.165f, 0.07f }, { 0.17f, 0.13f }, { 0.15f, 0.21f }, { 0.095f, 0.275f }, { 0.0f, 0.3f } }, 22 );
    kit.on( hd, GearE::GLOW, WHITE, blue )
        .lathe( MatrixTranslate( 0.0f, 0.1f, 0.0f ), { { 0.174f, 0.0f }, { 0.174f, 0.018f } }, 18, PI * 0.5f - 1.0f, PI * 0.5f + 1.0f );
    // The quiver and the posts, fanned.
    kit.box( sp, GearE::CLOTH, dark, { 0.0f, 0.18f, -0.25f }, { 0.17f, 0.22f, 0.08f }, 0.03f );
    for ( int i = -1; i <= 1; ++i )
    {
        const float x = i * 0.11f;
        kit.tube( sp, GearE::METAL, WHITE, { { x, -0.05f, -0.26f }, { x * 2.3f, 1.0f, -0.2f } }, 0.03f, 8 );
        kit.turned( sp, GearE::DARK, WHITE, { x * 2.3f, 0.97f, -0.2f }, { 0.05f, 0.0f, -x * 1.2f }, { { 0.045f, 0.0f }, { 0.05f, 0.06f }, { 0.04f, 0.08f } }, 12 );
        kit.lamp( sp, blue, { x * 2.38f, 1.09f, -0.195f }, { 0.036f, 0.055f, 0.036f } );
    }
    // A stubby emitter: a barrel with three prongs.
    kit.box( w, GearE::CLOTH, pale, { 0.0f, 0.0f, 0.03f }, { 0.05f, 0.065f, 0.17f }, 0.022f );
    kit.box( w, GearE::DARK, WHITE, { 0.0f, -0.1f, -0.07f }, { 0.022f, 0.06f, 0.03f }, 0.01f, { 0.3f, 0.0f, 0.0f } );
    kit.turned( w, GearE::DARK, WHITE, { 0.0f, 0.01f, 0.18f }, { PI * 0.5f, 0.0f, 0.0f }, { { 0.055f, 0.0f }, { 0.06f, 0.1f }, { 0.04f, 0.12f } }, 14 );
    kit.lamp( w, blue, { 0.0f, 0.01f, 0.31f }, { 0.026f, 0.026f, 0.02f } );
    for ( int i = 0; i < 3; ++i )
    {
        const float a = PI * 0.5f + i * 2.0f * PI / 3.0f;
        kit.tube( w, GearE::METAL, WHITE, { { cosf( a ) * 0.05f, 0.01f + sinf( a ) * 0.05f, 0.28f }, { cosf( a ) * 0.06f, 0.01f + sinf( a ) * 0.06f, 0.42f } }, 0.01f, 5 );
    }
}

/** @brief The rigger: overalls, a welder's mask pushed up, a carrying frame; on it, while they have one, a turret with
 *         its two barrels in the air. */
void rigger( GearKit &kit, bool carries )
{
    const BoneE sp = BoneE::SPINE, hd = BoneE::HEAD, w = BoneE::WEAPON;
    const Color overall = { 74, 84, 104, 255 };
    boots( kit );
    sleeves( kit, Leather );
    // A leather apron, the bib to the chest, tools at the belt.
    kit.drape( Leather, { { 1.36f, 0.19f, 0.18f }, { 1.1f, 0.215f, 0.19f }, { 0.92f, 0.235f, 0.2f }, { 0.62f, 0.25f, 0.23f } }, -0.9f, 0.9f );
    kit.turned( BoneE::PELVIS, GearE::CLOTH, Stripe, { 0.0f, 0.06f, 0.0f }, {}, { { 1.0f, 0.0f }, { 1.05f, 0.04f }, { 1.0f, 0.085f } }, 20, { 0.225f, 0.18f } );
    for ( int i = 0; i < 4; ++i )
    {
        const float a = 0.35f + i * 0.6f + ( i > 1 ? 1.1f : 0.0f );
        kit.tube( BoneE::PELVIS, i % 2 ? GearE::BRASS : GearE::METAL, WHITE,
                  { { cosf( a ) * 0.25f, 0.08f, sinf( a ) * 0.2f }, { cosf( a ) * 0.26f, -0.12f, sinf( a ) * 0.21f } }, 0.017f, 6 );
    }
    // The mask, pushed up over the brow, its dark window to the sky.
    kit.turned( hd, GearE::CLOTH, overall, { 0.0f, 0.1f, -0.01f }, {}, { { 0.122f, 0.0f }, { 0.12f, 0.07f }, { 0.08f, 0.135f }, { 0.0f, 0.15f } }, 16, { 1.0f, 1.1f } );
    kit.box( hd, GearE::CLOTH, Signal, { 0.0f, 0.245f, 0.1f }, { 0.105f, 0.125f, 0.035f }, 0.035f, { -1.0f, 0.0f, 0.0f } );
    kit.box( hd, GearE::DARK, WHITE, { 0.0f, 0.282f, 0.115f }, { 0.07f, 0.035f, 0.02f }, 0.01f, { -1.0f, 0.0f, 0.0f } );
    // The frame.
    for ( float x : { -0.17f, 0.17f } )
        kit.tube( sp, GearE::METAL, WHITE, { { x, -0.12f, -0.3f }, { x, -0.1f, -0.19f }, { x, 0.62f, -0.2f }, { x * 0.8f, 0.7f, -0.23f } }, 0.018f, 7 );
    for ( float y : { 0.0f, 0.3f, 0.6f } ) kit.tube( sp, GearE::METAL, WHITE, { { -0.17f, y, -0.2f }, { 0.17f, y, -0.2f } }, 0.014f, 6 );
    kit.box( sp, GearE::METAL, WHITE, { 0.0f, -0.11f, -0.34f }, { 0.2f, 0.014f, 0.14f }, 0.006f );
    for ( float x : { -0.12f, 0.12f } )
        kit.tube( sp, GearE::CLOTH, Leather, { { x, 0.5f, -0.17f }, { x * 1.2f, 0.54f, 0.0f }, { x * 1.1f, 0.38f, 0.17f }, { x * 1.2f, 0.08f, 0.17f } }, 0.026f, 6 );
    if ( carries )
    {
        // The turret: the round foot flat against the frame, the head on top of it, two barrels up past the ear.
        kit.turned( sp, GearE::METAL, WHITE, { 0.0f, 0.16f, -0.22f }, { -PI * 0.5f, 0.0f, 0.0f }, { { 0.0f, 0.0f }, { 0.25f, 0.0f }, { 0.25f, 0.06f }, { 0.12f, 0.08f }, { 0.1f, 0.2f }, { 0.0f, 0.2f } }, 20 );
        kit.box( sp, GearE::CLOTH, Signal, { 0.0f, 0.52f, -0.4f }, { 0.19f, 0.17f, 0.13f }, 0.04f );
        for ( float y : { 0.42f, 0.56f } ) kit.box( sp, GearE::CLOTH, Stripe, { 0.0f, y, -0.4f }, { 0.194f, 0.03f, 0.134f }, 0.03f );
        kit.lamp( sp, Amber, { 0.0f, 0.62f, -0.534f }, { 0.05f, 0.018f, 0.008f } );
        for ( float x : { -0.09f, 0.09f } )
        {
            kit.tube( sp, GearE::DARK, WHITE, { { x, 0.66f, -0.4f }, { x, 1.16f, -0.36f } }, 0.036f, 9 );
            kit.turned( sp, GearE::METAL, WHITE, { x, 1.13f, -0.362f }, { 0.08f, 0.0f, 0.0f }, { { 0.044f, 0.0f }, { 0.05f, 0.05f }, { 0.03f, 0.08f } }, 10 );
        }
    }
    // A rivet gun.
    kit.box( w, GearE::CLOTH, Signal, { 0.0f, 0.01f, 0.02f }, { 0.045f, 0.06f, 0.14f }, 0.02f );
    kit.turned( w, GearE::METAL, WHITE, { 0.0f, 0.02f, 0.15f }, { PI * 0.5f, 0.0f, 0.0f }, { { 0.038f, 0.0f }, { 0.038f, 0.16f }, { 0.018f, 0.18f }, { 0.018f, 0.27f } }, 12 );
    kit.turned( w, GearE::DARK, WHITE, { 0.0f, -0.05f, 0.06f }, {}, { { 0.0f, -0.16f }, { 0.05f, -0.15f }, { 0.05f, 0.0f } }, 12 );
}

}   // namespace

bool newcomerLook( const std::string &kind, int variant, GearKit &kit, NewcomerLook &out )
{
    if ( kind == "driver" )
    {
        driver( kit );
        out = { "soldier", { 0.16f, 0.13f, 0.12f }, WeaponE::BATON, { 1.05f, 1.06f, 1.05f } };
        return true;
    }
    if ( kind == "pledged" || kind == "freed" )
    {
        pledged( kit, variant, kind == "freed" );
        static const char *const bodies[3] = { "worn1", "worn3", "worn2" };
        static const Vector3     cloth[3] = { { 0.5f, 0.42f, 0.32f }, { 0.44f, 0.46f, 0.42f }, { 0.62f, 0.44f, 0.36f } };
        out = { bodies[variant % 3], cloth[variant % 3], kind == "freed" ? WeaponE::NONE : WeaponE::BATON };
        return true;
    }
    if ( kind == "medic" )
    {
        medic( kit );
        out = { "crowd5", { 0.3f, 0.38f, 0.36f }, WeaponE::RIFLE };
        return true;
    }
    if ( kind == "loader" )
    {
        loader( kit );
        out = { "heavy", { 0.24f, 0.24f, 0.26f }, WeaponE::NONE, { 1.24f, 1.2f, 1.24f } };
        return true;
    }
    if ( kind == "spotter" )
    {
        spotter( kit );
        out = { "soldier", { 0.3f, 0.32f, 0.26f }, WeaponE::RIFLE };
        return true;
    }
    if ( kind == "domer" )
    {
        domer( kit );
        out = { "soldier", { 0.5f, 0.58f, 0.64f }, WeaponE::RIFLE, { 1.04f, 1.0f, 1.04f } };
        return true;
    }
    if ( kind == "rigger" || kind == "rigged" )
    {
        rigger( kit, kind == "rigger" );
        out = { "worn3", { 0.27f, 0.31f, 0.4f }, WeaponE::RIFLE };
        return true;
    }
    if ( kind == "sealer" )
    {
        sealer( kit );
        out = { "soldier", { 0.72f, 0.3f, 0.1f }, WeaponE::RIFLE };
        return true;
    }
    return false;
}

}   // namespace spaceopera
