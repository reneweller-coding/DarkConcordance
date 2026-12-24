/**
 * @file GameFoes5.cpp
 * @brief The second five newcomers among the foes: a spotter whose mark makes the others hit, a dome setter whose dome
 *        stops the hero's shots, a rigger who puts up turrets, a walking magnet that draws slugs off their way, a ladle
 *        car that lays trails of slag.
 * @details Each has an answer for every hero: out of the spotter's sight the mark is gone; a dome can be walked into or
 *          shot down; a rigger's turrets go out with them; the magnet draws nothing but metal, and what it draws hurts
 *          it; the ladle car drives in a straight line. They are variants (GameFoes5.h) of kinds that move as they do;
 *          GameFoes4.cpp asks here for whatever concerns them (Game::later). The file is the same in all three parts.
 * @author Rene Weller
 */
#include "GameFoes5.h"

#include "Game.h"
#include "GameShared.h"
#include "MeshBuilder.h"

#include <raymath.h>

#include <algorithm>
#include <cmath>

namespace spaceopera
{

using namespace play;
using namespace later;

namespace
{

constexpr float MarkTime = 1.1f;       ///< the spotter needs this long until the mark lies (s)
constexpr float MarkSees = 17.0f;      ///< and sees this far (m)
constexpr float MastTop = 2.42f;       ///< its lamp over the floor (m)
constexpr float PlantTime = 1.0f;      ///< a dome's post driven in (s)
constexpr float DomeSize = 3.4f;       ///< the dome's radius (m)
constexpr float DomeLives = 15.0f;     ///< then it goes out by itself (s)
constexpr float RigTime = 2.7f;        ///< a turret put up (s)
constexpr int   Turrets = 2;           ///< a rigger carries the parts of this many
constexpr float Catch = 4.4f;          ///< a slug that would strike anyone this near goes to the magnet (m)
constexpr float PullTime = 1.0f;       ///< it hums before it pulls (s)
constexpr float PullReach = 7.5f;      ///< and pulls the hero from this far (m)
constexpr float PourTime = 0.75f;      ///< the ladle car tips before it drives (s)
constexpr float PourSpeed = 4.7f;      ///< m/s
constexpr float SlagStep = 1.0f;       ///< from one patch of slag to the next (m)
constexpr float SlagLives = 3.5f;      ///< a patch's glow (s)

const Color Mark = { 255, 60, 40, 255 };
const Color DomeBlue = { 120, 195, 255, 255 };
const Color Slag = { 255, 150, 50, 255 };

/** @brief Smoothstep of x clamped to 0..1. */
float soft( float x )
{
    x = Clamp( x, 0.0f, 1.0f );
    return x * x * ( 3.0f - 2.0f * x );
}

/** @brief The way from a to b on the floor: its direction, its length in `far`. */
Vector3 flatTo( Vector3 a, Vector3 b, float &far )
{
    Vector3 d = { b.x - a.x, 0.0f, b.z - a.z };
    far = Vector3Length( d );
    return far > 1e-3f ? Vector3Scale( d, 1.0f / far ) : Vector3{ 0.0f, 0.0f, 1.0f };
}

/** @brief Where the spotter's lamp is. */
Vector3 mastTop( Vector3 p, float yaw )
{
    return { p.x - sinf( yaw ) * 0.12f, p.y + MastTop, p.z - cosf( yaw ) * 0.12f };
}

}   // namespace

// ------------------------------------------------------------------------------------------------ who they are

const char *Game::laterNoun( const Foe &f ) const
{
    if ( f.m_kind == FoeE::SAW ) return f.m_variant == Magnet ? "foe.magnet" : "foe.ladle";
    return f.m_variant == Spotter ? "foe.spotter" : ( f.m_variant == Domer ? "foe.domer" : "foe.rigger" );
}

int Game::laterXp( const Foe &f ) const
{
    if ( f.m_kind == FoeE::SAW ) return f.m_variant == Magnet ? 20 : 22;
    return f.m_variant == Spotter ? 18 : ( f.m_variant == Domer ? 21 : 24 );
}

void Game::laterResist( const Foe &f, int r[4] ) const
{
    // Iron shrugs off iron and hates a spark in its coils; what carries molten slag does not burn.
    if ( f.m_kind != FoeE::SAW ) return;
    if ( f.m_variant == Magnet )
        r[0] = 25, r[1] = 0, r[2] = -50, r[3] = -25;
    else
        r[0] = 0, r[1] = 75, r[2] = 0, r[3] = -25;
}

void Game::buildLater()
{
    if ( m_magnetBody.vertexCount ) return;
    {
        // The magnet: a horseshoe as high as a man, wound with copper, on a low carriage with two tracks.
        MeshBuilder body, iron, coil, core;
        body.roundedBox( place( { 0.0f, 0.36f, 0.0f } ), { 0.4f, 0.15f, 0.5f }, 0.06f, 2 );
        body.roundedBox( place( { 0.0f, 0.56f, -0.24f } ), { 0.26f, 0.14f, 0.2f }, 0.04f, 2 );
        for ( float x : { -0.5f, 0.5f } )
        {
            body.roundedBox( place( { x, 0.22f, 0.0f } ), { 0.115f, 0.2f, 0.62f }, 0.1f, 3 );
            for ( int i = -3; i <= 3; ++i ) body.box( place( { x, 0.43f, i * 0.17f } ), { 0.125f, 0.018f, 0.035f } );
        }
        std::vector<Vector3> shoe = { { -0.4f, 1.72f, 0.06f }, { -0.4f, 1.1f, 0.06f } };
        for ( int i = 1; i < 10; ++i )
        {
            const float a = PI + PI * i / 10.0f;
            shoe.push_back( { cosf( a ) * 0.4f, 1.0f + sinf( a ) * 0.42f, 0.06f } );
        }
        shoe.push_back( { 0.4f, 1.1f, 0.06f } );
        shoe.push_back( { 0.4f, 1.72f, 0.06f } );
        iron.tube( shoe, std::vector<float>( shoe.size(), 0.135f ), 12 );
        for ( float x : { -0.4f, 0.4f } )
        {
            body.roundedBox( place( { x, 1.8f, 0.06f } ), { 0.16f, 0.1f, 0.17f }, 0.03f, 2 );
            for ( int i = 0; i < 6; ++i )
            {
                std::vector<Vector3> turn;
                for ( int k = 0; k <= 14; ++k )
                {
                    const float b = k * 2.0f * PI / 14.0f;
                    turn.push_back( { x + cosf( b ) * 0.17f, 1.02f + i * 0.085f, 0.06f + sinf( b ) * 0.17f } );
                }
                coil.tube( turn, std::vector<float>( turn.size(), 0.036f ), 6 );
            }
        }
        core.blob( MatrixIdentity(), { 0.15f, 0.15f, 0.15f }, 0.15f, 5u, 8 );
        m_magnetBody = body.build().front();
        m_magnetIron = iron.build().front();
        m_magnetCoil = coil.build().front();
        m_magnetCore = core.build().front();
    }
    {
        // The ladle car: a crucible hung between two frames, three wheels, a lip before it, the slag within.
        MeshBuilder frame, pot, slag, wheel;
        for ( float x : { -1.0f, 1.0f } )
        {
            frame.tube( { { x * 0.6f, 0.36f, -0.55f }, { x * 0.62f, 1.12f, 0.0f }, { x * 0.6f, 0.3f, 0.5f } },
                        { 0.05f, 0.06f, 0.05f }, 8 );
            frame.box( place( { x * 0.6f, 0.34f, -0.02f } ), { 0.045f, 0.055f, 0.6f } );
            frame.box( place( { x * 0.6f, 1.13f, 0.0f } ), { 0.075f, 0.09f, 0.1f } );
        }
        frame.box( place( { 0.0f, 0.34f, -0.6f } ), { 0.6f, 0.06f, 0.05f } );
        frame.box( place( { 0.0f, 0.3f, 0.56f } ), { 0.6f, 0.045f, 0.04f } );
        frame.roundedBox( place( { 0.0f, 0.56f, -0.76f } ), { 0.36f, 0.24f, 0.17f }, 0.05f, 2 );   // the engine
        frame.tube( { { 0.24f, 0.75f, -0.8f }, { 0.24f, 1.25f, -0.86f }, { 0.28f, 1.36f, -0.96f } }, { 0.045f, 0.045f, 0.045f },
                    8 );
        pot.lathe( MatrixIdentity(),
                   { { 0.0f, -0.52f }, { 0.26f, -0.5f }, { 0.36f, -0.38f }, { 0.45f, 0.1f }, { 0.48f, 0.3f }, { 0.53f, 0.31f },
                     { 0.53f, 0.38f }, { 0.44f, 0.38f }, { 0.41f, 0.2f } },
                   22 );
        for ( float y : { -0.2f, 0.08f } )
        {
            std::vector<Vector3> hoop;
            const float          r = y < 0.0f ? 0.405f : 0.455f;
            for ( int i = 0; i <= 22; ++i )
                hoop.push_back( { cosf( i * 2.0f * PI / 22.0f ) * r, y, sinf( i * 2.0f * PI / 22.0f ) * r } );
            pot.tube( hoop, std::vector<float>( hoop.size(), 0.028f ), 6 );
        }
        pot.box( MatrixMultiply( MatrixRotateX( -0.35f ), MatrixTranslate( 0.0f, 0.34f, 0.55f ) ), { 0.13f, 0.03f, 0.14f } );
        for ( float x : { -0.56f, 0.56f } ) pot.box( place( { x, 0.05f, 0.0f } ), { 0.1f, 0.06f, 0.06f } );
        slag.cylinder( MatrixTranslate( 0.0f, 0.24f, 0.0f ), 0.425f, 0.03f, 22 );
        wheel.lathe( MatrixMultiply( MatrixRotateZ( PI * 0.5f ), MatrixTranslate( 0.065f, 0.0f, 0.0f ) ),
                     { { 0.0f, 0.0f }, { 0.13f, 0.0f }, { 0.15f, 0.03f }, { 0.27f, 0.02f }, { 0.31f, 0.02f }, { 0.31f, 0.11f },
                       { 0.27f, 0.11f }, { 0.15f, 0.1f }, { 0.13f, 0.13f }, { 0.0f, 0.13f } },
                     18 );
        for ( int i = 0; i < 6; ++i )   // cleats: one sees it turn
        {
            const float a = i * PI / 3.0f;
            wheel.box( MatrixMultiply( MatrixRotateX( a ), MatrixTranslate( 0.0f, cosf( a ) * 0.3f, sinf( a ) * 0.3f ) ),
                       { 0.055f, 0.025f, 0.03f } );
        }
        m_ladleFrame = frame.build().front();
        m_ladlePot = pot.build().front();
        m_ladleSlag = slag.build().front();
        m_ladleWheel = wheel.build().front();
    }
    {
        // A dome's post: three feet, a rod, the lamp the field springs from.
        MeshBuilder post, lamp;
        for ( int i = 0; i < 3; ++i )
        {
            const float a = i * 2.0f * PI / 3.0f;
            post.tube( { { cosf( a ) * 0.42f, 0.03f, sinf( a ) * 0.42f }, { cosf( a ) * 0.1f, 0.42f, sinf( a ) * 0.1f } },
                       { 0.03f, 0.035f }, 7 );
            post.box( place( { cosf( a ) * 0.42f, 0.025f, sinf( a ) * 0.42f } ), { 0.07f, 0.025f, 0.07f } );
        }
        post.lathe( MatrixIdentity(),
                    { { 0.0f, 0.36f }, { 0.1f, 0.36f }, { 0.12f, 0.5f }, { 0.055f, 0.56f }, { 0.05f, 1.3f }, { 0.12f, 1.36f },
                      { 0.12f, 1.42f }, { 0.0f, 1.42f } },
                    14 );
        lamp.lathe( MatrixIdentity(), { { 0.0f, 1.42f }, { 0.085f, 1.46f }, { 0.1f, 1.56f }, { 0.06f, 1.68f }, { 0.0f, 1.72f } }, 14 );
        m_domePost = post.build().front();
        m_domeLamp = lamp.build().front();
    }
}

// ------------------------------------------------------------------------------------------------ what they do

void Game::updateLaterFoe( Foe &f, float dt, Vector3 dir, float dist, Vector3 path, Vector3 &want, float &faceYaw )
{
    if ( f.m_kind == FoeE::SAW )
    {
        if ( f.m_variant == Magnet )
            updateMagnet( f, dt, dir, dist, path, want, faceYaw );
        else
            updateLadle( f, dt, dir, dist, path, want, faceYaw );
        return;
    }
    if ( f.m_burst > 0 && f.m_timer <= 0.0f ) f.m_burst = 0;   // the recoil of a single shot
    f.m_waitT -= dt;
    if ( f.m_variant == Spotter )
        updateSpotter( f, dt, dir, dist, path, want, faceYaw );
    else if ( f.m_variant == Domer )
        updateDomer( f, dt, dir, dist, path, want, faceYaw );
    else
        updateRigger( f, dt, dir, dist, path, want, faceYaw );
}

void Game::sidearm( Foe &f, float dist, float hurt, float pause )
{
    if ( f.m_spit > 0.0f || !f.m_los || dist > 15.0f ) return;
    Vector3 muzzle = Vector3Add( f.m_pos, { sinf( f.m_yaw ) * 0.7f, 1.35f, cosf( f.m_yaw ) * 0.7f } );
    fireShot( muzzle, Vector3Add( m_pos, { 0.0f, 1.2f, 0.0f } ), 17.0f, hurt, 0.6f );
    f.m_burst = 1, f.m_timer = 0.14f;
    f.m_spit = pause * ( 0.8f + 0.5f * rnd() );
}

void Game::updateSpotter( Foe &f, float dt, Vector3 dir, float dist, Vector3 path, Vector3 &want, float &faceYaw )
{
    keepOff( dir, dist, path, f.m_los, f.m_id, { 8.5f, 13.5f }, 2.5f, want, faceYaw );
    if ( f.m_los && dist < MarkSees && f.m_waitT <= 0.0f )
    {
        const float was = f.m_job;
        want = Vector3Scale( want, 0.5f );
        f.m_job = fminf( 1.0f, f.m_job + dt / MarkTime );
        if ( was < 1.0f && f.m_job >= 1.0f )
        {
            m_audio.play( SfxE::HACK, m_pos, m_camTarget, 0.6f );
            callout( f, "callout.marked", Mark );
            ++m_laterStats[0];
        }
    }
    // With nobody left to point for they shoot themselves.
    bool others = false;
    for ( const Foe &o : m_foes )
        others = others || ( &o != &f && o.m_alive && o.m_awake && !o.m_hidden && !( newcomer( o ) && later( o ) && o.m_variant == Spotter ) &&
                             ( o.m_kind == FoeE::GUNNER || o.m_kind == FoeE::HEAVY ) &&
                             Vector3Distance( o.m_pos, f.m_pos ) < 24.0f );
    if ( !others ) sidearm( f, dist, 5.5f, 2.0f );
}

Vector3 Game::leadOn( Vector3 from, float speed, float usual ) const
{
    // Where the hero will be when the shot is there; how much of it the shooter knows depends on the mark.
    const float all = 0.9f * Vector3Distance( from, m_pos ) / fmaxf( 1.0f, speed );
    const float t = Lerp( usual, fmaxf( usual, fminf( all, 0.7f ) ), m_marked );
    return { m_vel.x * t, 0.0f, m_vel.z * t };
}

void Game::updateDomer( Foe &f, float dt, Vector3 dir, float dist, Vector3 path, Vector3 &want, float &faceYaw )
{
    const int me = (int)( &f - m_foes.data() );
    if ( f.m_job > 0.0f )
    {
        // Kneeling at the post.
        f.m_job += dt / PlantTime;
        if ( rnd() < dt * 18.0f ) sparks( f.m_jobAt, { 0.0f, 1.0f, 0.0f }, 2, DomeBlue, 1.6f );
        if ( f.m_job < 1.0f ) return;
        Dome d;
        d.m_pos = f.m_jobAt;
        d.m_hp = d.m_max = f.m_hpMax * 1.7f;
        d.m_by = me;
        d.m_end = DomeLives;
        m_domes.push_back( d );
        ++m_laterStats[5];
        f.m_job = 0.0f;
        f.m_waitT = 11.0f + 3.0f * rnd();
        m_audio.play( SfxE::ZAP, d.m_pos, m_camTarget, 0.9f );
        m_flashes.push_back( { Vector3Add( d.m_pos, { 0.0f, 1.6f, 0.0f } ), { 5.0f, 9.0f, 15.0f }, 7.0f, 0.35f, 0.35f } );
        return;
    }
    const Dome *mine = nullptr, *near = nullptr;
    for ( const Dome &d : m_domes )
    {
        if ( d.m_by == me ) mine = &d;
        if ( Vector3Distance( d.m_pos, f.m_pos ) < DomeSize * 1.7f ) near = &d;
    }
    if ( mine )
    {
        // Under their own dome they stay, and shoot out of it.
        float   far;
        Vector3 to = flatTo( f.m_pos, mine->m_pos, far );
        faceYaw = f.m_los ? atan2f( dir.x, dir.z ) : atan2f( path.x, path.z );
        if ( far > 1.7f ) want = Vector3Scale( to, 2.2f );
        sidearm( f, dist, 6.0f, 1.9f );
        return;
    }
    keepOff( dir, dist, path, f.m_los, f.m_id, { 6.5f, 11.0f }, 2.6f, want, faceYaw );
    if ( f.m_waitT <= 0.0f && !near && f.m_los && dist > 4.6f && dist < 15.0f )
    {
        // To whom it is worth it: the nearest of the others, then the post goes in between the two.
        int   with = -1;
        float best = 9.0f;
        for ( int i = 0; i < (int)m_foes.size(); ++i )
        {
            const Foe &o = m_foes[i];
            if ( i == me || !o.m_alive || o.m_hidden || !o.m_awake || o.m_kind == FoeE::DRONE || o.m_kind == FoeE::SAW ||
                 o.m_kind == FoeE::BATON || fabsf( o.m_pos.y - f.m_pos.y ) > 0.6f )
                continue;
            const float far = Vector3Distance( o.m_pos, f.m_pos );
            if ( far < best && los( Vector3Add( f.m_pos, { 0, 1, 0 } ), Vector3Add( o.m_pos, { 0, 1, 0 } ) ) ) best = far, with = i;
        }
        if ( with >= 0 && best > 3.0f && ( f.m_aim += dt ) < 1.0f )
        {
            float   far;
            Vector3 to = flatTo( f.m_pos, m_foes[with].m_pos, far );
            want = Vector3Scale( to, 3.0f );
            faceYaw = atan2f( to.x, to.z );
            return;
        }
        Vector3 at = Vector3Add( f.m_pos, { sinf( f.m_yaw ) * 0.75f, 0.0f, cosf( f.m_yaw ) * 0.75f } );
        if ( openSpot( at, f.m_pos.y, 0.35f, me ) )
        {
            f.m_jobAt = at;
            f.m_job = 0.01f;
            f.m_aim = 0.0f;
            m_audio.play( SfxE::SLAM, at, m_camTarget, 0.4f );
            return;
        }
        f.m_waitT = 0.5f;
    }
    sidearm( f, dist, 5.5f, 2.4f );
}

bool Game::openSpot( Vector3 &p, float level, float room, int me ) const
{
    // Open floor of the same height with nobody and nothing on it.
    int r, c;
    m_level.cellOf( p, r, c );
    const float floor = groundAt( p );
    if ( !m_level.walkable( r, c ) || m_level.cell( r, c ).m_kind == CellE::DOOR || fabsf( floor - level ) > 0.3f ) return false;
    p.y = floor;
    if ( hypotf( m_pos.x - p.x, m_pos.z - p.z ) < room + 0.6f ) return false;
    for ( int i = 0; i < 6; ++i )
    {
        const float a = i * PI / 3.0f;
        Vector3     rim = { p.x + cosf( a ) * room, p.y, p.z + sinf( a ) * room };
        int         rr, cc;
        m_level.cellOf( rim, rr, cc );
        if ( !m_level.walkable( rr, cc ) || fabsf( groundAt( rim ) - floor ) > 0.3f ) return false;
    }
    for ( const Person &q : m_people )
        if ( hypotf( q.m_pos.x - p.x, q.m_pos.z - p.z ) < room + 0.5f ) return false;
    for ( int i = 0; i < (int)m_foes.size(); ++i )
        if ( const Foe &o = m_foes[i]; i != me && o.m_alive && !o.m_hidden && o.m_kind != FoeE::DRONE &&
                                       hypotf( o.m_pos.x - p.x, o.m_pos.z - p.z ) < foeRadius( o ) + room )
            return false;
    for ( const Breakable &b : m_breakables )
        if ( b.m_alive && hypotf( b.m_pos.x - p.x, b.m_pos.z - p.z ) < room + 0.45f ) return false;
    for ( const auto &q : m_level.m_props )
        if ( hypotf( q.m_pos.x - p.x, q.m_pos.z - p.z ) < q.m_radius + room && fabsf( q.m_pos.y - p.y ) < 1.5f ) return false;
    return true;
}

void Game::updateRigger( Foe &f, float dt, Vector3 dir, float dist, Vector3 path, Vector3 &want, float &faceYaw )
{
    const int me = (int)( &f - m_foes.data() );
    if ( f.m_job > 0.0f )
    {
        // Kneeling before it: the feet, the column, the head; every hit costs time (laterHurt).
        faceYaw = atan2f( f.m_jobAt.x - f.m_pos.x, f.m_jobAt.z - f.m_pos.z );
        f.m_job += dt / RigTime;
        if ( rnd() < dt * 14.0f )
            sparks( Vector3Add( f.m_jobAt, { 0.0f, 0.2f + 0.9f * f.m_job, 0.0f } ), { 0.0f, 1.0f, 0.0f }, 4, { 255, 220, 150, 255 }, 2.0f );
        if ( f.m_job < 1.0f ) return;
        // (The list of foes must not grow while it is walked: updateLater puts the turret there.)
        m_rigged.push_back( { f.m_jobAt, me, f.m_yaw } );
        f.m_job = 0.0f;
        f.m_waitT = 9.0f + 3.0f * rnd();
        ++f.m_stage;
        return;
    }
    bool stands = false;
    for ( const Foe &o : m_foes ) stands = stands || ( o.m_alive && o.m_kind == FoeE::HEAVY && o.m_variant == 1 && o.m_mate == me );
    keepOff( dir, dist, path, f.m_los, f.m_id, { 8.0f, 13.0f }, 2.7f, want, faceYaw );
    if ( f.m_stage < Turrets && !stands && f.m_waitT <= 0.0f && f.m_los && dist > 5.0f && dist < 16.0f )
    {
        for ( float turn : { 0.0f, 0.7f, -0.7f, 1.5f, -1.5f } )
        {
            Vector3 to = turnYaw( dir, turn ), at = Vector3Add( f.m_pos, Vector3Scale( to, 1.35f ) );
            if ( !openSpot( at, f.m_pos.y, 0.6f, me ) ) continue;
            f.m_jobAt = at;
            f.m_job = 0.01f;
            m_audio.play( SfxE::SLAM, at, m_camTarget, 0.5f );
            return;
        }
        f.m_waitT = 0.6f;
    }
    sidearm( f, dist, 6.0f, 2.2f );
}

void Game::updateMagnet( Foe &f, float dt, Vector3 dir, float dist, Vector3 path, Vector3 &want, float &faceYaw )
{
    const int me = (int)( &f - m_foes.data() );
    faceYaw = f.m_los ? atan2f( dir.x, dir.z ) : atan2f( path.x, path.z );
    if ( f.m_swingT >= 0.0f )
    {
        // It rears and comes down.
        const float was = f.m_swingT;
        f.m_swingT += dt / 0.9f;
        if ( was < 0.5f && f.m_swingT >= 0.5f )
        {
            m_audio.play( SfxE::SLAM, f.m_pos, m_camTarget, 0.7f );
            m_shake = fmaxf( m_shake, 0.2f );
            m_hurtBy = "magnet";
            if ( dist < 2.1f && fabsf( m_pos.y - f.m_pos.y ) < 1.4f )
                hurtHero( 13.0f * m_hitScale, { dir.x * 3.5f, 0.6f, dir.z * 3.5f }, f.m_pos );
        }
        if ( f.m_swingT >= 1.0f ) f.m_swingT = -1.0f, f.m_timer = 1.0f;
        return;
    }
    if ( f.m_job > 0.0f )
    {
        // The coils hum, the ring closes: then whoever wears iron comes nearer.
        f.m_job += dt / PullTime;
        if ( f.m_job < 1.0f ) return;
        f.m_job = 0.0f;
        f.m_spit = 5.0f + 2.0f * rnd();
        m_audio.play( SfxE::ZAP, f.m_pos, m_camTarget, 0.9f );
        if ( f.m_los && dist < PullReach && fabsf( m_pos.y - f.m_pos.y ) < 1.5f )
        {
            const float far = Clamp( ( dist - 1.2f ) * 2.1f, 0.0f, 9.0f );
            m_hurtBy = "magnet";
            hurtHero( 3.0f * m_hitScale, { -dir.x * far, 1.2f, -dir.z * far }, f.m_pos );
            for ( int i = 0; i < 14; ++i )
                m_particles.push_back( { Vector3Add( m_pos, { ( rnd() - 0.5f ) * 0.6f, 0.4f + rnd(), ( rnd() - 0.5f ) * 0.6f } ),
                                         { -dir.x * 7.0f, 0.4f, -dir.z * 7.0f }, 0.35f, 0.35f, 0.02f, DomeBlue, 0 } );
        }
        return;
    }
    if ( dist < 1.75f && f.m_los && f.m_timer <= 0.0f && fabsf( m_pos.y - f.m_pos.y ) < 1.2f )
    {
        f.m_swingT = 0.0f;
        m_audio.play( SfxE::SWING, f.m_pos, m_camTarget, 0.5f );
        return;
    }
    if ( f.m_spit <= 0.0f && f.m_los && dist > 2.8f && dist < PullReach - 0.5f )
    {
        f.m_job = 0.01f;
        m_audio.play( SfxE::CRACKLE, f.m_pos, m_camTarget, 0.6f );
        return;
    }
    // Before whoever is nearest to it, on the hero's side; with nobody left, at the hero.
    const Foe *with = nullptr;
    float      best = 15.0f;
    for ( int i = 0; i < (int)m_foes.size(); ++i )
    {
        const Foe &o = m_foes[i];
        if ( i == me || !o.m_alive || o.m_hidden || !o.m_awake || o.m_hacked > 0.0f ||
             ( newcomer( o ) && o.m_kind == FoeE::SAW && o.m_variant == Magnet ) )
            continue;
        const float far = Vector3Distance( o.m_pos, f.m_pos );
        if ( far < best ) best = far, with = &o;
    }
    if ( !with || !f.m_los )
    {
        want = Vector3Scale( path, 2.1f );
        return;
    }
    float   far;
    Vector3 to = flatTo( with->m_pos, m_pos, far );
    Vector3 goal = Vector3Add( with->m_pos, Vector3Scale( to, fminf( 1.9f, far * 0.5f ) ) );
    to = flatTo( f.m_pos, goal, far );
    want = Vector3Scale( to, fminf( 2.5f, far * 1.6f ) );
}

int Game::magnetFor( int struck, Vector3 from ) const
{
    // Only metal bends to it: heat, arcs and acid fly on.
    if ( heroDamage() != DamageE::KINETIC ) return -1;
    const Foe &s = m_foes[struck];
    int        by = -1;
    float      best = Catch;
    for ( int i = 0; i < (int)m_foes.size(); ++i )
    {
        const Foe &f = m_foes[i];
        if ( f.m_kind != FoeE::SAW || f.m_variant != Magnet || !f.m_alive || f.m_hidden || f.m_stun > 0.0f || f.m_hacked > 0.0f )
            continue;
        if ( i == struck ) return -1;
        const float far = Vector3Distance( f.m_pos, s.m_pos );
        // (Behind the hero's back it is of no use, nor through a wall.)
        if ( far >= best || fabsf( f.m_pos.y - s.m_pos.y ) > 1.6f ||
             Vector3Distance( f.m_pos, from ) > Vector3Distance( s.m_pos, from ) + 2.5f ||
             !los( Vector3Add( f.m_pos, { 0.0f, 1.4f, 0.0f } ), Vector3Add( s.m_pos, { 0.0f, 1.4f, 0.0f } ) ) )
            continue;
        best = far, by = i;
    }
    return by;
}

void Game::updateLadle( Foe &f, float dt, Vector3 dir, float dist, Vector3 path, Vector3 &want, float &faceYaw )
{
    const int   me = (int)( &f - m_foes.data() );
    const float speed = hypotf( f.m_vel.x, f.m_vel.z );
    f.m_spin += speed * dt / 0.31f;
    if ( rnd() < dt * 9.0f )
        m_particles.push_back( { Vector3Add( f.m_pos, { ( rnd() - 0.5f ) * 0.6f, 1.4f, ( rnd() - 0.5f ) * 0.6f } ),
                                 { 0.0f, 0.9f, 0.0f }, 0.7f, 0.7f, 0.025f, Slag, 3 } );
    if ( f.m_stage == 1 )
    {
        // It tips forward and roars: from now on it does not turn any more.
        faceYaw = atan2f( f.m_rush.x, f.m_rush.z );
        f.m_job += dt / PourTime;
        if ( f.m_job >= 1.0f ) f.m_stage = 2, f.m_job = 1.0f, f.m_aim = 0.0f, f.m_jobAt = f.m_pos;
        return;
    }
    if ( f.m_stage == 2 )
    {
        want = Vector3Scale( f.m_rush, PourSpeed );
        faceYaw = atan2f( f.m_rush.x, f.m_rush.z );
        f.m_aim += dt;
        // Behind it the slag.
        if ( Vector3Distance( f.m_pos, f.m_jobAt ) > SlagStep )
        {
            f.m_jobAt = f.m_pos;
            Vector3     back = Vector3Subtract( f.m_pos, Vector3Scale( f.m_rush, 0.6f ) );
            const float floor = groundAt( back );
            if ( floor > -100.0f )
            {
                m_hazards.push_back( { { back.x, floor, back.z }, 0.62f, SlagLives, SlagLives, 6.0f * m_hitScale, 0 } );
                ++m_laterStats[4];
            }
            m_audio.play( SfxE::SIZZLE, back, m_camTarget, 0.35f );
        }
        if ( dist < 1.25f && f.m_timer <= 0.0f && fabsf( m_pos.y - f.m_pos.y ) < 1.3f && dir.x * f.m_rush.x + dir.z * f.m_rush.z > -0.2f )
        {
            // Run over: thrown to the side it does not go to.
            const float side = f.m_rush.x * dir.z - f.m_rush.z * dir.x > 0.0f ? 1.0f : -1.0f;
            m_hurtBy = "ladle";
            hurtHero( 15.0f * m_hitScale, { -f.m_rush.z * side * 4.5f, 1.4f, f.m_rush.x * side * 4.5f }, f.m_pos );
            f.m_timer = 1.2f;
        }
        for ( int i = 0; i < (int)m_foes.size(); ++i )
        {
            // It does not brake for its own.
            Foe  &o = m_foes[i];
            float far;
            if ( i == me || !o.m_alive || o.m_hidden || o.m_kind == FoeE::DRONE || o.m_kind == FoeE::TAXATOR || o.m_elite || o.m_stun > 0.0f )
                continue;
            Vector3 to = flatTo( f.m_pos, o.m_pos, far );
            if ( far > 1.2f || to.x * f.m_rush.x + to.z * f.m_rush.z < 0.3f ) continue;
            o.m_stun = 0.8f;
            hurtFoe( o, o.m_hpMax * 0.35f, to );
        }
        if ( f.m_aim > f.m_waitT || ( f.m_aim > 0.35f && speed < 1.2f ) )
        {
            f.m_stage = 3;
            f.m_spit = 3.4f + 0.8f * rnd();   // long enough for a hammer to get there
        }
        return;
    }
    if ( f.m_stage == 3 )
    {
        // Spent: it stands, the crucible swings back.
        f.m_job = fmaxf( 0.0f, f.m_job - dt * 1.5f );
        if ( f.m_spit <= 0.0f ) f.m_stage = 0;
        return;
    }
    faceYaw = f.m_los ? atan2f( dir.x, dir.z ) : atan2f( path.x, path.z );
    const bool ahead = sinf( f.m_yaw ) * dir.x + cosf( f.m_yaw ) * dir.z > 0.94f;
    if ( f.m_los && dist < 13.0f && ahead && f.m_spit <= 0.0f && fabsf( m_pos.y - f.m_pos.y ) < 1.0f )
    {
        f.m_stage = 1;
        f.m_job = 0.0f;
        f.m_rush = dir;
        f.m_waitT = ( dist + 2.5f ) / PourSpeed;   // through where they stand, and on
        m_audio.play( SfxE::KLAXON, f.m_pos, m_camTarget, 0.45f );
        return;
    }
    if ( !f.m_los || dist > 9.0f ) want = Vector3Scale( path, 1.7f );
}

// ------------------------------------------------------------------------------------------------ every frame

int Game::domeOnRay( Vector3 from, Vector3 dir, float &t ) const
{
    int best = -1;
    for ( int i = 0; i < (int)m_domes.size(); ++i )
    {
        const Dome &d = m_domes[i];
        const float size = DomeSize * soft( d.m_age / 0.5f );
        if ( Vector3Distance( from, d.m_pos ) < size + 0.15f ) continue;   // from within they fly out
        const float u = raySphere( from, dir, d.m_pos, size );
        if ( u >= 0.0f && u < t ) t = u, best = i;
    }
    return best;
}

void Game::hitDome( int i, float damage, Vector3 at )
{
    Dome &d = m_domes[i];
    d.m_hp -= damage;
    d.m_flash = 1.0f;
    sparks( at, Vector3Normalize( Vector3Subtract( at, d.m_pos ) ), 7, DomeBlue, 2.5f );
    m_audio.play( SfxE::BLOCK, at, m_camTarget, 0.4f );
    if ( d.m_hp > 0.0f ) return;
    // Shot down: whoever stood under it stands dazed.
    ++m_laterStats[2];
    d.m_end = 0.0f;
    m_audio.play( SfxE::BURST, d.m_pos, m_camTarget, 0.8f );
    m_flashes.push_back( { Vector3Add( d.m_pos, { 0.0f, 1.5f, 0.0f } ), { 9.0f, 16.0f, 26.0f }, 9.0f, 0.35f, 0.35f } );
    for ( int k = 0; k < 60; ++k )
    {
        const float a = k * 2.39996f, y = rnd();
        const float r = sqrtf( 1.0f - y * y );
        Vector3     n = { cosf( a ) * r, y, sinf( a ) * r };
        m_particles.push_back( { Vector3Add( d.m_pos, Vector3Scale( n, DomeSize ) ), Vector3Scale( n, 1.5f + rnd() ), 0.7f, 0.7f,
                                 0.028f, DomeBlue, 0 } );
    }
    for ( Foe &o : m_foes )
        if ( o.m_alive && !o.m_hidden && Vector3Distance( o.m_pos, d.m_pos ) < DomeSize && o.m_kind != FoeE::TAXATOR )
            o.m_stun = fmaxf( o.m_stun, 1.3f );
}

void Game::mindPens( float dt )
{
    // Whoever has got in between blocks (thrown there, squeezed past a crate) and pushes for two seconds without getting
    // out: the smallest of them lets them through.
    if ( Vector2Distance( { m_pos.x, m_pos.z }, { m_penAt.x, m_penAt.z } ) > 1.1f )
    {
        m_penAt = m_pos, m_penT = 0.0f;
        return;
    }
    if ( hypotf( m_vel.x, m_vel.z ) > 1.0f && !m_dead ) m_penT += dt;
    if ( m_penT < 2.0f ) return;
    m_penT = 0.0f;
    if ( m_level.openPen( m_pos, HeroRadius ) )
        TraceLog( LOG_WARNING, "PENNED: %s at %.1f,%.1f t=%.0f, a block let the hero out", m_levelFile.c_str(), m_pos.x, m_pos.z, m_time );
}

void Game::updateLater( float dt )
{
    bool marked = false;
    for ( Foe &f : m_foes )
    {
        if ( !f.m_alive || f.m_hidden || !later( f ) || f.m_kind == FoeE::SAW ) continue;
        const bool idle = f.m_stun > 0.0f || f.m_hacked > 0.0f || !f.m_awake || m_dead;
        if ( f.m_variant != Spotter )
        {
            if ( idle ) f.m_job = 0.0f;
            continue;
        }
        if ( idle || !f.m_los || f.m_waitT > 0.0f ) f.m_job = fmaxf( 0.0f, f.m_job - dt * 2.5f );
        marked = marked || f.m_job >= 1.0f;
    }
    m_marked = marked ? fminf( 1.0f, m_marked + dt * 4.0f ) : fmaxf( 0.0f, m_marked - dt * 3.0f );
    if ( marked )
        for ( Foe &o : m_foes )   // whoever has a gun is quicker with it
            if ( o.m_alive && o.m_awake && o.m_los && !later( o ) && ( o.m_kind == FoeE::GUNNER || o.m_kind == FoeE::HEAVY ) )
                o.m_spit -= dt * 0.4f;
    for ( size_t i = 0; i < m_domes.size(); )
    {
        Dome &d = m_domes[i];
        d.m_age += dt;
        d.m_flash = fmaxf( 0.0f, d.m_flash - dt * 4.0f );
        if ( d.m_by >= 0 && !m_foes[d.m_by].m_alive ) d.m_by = -1, d.m_end = fminf( d.m_end, d.m_age + 2.5f );
        if ( d.m_age > d.m_end || d.m_hp <= 0.0f )
        {
            m_domes[i] = m_domes.back();
            m_domes.pop_back();
        }
        else
            ++i;
    }
    for ( const Rigged &g : m_rigged )
    {
        if ( !m_foes[g.m_by].m_alive ) continue;
        spawnFoe( FoeE::HEAVY, g.m_pos, true );
        Foe &t = m_foes.back();
        t.m_variant = 1;
        t.m_hp *= 0.28f, t.m_hpMax = t.m_hp;   // light enough to be carried
        t.m_mate = g.m_by;
        t.m_again = true;   // worth half
        t.m_yaw = g.m_yaw;
        t.m_spit = 1.2f;
        ++m_laterStats[3];
        m_audio.play( SfxE::DOOR, g.m_pos, m_camTarget, 0.8f );
        callout( t, "callout.rigged", { 255, 220, 120, 255 } );
    }
    m_rigged.clear();
}

void Game::laterHurt( Foe &f )
{
    if ( f.m_kind == FoeE::SAW )
    {
        if ( f.m_variant == Magnet && heroDamage() == DamageE::SHOCK && f.m_stun <= 0.0f && rnd() < 0.35f )
        {
            // A spark in the coils: they fall silent.
            f.m_stun = 1.6f;
            f.m_job = 0.0f;
            callout( f, "callout.coils", DomeBlue );
        }
        return;
    }
    if ( f.m_variant == Spotter && f.m_job > 0.0f )
    {
        if ( f.m_job >= 1.0f ) callout( f, "callout.unmarked", { 235, 235, 240, 255 } );
        f.m_job = 0.0f;
        f.m_waitT = 1.7f;
    }
    if ( f.m_job > 0.0f ) f.m_job = fmaxf( 0.01f, f.m_job - ( f.m_variant == Domer ? 0.12f : 0.22f ) );   // the hands slip
}

bool Game::laterDown( Foe &f )
{
    const int me = (int)( &f - m_foes.data() );
    if ( f.m_kind != FoeE::SAW )
    {
        f.m_job = 0.0f;
        if ( f.m_variant == Rigger )
            for ( Foe &o : m_foes )   // whose turrets have nobody left to answer to
                if ( o.m_alive && o.m_kind == FoeE::HEAVY && o.m_variant == 1 && o.m_mate == me )
                    hurtFoe( o, o.m_hpMax * 50.0f, { 0.0f, 1.0f, 0.0f } );
        return false;   // they fall as people do
    }
    if ( f.m_variant == Ladle )
    {
        // The crucible turns over.
        const float floor = groundAt( f.m_pos );
        if ( floor > -100.0f ) m_hazards.push_back( { { f.m_pos.x, floor, f.m_pos.z }, 1.7f, 6.0f, 6.0f, 7.0f, 0 } );
        sparks( Vector3Add( f.m_pos, { 0.0f, 0.8f, 0.0f } ), { 0.0f, 1.0f, 0.0f }, 50, Slag, 5.0f );
    }
    else
        sparks( Vector3Add( f.m_pos, { 0.0f, 1.4f, 0.0f } ), { 0.0f, 1.0f, 0.0f }, 36, DomeBlue, 4.0f );
    explode( Vector3Add( f.m_pos, { 0.0f, 0.9f, 0.0f } ), 0.6f );
    return false;   // and it bursts as machines do
}

// ------------------------------------------------------------------------------------------------ how they are drawn

void Game::laterPose( const Foe &f, FigurePose &p ) const
{
    if ( f.m_kind == FoeE::SAW || !f.m_alive || f.m_variant == Spotter || f.m_job <= 0.0f ) return;
    const float all = f.m_variant == Domer ? PlantTime : RigTime;
    p.m_chair = soft( f.m_job * all * 2.5f ), p.m_seat = 0.24f, p.m_recoil = 0.0f;   // on one knee
}

void Game::laterLights( std::vector<PointLight> &all ) const
{
    for ( const Dome &d : m_domes )
        all.push_back( { Vector3Add( d.m_pos, { 0.0f, 1.6f, 0.0f } ), 5.0f,
                         Vector3Scale( { 1.6f, 3.4f, 6.0f }, soft( d.m_age / 0.5f ) * ( 0.7f + 1.5f * d.m_flash ) ), 0.7f } );
    for ( const Foe &f : m_foes )
    {
        if ( !f.m_alive || f.m_hidden || !later( f ) || f.m_kind != FoeE::SAW ) continue;
        if ( f.m_variant == Ladle )
        {
            const float k = 0.85f + 0.15f * sinf( m_time * 11.0f + f.m_id ) + 0.8f * f.m_job;
            all.push_back( { Vector3Add( f.m_pos, { 0.0f, 1.75f, 0.0f } ), 4.6f, { 9.0f * k, 3.6f * k, 0.7f * k }, 0.7f } );
        }
        else
            all.push_back( { Vector3Add( f.m_pos, { 0.0f, 1.5f, 0.0f } ), 3.2f,
                             Vector3Scale( { 1.0f, 2.4f, 4.5f }, f.m_stun > 0.0f ? 0.1f : 0.6f + 2.0f * f.m_job ), 0.6f } );
    }
}

void Game::poseLater( std::vector<Drawable> &out )
{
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
    { add( m_ring, S_GLOW, stand( MatrixScale( size / 0.78f, 1.0f, size / 0.78f ), { at.x, at.y + 0.05f, at.z } ), glow ); };
    if ( m_magnetBody.vertexCount == 0 ) return;
    for ( const Dome &d : m_domes )
    {
        const float k = soft( d.m_age / 0.5f ) * ( 0.8f + 1.8f * d.m_flash );
        add( m_domePost, S_METAL, stand( MatrixIdentity(), d.m_pos ) );
        add( m_domeLamp, S_GLOW, stand( MatrixIdentity(), d.m_pos ), { 1.6f * k, 3.6f * k, 6.5f * k, 0.0f } );
    }
    for ( const Foe &f : m_foes )
    {
        if ( !f.m_alive || f.m_hidden || !later( f ) ) continue;
        const float white = 3.0f * f.m_flash;
        if ( f.m_kind == FoeE::GUNNER )
        {
            if ( f.m_variant == Spotter && f.m_job > 0.0f )
            {
                // The ring closes round the hero's feet; closed, it blinks.
                const float k = f.m_job >= 1.0f ? 0.75f + 0.25f * sinf( m_time * 16.0f ) : 0.5f;
                const float floor = groundAt( m_pos );
                ring( { m_pos.x, floor > -100.0f ? floor : m_pos.y, m_pos.z }, 0.65f + 1.3f * ( 1.0f - soft( f.m_job ) ),
                      { 5.5f * k, 0.7f * k, 0.3f * k, 0.0f } );
            }
            if ( f.m_variant == Domer && f.m_job > 0.0f )
                add( m_domePost, S_METAL, stand( MatrixScale( 1.0f, 0.3f + 0.7f * soft( f.m_job ), 1.0f ), f.m_jobAt ) );
            if ( f.m_variant == Rigger && f.m_job > 0.0f )
            {
                const float up = soft( f.m_job * 1.8f );
                add( m_turretBase, S_METAL, stand( MatrixMultiply( MatrixScale( up, up, up ), MatrixRotateY( f.m_yaw ) ), f.m_jobAt ) );
                if ( f.m_job > 0.55f )
                {
                    const float s = soft( ( f.m_job - 0.55f ) * 3.0f );
                    add( m_turretHead, S_DARK,
                         stand( MatrixMultiply( MatrixScale( s, s, s ), MatrixRotateY( f.m_yaw ) ),
                                Vector3Add( f.m_jobAt, { 0.0f, 1.25f, 0.0f } ) ) );
                }
            }
            continue;
        }
        const Matrix turn = stance( f );
        if ( f.m_variant == Magnet )
        {
            // Rearing back, then down on its nose; the core between the poles beats with what it does.
            const float t = f.m_swingT;
            const float tip = t < 0.0f ? 0.0f : ( t < 0.5f ? -0.42f * soft( t * 2.4f ) : -0.42f + 0.8f * soft( ( t - 0.5f ) * 5.0f ) - 0.38f * soft( ( t - 0.7f ) * 3.4f ) );
            const Matrix at = stand( MatrixMultiply( MatrixRotateX( tip ), turn ), f.m_pos );
            const bool   dead = f.m_stun > 0.0f;
            const float  k = dead ? 0.05f + 0.1f * hash1( (int)( m_time * 20.0f ) ) : 0.7f + 0.2f * sinf( m_time * 6.0f + f.m_id ) + 2.4f * f.m_job;
            const float  s = 1.0f + 0.12f * sinf( m_time * 9.0f ) + 0.7f * f.m_job;
            add( m_magnetBody, S_DARK, at );
            add( m_magnetIron, S_RUST, at );
            add( m_magnetCoil, S_FOIL, at );
            add( m_magnetCore, S_GLOW, MatrixMultiply( MatrixMultiply( MatrixScale( s, s, s ), MatrixTranslate( 0.0f, 1.55f, 0.06f ) ), at ),
                 { 1.2f * k + white, 3.0f * k + white, 6.0f * k + white, 0.0f } );
        }
        else
        {
            const Matrix at = stand( turn, f.m_pos );
            add( m_ladleFrame, S_DARK, at );
            for ( int i = 0; i < 4; ++i )
            {
                Matrix w = MatrixMultiply( MatrixRotateX( f.m_spin ), MatrixTranslate( i % 2 ? 0.7f : -0.7f, 0.31f, i < 2 ? -0.42f : 0.44f ) );
                add( m_ladleWheel, S_METAL, MatrixMultiply( w, at ) );
            }
            const float  tilt = f.m_stage == 1 || f.m_stage == 2 ? 0.34f * soft( f.m_job ) : 0.34f * f.m_job;
            const Matrix pot = MatrixMultiply( MatrixMultiply( MatrixRotateX( tilt + 0.04f * sinf( m_time * 5.0f + f.m_id ) ), MatrixTranslate( 0.0f, 1.13f, 0.0f ) ), at );
            const float  k = 0.85f + 0.15f * sinf( m_time * 11.0f + f.m_id ) + 0.7f * f.m_job;
            add( m_ladlePot, f.m_flash > 0.3f ? (int)S_METAL : (int)S_RUST, pot );
            add( m_ladleSlag, S_GLOW, pot, { 7.0f * k + white, 2.6f * k + white, 0.35f * k + white, 0.0f } );
            if ( f.m_stage == 1 )
                for ( int i = 1; i <= 6; ++i )   // where it will go
                    ring( Vector3Add( f.m_pos, Vector3Scale( f.m_rush, i * 1.5f ) ), 0.26f, { 4.5f * f.m_job, 1.5f * f.m_job, 0.15f, 0.0f } );
        }
    }
}

void Game::drawLater( const std::function<void( Vector3, Vector3, float, Color )> &streak ) const
{
    for ( const Dome &d : m_domes )
    {
        // Ribs and hoops of thin light, a shimmer running up them.
        const float size = DomeSize * soft( d.m_age / 0.5f );
        auto        at = [&]( float a, float up )
        { return Vector3Add( d.m_pos, { cosf( a ) * cosf( up ) * size, sinf( up ) * size, sinf( a ) * cosf( up ) * size } ); };
        auto light = [&]( float up )
        {
            const float run = fmodf( m_time * 0.55f + 0.13f * d.m_by, 1.0f );
            const float k = 0.34f + 0.5f * fmaxf( 0.0f, 1.0f - fabsf( up / ( PI * 0.5f ) - run ) * 5.0f ) + 0.6f * d.m_flash;
            return Color{ DomeBlue.r, DomeBlue.g, DomeBlue.b, (unsigned char)( 200.0f * fminf( 1.0f, k * ( 0.4f + 0.6f * d.m_hp / d.m_max ) ) ) };
        };
        for ( int i = 0; i < 12; ++i )
            for ( int k = 0; k < 7; ++k )
            {
                const float a = i * PI / 6.0f, u = k * PI * 0.5f / 7.0f, v = ( k + 1 ) * PI * 0.5f / 7.0f;
                streak( at( a, u ), at( a, v ), 0.022f, light( u ) );
            }
        for ( int i = 0; i < 36; ++i )
            streak( Vector3Add( at( i * PI / 18.0f, 0.0f ), { 0.0f, 0.05f, 0.0f } ),
                    Vector3Add( at( ( i + 1 ) * PI / 18.0f, 0.0f ), { 0.0f, 0.05f, 0.0f } ), 0.035f, light( 0.0f ) );
        for ( int k = 1; k < 7; k += 2 )
            for ( int i = 0; i < 24; ++i )
                streak( at( i * PI / 12.0f, k * PI * 0.5f / 7.0f ), at( ( i + 1 ) * PI / 12.0f, k * PI * 0.5f / 7.0f ), 0.018f,
                        light( k * PI * 0.5f / 7.0f ) );
    }
    for ( const Foe &f : m_foes )
    {
        if ( !f.m_alive || f.m_hidden || !later( f ) ) continue;
        if ( f.m_kind == FoeE::GUNNER && f.m_variant == Spotter && f.m_job > 0.0f )
        {
            const Vector3 from = mastTop( f.m_pos, f.m_yaw ), to = Vector3Add( m_pos, { 0.0f, 1.15f, 0.0f } );
            const bool    on = f.m_job >= 1.0f;
            streak( to, from, on ? 0.02f : 0.012f, { Mark.r, Mark.g, Mark.b, (unsigned char)( on ? 230 : 90 ) } );
            if ( on ) streak( to, from, 0.07f, { Mark.r, Mark.g, Mark.b, 60 } );
        }
        if ( f.m_kind == FoeE::SAW && f.m_variant == Magnet && f.m_stun <= 0.0f )
        {
            // How far it pulls, a ring closing on it.
            if ( f.m_job > 0.0f )
            {
                const float size = PullReach * ( 1.0f - 0.75f * soft( f.m_job ) );
                for ( int i = 0; i < 40; ++i )
                {
                    const float a = i * PI / 20.0f, b = ( i + 1 ) * PI / 20.0f;
                    streak( Vector3Add( f.m_pos, { cosf( a ) * size, 0.06f, sinf( a ) * size } ),
                            Vector3Add( f.m_pos, { cosf( b ) * size, 0.06f, sinf( b ) * size } ), 0.03f, DomeBlue );
                }
            }
            // Lines from pole to pole, restless.
            const Vector3 x = { cosf( f.m_yaw ), 0.0f, -sinf( f.m_yaw ) };
            const int     tick = (int)( m_time * 14.0f );
            for ( int line = 0; line < 3; ++line )
            {
                const float high = 0.18f + 0.22f * line + 0.1f * hash1( tick * 7 + line * 31 + f.m_id );
                Vector3     was = {};
                for ( int i = 0; i <= 8; ++i )
                {
                    const float   u = i / 8.0f;
                    const Vector3 p = Vector3Add( f.m_pos, { x.x * ( u - 0.5f ) * 0.8f, 1.88f + high * sinf( PI * u ), x.z * ( u - 0.5f ) * 0.8f } );
                    if ( i ) streak( p, was, 0.014f, { DomeBlue.r, DomeBlue.g, DomeBlue.b, (unsigned char)( 150 + 100 * f.m_job ) } );
                    was = p;
                }
            }
        }
    }
}

void Game::laterSheet()
{
    // The five before the hero (--figures 41), a dome behind them, a turret half built.
    m_untouchable = true;
    const char *const row[] = { "spotter", "domer", "rigger", "rigger", "magnet", "ladle" };
    buildLater();
    for ( int i = 0; i < 6; ++i )
    {
        newNative( row[i], { m_pos.x - 5.4f + i * 2.1f, m_pos.y, m_pos.z - 2.4f } );
        Foe &f = m_foes.back();
        f.m_yaw = 0.3f;
        f.m_stun = i == 4 ? 0.0f : 1e6f;
        if ( i == 3 ) f.m_yaw = PI + 0.3f;   // the back, with what it carries
    }
    Dome d;
    d.m_pos = { m_pos.x + 3.6f, m_pos.y, m_pos.z - 7.6f };
    d.m_hp = d.m_max = 100.0f;
    d.m_age = 1.0f;
    d.m_end = 1e6f;
    m_domes.push_back( d );
}

}   // namespace spaceopera
