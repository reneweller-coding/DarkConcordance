/**
 * @file GameFoes4.cpp
 * @brief The newcomers among the foes: a driver with those pledged to them, a medic who brings the fallen back, a
 *        loader who throws crates, a sealer who sprays walls of foam, a lamp eater that drinks a room dark, two drones
 *        with an arc between them, an echo that does what the hero did five seconds ago.
 * @details Each is a variant (from Game::NewFirst on) of a kind that moves as it does: the driver and the pledged of the
 *          baton men, the medic and the sealer of the gunners, the loader of the heavies, the rest of the drones. A level
 *          names them among its natives ("natives driver pledged"), and its packs place them by that line's digits. The
 *          file is the same in all three parts.
 * @author Rene Weller
 */
#include "FigureNew.h"
#include "Game.h"
#include "GameFoes5.h"
#include "GameShared.h"
#include "Journal.h"
#include "MeshBuilder.h"

#include <raymath.h>
#include <rlgl.h>

#include <algorithm>
#include <cmath>

namespace spaceopera
{

using namespace play;

namespace
{

// The variants, by the kind they are of.
constexpr int Driver = 20, Pledged = 21;           // baton men
constexpr int Sealer = 20, Medic = 21;             // gunners
constexpr int Loader = 20;                         // a heavy
constexpr int Eater = 20, Tether = 21, Echo = 22;  // drones

constexpr float PledgedHit = 0.45f;    ///< what a pledged one's blow does, of a baton man's
constexpr float Driven = 2.4f;         ///< seconds a jolt of the collar drives them
constexpr float GoadTime = 0.9f;       ///< the driver's sign, from raising the goad to lowering it (s)
constexpr float KneelTime = 2.8f;      ///< the medic needs this long at a fallen one (s)
constexpr float MedicSees = 13.0f;     ///< and sees the fallen this far (m)
constexpr float LiftTime = 0.85f;      ///< a crate up onto the fork (s)
constexpr float AimTime = 1.15f;       ///< and from there to the throw (s)
constexpr float CrateHurt = 20.0f;     ///< a crate on the head
constexpr float CrateReach = 1.7f;     ///< and how far round it (m)
constexpr float SprayTime = 1.5f;      ///< a wall of foam (s)
constexpr int   Lumps = 9;             ///< its places in a row, two of them left open
constexpr float LumpStep = 0.64f;      ///< from one to the next (m)
constexpr float FoamLives = 12.0f;     ///< then it crumbles (s)
constexpr int   MostFoam = 28;         ///< lumps standing at once
constexpr float DrinkTime = 2.3f;      ///< a lamp drunk (s)
constexpr float Dark = 0.93f;          ///< how much of its light is gone then
constexpr int   MostLamps = 5;         ///< more it cannot hold
constexpr float ChargeTime = 0.95f;    ///< it swells before it lets go (s)
constexpr float ArcReach = 11.0f;      ///< two drones further apart than this have no arc (m)
constexpr float Reel = 4.0f;   ///< how long a tether drone reels once its partner is shot down (s)
constexpr float ArcHurt = 10.0f;
constexpr float TraceStep = 0.05f;     ///< the hero's way is written down this often (s)
constexpr float EchoLate = 5.0f;       ///< and walked again so much later (s)
constexpr float ForkUp = 2.55f;        ///< the fork's height over the floor (m)

const Color Healing = { 90, 255, 150, 255 };
const Color LampGold = { 255, 214, 120, 255 };

/** @brief Smoothstep of x clamped to 0..1. */
float soft( float x )
{
    x = Clamp( x, 0.0f, 1.0f );
    return x * x * ( 3.0f - 2.0f * x );
}

/** @brief How far to turn from one yaw to another (-pi .. pi). */
float turnTo( float from, float to )
{
    return atan2f( sinf( to - from ), cosf( to - from ) );
}

/** @brief The way from a to b on the floor: its direction, its length in `far`. */
Vector3 flatTo( Vector3 a, Vector3 b, float &far )
{
    Vector3 d = { b.x - a.x, 0.0f, b.z - a.z };
    far = Vector3Length( d );
    return far > 1e-3f ? Vector3Scale( d, 1.0f / far ) : Vector3{ 0.0f, 0.0f, 1.0f };
}

/** @brief How far a point is from a line on the floor, and where along it (0 .. 1). */
float besideLine( Vector3 p, Vector3 a, Vector3 b, float &along )
{
    float dx = b.x - a.x, dz = b.z - a.z, len = dx * dx + dz * dz;
    along = len > 1e-4f ? Clamp( ( ( p.x - a.x ) * dx + ( p.z - a.z ) * dz ) / len, 0.0f, 1.0f ) : 0.0f;
    return hypotf( p.x - ( a.x + dx * along ), p.z - ( a.z + dz * along ) );
}

}   // namespace

// ------------------------------------------------------------------------------------------------ who they are

bool Game::newNative( const std::string &name, Vector3 at )
{
    // The name a level calls it by, what it is, how much of its kind's health it has.
    struct Newcomer
    {
        const char *m_name;
        FoeE        m_kind;
        int         m_variant;
        float       m_health;
    };
    static const Newcomer Newcomers[] = {
        { "driver", FoeE::BATON, Driver, 1.5f },      { "pledged", FoeE::BATON, Pledged, 0.45f },
        { "sealer", FoeE::GUNNER, Sealer, 1.3f },     { "medic", FoeE::GUNNER, Medic, 1.0f },
        { "loader", FoeE::HEAVY, Loader, 0.85f },     { "lampeater", FoeE::DRONE, Eater, 1.5f },
        { "tether", FoeE::DRONE, Tether, 1.0f },      { "echo", FoeE::DRONE, Echo, 1.7f },
        { "spotter", FoeE::GUNNER, later::Spotter, 0.9f }, { "domer", FoeE::GUNNER, later::Domer, 1.3f },
        { "rigger", FoeE::GUNNER, later::Rigger, 1.2f },   { "magnet", FoeE::SAW, later::Magnet, 7.5f },
        { "ladle", FoeE::SAW, later::Ladle, 8.0f },
    };
    for ( const Newcomer &n : Newcomers )
    {
        if ( name != n.m_name ) continue;
        const bool flies = n.m_kind == FoeE::DRONE && n.m_variant != Echo;
        spawnFoe( n.m_kind, flies ? Vector3Add( at, { 0.0f, 1.75f, 0.0f } ) : at, false );
        Foe &f = m_foes.back();
        f.m_variant = n.m_variant;
        f.m_hp = f.m_hpMax = f.m_hp * n.m_health;
        f.m_rush.y = at.y;
        return true;
    }
    return false;
}

const char *Game::newNoun( const Foe &f ) const
{
    if ( later( f ) ) return laterNoun( f );
    switch ( f.m_kind )
    {
    case FoeE::BATON: return f.m_variant == Driver ? "foe.driver" : "foe.pledged";
    case FoeE::GUNNER: return f.m_variant == Sealer ? "foe.sealer" : "foe.medic";
    case FoeE::HEAVY: return "foe.loader";
    default: return f.m_variant == Eater ? "foe.lampeater" : ( f.m_variant == Tether ? "foe.tether" : "foe.echo" );
    }
}

float Game::newRadius( const Foe &f ) const
{
    if ( f.m_kind == FoeE::HEAVY ) return 0.62f;
    if ( f.m_kind == FoeE::SAW ) return f.m_variant == later::Magnet ? 0.62f : 0.7f;
    if ( f.m_kind != FoeE::DRONE ) return 0.42f;
    return f.m_variant == Eater ? 0.55f + 0.06f * f.m_stage : ( f.m_variant == Tether ? 0.55f : 0.45f );
}

float Game::newHeight( const Foe &f ) const
{
    if ( f.m_kind == FoeE::SAW ) return 0.95f;
    // (Of the drones: the echo stands on the floor, the others are where they fly.)
    return f.m_variant == Echo ? 1.15f : 0.0f;
}

bool Game::newMachine( const Foe &f ) const
{
    return ( f.m_kind == FoeE::DRONE && f.m_variant == Tether ) || f.m_kind == FoeE::SAW;
}

void Game::newResist( const Foe &f, int r[4] ) const
{
    if ( later( f ) ) laterResist( f, r );
    // What drinks light does not mind heat; what is made of light is torn by a spark.
    if ( f.m_kind == FoeE::DRONE && f.m_variant == Eater ) r[0] = 0, r[1] = 75, r[2] = -25, r[3] = 0;
    if ( f.m_kind == FoeE::DRONE && f.m_variant == Echo ) r[0] = 0, r[1] = 25, r[2] = -50, r[3] = 75;
}

int Game::newXp( const Foe &f, int base ) const
{
    if ( later( f ) )
        base = laterXp( f );
    else if ( newcomer( f ) )
        switch ( f.m_kind )
        {
        case FoeE::BATON: base = f.m_variant == Driver ? 26 : ( f.m_freed ? 12 : 5 ); break;   // spared: worth more
        case FoeE::GUNNER: base = f.m_variant == Medic ? 22 : 18; break;
        case FoeE::HEAVY: base = 36; break;
        default: base = f.m_variant == Tether ? 11 : 20; break;
        }
    return f.m_again ? base / 2 : base;   // brought back by a medic: the second time teaches less
}

Figure &Game::newFigure( const Foe &f )
{
    // The pledged by their voice (GameBlood.cpp, cry): two men, a woman.
    const int   voice = f.m_id * 7 % 10 < 4 ? 0 : ( f.m_id * 7 % 10 < 7 ? 1 : 2 );
    const bool  one = f.m_kind == FoeE::BATON && f.m_variant == Pledged;
    std::string kind = one && f.m_freed ? "freed" : newNoun( f ) + 4;
    if ( f.m_kind == FoeE::GUNNER && f.m_variant == later::Rigger && f.m_stage > 1 ) kind = "rigged";   // nothing left to put up
    std::string key = kind + ( one ? std::to_string( voice ) : "" );
    auto        known = m_newFigures.find( key );
    if ( known != m_newFigures.end() ) return *known->second;
    const GearSurfaces stuff = {
        m_garmentSurface >= 0 ? m_garmentSurface : (int)S_CLOTH, S_METAL, S_DARK, S_RUST, S_FOIL, S_GLOW };
    GearKit      kit( stuff );
    NewcomerLook look;
    newcomerLook( kind, voice, kit, look );
    auto           figure = std::make_unique<Figure>();
    FigureSurfaces s = { S_BOARDER, S_DARK, S_METAL, S_GLOW };
    s.m_weapon = look.m_weapon;
    s.m_scale = look.m_scale;
    figure->build( s );
    const int  body = m_skins ? dressed( look.m_body ) : -1;
    FigureGear gear = kit.build();
    gear.m_weapon = gear.m_shield = false;
    gear.m_plates = body < 0;
    if ( body >= 0 )
    {
        FigureBody b;
        b.m_model = &m_dressed[body].m_model;
        b.m_surfaces = m_dressed[body].m_surfaces;
        b.m_dressed = true;
        b.m_cloth = look.m_cloth;
        figure->body( b );
    }
    figure->wear( std::make_shared<const FigureGear>( std::move( gear ) ) );   // (its meshes go with the place)
    return *( m_newFigures[key] = std::move( figure ) );
}

void Game::buildNewcomers()
{
    // The figures the place needs, built before it starts (none hitches as it appears); the pledged both ways.
    bool eater = false, tether = false;
    for ( Foe &f : m_foes )
    {
        if ( !newcomer( f ) ) continue;
        eater = eater || ( f.m_kind == FoeE::DRONE && f.m_variant == Eater );
        tether = tether || ( f.m_kind == FoeE::DRONE && f.m_variant == Tether );
        m_echoes = m_echoes || ( f.m_kind == FoeE::DRONE && f.m_variant == Echo );
        if ( later( f ) ) buildLater();
        if ( f.m_kind == FoeE::DRONE || f.m_kind == FoeE::SAW ) continue;
        newFigure( f );
        if ( f.m_kind == FoeE::GUNNER && f.m_variant == later::Rigger )
        {
            Foe o = f;
            o.m_stage = 2;
            newFigure( o );
        }
        if ( f.m_kind == FoeE::BATON && f.m_variant == Pledged )
        {
            Foe o = f;
            o.m_freed = true;
            newFigure( o );
        }
    }
    if ( eater ) buildEater();
    if ( tether ) buildTether();
}

void Game::buildEater()
{
    if ( m_eaterBell.vertexCount ) return;
    // A bell of thin glass, ribbed; a dark crown on it, its heart within, eight threads below.
    MeshBuilder bell, crown, heart, thread;
    bell.lathe( MatrixIdentity(),
                { { 0.36f, -0.16f }, { 0.42f, -0.05f }, { 0.4f, 0.1f }, { 0.3f, 0.24f }, { 0.14f, 0.32f }, { 0.0f, 0.34f } },
                24 );
    bell.lathe( MatrixIdentity(), { { 0.0f, 0.28f }, { 0.26f, 0.2f }, { 0.36f, 0.06f }, { 0.36f, -0.16f } }, 24 );
    for ( int i = 0; i < 8; ++i )
    {
        const float          a = i * PI * 0.25f;
        std::vector<Vector3> rib;
        for ( const Vector2 q : { Vector2{ 0.37f, -0.18f }, Vector2{ 0.435f, -0.05f }, Vector2{ 0.415f, 0.1f },
                                  Vector2{ 0.31f, 0.25f }, Vector2{ 0.12f, 0.345f } } )
            rib.push_back( { cosf( a ) * q.x, q.y, sinf( a ) * q.x } );
        crown.tube( rib, { 0.02f, 0.018f, 0.016f, 0.014f, 0.02f }, 6 );
    }
    crown.blob( MatrixTranslate( 0.0f, 0.35f, 0.0f ), { 0.13f, 0.07f, 0.13f }, 0.35f, 3u, 7 );
    heart.blob( MatrixIdentity(), { 0.17f, 0.15f, 0.17f }, 0.3f, 8u, 8 );
    thread.tube( { { 0.0f, 0.0f, 0.0f }, { 0.03f, -0.2f, 0.0f }, { -0.02f, -0.42f, 0.02f }, { 0.03f, -0.62f, 0.0f },
                   { 0.0f, -0.8f, 0.01f } },
                 { 0.018f, 0.014f, 0.011f, 0.008f, 0.003f }, 5 );
    m_eaterBell = bell.build().front();
    m_eaterCrown = crown.build().front();
    m_eaterHeart = heart.build().front();
    m_eaterThread = thread.build().front();
}

void Game::buildTether()
{
    if ( m_tetherBody.vertexCount ) return;
    // No rotors: a ring wound with copper that stands upright, a core in its middle held by three struts, two horns
    // the arc springs from. It looks like nothing else that flies here.
    MeshBuilder          frame, coil, core;
    std::vector<Vector3> ring;
    for ( int i = 0; i <= 28; ++i )
    {
        const float a = i * 2.0f * PI / 28.0f;
        ring.push_back( { cosf( a ) * 0.36f, sinf( a ) * 0.36f, 0.0f } );
    }
    frame.tube( ring, std::vector<float>( ring.size(), 0.045f ), 8 );
    for ( int i = 0; i < 14; ++i )
    {
        const float          a = i * 2.0f * PI / 14.0f;
        std::vector<Vector3> turn;
        for ( int k = 0; k <= 10; ++k )
        {
            const float b = k * 2.0f * PI / 10.0f, r = 0.36f + 0.066f * cosf( b );
            turn.push_back( { cosf( a ) * r, sinf( a ) * r, 0.066f * sinf( b ) } );
        }
        coil.tube( turn, std::vector<float>( turn.size(), 0.017f ), 5 );
    }
    for ( int i = 0; i < 3; ++i )
    {
        const float a = PI * 0.5f + i * 2.0f * PI / 3.0f;
        frame.tube( { { cosf( a ) * 0.34f, sinf( a ) * 0.34f, 0.0f }, { cosf( a ) * 0.1f, sinf( a ) * 0.1f, 0.0f } },
                    { 0.02f, 0.028f }, 6 );
    }
    for ( float x : { -1.0f, 1.0f } )
        frame.tube( { { x * 0.12f, 0.33f, 0.0f }, { x * 0.15f, 0.46f, 0.05f }, { x * 0.05f, 0.56f, 0.14f } },
                    { 0.03f, 0.022f, 0.008f }, 6 );
    frame.box( place( { 0.0f, -0.42f, 0.0f } ), { 0.07f, 0.06f, 0.09f } );
    core.blob( MatrixIdentity(), { 0.115f, 0.115f, 0.115f }, 0.05f, 4u, 8 );
    m_tetherBody = frame.build().front();
    m_tetherCoil = coil.build().front();
    m_tetherCore = core.build().front();
}

// ------------------------------------------------------------------------------------------------ what they do

void Game::updateNew( Foe &f, float dt, Vector3 dir, float dist, Vector3 path, Vector3 &want, float &faceYaw )
{
    fire( newNoun( f ) + 4 );   // the first one met: its hint
    f.m_spit -= dt;
    if ( later( f ) )
        updateLaterFoe( f, dt, dir, dist, path, want, faceYaw );
    else if ( f.m_kind == FoeE::BATON )
    {
        if ( f.m_variant == Driver )
            updateDriver( f, dt, dir, dist, path, want, faceYaw );
        else
            updatePledged( f, dt, dir, dist, path, want, faceYaw );
    }
    else if ( f.m_kind == FoeE::GUNNER )
    {
        if ( f.m_burst > 0 && f.m_timer <= 0.0f ) f.m_burst = 0;   // the recoil of a single shot
        if ( f.m_variant == Medic )
            updateMedic( f, dt, dir, dist, path, want, faceYaw );
        else
            updateSealer( f, dt, dir, dist, path, want, faceYaw );
    }
    else if ( f.m_kind == FoeE::HEAVY )
        updateLoader( f, dt, dir, dist, path, want, faceYaw );
    else if ( f.m_variant == Eater )
        updateEater( f, dt, dir, dist, path, want, faceYaw );
    else if ( f.m_variant == Tether )
        updateTether( f, dt, dir, dist, path, want, faceYaw );
    else
        updateEcho( f, dt, want, faceYaw );
}

void Game::keepOff( Vector3 dir, float dist, Vector3 path, bool sees, int id, Vector2 between, float speed, Vector3 &want,
                    float &faceYaw ) const
{
    // Neither near nor far: up to the hero, back from them, else round them, now this way and now that.
    faceYaw = sees ? atan2f( dir.x, dir.z ) : atan2f( path.x, path.z );
    if ( !sees || dist > between.y )
        want = Vector3Scale( path, speed );
    else if ( dist < between.x )
        want = Vector3Scale( dir, -speed );
    else
    {
        float side = ( ( id + (int)( m_time / 3.5f ) ) % 2 ) ? 1.0f : -1.0f;
        want = { -dir.z * side * speed * 0.45f, 0.0f, dir.x * side * speed * 0.45f };
    }
}

void Game::updateDriver( Foe &f, float dt, Vector3 dir, float dist, Vector3 path, Vector3 &want, float &faceYaw )
{
    const int me = (int)( &f - m_foes.data() );
    int       held = 0;
    for ( const Foe &o : m_foes )
        if ( o.m_alive && o.m_mate == me && o.m_kind == FoeE::BATON && o.m_variant == Pledged ) ++held;
    // With nobody left to send ahead, or the hero right there, they strike themselves.
    if ( f.m_swingT >= 0.0f || dist < 2.2f || !held )
    {
        f.m_job = 0.0f;
        updateBoarder( f, dt, dir, dist, path, want, faceYaw );
        return;
    }
    keepOff( dir, dist, path, f.m_los, f.m_id, { 8.0f, 12.5f }, 2.7f, want, faceYaw );
    if ( f.m_job > 0.0f )
    {
        // The goad goes up, and as it falls the collars bite.
        const float was = f.m_job;
        f.m_job -= dt;
        want = Vector3Scale( want, 0.2f );
        if ( was > GoadTime * 0.5f && f.m_job <= GoadTime * 0.5f )
        {
            Vector3 tip = Vector3Add( f.m_pos, { sinf( f.m_yaw ) * 0.5f, 2.5f, cosf( f.m_yaw ) * 0.5f } );
            m_audio.play( SfxE::ZAP, tip, m_camTarget, 0.8f );
            m_flashes.push_back( { tip, { 14.0f, 1.6f, 0.8f }, 5.0f, 0.2f, 0.2f } );
            for ( Foe &o : m_foes )
            {
                if ( !o.m_alive || o.m_mate != me || o.m_variant != Pledged || o.m_kind != FoeE::BATON ) continue;
                Vector3 neck = Vector3Add( o.m_pos, { 0.0f, 1.55f, 0.0f } );
                o.m_job = Driven;
                o.m_awake = true;
                m_tracers.push_back( { tip, neck, 0.12f } );
                sparks( neck, { 0.0f, 1.0f, 0.0f }, 10, { 255, 90, 60, 255 }, 2.2f );
            }
        }
    }
    else if ( f.m_spit <= 0.0f && dist < 22.0f )
    {
        f.m_job = GoadTime;
        f.m_spit = 5.0f + rnd() * 2.0f;
        m_audio.play( SfxE::SWING, f.m_pos, m_camTarget, 0.5f );
    }
}

void Game::updatePledged( Foe &f, float dt, Vector3 dir, float dist, Vector3 path, Vector3 &want, float &faceYaw )
{
    // They do not want to: slow, weak, until the collar bites; then for a while as fast as anyone.
    const float keep = m_hitScale;
    m_hitScale *= PledgedHit;
    updateBoarder( f, dt, dir, dist, path, want, faceYaw );
    m_hitScale = keep;
    if ( f.m_swingT >= 0.0f ) return;
    want = Vector3Scale( want, f.m_job > 0.0f ? 1.05f : ( dist > 14.0f ? 0.75f : 0.52f ) );
    f.m_job = fmaxf( 0.0f, f.m_job - dt );
}

void Game::freePledged( Foe &f )
{
    // The collar springs open. Whoever wore it takes no further part, and is worth more than if they had been struck down.
    f.m_freed = true;
    f.m_alive = false;
    f.m_swingT = -1.0f;
    f.m_burnTime = f.m_job = 0.0f;
    f.m_vel = { 0.0f, 0.0f, 0.0f };
    Vector3 neck = Vector3Add( f.m_pos, { 0.0f, 1.55f, 0.0f } );
    sparks( neck, { 0.0f, 1.0f, 0.0f }, 14, { 255, 220, 150, 255 }, 2.5f );
    m_audio.play( SfxE::CRACKLE, neck, m_camTarget, 0.5f );
    gainXp( xpFor( f ) );
    journal::count( "freed" );
    fire( "freed" );
    // Not all of them speak, and not at once.
    if ( ++m_freedCount % 2 == 1 )
        m_callouts.push_back( { Vector3Add( f.m_pos, { 0.0f, 2.0f, 0.0f } ),
                                tr( TextFormat( "callout.freed.%d", ( m_freedCount / 2 ) % 6 ) ),
                                { 235, 225, 200, 255 },
                                2.6f } );
}

bool Game::canRaise( const Foe &o ) const
{
    return human( o ) && !o.m_alive && !o.m_freed && !o.m_again && !o.m_elite && o.m_kind != FoeE::TAXATOR &&
           o.m_kind != FoeE::HEAVY && o.m_group == 0 && o.m_corpse > 3.0f && o.m_down > 0.9f &&
           !( o.m_kind == FoeE::BATON && o.m_variant == Pledged );
}

void Game::updateMedic( Foe &f, float dt, Vector3 dir, float dist, Vector3 path, Vector3 &want, float &faceYaw )
{
    const int me = (int)( &f - m_foes.data() );
    if ( f.m_mate >= 0 && ( f.m_mate >= (int)m_foes.size() || !canRaise( m_foes[f.m_mate] ) ) ) f.m_mate = -1, f.m_job = 0.0f;
    if ( f.m_mate < 0 && f.m_spin <= 0.0f )
    {
        // Who lies near, in sight, on the same floor, with no other medic on the way?
        f.m_spin = 0.35f;
        float best = MedicSees;
        for ( int i = 0; i < (int)m_foes.size(); ++i )
        {
            const Foe &o = m_foes[i];
            float      far = Vector3Distance( o.m_pos, f.m_pos );
            if ( far > best || !canRaise( o ) || fabsf( o.m_pos.y - f.m_pos.y ) > 0.7f ) continue;
            bool taken = false;
            for ( int k = 0; k < (int)m_foes.size(); ++k )
                taken = taken || ( k != me && m_foes[k].m_alive && m_foes[k].m_kind == FoeE::GUNNER &&
                                   m_foes[k].m_variant == Medic && m_foes[k].m_mate == i );
            if ( taken || gapBetween( f.m_pos, o.m_pos ) ||
                 !los( Vector3Add( f.m_pos, { 0.0f, 0.9f, 0.0f } ), Vector3Add( o.m_pos, { 0.0f, 0.5f, 0.0f } ) ) )
                continue;
            best = far, f.m_mate = i, f.m_job = 0.0f, f.m_waitT = 0.0f;
        }
    }
    f.m_spin -= dt;
    if ( f.m_mate >= 0 )
    {
        Foe    &o = m_foes[f.m_mate];
        float   far;
        Vector3 to = flatTo( f.m_pos, o.m_pos, far );
        faceYaw = atan2f( to.x, to.z );
        if ( far > 1.15f )
        {
            want = Vector3Scale( to, 3.7f );
            f.m_job = 0.0f;
            if ( ( f.m_waitT += dt ) > 6.0f ) o.m_again = true, f.m_mate = -1;   // no way there: left lying for good
            return;
        }
        // Kneeling: a green light grows between them; a hit puts it out (newHurt).
        f.m_job += dt / KneelTime;
        if ( rnd() < dt * 26.0f )
            m_particles.push_back( { Vector3Add( o.m_pos, { ( rnd() - 0.5f ) * 1.2f, 0.15f, ( rnd() - 0.5f ) * 1.2f } ),
                                     { 0.0f, 0.9f, 0.0f },
                                     0.8f,
                                     0.8f,
                                     0.022f,
                                     Healing,
                                     3 } );
        if ( f.m_job < 1.0f ) return;
        o.m_alive = o.m_again = o.m_awake = o.m_ground = true;
        o.m_corpse = 0.0f;
        o.m_hp = o.m_hpMax * 0.5f;
        o.m_stun = 1.3f;
        o.m_swingT = -1.0f;
        o.m_vel = { 0.0f, 0.0f, 0.0f };
        o.m_flash = 0.5f;
        f.m_mate = -1;
        f.m_job = 0.0f;
        sparks( Vector3Add( o.m_pos, { 0.0f, 0.6f, 0.0f } ), { 0.0f, 1.0f, 0.0f }, 30, Healing, 3.0f );
        m_flashes.push_back( { Vector3Add( o.m_pos, { 0.0f, 1.0f, 0.0f } ), { 2.0f, 14.0f, 6.0f }, 5.0f, 0.4f, 0.4f } );
        m_audio.play( SfxE::HACK, o.m_pos, m_camTarget, 0.9f );
        callout( o, "callout.raised", Healing );
        ++m_newStats[6];
        return;
    }
    // Nobody lies there: behind the others, with something small to shoot.
    keepOff( dir, dist, path, f.m_los, f.m_id, { 7.5f, 11.5f }, 2.6f, want, faceYaw );
    if ( f.m_spit <= 0.0f && f.m_los && dist < 15.0f )
    {
        Vector3 muzzle = Vector3Add( f.m_pos, { sinf( f.m_yaw ) * 0.7f, 1.35f, cosf( f.m_yaw ) * 0.7f } );
        fireShot( muzzle, Vector3Add( m_pos, { 0.0f, 1.2f, 0.0f } ), 17.0f, 5.0f, 0.6f );
        f.m_burst = 1, f.m_timer = 0.14f;
        f.m_spit = 2.4f + rnd() * 1.2f;
    }
}

// ------------------------------------------------------------------------------------------------ the loader

Vector3 Game::loadAt( const Foe &f ) const
{
    // The crate's foot: from the floor before it up onto the fork.
    Vector3     fwd = { sinf( f.m_yaw ), 0.0f, cosf( f.m_yaw ) };
    const float up = f.m_stage == 1 ? soft( f.m_job ) : 1.0f;
    const float out = Lerp( 1.15f, 0.38f, up ) + 0.25f * sinf( PI * up );
    return Vector3Add( f.m_pos, { fwd.x * out, ForkUp * up, fwd.z * out } );
}

void Game::updateLoader( Foe &f, float dt, Vector3 dir, float dist, Vector3 path, Vector3 &want, float &faceYaw )
{
    const int me = (int)( &f - m_foes.data() );
    if ( f.m_stage == 1 )
    {
        f.m_job += dt / LiftTime;
        if ( f.m_job >= 1.0f ) f.m_stage = 2, f.m_job = 0.0f;
        return;
    }
    if ( f.m_stage == 2 )
    {
        faceYaw = f.m_los ? atan2f( dir.x, dir.z ) : atan2f( path.x, path.z );
        if ( !f.m_los || dist > 13.0f )
        {
            want = Vector3Scale( path, 1.9f );   // it carries it up to them
            f.m_job = 0.0f;
            return;
        }
        // It takes aim; for the last third the mark on the floor stays where it is.
        f.m_job += dt / AimTime;
        if ( f.m_job < 0.68f )
        {
            Vector3 at = Vector3Add( m_pos, { m_vel.x * 0.3f, 0.0f, m_vel.z * 0.3f } );
            float   floor = groundAt( at );
            f.m_jobAt = { at.x, floor > -100.0f ? floor : m_pos.y, at.z };
        }
        if ( f.m_job < 1.0f ) return;
        Thrown  t;
        Vector3 d = Vector3Subtract( f.m_jobAt, loadAt( f ) );
        float   flat = hypotf( d.x, d.z ), g = m_level.m_gravity;
        float   time = Clamp( flat / 10.5f, 0.5f, 1.2f );
        t.m_break = f.m_load;
        t.m_pos = loadAt( f );
        t.m_vel = { d.x / time, ( d.y + 0.5f * g * time * time ) / time, d.z / time };
        t.m_by = me;
        t.m_hurt = CrateHurt * m_hitScale;
        t.m_yaw = f.m_yaw;
        m_thrown.push_back( t );
        ++m_newStats[0];
        m_audio.play( SfxE::THROW, t.m_pos, m_camTarget, 1.0f );
        f.m_stage = 0, f.m_load = -1, f.m_job = 0.0f;
        f.m_spit = 1.5f + rnd();
        return;
    }
    // Something to throw? Not with the hero at arm's length.
    if ( f.m_load < 0 && f.m_swingT < 0.0f && f.m_spit <= 0.0f && dist > 3.4f )
    {
        f.m_spit = 0.5f;
        float best = 9.0f;
        for ( int i = 0; i < (int)m_breakables.size(); ++i )
        {
            const Breakable &b = m_breakables[i];
            const float      far = Vector3Distance( b.m_pos, f.m_pos );
            if ( !b.m_alive || b.m_kind == BreakE::FOAM || far > best || fabsf( b.m_pos.y - f.m_pos.y ) > 0.5f ) continue;
            bool taken = false;
            for ( const Foe &o : m_foes )
                taken = taken || ( &o != &f && o.m_alive && o.m_kind == FoeE::HEAVY && newcomer( o ) && o.m_load == i );
            if ( taken || gapBetween( f.m_pos, b.m_pos ) ||
                 !los( Vector3Add( f.m_pos, { 0.0f, 1.0f, 0.0f } ), Vector3Add( b.m_pos, { 0.0f, 0.9f, 0.0f } ) ) )
                continue;
            best = far, f.m_load = i, f.m_waitT = 0.0f;
        }
    }
    if ( f.m_load >= 0 )
    {
        Breakable &b = m_breakables[f.m_load];
        float      far;
        Vector3    to = flatTo( f.m_pos, b.m_pos, far );
        if ( !b.m_alive || dist < 2.3f || ( f.m_waitT += dt ) > 6.0f )
        {
            f.m_load = -1;   // broken under its hands, the hero too near, or no way there
            f.m_spit = 2.0f;
        }
        else
        {
            faceYaw = atan2f( to.x, to.z );
            if ( far > 1.5f )
                want = Vector3Scale( to, 2.7f );
            else if ( fabsf( turnTo( f.m_yaw, faceYaw ) ) < 0.35f )
            {
                b.m_alive = false;
                if ( b.m_prop >= 0 && b.m_prop < (int)m_level.m_props.size() )
                    m_level.m_props[b.m_prop].m_pos.y = -1000.0f;
                f.m_stage = 1;
                f.m_job = 0.0f;
                m_audio.play( SfxE::SLAM, f.m_pos, m_camTarget, 0.35f );
            }
            return;
        }
    }
    // Nothing at hand: the claws.
    const float keep = m_hitScale;
    m_hitScale *= 1.2f;
    updateGuard( f, dt, dir, dist, path, want, faceYaw );
    m_hitScale = keep;
}

void Game::crateLands( const Thrown &t )
{
    // It bursts where it comes down: on the hero, on whoever else stands there; a drum's fuel burns on.
    Breakable    &b = m_breakables[t.m_break];
    const BreakE  kind = b.m_kind;
    const Vector3 p = t.m_pos;
    b.m_pos = p;
    b.m_prop = -1;
    b.m_alive = true;
    b.m_hp = 1.0f;
    Vector3 way = Vector3Normalize( { t.m_vel.x, 0.0f, t.m_vel.z + 1e-4f } );
    hitBreakable( t.m_break, 10.0f, Vector3Add( p, { 0.0f, 0.4f, 0.0f } ), Vector3Scale( way, 0.6f ) );
    m_audio.play( SfxE::SLAM, p, m_camTarget, 0.8f );
    m_shake = fmaxf( m_shake, 0.25f );
    auto hero = [&]()
    {
        float   far;
        Vector3 to = flatTo( p, m_pos, far );
        if ( m_dead || far > CrateReach || fabsf( m_pos.y - p.y ) > 2.0f ) return false;
        m_hurtBy = "crate";
        const float keep = m_hitScale;
        m_hitScale = 1.0f;
        hurtHero( t.m_hurt * ( 1.0f - 0.45f * far / CrateReach ), { to.x * 4.0f, 1.0f, to.z * 4.0f },
                  Vector3Subtract( p, Vector3Scale( way, 2.0f ) ) );
        m_hitScale = keep;
        return true;
    };
    if ( !hero() ) asPartner( hero );
    for ( int i = 0; i < (int)m_foes.size(); ++i )
    {
        Foe  &o = m_foes[i];
        float far;
        if ( i == t.m_by || !o.m_alive || o.m_hidden || fabsf( o.m_pos.y - p.y ) > 2.0f ) continue;
        Vector3 to = flatTo( p, o.m_pos, far );
        if ( far > CrateReach + foeRadius( o ) ) continue;
        hurtFoe( o, o.m_hpMax * ( o.m_elite || o.m_kind == FoeE::TAXATOR ? 0.08f : 0.55f ), to );
        ++m_newStats[1];
    }
    if ( kind == BreakE::DRUM || kind == BreakE::CANISTERS )
    {
        explode( Vector3Add( p, { 0.0f, 0.3f, 0.0f } ), 0.9f );
        float floor = groundAt( p );
        if ( floor > -100.0f ) m_hazards.push_back( { { p.x, floor, p.z }, 1.3f, 4.5f, 4.5f, 7.0f, 0 } );
    }
}

void Game::updateThrown( float dt )
{
    const float g = m_level.m_gravity;
    for ( size_t i = 0; i < m_thrown.size(); )
    {
        Thrown &t = m_thrown[i];
        Vector3 was = t.m_pos, hit, n;
        t.m_age += dt;
        t.m_vel.y -= g * dt;
        t.m_pos = Vector3Add( t.m_pos, Vector3Scale( t.m_vel, dt ) );
        bool  done = t.m_age > 4.0f;
        float floor = groundAt( t.m_pos );
        if ( floor > -100.0f && t.m_pos.y <= floor && t.m_vel.y < 0.0f ) t.m_pos.y = floor, done = true;
        if ( !done && m_level.raycast( Vector3Add( was, { 0.0f, 0.4f, 0.0f } ), Vector3Add( t.m_pos, { 0.0f, 0.4f, 0.0f } ),
                                       hit, n ) )
            t.m_pos = Vector3Add( was, Vector3Scale( n, 0.2f ) ), done = true;
        auto near = [&]() { return !m_dead && Vector3Distance( Vector3Add( m_pos, { 0, 0.9f, 0 } ), t.m_pos ) < 0.85f; };
        if ( !done && ( near() || asPartner( near ) ) ) done = true;
        for ( int k = 0; k < (int)m_foes.size() && !done; ++k )
            done = k != t.m_by && m_foes[k].m_alive && !m_foes[k].m_hidden &&
                   Vector3Distance( Vector3Add( m_foes[k].m_pos, { 0.0f, foeHeight( m_foes[k] ), 0.0f } ), t.m_pos ) <
                       foeRadius( m_foes[k] ) + 0.4f;
        if ( !done )
        {
            ++i;
            continue;
        }
        const Thrown landed = t;
        m_thrown.erase( m_thrown.begin() + i );
        if ( landed.m_pos.y > -20.0f ) crateLands( landed );
    }
}

// ------------------------------------------------------------------------------------------------ the sealer

void Game::updateSealer( Foe &f, float dt, Vector3 dir, float dist, Vector3 path, Vector3 &want, float &faceYaw )
{
    if ( f.m_job > 0.0f )
    {
        // Spraying: lump by lump along the row; two next to each other stay open.
        faceYaw = atan2f( f.m_jobAt.x - f.m_pos.x, f.m_jobAt.z - f.m_pos.z );
        f.m_job -= dt;
        const int due = std::min( Lumps, (int)( ( 1.0f - f.m_job / SprayTime ) * Lumps + 1.0f ) );
        for ( ; f.m_stage < due; ++f.m_stage )
        {
            const float s = ( f.m_stage - ( Lumps - 1 ) * 0.5f ) * LumpStep;
            Vector3     p = Vector3Add( f.m_jobAt, { f.m_rush.x * s, 0.0f, f.m_rush.z * s } );
            Vector3     from = Vector3Add( f.m_pos, { sinf( f.m_yaw ) * 0.75f, 1.35f, cosf( f.m_yaw ) * 0.75f } );
            Vector3     v = Vector3Scale( Vector3Subtract( Vector3Add( p, { 0.0f, 0.4f, 0.0f } ), from ), 2.6f );
            for ( int k = 0; k < 9; ++k )
                m_particles.push_back( { from,
                                         { v.x + ( rnd() - 0.5f ) * 1.4f, v.y + 0.6f + rnd() * 0.8f, v.z + ( rnd() - 0.5f ) * 1.4f },
                                         0.4f,
                                         0.4f,
                                         0.05f + rnd() * 0.05f,
                                         { 240, 230, 205, 190 },
                                         1 } );
            if ( f.m_stage == f.m_load || f.m_stage == f.m_load + 1 ) continue;
            if ( putFoam( p, f.m_pos.y ) ) ++m_newStats[2];
        }
        return;
    }
    f.m_waitT -= dt;
    keepOff( dir, dist, path, f.m_los, f.m_id, { 6.5f, 11.0f }, 2.5f, want, faceYaw );
    if ( !f.m_los || dist > 14.0f ) return;
    int standing = 0;
    for ( const Foam &m : m_foam ) standing += m.m_break >= 0 ? 1 : 0;
    if ( f.m_waitT <= 0.0f && dist > 4.6f && standing + Lumps - 2 <= MostFoam &&
         fabsf( turnTo( f.m_yaw, atan2f( dir.x, dir.z ) ) ) < 0.4f )
    {
        // Across the way between the two, nearer to itself.
        const float at = fminf( dist - 2.2f, dist * 0.45f + 0.4f );
        f.m_jobAt = Vector3Add( f.m_pos, Vector3Scale( dir, at ) );
        f.m_rush = { -dir.z, f.m_rush.y, dir.x };
        f.m_job = SprayTime;
        f.m_stage = 0;
        f.m_load = 1 + (int)( rnd() * ( Lumps - 3 ) );
        m_audio.play( SfxE::SIZZLE, f.m_pos, m_camTarget, 0.9f );
        f.m_waitT = 6.5f + rnd() * 2.5f;
        return;
    }
    if ( f.m_spit <= 0.0f )
    {
        // Between two walls a clot at the hero: it hardly hurts, but it sticks to the legs.
        Vector3 muzzle = Vector3Add( f.m_pos, { sinf( f.m_yaw ) * 0.75f, 1.35f, cosf( f.m_yaw ) * 0.75f } );
        enemyShot( muzzle, Vector3Add( m_pos, { 0.0f, 1.1f, 0.0f } ), 13.0f, 5.0f, 5, 0.6f );
        f.m_burst = 1, f.m_timer = 0.14f;
        f.m_spit = 2.6f + rnd() * 1.4f;
    }
}

bool Game::putFoam( Vector3 p, float level )
{
    // Only on open floor of the same height, never on top of anyone.
    int r, c;
    m_level.cellOf( p, r, c );
    const float floor = groundAt( p );
    if ( !m_level.walkable( r, c ) || m_level.cell( r, c ).m_kind == CellE::DOOR || fabsf( floor - level ) > 0.35f ) return false;
    p.y = floor;
    auto on = [&]() { return hypotf( m_pos.x - p.x, m_pos.z - p.z ) < 1.1f; };
    if ( on() || asPartner( on ) ) return false;
    for ( const Person &q : m_people )
        if ( hypotf( q.m_pos.x - p.x, q.m_pos.z - p.z ) < 0.9f ) return false;
    for ( const Foe &o : m_foes )
        if ( ( o.m_alive || o.m_freed ) && !o.m_hidden && o.m_kind != FoeE::DRONE &&
             hypotf( o.m_pos.x - p.x, o.m_pos.z - p.z ) < foeRadius( o ) + 0.45f )
            return false;
    for ( const Breakable &b : m_breakables )
        if ( b.m_alive && hypotf( b.m_pos.x - p.x, b.m_pos.z - p.z ) < 0.5f ) return false;
    // A place in the lists that is free again, else a new one.
    size_t k = 0;
    while ( k < m_foam.size() && m_foam[k].m_break >= 0 ) ++k;
    if ( k == m_foam.size() ) m_foam.push_back( {} );
    Foam &m = m_foam[k];
    if ( m.m_slot < 0 )
    {
        m.m_slot = (int)m_breakables.size();
        m_breakables.push_back( { p, 0.0f, BreakE::FOAM, 1.0f, (int)m_level.m_props.size() } );
        m_level.m_props.push_back( { p, 0.38f } );
    }
    Breakable &b = m_breakables[m.m_slot];
    b.m_pos = p;
    b.m_yaw = rnd() * 6.28f;
    b.m_hp = 6.0f;   // the first hit breaks it
    b.m_alive = true;
    b.m_shake = 0.0f;
    m_level.m_props[b.m_prop].m_pos = p;
    m.m_break = m.m_slot;
    m.m_age = 0.0f;
    m.m_size = 0.9f + 0.25f * rnd();
    return true;
}

void Game::updateFoam( float dt )
{
    for ( Foam &m : m_foam )
    {
        if ( m.m_break < 0 ) continue;
        Breakable &b = m_breakables[m.m_break];
        m.m_age += dt;
        if ( b.m_alive )
            for ( Foe &o : m_foes )
                // Whoever of them runs into it breaks through.
                if ( o.m_alive && !o.m_hidden && o.m_kind != FoeE::DRONE && fabsf( o.m_pos.y - b.m_pos.y ) < 1.0f &&
                     Vector2Length( { o.m_vel.x, o.m_vel.z } ) > 0.4f &&
                     hypotf( o.m_pos.x - b.m_pos.x, o.m_pos.z - b.m_pos.z ) < fminf( 0.9f, foeRadius( o ) ) + 0.46f )
                {
                    hitBreakable( m.m_break, 100.0f, Vector3Add( b.m_pos, { 0.0f, 0.6f, 0.0f } ),
                                  Vector3Normalize( { o.m_vel.x, 0.0f, o.m_vel.z } ) );
                    break;
                }
        if ( b.m_alive && m.m_age < FoamLives ) continue;
        if ( b.m_alive )
        {
            // It crumbles by itself.
            b.m_alive = false;
            m_level.m_props[b.m_prop].m_pos.y = -1000.0f;
        }
        m.m_break = -1;
    }
}

// ------------------------------------------------------------------------------------------------ the lamp eater

void Game::updateEater( Foe &f, float dt, Vector3 dir, float dist, Vector3 path, Vector3 &want, float &faceYaw )
{
    const int me = (int)( &f - m_foes.data() );
    float     floor = groundAt( f.m_pos );
    if ( floor > -100.0f ) f.m_rush.y = floor;
    faceYaw = atan2f( dir.x, dir.z );
    const float hover = f.m_rush.y + 1.7f + 0.16f * sinf( m_time * 1.7f + f.m_id );
    want.y = ( hover - f.m_pos.y ) * 2.5f;
    if ( f.m_fuse >= 0.0f )
    {
        // It swells, white-hot, and lets go of what it has drunk.
        want = Vector3Scale( dir, 0.5f );
        f.m_fuse -= dt;
        if ( f.m_fuse <= 0.0f ) discharge( f );
        return;
    }
    const std::vector<LevelLight> &lamps = m_level.m_lights;
    if ( m_lampDrain.size() != lamps.size() ) m_lampDrain.assign( lamps.size(), 0.0f ), m_lampBy.assign( lamps.size(), -1 );
    if ( f.m_load >= 0 )
    {
        // At a lamp: up to it, then it hangs there and drinks.
        const LevelLight &l = lamps[f.m_load];
        const float       low = f.m_rush.y + 1.1f;
        Vector3           at = { l.m_pos.x, Clamp( l.m_pos.y - 0.55f, low, low + 1.7f ), l.m_pos.z };
        Vector3           to = Vector3Subtract( at, f.m_pos );
        float             far = hypotf( to.x, to.z );
        const bool        mine = m_lampBy[f.m_load] == me || m_lampBy[f.m_load] < 0;
        if ( !mine || ( f.m_waitT += dt ) > 8.0f )
        {
            if ( mine ) m_lampBy[f.m_load] = -1;   // half drunk, let go again
            f.m_load = -1;
            f.m_job = 0.0f;
            return;
        }
        if ( far > 0.95f && f.m_job <= 0.0f )
        {
            want = Vector3Scale( Vector3Normalize( to ), 3.5f );
            return;
        }
        m_lampBy[f.m_load] = me;
        want = Vector3Scale( to, 0.8f );
        f.m_job += dt / DrinkTime;
        if ( rnd() < dt * 40.0f )
        {
            Vector3 off = { ( rnd() - 0.5f ) * 0.5f, ( rnd() - 0.5f ) * 0.4f, ( rnd() - 0.5f ) * 0.5f };
            Vector3 from = Vector3Add( l.m_pos, off );
            m_particles.push_back( { from, Vector3Scale( Vector3Subtract( f.m_pos, from ), 1.7f ), 0.55f, 0.55f, 0.03f,
                                     LampGold, 3 } );
        }
        if ( f.m_job < 1.0f ) return;
        ++m_newStats[3];
        f.m_load = -1;
        f.m_job = 0.0f;
        f.m_spit = 0.7f;
        if ( f.m_stage < MostLamps )
        {
            const float more = f.m_hpMax * 0.2f;
            ++f.m_stage;
            f.m_hpMax += more;
            f.m_hp += more;
        }
        m_audio.play( SfxE::OVERHEAT, f.m_pos, m_camTarget, 0.4f );
        fire( "lampout" );
        return;
    }
    // Strong enough and the hero near: at them. Else the next lamp.
    if ( f.m_stage > 0 && f.m_los && dist < 3.3f && f.m_spit <= 0.0f )
    {
        f.m_fuse = ChargeTime;
        m_audio.play( SfxE::CRACKLE, f.m_pos, m_camTarget, 0.8f );
        return;
    }
    if ( ( f.m_spin -= dt ) <= 0.0f && f.m_stage < MostLamps && dist > 2.4f )
    {
        f.m_spin = 0.6f;
        float best = f.m_stage == 0 ? 14.0f : ( f.m_stage < 3 ? 11.0f : 7.0f );
        for ( int i = 0; i < (int)lamps.size(); ++i )
        {
            const LevelLight &l = lamps[i];
            const float       far = hypotf( l.m_pos.x - f.m_pos.x, l.m_pos.z - f.m_pos.z );
            if ( m_lampBy[i] >= 0 || l.m_radius > 14.0f || far > best || l.m_pos.y > f.m_rush.y + 4.5f ||
                 l.m_pos.y < f.m_rush.y )
                continue;
            // (A lamp hangs at a wall: seen from a step before it.)
            float   len;
            Vector3 way = flatTo( f.m_pos, l.m_pos, len );
            Vector3 before = Vector3Subtract( l.m_pos, Vector3Scale( way, fminf( 0.5f, len ) ) );
            if ( !los( f.m_pos, before ) ) continue;
            best = far, f.m_load = i, f.m_job = 0.0f, f.m_waitT = 0.0f;
        }
        if ( f.m_load >= 0 ) return;
    }
    Vector3 to = Vector3Scale( path, dist > 1.0f ? 2.5f + 0.22f * f.m_stage : 0.3f );
    want.x = to.x, want.z = to.z;
    if ( dist < 0.95f && fabsf( f.m_pos.y - m_pos.y - 1.2f ) < 1.3f && f.m_timer <= 0.0f && !m_dead )
    {
        // Its threads sting.
        m_hurtBy = "threads";
        hurtHero( 5.0f + f.m_stage, { dir.x * 0.8f, 0.2f, dir.z * 0.8f }, f.m_pos );
        sparks( Vector3Add( m_pos, { 0.0f, 1.3f, 0.0f } ), Vector3Negate( dir ), 8, { 190, 160, 255, 255 }, 2.0f );
        f.m_timer = 1.0f;
    }
}

void Game::discharge( Foe &f )
{
    const float reach = 2.5f + 0.22f * f.m_stage;
    f.m_fuse = -1.0f;
    f.m_spit = 2.2f;
    m_flashes.push_back( { f.m_pos, { 26.0f, 21.0f, 11.0f }, 9.0f, 0.3f, 0.3f } );
    m_audio.play( SfxE::BURST, f.m_pos, m_camTarget, 0.9f );
    for ( int i = 0; i < 44; ++i )
    {
        const float a = i * 2.0f * PI / 44.0f;
        m_particles.push_back( { { f.m_pos.x, f.m_rush.y + 0.9f, f.m_pos.z },
                                 { cosf( a ) * reach * 3.0f, 0.4f, sinf( a ) * reach * 3.0f },
                                 0.33f,
                                 0.33f,
                                 0.035f,
                                 LampGold,
                                 0 } );
    }
    float   far;
    Vector3 to = flatTo( f.m_pos, m_pos, far );
    if ( far < reach && fabsf( m_pos.y - f.m_rush.y ) < 1.6f && f.m_los )
    {
        m_hurtBy = "light";
        hurtHero( 8.0f + 3.0f * f.m_stage, { to.x * 3.5f, 0.8f, to.z * 3.5f }, f.m_pos );
    }
    f.m_stage = std::max( 0, f.m_stage - 1 );   // that much is spent; the lamps stay dark while it lives
}

void Game::updateLamps( float dt )
{
    if ( m_lampDrain.empty() ) return;
    for ( size_t i = 0; i < m_lampDrain.size(); ++i )
    {
        float goal = 0.0f;
        if ( m_lampBy[i] >= 0 )
        {
            const Foe &f = m_foes[m_lampBy[i]];
            if ( !f.m_alive )
                m_lampBy[i] = -1;   // it is dead: the light comes back
            else if ( f.m_load == (int)i )
                goal = f.m_job * Dark;
            else
                goal = f.m_job < 0.0f ? 0.0f : Dark;
        }
        float &d = m_lampDrain[i];
        d += Clamp( goal - d, -dt * 0.9f, dt * 1.6f );
    }
}

// ------------------------------------------------------------------------------------------------ the tethered drones

void Game::updateTether( Foe &f, float dt, Vector3 dir, float dist, Vector3 path, Vector3 &want, float &faceYaw )
{
    const int me = (int)( &f - m_foes.data() );
    f.m_spin += dt;
    float floor = groundAt( f.m_pos );
    if ( floor > -100.0f ) f.m_rush.y = floor;
    if ( f.m_waitT > 0.0f )
    {
        // Its partner has just been shot off the line: it reels, low over the floor, and cannot fire.
        f.m_waitT -= dt;
        want.y = ( f.m_rush.y + 0.65f + 0.12f * sinf( m_time * 9.0f ) - f.m_pos.y ) * 4.0f;
        faceYaw = f.m_yaw + dt * 9.0f;
        if ( rnd() < dt * 12.0f ) sparks( f.m_pos, { 0.0f, 1.0f, 0.0f }, 4, { 150, 210, 255, 255 }, 1.6f );
        return;
    }
    const Foe &o = m_foes[std::max( 0, f.m_mate )];
    if ( f.m_mate < 0 || !o.m_alive )
    {
        // Alone it is a drone like any other: it hangs back and shoots.
        updateCritter( f, dt, dir, dist, path, want, faceYaw );
        return;
    }
    // The two keep the hero between them and draw the line across, from one side to the other and back.
    const int     lead = std::min( me, f.m_mate );
    const float   turn = m_time * 0.22f + lead * 1.3f, sweep = m_time * 0.85f + lead * 2.1f;
    const Vector3 axis = { sinf( turn ), 0.0f, cosf( turn ) }, side = { axis.z, 0.0f, -axis.x };
    Vector3       goal = Vector3Add( m_pos, Vector3Add( Vector3Scale( axis, me == lead ? 3.7f : -3.7f ),
                                                        Vector3Scale( side, 2.5f * cosf( sweep ) ) ) );
    if ( !f.m_los && dist > 5.0f )
        want = Vector3Scale( path, 3.3f );
    else
    {
        float   far;
        Vector3 to = flatTo( f.m_pos, goal, far );
        want = Vector3Scale( to, fminf( 3.7f, far * 1.8f ) );
    }
    const float hover = f.m_rush.y + 1.25f + 0.08f * sinf( m_time * 2.3f + f.m_id );
    want.y = ( hover - f.m_pos.y ) * 3.0f;
    faceYaw = atan2f( o.m_pos.x - f.m_pos.x, o.m_pos.z - f.m_pos.z );
}

void Game::updateArcs( float dt )
{
    for ( int i = 0; i < (int)m_foes.size(); ++i )
    {
        Foe &a = m_foes[i];
        if ( a.m_kind != FoeE::DRONE || a.m_variant != Tether || !a.m_alive || a.m_hidden ) continue;
        if ( a.m_mate >= 0 && ( !m_foes[a.m_mate].m_alive || m_foes[a.m_mate].m_mate != i ) ) a.m_mate = -1;
        if ( a.m_mate < 0 )
        {
            // The nearest one without a partner.
            float best = 16.0f;
            int   with = -1;
            for ( int k = 0; k < (int)m_foes.size(); ++k )
            {
                const Foe &o = m_foes[k];
                if ( k == i || o.m_kind != FoeE::DRONE || o.m_variant != Tether || !o.m_alive || o.m_hidden || o.m_mate >= 0 )
                    continue;
                float far = Vector3Distance( a.m_pos, o.m_pos );
                if ( far < best ) best = far, with = k;
            }
            a.m_job = 0.0f;
            if ( with < 0 ) continue;
            a.m_mate = with, m_foes[with].m_mate = i, m_foes[with].m_job = 0.0f;
        }
        if ( a.m_mate < i ) continue;   // the first of the two sees to the arc
        Foe &b = m_foes[a.m_mate];
        if ( b.m_awake ) a.m_awake = true;
        if ( a.m_awake ) b.m_awake = true;
        const float far = Vector3Distance( a.m_pos, b.m_pos );
        const bool  joined = a.m_awake && !m_dead && far > 0.8f && far < ArcReach && a.m_stun <= 0.0f && b.m_stun <= 0.0f &&
                            a.m_waitT <= 0.0f && b.m_waitT <= 0.0f &&
                            a.m_hacked <= 0.0f && b.m_hacked <= 0.0f && los( a.m_pos, b.m_pos );
        const float was = a.m_job;
        a.m_job = joined ? fminf( 1.0f, a.m_job + dt * 1.1f ) : fmaxf( 0.0f, a.m_job - dt * 4.0f );
        b.m_job = a.m_job;
        if ( a.m_job <= 0.0f ) continue;
        if ( was < 1.0f && a.m_job >= 1.0f ) m_audio.play( SfxE::ZAP, Vector3Lerp( a.m_pos, b.m_pos, 0.5f ), m_camTarget, 0.8f );
        if ( a.m_job < 1.0f )
        {
            // It is only sparking yet: a warning.
            if ( rnd() < dt * 20.0f )
                sparks( Vector3Lerp( a.m_pos, b.m_pos, rnd() ), { 0.0f, 1.0f, 0.0f }, 2, { 150, 210, 255, 255 }, 1.0f );
            continue;
        }
        auto touched = [&]()
        {
            float along;
            float off = besideLine( m_pos, a.m_pos, b.m_pos, along );
            float y = Lerp( a.m_pos.y, b.m_pos.y, along ) - m_pos.y;
            if ( m_dead || off > 0.42f || y < 0.0f || y > 2.0f ) return false;
            Vector3 line = Vector3Normalize( { b.m_pos.z - a.m_pos.z, 0.0f, a.m_pos.x - b.m_pos.x } );
            Vector3 at = Vector3Lerp( a.m_pos, b.m_pos, along );
            m_hurtBy = "arc";
            hurtHero( ArcHurt, Vector3Scale( line, 1.0f ), at );
            sparks( at, { 0.0f, 1.0f, 0.0f }, 16, { 160, 220, 255, 255 }, 3.0f );
            return true;
        };
        if ( a.m_timer <= 0.0f && ( touched() || asPartner( touched ) ) ) a.m_timer = 1.0f, ++m_newStats[4];
    }
}

// ------------------------------------------------------------------------------------------------ the echo

void Game::writeTrace( float dt )
{
    // Where the hero is and what they do, twenty times a second, for as long as the latest echo needs it.
    if ( !m_echoes || m_dead ) return;
    const bool struck = m_swing >= 0 && m_swingT >= 0.5f && m_traceSwing < 0.5f;
    m_traceSwing = m_swing >= 0 ? m_swingT : 0.0f;
    m_traceBlow = m_traceBlow || struck;
    m_traceT += dt;
    if ( m_traceT < TraceStep ) return;
    m_traceT = fmodf( m_traceT, TraceStep );
    const bool melee = m_hero.look().m_weapon == WeaponE::HAMMER;
    m_traces.push_back( { m_pos, { m_vel.x, m_vel.z }, m_yaw, m_swing, m_swingT, m_hero.m_roll, m_firing && !melee, m_traceBlow } );
    m_traceBlow = false;
    if ( m_traces.size() > 200 ) m_traces.pop_front();
}

void Game::updateEcho( Foe &f, float dt, Vector3 &want, float &faceYaw )
{
    want = { 0.0f, 0.0f, 0.0f };
    const int late = (int)( ( EchoLate + 1.4f * ( f.m_id % 3 ) ) / TraceStep );
    if ( (int)m_traces.size() <= late ) return;
    const Trace &t = m_traces[m_traces.size() - 1 - late];
    if ( f.m_stage == 0 )
    {
        // Where it was put it stands and waits; when the trail is old enough it steps onto it.
        if ( Vector3Distance( t.m_pos, f.m_pos ) > 26.0f ) return;
        f.m_job += dt;
        if ( f.m_job < 0.7f ) return;
        for ( Vector3 p : { f.m_pos, t.m_pos } )
            sparks( Vector3Add( p, { 0.0f, 1.0f, 0.0f } ), { 0.0f, 1.0f, 0.0f }, 26, { 170, 215, 255, 255 }, 2.0f );
        m_audio.play( SfxE::HACK, t.m_pos, m_camTarget, 0.7f );
        f.m_pos = t.m_pos;
        f.m_stage = 1;
        return;
    }
    f.m_pos = t.m_pos;
    f.m_rush.y = t.m_pos.y;
    f.m_vel = { 0.0f, 0.0f, 0.0f };
    f.m_yaw = faceYaw = t.m_yaw;
    FigurePose p;
    p.m_vel = t.m_vel, p.m_yaw = t.m_yaw, p.m_phase = f.m_phase, p.m_lead = f.m_lead, p.m_back = f.m_back;
    m_hero.step( p, dt );
    f.m_phase = p.m_phase, f.m_lead = p.m_lead, f.m_back = p.m_back;
    const Vector3 fwd = { sinf( t.m_yaw ), 0.0f, cosf( t.m_yaw ) };
    if ( t.m_shoots && f.m_spit <= 0.0f )
    {
        // Its shot flies where the hero's flew, and does not ask who stands there now.
        Vector3 muzzle = Vector3Add( f.m_pos, { fwd.x * 0.7f, 1.3f, fwd.z * 0.7f } );
        enemyShot( muzzle, Vector3Add( muzzle, Vector3Scale( fwd, 9.0f ) ), 24.0f, 6.0f, 6, 0.5f );
        m_shotsInFlight.back().m_all = true;
        f.m_spit = 0.34f;
    }
    if ( t.m_blow && f.m_spit <= 0.0f )
    {
        f.m_spit = 0.2f;
        m_audio.play( SfxE::SWING, f.m_pos, m_camTarget, 0.5f );
        float   far;
        Vector3 to = flatTo( f.m_pos, m_pos, far );
        if ( far < 2.3f && to.x * fwd.x + to.z * fwd.z > 0.3f )
            hurtHero( 11.0f, { to.x * 2.5f, 0.3f, to.z * 2.5f }, f.m_pos );
        for ( Foe &o : m_foes )
        {
            if ( &o == &f || !o.m_alive || o.m_hidden ) continue;
            to = flatTo( f.m_pos, o.m_pos, far );
            if ( far < 2.4f && to.x * fwd.x + to.z * fwd.z > 0.3f )
                hurtFoe( o, o.m_hpMax * ( o.m_elite ? 0.08f : 0.35f ), to ), ++m_newStats[5];
        }
    }
    // Whoever stands still on their own trail is walked through.
    float   far;
    Vector3 to = flatTo( f.m_pos, m_pos, far );
    if ( far < 0.65f && f.m_timer <= 0.0f && fabsf( m_pos.y - f.m_pos.y ) < 1.2f )
    {
        m_hurtBy = "echo";
        hurtHero( 7.0f, { to.x * 2.0f, 0.3f, to.z * 2.0f }, f.m_pos );
        f.m_timer = 1.4f;
    }
}

bool Game::newShot( Shot &s, Vector3 from )
{
    // An echo's shot strikes anyone; foam in the way takes any of them.
    if ( s.m_all )
        for ( Foe &o : m_foes )
        {
            if ( !o.m_alive || o.m_hidden || ( newcomer( o ) && o.m_kind == FoeE::DRONE && o.m_variant == Echo ) ) continue;
            if ( Vector3Distance( s.m_pos, Vector3Add( o.m_pos, { 0.0f, foeHeight( o ), 0.0f } ) ) > foeRadius( o ) + 0.35f ) continue;
            hurtFoe( o, o.m_hpMax * ( o.m_elite || o.m_kind == FoeE::TAXATOR ? 0.03f : 0.2f ), Vector3Normalize( s.m_vel ) );
            ++m_newStats[5];
            return true;
        }
    for ( const Foam &m : m_foam )
    {
        if ( m.m_break < 0 || !m_breakables[m.m_break].m_alive ) continue;
        const Vector3 at = m_breakables[m.m_break].m_pos;
        float         along;
        if ( besideLine( at, from, s.m_pos, along ) > 0.42f ) continue;
        const float y = Lerp( from.y, s.m_pos.y, along ) - at.y;
        if ( y < 0.0f || y > 1.25f || m.m_age < 0.2f ) continue;
        hitBreakable( m.m_break, 100.0f, Vector3Lerp( from, s.m_pos, along ), Vector3Normalize( s.m_vel ) );
        return true;
    }
    return false;
}

// ------------------------------------------------------------------------------------------------ every frame

void Game::updateNewcomers( float dt )
{
    writeTrace( dt );
    updateThrown( dt );
    updateFoam( dt );
    updateLamps( dt );
    updateArcs( dt );
    updateLater( dt );
    // Whose collar hangs on whom; with no driver left it opens.
    m_linkT -= dt;
    const bool link = m_linkT <= 0.0f;
    if ( link ) m_linkT = 0.4f;
    for ( Foe &f : m_foes )
    {
        if ( f.m_alive && f.m_again && f.m_down > 0.0f ) f.m_down = fmaxf( 0.0f, f.m_down - dt / 1.1f );   // up again
        if ( f.m_freed ) f.m_job = fminf( 1.0f, f.m_job + dt * 0.8f );   // down they sit
        if ( !link || !f.m_alive || f.m_hidden || f.m_kind != FoeE::BATON || f.m_variant != Pledged ) continue;
        const bool held = f.m_mate >= 0 && m_foes[f.m_mate].m_alive;
        if ( held ) continue;
        float best = 40.0f;
        int   by = -1;
        for ( int i = 0; i < (int)m_foes.size(); ++i )
        {
            const Foe  &o = m_foes[i];
            const float far = Vector3Distance( o.m_pos, f.m_pos );
            if ( o.m_alive && !o.m_hidden && o.m_kind == FoeE::BATON && o.m_variant == Driver && far < best ) best = far, by = i;
        }
        f.m_mate = by;
        if ( by < 0 ) freePledged( f );
    }
}

void Game::newHurt( Foe &f, float &amount, Vector3 dir )
{
    if ( later( f ) ) return laterHurt( f );
    if ( f.m_kind == FoeE::HEAVY )
    {
        // From behind the blow goes the way the loader looks: into the cell.
        const float along = sinf( f.m_yaw ) * dir.x + cosf( f.m_yaw ) * dir.z;
        if ( along > 0.45f )
        {
            amount *= 2.2f;
            Vector3 cell = Vector3Add( f.m_pos, { -sinf( f.m_yaw ) * 0.5f, 1.6f, -cosf( f.m_yaw ) * 0.5f } );
            sparks( cell, { -sinf( f.m_yaw ), 0.5f, -cosf( f.m_yaw ) }, 12, { 130, 210, 255, 255 }, 3.5f );
            callout( f, "callout.back", { 255, 230, 90, 255 } );
        }
        else if ( along < -0.3f )
            amount *= 0.65f;
    }
    if ( f.m_kind == FoeE::GUNNER && f.m_variant == Medic && f.m_job > 0.0f )
    {
        f.m_job = 0.0f;   // begins again
        callout( f, "callout.broken", { 235, 235, 240, 255 } );
    }
    if ( f.m_kind == FoeE::DRONE && f.m_variant == Eater && f.m_load >= 0 && f.m_job > 0.0f )
    {
        // Torn from the lamp: its light comes back at once.
        m_lampBy[f.m_load] = -1;
        f.m_load = -1;
        f.m_job = 0.0f;
        f.m_spin = 1.6f;
    }
}

bool Game::newDown( Foe &f, bool drops )
{
    if ( later( f ) ) return laterDown( f );
    const int me = (int)( &f - m_foes.data() );
    if ( f.m_kind == FoeE::BATON )
    {
        // With the driver the sender falls silent: every collar on it opens.
        if ( f.m_variant == Driver )
            for ( Foe &o : m_foes )
                if ( o.m_alive && o.m_kind == FoeE::BATON && o.m_variant == Pledged && o.m_mate == me ) freePledged( o );
        return false;   // they fall as people do
    }
    if ( f.m_kind == FoeE::HEAVY )
    {
        // What it held comes down on it.
        if ( f.m_stage > 0 && f.m_load >= 0 )
        {
            Thrown t;
            t.m_break = f.m_load;
            t.m_pos = loadAt( f );
            t.m_vel = { 0.0f, 0.0f, 0.0f };
            t.m_by = me;
            t.m_hurt = CrateHurt * 0.6f;
            t.m_yaw = f.m_yaw;
            m_thrown.push_back( t );
            f.m_load = -1;
        }
        explode( Vector3Add( f.m_pos, { -sinf( f.m_yaw ) * 0.5f, 1.5f, -cosf( f.m_yaw ) * 0.5f } ), 0.6f );   // the cell
        return false;
    }
    if ( f.m_kind == FoeE::GUNNER ) return false;
    if ( f.m_variant == Tether )
    {
        for ( Foe &o : m_foes )
            if ( o.m_alive && o.m_kind == FoeE::DRONE && o.m_variant == Tether && o.m_mate == me ) o.m_waitT = Reel;
        return false;   // a drone's end
    }
    if ( f.m_variant == Eater )
    {
        // All it drank at once.
        const float k = 1.0f + 0.35f * f.m_stage;
        sparks( f.m_pos, { 0.0f, 1.0f, 0.0f }, 34 + 16 * f.m_stage, LampGold, 4.5f );
        m_flashes.push_back( { f.m_pos, { 24.0f * k, 19.0f * k, 9.0f * k }, 8.0f + 1.5f * f.m_stage, 0.7f, 0.7f } );
        m_audio.play( SfxE::BURST, f.m_pos, m_camTarget, 0.8f );
        f.m_load = -1;
    }
    else
    {
        // An echo goes out as a picture does.
        for ( int i = 0; i < 46; ++i )
            m_particles.push_back( { Vector3Add( f.m_pos, { ( rnd() - 0.5f ) * 0.6f, rnd() * 1.8f, ( rnd() - 0.5f ) * 0.6f } ),
                                     { ( rnd() - 0.5f ) * 0.6f, 0.9f + rnd(), ( rnd() - 0.5f ) * 0.6f },
                                     0.9f,
                                     0.9f,
                                     0.022f,
                                     { 170, 215, 255, 255 },
                                     3 } );
        m_flashes.push_back( { Vector3Add( f.m_pos, { 0.0f, 1.0f, 0.0f } ), { 5.0f, 9.0f, 15.0f }, 6.0f, 0.4f, 0.4f } );
        m_audio.play( SfxE::CRACKLE, f.m_pos, m_camTarget, 0.7f );
    }
    if ( drops && rnd() < 0.6f )
        m_pickups.push_back( { 0, 4 + (int)( rnd() * 6 ), Vector3Add( f.m_pos, { 0.0f, 0.4f, 0.0f } ), { 0.4f, 2.5f, 0.3f } } );
    return true;
}

// ------------------------------------------------------------------------------------------------ how they are drawn

void Game::newPose( const Foe &f, FigurePose &p ) const
{
    if ( later( f ) ) return laterPose( f, p );
    if ( f.m_kind == FoeE::BATON && f.m_variant == Driver && f.m_job > 0.0f )
        p.m_swing = 2, p.m_swingT = 0.62f * ( 1.0f - f.m_job / GoadTime );   // the goad up, and down
    if ( f.m_kind == FoeE::GUNNER && f.m_variant == Medic && f.m_alive && f.m_mate >= 0 && f.m_job > 0.0f )
        p.m_chair = soft( f.m_job * KneelTime * 2.5f ), p.m_seat = 0.24f, p.m_recoil = 0.0f;   // down by them
    if ( f.m_kind == FoeE::HEAVY ) p.m_recoil = 0.0f;
}

void Game::newLights( std::vector<PointLight> &all ) const
{
    laterLights( all );
    for ( const Foe &f : m_foes )
    {
        if ( !f.m_alive || f.m_hidden || !newcomer( f ) ) continue;
        if ( f.m_kind == FoeE::DRONE && f.m_variant == Eater )
        {
            const float swell = f.m_fuse >= 0.0f ? 2.6f * ( 1.0f - f.m_fuse / ChargeTime ) : 0.0f;
            const float k = 0.3f + 0.4f * f.m_stage + 3.0f * swell + ( f.m_load >= 0 ? f.m_job : 0.0f );
            all.push_back( { f.m_pos, 3.5f + 0.9f * f.m_stage + swell, { 5.0f * k, 4.0f * k, 2.1f * k }, 0.8f } );
        }
        if ( f.m_kind == FoeE::DRONE && f.m_variant == Tether && f.m_mate > (int)( &f - m_foes.data() ) && f.m_job >= 1.0f )
        {
            const float k = 0.8f + 0.4f * sinf( m_time * 47.0f );
            for ( float t : { 0.2f, 0.8f } )
                all.push_back( { Vector3Lerp( f.m_pos, m_foes[f.m_mate].m_pos, t ), 4.5f, { 2.4f * k, 5.0f * k, 9.0f * k }, 0.7f } );
        }
        // The collar bites: its light runs over the shoulders of whoever wears it.
        if ( f.m_kind == FoeE::BATON && f.m_variant == Pledged && f.m_job > 0.0f )
        {
            const float k = 0.6f + 0.4f * sinf( m_time * 40.0f );
            all.push_back( { Vector3Add( f.m_pos, { sinf( f.m_yaw ) * 0.3f, 1.62f, cosf( f.m_yaw ) * 0.3f } ), 1.5f,
                             { 8.0f * k, 0.9f * k, 0.4f * k }, 0.3f } );
        }
        if ( f.m_kind == FoeE::DRONE && f.m_variant == Echo )
            all.push_back( { Vector3Add( f.m_pos, { 0.0f, 1.2f, 0.0f } ), 3.5f, { 1.6f, 3.0f, 5.0f }, 0.5f } );
        if ( f.m_kind == FoeE::GUNNER && f.m_variant == Medic && f.m_job > 0.0f )
            all.push_back( { Vector3Add( f.m_pos, { sinf( f.m_yaw ) * 0.7f, 0.7f, cosf( f.m_yaw ) * 0.7f } ), 4.0f,
                             Vector3Scale( { 1.5f, 9.0f, 4.0f }, f.m_job ), 0.7f } );
    }
}

void Game::poseNewcomers( std::vector<Drawable> &out )
{
    poseLater( out );
    auto add = [&]( const Mesh &mesh, int surface, const Matrix &at, Vector4 glow = { -1.0f, 0.0f, 0.0f, 0.0f } )
    {
        Drawable d;
        d.m_mesh = mesh;
        d.m_surface = surface;
        d.m_transform = at;
        d.m_emissive = glow;
        if ( surface == S_GLOW ) d.m_sunShadow = d.m_spotShadow = false;
        out.push_back( d );
    };
    auto stand = []( const Matrix &m, Vector3 p ) { return MatrixMultiply( m, MatrixTranslate( p.x, p.y, p.z ) ); };
    auto ring = [&]( Vector3 at, float size, Vector4 glow )
    { add( m_ring, S_GLOW, stand( MatrixScale( size / 0.78f, 1.0f, size / 0.78f ), at ), glow ); };
    for ( const Foe &f : m_foes )
    {
        if ( f.m_hidden || !newcomer( f ) ) continue;
        if ( f.m_freed )
        {
            if ( !posed( f.m_pos ) ) continue;
            FigurePose p;
            p.m_pos = f.m_pos;
            p.m_yaw = f.m_yaw;
            p.m_time = m_time + f.m_id;
            p.m_sit = soft( f.m_job );
            newFigure( f ).pose( p, { 0.0f, 0.0f, 0.0f, 0.0f }, out );
            continue;
        }
        if ( !f.m_alive ) continue;
        const float white = 3.0f * f.m_flash;
        if ( f.m_kind == FoeE::HEAVY && f.m_stage > 0 && f.m_load >= 0 )
        {
            const Breakable &b = m_breakables[f.m_load];
            poseBreak( b.m_kind, stand( MatrixRotateY( f.m_yaw ), loadAt( f ) ), 1.0f, out );
            if ( f.m_stage == 2 && f.m_job > 0.0f )
            {
                // Where it will come down.
                const float k = f.m_job > 0.68f ? 1.0f : 0.45f + 0.25f * sinf( m_time * 14.0f );
                ring( Vector3Add( f.m_jobAt, { 0.0f, 0.05f, 0.0f } ), CrateReach * ( 1.25f - 0.25f * f.m_job ),
                      { 3.6f * k, 1.2f * k, 0.12f * k, 0.0f } );
            }
        }
        else if ( f.m_kind == FoeE::DRONE && f.m_variant == Eater )
        {
            if ( !m_eaterBell.vertexCount ) buildEater();
            const float swell = f.m_fuse >= 0.0f ? 1.0f - f.m_fuse / ChargeTime : 0.0f;
            const float beat = 1.0f + 0.07f * sinf( m_time * 3.1f + f.m_id );
            const float size = ( 1.0f + 0.13f * f.m_stage ) * ( 1.0f + 0.25f * swell );
            Matrix      at = MatrixMultiply( MatrixScale( size * beat, size * ( 2.0f - beat ), size * beat ),
                                        MatrixMultiply( MatrixRotateY( m_time * 0.4f + f.m_id ),
                                                             MatrixRotateX( Clamp( f.m_vel.z * 0.08f, -0.3f, 0.3f ) ) ) );
            at = stand( MatrixMultiply( at, MatrixRotateZ( Clamp( -f.m_vel.x * 0.08f, -0.3f, 0.3f ) ) ), f.m_pos );
            const float k = 0.12f + 0.3f * f.m_stage + 2.2f * swell + ( f.m_load >= 0 ? 0.4f * f.m_job : 0.0f );
            add( m_eaterCrown, S_DARK, at );
            add( m_eaterBell, S_GLOW, at, { 0.1f + 0.42f * k + white, 0.07f + 0.3f * k + white, 0.16f + 0.12f * k + white, 0.0f } );
            add( m_eaterHeart, S_GLOW, stand( at, { 0.0f, -0.08f * size, 0.0f } ),
                 { 0.9f + 6.0f * k, 0.6f + 4.8f * k, 1.3f + 2.2f * k, 0.0f } );
            for ( int i = 0; i < 8; ++i )
            {
                // The threads trail and sway; where it drinks they reach up to the lamp.
                const float a = i * PI * 0.25f, reach = f.m_load >= 0 && f.m_job > 0.0f ? PI * 0.72f : 0.25f;
                Matrix      t = MatrixMultiply( MatrixRotateZ( reach + 0.16f * sinf( m_time * 2.2f + i * 1.9f ) ),
                                                MatrixRotateY( -a + 0.2f * sinf( m_time * 1.3f + i ) ) );
                t = MatrixMultiply( t, MatrixTranslate( cosf( a ) * 0.27f, -0.14f, sinf( a ) * 0.27f ) );
                add( m_eaterThread, i % 2 ? (int)S_DARK : (int)S_GLOW, MatrixMultiply( t, at ),
                     i % 2 ? Vector4{ -1.0f, 0.0f, 0.0f, 0.0f } : Vector4{ 0.5f + 2.0f * k, 0.4f + 1.6f * k, 0.9f + 0.6f * k, 0.0f } );
            }
            if ( swell > 0.0f )
                ring( { f.m_pos.x, f.m_rush.y + 0.05f, f.m_pos.z }, ( 2.5f + 0.22f * f.m_stage ) * ( 0.35f + 0.65f * swell ),
                      { 6.0f * swell, 5.0f * swell, 2.4f * swell, 0.0f } );
        }
        else if ( f.m_kind == FoeE::DRONE && f.m_variant == Tether )
        {
            if ( !m_tetherBody.vertexCount ) buildTether();
            Matrix at = stand( MatrixMultiply( MatrixRotateY( f.m_yaw + PI * 0.5f + ( f.m_mate < 0 ? m_time * 1.5f : 0.0f ) ),
                                               MatrixMultiply( MatrixRotateX( Clamp( f.m_vel.z * 0.05f, -0.25f, 0.25f ) ),
                                                               MatrixRotateZ( Clamp( -f.m_vel.x * 0.05f, -0.25f, 0.25f ) ) ) ),
                               f.m_pos );
            const float k = f.m_job >= 1.0f ? 1.0f + 0.4f * sinf( m_time * 53.0f + f.m_id ) : 0.25f + 0.5f * f.m_job;
            add( m_tetherBody, S_DARK, at );
            add( m_tetherCoil, S_FOIL, at );
            add( m_tetherCore, S_GLOW, at, { 1.4f * k + white, 3.4f * k + white, 6.5f * k + white, 0.0f } );
        }
        else if ( f.m_kind == FoeE::DRONE && f.m_variant == Echo )
        {
            // The hero's own figure, five seconds late, all light.
            FigurePose p;
            p.m_pos = f.m_pos, p.m_yaw = f.m_yaw, p.m_time = m_time + 7.0f;
            p.m_phase = f.m_phase, p.m_lead = f.m_lead, p.m_back = f.m_back;
            const int late = (int)( ( EchoLate + 1.4f * ( f.m_id % 3 ) ) / TraceStep );
            if ( f.m_stage && (int)m_traces.size() > late )
            {
                const Trace &t = m_traces[m_traces.size() - 1 - late];
                p.m_vel = t.m_vel, p.m_swing = t.m_swing, p.m_swingT = t.m_swingT, p.m_roll = t.m_roll;
                p.m_recoil = f.m_spit > 0.2f ? 0.6f : 0.0f;
            }
            const size_t from = out.size();
            m_hero.pose( p, { 2.0f, 5.0f, 9.0f, 0.0f }, out );
            const float k = 0.75f + 0.25f * sinf( m_time * 23.0f + f.m_id ) * sinf( m_time * 7.0f );
            for ( size_t i = from; i < out.size(); ++i )
            {
                out[i].m_emissive = { 0.28f * k + white, 0.8f * k + white, 1.7f * k + white, 0.0f };
                out[i].m_sunShadow = out[i].m_spotShadow = false;
            }
        }
    }
    for ( const Thrown &t : m_thrown )
        poseBreak( m_breakables[t.m_break].m_kind,
                   stand( MatrixMultiply( MatrixMultiply( MatrixTranslate( 0.0f, -0.4f, 0.0f ), MatrixRotateX( t.m_age * 5.0f ) ),
                                          MatrixMultiply( MatrixTranslate( 0.0f, 0.4f, 0.0f ), MatrixRotateY( t.m_yaw ) ) ),
                          t.m_pos ),
                   1.0f, out );
    for ( const Foam &m : m_foam )
    {
        if ( m.m_break < 0 ) continue;
        const Breakable &b = m_breakables[m.m_break];
        if ( !b.m_alive ) continue;
        // It swells up as it leaves the nozzle, and shrinks again at the end.
        const float s = m.m_size * soft( m.m_age / 0.45f + 0.15f ) * soft( ( FoamLives - m.m_age ) / 1.2f );
        poseBreak( BreakE::FOAM, stand( MatrixMultiply( MatrixScale( s, s, s ), MatrixRotateY( b.m_yaw ) ), b.m_pos ), 1.0f, out );
    }
    // A lamp that has been drunk: a skin of dark over what is left of its glow.
    for ( size_t i = 0; i < m_lampDrain.size(); ++i )
        if ( m_lampDrain[i] > 0.3f && m_eaterHeart.vertexCount && Vector3Distance( m_level.m_lights[i].m_pos, m_pos ) < 24.0f )
            add( m_eaterHeart, S_DARK, stand( MatrixScale( 1.1f * m_lampDrain[i], 0.8f * m_lampDrain[i], 1.1f * m_lampDrain[i] ),
                                              m_level.m_lights[i].m_pos ) );
}

void Game::drawArcs( const std::function<void( Vector3, Vector3, float, Color )> &streak ) const
{
    drawLater( streak );
    for ( const Foe &f : m_foes )
    {
        if ( !f.m_alive || f.m_hidden || f.m_kind != FoeE::DRONE || f.m_variant != Tether || f.m_job < 1.0f ||
             f.m_mate < (int)( &f - m_foes.data() ) )
            continue;
        // Two ragged lines, new thirty times a second.
        const Vector3 a = f.m_pos, b = m_foes[f.m_mate].m_pos;
        const int     tick = (int)( m_time * 30.0f );
        const int     n = std::max( 4, (int)( Vector3Distance( a, b ) / 0.55f ) );
        for ( int line = 0; line < 2; ++line )
        {
            Vector3 was = a;
            for ( int i = 1; i <= n; ++i )
            {
                auto  h = [&]( int k ) { return hash1( tick * 131 + line * 977 + i * 57 + k * 13 ) - 0.5f; };
                float loose = i == n ? 0.0f : 0.34f;
                Vector3 p = Vector3Add( Vector3Lerp( a, b, (float)i / n ), { h( 1 ) * loose, h( 2 ) * loose, h( 3 ) * loose } );
                streak( p, was, line ? 0.018f : 0.03f, { 235, 246, 255, 255 } );
                streak( p, was, line ? 0.09f : 0.15f, { 80, 150, 255, 130 } );
                was = p;
            }
        }
    }
}

void Game::newcomerSheet()
{
    // All of them before the hero (--figures 40): those of flesh in the front row, those of light and wire behind.
    const char *const row[] = { "driver", "pledged", "pledged", "pledged", "medic", "sealer", "loader" };
    m_untouchable = true;
    for ( int i = 0; i < 7; ++i )
    {
        newNative( row[i], { m_pos.x - 5.1f + i * 1.7f, m_pos.y, m_pos.z - 2.6f } );
        Foe &f = m_foes.back();
        f.m_yaw = 0.25f;
        f.m_stun = 1e6f;
        if ( i >= 1 && i <= 3 ) f.m_id = i == 1 ? 10 : ( i == 2 ? 2 : 1 );   // each of the three
        if ( i == 6 && !m_breakables.empty() ) f.m_stage = 2, f.m_load = 0;
    }
    const char *const back[] = { "lampeater", "lampeater", "tether", "tether", "echo" };
    for ( int i = 0; i < 5; ++i )
    {
        newNative( back[i], { m_pos.x - 4.6f + i * 2.3f, m_pos.y, m_pos.z - 5.4f } );
        Foe &f = m_foes.back();
        f.m_yaw = 0.25f;
        f.m_stun = 1e6f;
        if ( i == 1 ) f.m_stage = 4;
    }
    Foe free = m_foes[m_foes.size() - 11];
    free.m_freed = true, free.m_alive = false, free.m_pos.x += 0.85f, free.m_pos.z += 1.7f, free.m_job = 1.0f;
    m_foes.push_back( free );
}

}   // namespace spaceopera
