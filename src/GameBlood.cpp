/**
 * @file GameBlood.cpp
 * @brief What a hit does to a person: blood in the way of the blow, stains where it lands, a cry; and how they die: the
 *        body falls and lies on a growing pool, instead of bursting like a machine. (Machines spark and burst as before,
 *        the places' creatures die in their own ways: GameFamilies.cpp.)
 * @author Rene Weller
 */
#include "Game.h"
#include "Ledger.h"
#include "Gfx.h"
#include "MeshBuilder.h"
#include "Rig.h"

#include <raymath.h>
#include <rlgl.h>

#include <algorithm>
#include <cmath>
#include <vector>

namespace spaceopera
{

namespace
{

constexpr float FallTime = 1.5f;      ///< a body needs this long to lie (s, on a planet of 9.8 m/s2)
constexpr float BodyLies = 40.0f;     ///< and lies this long (s)
constexpr float BodySinks = 1.6f;     ///< its last seconds, sinking away
constexpr int   Bodies = 12;          ///< so many lie at once, the oldest goes first
constexpr int   Stains = 110;         ///< so many stains (pools are the last to go)
constexpr float PoolGrows = 8.0f;     ///< a pool spreads this long (s)
constexpr float ShowWound = 0.025f;   ///< wounds under this share of the health add up until they show
constexpr Color Fresh = { 84, 3, 3, 245 };

/** @brief A picture's own random numbers (the stains look the same in every run). */
struct Dice
{
    unsigned m_state;
    float operator()()
    {
        m_state = m_state * 1664525u + 1013904223u;
        return ( m_state >> 8 ) / 16777216.0f;
    }
};

/** @brief A drop on the floor: its middle, its half axes, where the long one points (0 along +y). */
struct Spot
{
    float m_x, m_y, m_r, m_long, m_turn;
};

/**
 * @brief Paints a stain: drops that run together where they touch, darker where the blood stands deeper.
 * @param[in] kind  0, 1 a pool; 2 .. 4 a splash along +y; 5 .. 7 a few drops
 * @return the picture (its alpha the stain's shape)
 */
Image paintStain( int kind )
{
    const int         S = 256;
    Dice              dice{ 7919u * (unsigned)( kind + 3 ) };
    std::vector<Spot> spots;
    auto              round = [&]( float x, float y, float r ) { spots.push_back( { x, y, r, r, 0.0f } ); };
    if ( kind < 2 )
    {
        // A pool: a heap of round ones in the middle, tongues where it ran, a few drops round it.
        for ( int i = 0; i < 12; ++i )
        {
            float a = dice() * 6.28f, d = 0.32f * sqrtf( dice() );
            round( cosf( a ) * d, sinf( a ) * d, 0.2f + 0.14f * dice() );
        }
        for ( int i = 0; i < 5; ++i )
        {
            float a = dice() * 6.28f, d = 0.45f + 0.14f * dice();
            spots.push_back(
                { cosf( a ) * d, sinf( a ) * d, 0.07f + 0.05f * dice(), 0.2f, atan2f( cosf( a ), sinf( a ) ) } );
        }
        for ( int i = 0; i < 14; ++i )
        {
            float a = dice() * 6.28f, d = 0.68f + 0.24f * dice();
            round( cosf( a ) * d, sinf( a ) * d, 0.012f + 0.035f * dice() * dice() );
        }
    }
    else if ( kind < 5 )
    {
        // A splash: thick where it struck, thinning out into long drops ahead.
        for ( int i = 0; i < 9; ++i )
        {
            float t = i / 8.0f;
            spots.push_back( { ( dice() - 0.5f ) * ( 0.2f + 0.3f * t ), -0.62f + 0.62f * t + 0.08f * dice(),
                               ( 0.05f + 0.07f * dice() ) * ( 1.0f - 0.55f * t ), 0.1f + 0.08f * dice(),
                               ( dice() - 0.5f ) * 0.9f } );
        }
        const float wide = kind == 2 ? 0.75f : kind == 3 ? 1.25f : 1.7f;
        for ( int i = 0; i < 64; ++i )
        {
            float a = ( dice() - 0.5f ) * wide, d = 0.15f + 1.35f * dice();
            float r = ( 0.007f + 0.034f * dice() * dice() * dice() ) * ( 1.3f - 0.5f * d );
            float x = sinf( a ) * d, y = -0.6f + cosf( a ) * d;
            if ( fabsf( x ) < 0.92f && y < 0.92f ) spots.push_back( { x, y, r, r * ( 1.3f + 2.6f * d * dice() ), a } );
        }
    }
    else
        for ( int i = 0; i < 16; ++i )
        {
            float a = dice() * 6.28f, d = 0.8f * dice();
            round( cosf( a ) * d, sinf( a ) * d, 0.012f + 0.1f * dice() * dice() * dice() );
        }

    Image  img = GenImageColor( S, S, BLANK );
    Color *px = (Color *)img.data;
    for ( int y = 0; y < S; ++y )
        for ( int x = 0; x < S; ++x )
        {
            float u = ( x + 0.5f ) / S * 2.0f - 1.0f, v = ( y + 0.5f ) / S * 2.0f - 1.0f, field = 0.0f;
            // The rim wavers a little.
            float wu = u + 0.012f * sinf( v * 31.0f + kind ) + 0.02f * sinf( v * 11.0f + 2.0f * kind );
            float wv = v + 0.012f * sinf( u * 27.0f + 3.0f * kind ) + 0.02f * sinf( u * 13.0f );
            for ( const Spot &s : spots )
            {
                float dx = wu - s.m_x, dy = wv - s.m_y, c = cosf( s.m_turn ), n = sinf( s.m_turn );
                float across = ( dx * c - dy * n ) / ( 1.7f * s.m_r ),
                      along = ( dx * n + dy * c ) / ( 1.7f * s.m_long );
                float q = 1.0f - across * across - along * along;
                if ( q > 0.0f ) field += q * q;
            }
            // At 1 / 1.7 of a drop's reach the field is 0.43: there it ends.
            float alpha = Clamp( ( field - 0.36f ) / 0.14f, 0.0f, 1.0f );
            float deep = Clamp( ( field - 0.43f ) / 1.1f, 0.0f, 1.0f );
            // Darker at the very rim too, where it dries first.
            float rim = 1.0f - Clamp( ( field - 0.43f ) / 0.12f, 0.0f, 1.0f );
            float light = ( 1.0f - 0.5f * deep ) * ( 1.0f - 0.25f * rim );
            px[y * S + x] = { (unsigned char)( 104.0f * light ), (unsigned char)( 6.0f * light ),
                              (unsigned char)( 7.0f * light ), (unsigned char)( 245.0f * alpha ) };
        }
    return img;
}

}   // namespace

bool Game::bleeds( const Foe &f ) const
{
    return human( f ) || f.m_kind == FoeE::SHELL;
}

bool Game::pilotLives( const Foe &f ) const
{
    // Okafor, the foreman and Ysolde are spoken with after the fight: their frame falls, not they.
    return f.m_kind == FoeE::TAXATOR && ( f.m_variant == 2 || f.m_variant == 7 || f.m_variant == 8 );
}

void Game::wound( Foe &f, float amount, Vector3 dir )
{
    if ( !bleeds( f ) || f.m_hpMax <= 0.0f ) return;
    f.m_bleed += amount / f.m_hpMax;
    if ( Vector3Length( dir ) > 0.1f ) f.m_woundDir = Vector3Normalize( { dir.x, 0.0f, dir.z } );
    if ( f.m_bleed < ShowWound ) return;
    m_bled = true;
    // Where the shot struck, if it says so; else the chest (a blast gives the feet).
    Vector3 at = Vector3Add( f.m_pos, { 0.0f, foeTall( f ) * 0.66f, 0.0f } );
    if ( m_hitAt && m_hitAt->y > f.m_pos.y + 0.4f && Vector3Distance( *m_hitAt, at ) < 2.0f ) at = *m_hitAt;
    // Through a boss's frame less comes than out of a suit; a shell has little left.
    float share = fminf( 1.0f, f.m_bleed * 2.5f );
    int   drops = (int)( 5.0f + 15.0f * share );
    if ( f.m_kind == FoeE::SHELL || f.m_kind == FoeE::TAXATOR ) drops /= 2;
    bleed( at, f.m_woundDir, drops, 0.8f + 0.5f * share );
    f.m_bleed = 0.0f;
    if ( m_time >= m_fleshQuiet )
    {
        m_audio.play( SfxE::FLESH, at, m_camTarget, 0.45f + 0.35f * share );
        m_fleshQuiet = m_time + 0.06f;
    }
    if ( f.m_hp > 0.0f ) cry( f, false, share );
}

void Game::bleed( Vector3 at, Vector3 dir, int drops, float size )
{
    // Most goes on the way the blow went, a little comes back at the one who struck.
    for ( int i = 0; i < drops; ++i )
    {
        float   go = i % 5 == 4 ? -0.4f - 1.2f * rnd() : 0.6f + 3.0f * rnd();
        Vector3 v = { dir.x * go + ( rnd() - 0.5f ) * 1.7f, 0.4f + 1.9f * rnd(), dir.z * go + ( rnd() - 0.5f ) * 1.7f };
        // One heavy drop in six splashes where it lands.
        float s = i % 7 == 0 ? 0.034f + 0.02f * rnd() : ( 0.011f + 0.013f * rnd() ) * size;
        m_particles.push_back( { at, v, 3.0f, 3.0f, s, Fresh, 7 } );
    }
    // The fine spray hangs a moment.
    for ( int i = 0; i < 2 + drops / 7; ++i )
    {
        float   life = 0.25f + 0.25f * rnd(), go = 0.4f + 1.6f * rnd();
        Vector3 v = { dir.x * go + ( rnd() - 0.5f ) * 0.8f, 0.3f * rnd(), dir.z * go + ( rnd() - 0.5f ) * 0.8f };
        m_particles.push_back( { at, v, life, life, ( 0.07f + 0.08f * rnd() ) * size, { 80, 4, 3, 130 }, 8 } );
    }
}

void Game::cry( Foe &f, bool death, float hurt )
{
    if ( !human( f ) ) return;
    const bool boss = f.m_kind == FoeE::TAXATOR;
    if ( death )
    {
        // Now and then one falls without a sound, and of several at once not everybody is heard.
        if ( !boss && ( m_time < m_deathQuiet || callRnd() < 0.3f ) ) return;
        m_deathQuiet = m_time + 0.35f;
    }
    else
    {
        if ( m_time < f.m_cryAt || m_time < m_cryQuiet ) return;
        // Not every graze gets a sound: the worse the wound, the likelier. Some curse instead of crying out.
        if ( callRnd() > 0.15f + 0.85f * hurt )
        {
            f.m_cryAt = m_time + 0.8f;
            return;
        }
        if ( callRnd() < 0.15f && callOut( f, CallE::HURT ) ) return;
        f.m_cryAt = m_time + 3.0f + 3.0f * callRnd();
        m_cryQuiet = m_time + 2.0f + 1.5f * callRnd();
    }
    int voice = callVoice( f ) - 'a';
    if ( boss && ( f.m_variant == 2 || f.m_variant == 8 ) ) voice = 2;   // Okafor, Ysolde
    const FoeVoice own = foeVoice( f );
    m_audio.cry( voice, death, Vector3Add( f.m_pos, { 0.0f, foeTall( f ) * 0.9f, 0.0f } ), m_camTarget,
                 death ? 0.95f : 0.55f + 0.35f * hurt, own.m_mask, own.m_pitch );
}

void Game::fallDown( Foe &f )
{
    f.m_swingT = -1.0f;
    f.m_aim = f.m_stun = f.m_burnTime = 0.0f;
    f.m_burst = 0;
    f.m_down = 0.001f;
    f.m_corpse = f.m_kind == FoeE::TAXATOR ? 3.0f * BodyLies : BodyLies;
    Vector3 chest = Vector3Add( f.m_pos, { 0.0f, foeTall( f ) * 0.66f, 0.0f } );
    bleed( chest, f.m_woundDir, pilotLives( f ) ? 10 : 26, f.m_kind == FoeE::TAXATOR ? 1.7f : 1.25f );
    m_audio.play( SfxE::FLESH, chest, m_camTarget, 0.9f );
    cry( f, !pilotLives( f ) );
    callFallen( f );
    // The blow turns them towards it (they fall on their back, away from it) and carries them along.
    float to = atan2f( -f.m_woundDir.x, -f.m_woundDir.z );
    f.m_fall = FallE::BACK;
    if ( Vector3Length( f.m_woundDir ) > 0.1f )
    {
        // Hit from behind it goes to its knees and on its face; else some sink down where they stand.
        const float turn = angleTo( f.m_yaw, to );
        const bool  boss = f.m_kind == FoeE::TAXATOR;
        if ( fabsf( turn ) > 1.9f && !boss )
            f.m_fall = FallE::FACE, f.m_fallTurn = Clamp( angleTo( f.m_yaw, to + PI ), -1.2f, 1.2f );
        else
        {
            f.m_fallTurn = Clamp( turn, -1.3f, 1.3f );
            if ( !boss && f.m_knock < 0.5f && f.m_id % 5 < 2 ) f.m_fall = FallE::SLUMP;
        }
    }
    if ( f.m_kind != FoeE::TAXATOR )
        f.m_vel = { f.m_vel.x * 0.5f + f.m_woundDir.x * 1.8f, fminf( f.m_vel.y, 1.5f ),
                    f.m_vel.z * 0.5f + f.m_woundDir.z * 1.8f };
    // Not more bodies than the place holds.
    int  lying = 0;
    Foe *oldest = nullptr;
    for ( Foe &o : m_foes )
        if ( !o.m_alive && o.m_corpse > BodySinks && o.m_kind != FoeE::TAXATOR )
        {
            ++lying;
            if ( !oldest || o.m_corpse < oldest->m_corpse ) oldest = &o;
        }
    if ( lying > Bodies && oldest ) oldest->m_corpse = BodySinks;
}

void Game::updateBody( Foe &f, float dt )
{
    if ( f.m_corpse <= 0.0f ) return;
    f.m_corpse -= dt;
    f.m_flash = fmaxf( 0.0f, f.m_flash - dt * 5.0f );
    f.m_knock = 0.0f;
    // Slower down where things weigh less.
    float was = f.m_down, g = m_level.m_gravity;
    f.m_down = fminf( 1.0f, f.m_down + dt / FallTime * Clamp( sqrtf( g / 9.8f ), 0.45f, 1.0f ) );
    float turn = f.m_fallTurn * fminf( 1.0f, dt * 6.0f );
    f.m_yaw += turn;
    f.m_fallTurn -= turn;
    // Carried on by the blow, along by the ship's dodges; it stays where it comes to lie.
    f.m_vel.y -= g * dt;
    f.m_pos = Vector3Add( f.m_pos, Vector3Scale( Vector3Add( f.m_vel, Vector3Scale( thrust(), 0.15f ) ), dt ) );
    m_level.collide( f.m_pos, 0.4f, 0.3f );
    float floor = groundAt( f.m_pos );
    if ( floor > -100.0f && f.m_pos.y <= floor && f.m_pos.y > floor - 1.5f )
    {
        f.m_pos.y = floor;
        float drag = fmaxf( 0.0f, 1.0f - 5.0f * dt );
        f.m_vel = { f.m_vel.x * drag, 0.0f, f.m_vel.z * drag };
    }
    if ( f.m_pos.y < -12.0f ) f.m_corpse = 0.0f;   // down a shaft
    if ( was < 0.5f && f.m_down >= 0.5f )
        m_audio.play( SfxE::BODY, f.m_pos, m_camTarget, f.m_kind == FoeE::TAXATOR ? 1.0f : 0.7f );
    if ( was < 0.7f && f.m_down >= 0.7f && !pilotLives( f ) )
    {
        // The pool spreads from under the chest: on its back it lies behind where it stood.
        float   tall = foeTall( f );
        Vector3 under = { f.m_pos.x - sinf( f.m_yaw ) * tall * 0.4f, f.m_pos.y,
                          f.m_pos.z - cosf( f.m_yaw ) * tall * 0.4f };
        stain( under, rnd() * 6.28f, tall * ( 0.42f + 0.12f * rnd() ), rnd() < 0.5f ? 0 : 1 );
    }
}

void Game::stain( Vector3 p, float yaw, float size, int kind )
{
    // Only where the whole of it lies on one floor (not over an edge, under a wall, on the lift).
    float floor = groundAt( p );
    if ( floor < -100.0f || floor > 100.0f || fabsf( floor - p.y ) > 0.6f ) return;
    if ( m_liftMax.x > m_liftMin.x && p.x > m_liftMin.x - size && p.x < m_liftMax.x + size &&
         p.z > m_liftMin.z - size && p.z < m_liftMax.z + size )
        return;
    auto fits = [&]( float r )
    {
        for ( int i = 0; i < 8; ++i )
        {
            float a = i * PI * 0.25f;
            if ( fabsf( groundAt( { p.x + cosf( a ) * r, p.y, p.z + sinf( a ) * r } ) - floor ) > 0.04f ) return false;
        }
        return true;
    };
    while ( !fits( size * 0.85f ) )
        if ( ( size *= 0.75f ) < 0.08f ) return;
    if ( (int)m_stains.size() >= Stains )
    {
        // The oldest small one makes room, a pool only when there is none.
        size_t out = 0;
        for ( size_t i = 0; i < m_stains.size(); ++i )
            if ( m_stains[i].m_kind > 1 )
            {
                out = i;
                break;
            }
        m_stains.erase( m_stains.begin() + out );
    }
    m_stains.push_back( { { p.x, floor, p.z }, yaw, size, 0.0f, kind } );
}

void Game::dropLands( const Particle &p )
{
    float speed = sqrtf( p.m_vel.x * p.m_vel.x + p.m_vel.z * p.m_vel.z );
    if ( p.m_size > 0.03f )
        stain( p.m_pos, speed > 0.3f ? atan2f( p.m_vel.x, p.m_vel.z ) : rnd() * 6.28f,
               p.m_size * ( 4.0f + 9.0f * rnd() ), 2 + (int)( rnd() * 2.99f ) );
    else if ( rnd() < 0.3f )
        stain( p.m_pos, rnd() * 6.28f, p.m_size * ( 6.0f + 9.0f * rnd() ), 5 + (int)( rnd() * 2.99f ) );
}

void Game::poseBlood( std::vector<Drawable> &out )
{
    if ( !m_gfx ) return;
    if ( m_bloodSurface[0] < 0 )
    {
        // Painted once: wet (smooth, no metal), blended over the floor and lit with it.
        Image     o = GenImageColor( 4, 4, { 255, 46, 0, 255 } );
        Texture2D orm = ownTexture( LoadTextureFromImage( o ) );
        UnloadImage( o );
        o = GenImageColor( 4, 4, { 128, 128, 255, 255 } );
        Texture2D flat = ownTexture( LoadTextureFromImage( o ) );
        UnloadImage( o );
        for ( int k = 0; k < BloodKinds; ++k )
        {
            Image     img = paintStain( k );
            Texture2D tex = ownTexture( LoadTextureFromImage( img ) );
            UnloadImage( img );
            GenTextureMipmaps( &tex );
            SetTextureFilter( tex, TEXTURE_FILTER_TRILINEAR );
            SetTextureWrap( tex, TEXTURE_WRAP_CLAMP );
            Surface s = m_gfx->surface( tex, orm, flat, Texture2D{} );
            s.m_uvScale = 1.0f;
            s.m_params = { 1.0f, 0.0f, 0.0f, 3.0f };
            s.m_variation = 0.0f;
            s.m_tint = WHITE;
            m_surfaces.push_back( s );
            m_bloodSurface[k] = (int)m_surfaces.size() - 1;
            m_bloodTex[k] = tex;
        }
        MeshBuilder quad;
        quad.card( { -1.0f, 0.0f, -1.0f }, { 1.0f, 0.0f, -1.0f }, { 1.0f, 0.0f, 1.0f }, { -1.0f, 0.0f, 1.0f },
                   { 0.0f, 1.0f, 0.0f } );
        m_bloodMesh = quad.build().front();
    }
    m_iceStains.clear();
    for ( const Stain &s : m_stains )
    {
        if ( Vector2Distance( { s.m_pos.x, s.m_pos.z }, { m_camTarget.x, m_camTarget.z } ) > 34.0f ) continue;
        // A pool spreads, fast at first; a splash is there at once.
        float t = s.m_kind < 2 ? Clamp( s.m_age / PoolGrows, 0.0f, 1.0f ) : 1.0f;
        float r = s.m_size * ( s.m_kind < 2 ? 0.25f + 0.75f * ( 1.0f - ( 1.0f - t ) * ( 1.0f - t ) ) : 1.0f );
        // (Clear ice is drawn after the scene: what lies on it comes after it, as the shades do.)
        int row = 0, col = 0;
        m_level.cellOf( s.m_pos, row, col );
        if ( m_level.m_ice && m_level.cell( row, col ).m_kind == CellE::GLASS )
        {
            m_iceStains.push_back( s );
            m_iceStains.back().m_size = r;
            continue;
        }
        Drawable d;
        d.m_mesh = m_bloodMesh;
        d.m_surface = m_bloodSurface[s.m_kind];
        // (Each a little wider or narrower than the next, some mirrored: eight pictures are not many.)
        float w =
            r * ( 0.75f + 0.5f * fabsf( sinf( s.m_yaw * 37.0f ) ) ) * ( sinf( s.m_yaw * 91.0f ) > 0.0f ? 1.0f : -1.0f );
        d.m_transform = MatrixMultiply( MatrixMultiply( MatrixScale( w, 1.0f, r ), MatrixRotateY( s.m_yaw ) ),
                                        MatrixTranslate( s.m_pos.x, s.m_pos.y + 0.022f, s.m_pos.z ) );
        d.m_sunShadow = d.m_spotShadow = false;
        out.push_back( d );
    }
}

void Game::drawIceStains( Gfx &gfx )
{
    if ( m_iceStains.empty() ) return;
    gfx.beginParticles( 1.0f, true, true );
    for ( const Stain &s : m_iceStains )
    {
        rlSetTexture( m_bloodTex[s.m_kind].id );
        rlBegin( RL_QUADS );
        rlColor4ub( 118, 118, 118, 255 );   // (the particles take a picture's colours as linear)
        const float c = cosf( s.m_yaw ) * s.m_size, n = sinf( s.m_yaw ) * s.m_size, y = s.m_pos.y + 0.028f;
        rlTexCoord2f( 0.0f, 0.0f );
        rlVertex3f( s.m_pos.x - c - n, y, s.m_pos.z + n - c );
        rlTexCoord2f( 0.0f, 1.0f );
        rlVertex3f( s.m_pos.x - c + n, y, s.m_pos.z + n + c );
        rlTexCoord2f( 1.0f, 1.0f );
        rlVertex3f( s.m_pos.x + c + n, y, s.m_pos.z - n + c );
        rlTexCoord2f( 1.0f, 0.0f );
        rlVertex3f( s.m_pos.x + c - n, y, s.m_pos.z - n - c );
        rlEnd();
    }
    rlSetTexture( 0 );
    gfx.endParticles();
}

}   // namespace spaceopera
