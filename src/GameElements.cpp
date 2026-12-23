/**
 * @file GameElements.cpp
 * @brief The elements of Act II's places: the suit's warmth in the cold, its dose of radiation, the day side's heat
 *        and the night side's frost; wind that bends what flies and gusts that throw the enemies off the edges; ice
 *        that breaks over a glowing ocean (falling in is cold, not deadly); nitrogen geysers; darkness and the hero's
 *        lamp; magnetic coils that pull at metal; a guard that keeps sending men; people who show up once something has
 *        happened (a beaten boss who offers a deal).
 * @author Rene Weller
 */
#include "Game.h"
#include "Ledger.h"
#include "GameShared.h"

#include "MeshBuilder.h"
#include "Text.h"

#include <raymath.h>

#include <cmath>
#include <cstring>

namespace spaceopera
{

using namespace play;

namespace
{

constexpr float IceHp = 2.0f;         ///< blasts a pane of ice takes
constexpr float DunkHarm = 0.18f;     ///< of the hero's health, for a fall into the ocean
constexpr float GustWarn = 2.5f;      ///< seconds of warning before a gust
constexpr float GustTime = 3.5f;      ///< seconds it blows
constexpr float GustPush = 4.5f;      ///< how fast it carries enemies (m/s)
constexpr float GeyserReach = 1.7f;   ///< the column's width (from the vent)
constexpr float GeyserHarm = 16.0f;   ///< health per second in it
constexpr float CoilReach = 14.0f;    ///< how far a coil bends what flies
constexpr float LampRange = 11.0f;    ///< the hero's lamp
constexpr float DarkSight = 7.5f;     ///< how near an enemy sees the hero in the dark (13 in the light)
constexpr int   Colonies = 70;        ///< glowing colonies under the ice

/**
 * @brief The heights of the storm under a refinery (the sky's shader reads them): red round billows, green fine wisps,
 *        blue the wide banks. It repeats seamlessly.
 */
Image cloudPicture()
{
    constexpr int Size = 512;
    auto          hash = []( int x, int y, int cells, unsigned salt )
    {
        unsigned h = (unsigned)( ( x % cells + cells ) % cells ) * 374761393u +
                     (unsigned)( ( y % cells + cells ) % cells ) * 668265263u + salt * 2246822519u;
        h = ( h ^ ( h >> 13 ) ) * 1274126177u;
        return ( ( h ^ ( h >> 16 ) ) & 0xffffu ) / 65535.0f;
    };
    auto smooth = [&]( float x, float y, int cells, unsigned salt )
    {
        int   i = (int)floorf( x ), j = (int)floorf( y );
        float u = x - i, v = y - j;
        u = u * u * ( 3.0f - 2.0f * u ), v = v * v * ( 3.0f - 2.0f * v );
        return Lerp( Lerp( hash( i, j, cells, salt ), hash( i + 1, j, cells, salt ), u ),
                     Lerp( hash( i, j + 1, cells, salt ), hash( i + 1, j + 1, cells, salt ), u ), v );
    };
    // Round heads: how near the nearest of a scatter of points is.
    auto heads = [&]( float x, float y, int cells, unsigned salt )
    {
        int   i = (int)floorf( x ), j = (int)floorf( y );
        float near = 9.0f;
        for ( int b = -1; b <= 1; ++b )
            for ( int a = -1; a <= 1; ++a )
            {
                float dx = i + a + hash( i + a, j + b, cells, salt ) - x,
                      dy = j + b + hash( i + a, j + b, cells, salt + 1u ) - y;
                near = fminf( near, dx * dx + dy * dy );
            }
        return Clamp( 1.0f - sqrtf( near ) * 0.95f, 0.0f, 1.0f );
    };
    std::vector<Color> px( (size_t)Size * Size );
    for ( int y = 0; y < Size; ++y )
        for ( int x = 0; x < Size; ++x )
        {
            const float u = (float)x / Size, v = (float)y / Size;
            const float wx = ( smooth( u * 8, v * 8, 8, 3 ) - 0.5f ) * 0.09f,
                        wy = ( smooth( u * 8, v * 8, 8, 4 ) - 0.5f ) * 0.09f;
            const float round = heads( ( u + wx ) * 7, ( v + wy ) * 7, 7, 11 ) * 0.55f +
                                heads( ( u + wx ) * 17, ( v + wy ) * 17, 17, 21 ) * 0.29f +
                                heads( u * 39, v * 39, 39, 31 ) * 0.16f;
            float       wisp = 0.0f, bank = 0.0f, k = 0.5f;
            for ( int o = 0, n = 6; o < 5; ++o, n *= 2, k *= 0.55f )
                wisp += k * smooth( u * n * 4, v * n, n * 4, 41u + o );
            k = 0.5f;
            for ( int o = 0, n = 3; o < 5; ++o, n *= 2, k *= 0.5f ) bank += k * smooth( u * n, v * n, n, 51u + o );
            auto byte = []( float q ) { return (unsigned char)( 255.0f * Clamp( q, 0.0f, 1.0f ) ); };
            px[(size_t)y * Size + x] = { byte( round * 1.35f ), byte( wisp ), byte( ( bank - 0.25f ) * 1.9f ), 255 };
        }
    Image img = GenImageColor( Size, Size, BLACK );
    memcpy( img.data, px.data(), px.size() * sizeof( Color ) );
    return img;
}

}   // namespace

void Game::loadElements()
{
    // A sky of one colour where the level has no picture of one (a gas giant's haze).
    if ( m_level.m_sky.empty() && m_level.m_skyColor.x >= 0.0f )
    {
        Color      c = { (unsigned char)( Clamp( m_level.m_skyColor.x, 0.0f, 1.0f ) * 255 ),
                         (unsigned char)( Clamp( m_level.m_skyColor.y, 0.0f, 1.0f ) * 255 ),
                         (unsigned char)( Clamp( m_level.m_skyColor.z, 0.0f, 1.0f ) * 255 ), 255 };
        const bool clouds = m_level.m_below == "clouds";
        Image      img = clouds ? cloudPicture() : GenImageColor( 4, 4, c );
        m_skyColorTex = ownTexture( LoadTextureFromImage( img ) );
        UnloadImage( img );
        if ( clouds )
        {
            GenTextureMipmaps( &m_skyColorTex );
            SetTextureFilter( m_skyColorTex, TEXTURE_FILTER_TRILINEAR );
            SetTextureWrap( m_skyColorTex, TEXTURE_WRAP_REPEAT );
        }
    }
    // The suit's other need: as long as the level says where it drains.
    if ( !m_level.m_meter.empty() )
        m_oxygenMax = m_oxygen = m_level.m_meterSecs * ( 1.0f + stat( StatE::RESIST ) / 100.0f );
    m_gustTimer = m_level.m_gusts * 0.7f;
    m_safeSpot = m_pos;
    m_pressureT = m_level.m_pressure * 0.5f;
    m_clock = m_level.m_pressure > 0.0f ? 20.0f * 60.0f : 0.0f;
    for ( const Marker &m : m_level.m_markers )
    {
        if ( m.m_kind == ')' ) m_geysers.push_back( { m.m_pos, 2.0f + rnd() * 5.0f, 0 } );
        if ( m.m_kind == ']' )
        {
            // A wandering component: it glides along the longer free run through its cell, to and fro.
            auto run = [&]( int dr, int dc )
            {
                int n = 0;
                while ( n < 12 && m_level.walkable( m.m_row + dr * ( n + 1 ), m.m_col + dc * ( n + 1 ) ) ) ++n;
                return n;
            };
            int     e = run( 0, 1 ), w = run( 0, -1 ), s = run( 1, 0 ), nn = run( -1, 0 );
            bool    alongX = e + w >= s + nn;
            Vector3 a = alongX ? m_level.centre( m.m_row, m.m_col - w ) : m_level.centre( m.m_row - nn, m.m_col );
            Vector3 b = alongX ? m_level.centre( m.m_row, m.m_col + e ) : m_level.centre( m.m_row + s, m.m_col );
            float   len = Vector3Distance( a, b );
            if ( len > 5.0f ) m_movers.push_back( { a, b, rnd(), rnd() < 0.5f ? 1.0f : -1.0f, len } );
        }
        if ( m.m_kind == '[' )
        {
            m_coils.push_back( m.m_pos );
            m_level.m_props.push_back( { m.m_pos, 0.8f } );
        }
    }
    // Ice: each pane takes a blast or two; the ocean under it glows where the colonies live.
    if ( m_level.m_ice )
    {
        for ( auto rc : m_level.m_glass )
            if ( !m_level.m_firm.count( rc.first * 1000 + rc.second ) ) m_iceHp[rc.first * 1000 + rc.second] = IceHp;
        Vector3 lo = { 1e9f, 0.0f, 1e9f }, hi = { -1e9f, 0.0f, -1e9f };
        for ( int r = 0; r < m_level.rows(); ++r )
            for ( int c = 0; c < m_level.cols(); ++c )
            {
                Vector3 p = m_level.centre( r, c );
                lo.x = fminf( lo.x, p.x ), lo.z = fminf( lo.z, p.z ), hi.x = fmaxf( hi.x, p.x ),
                hi.z = fmaxf( hi.z, p.z );
            }
        m_oceanLo = lo, m_oceanHi = hi;
        // The sea under the ice: dark, still; the colonies hang just beneath the crust.
        MeshBuilder deep;
        deep.box( place( { ( lo.x + hi.x ) * 0.5f, -1.7f, ( lo.z + hi.z ) * 0.5f } ),
                  { ( hi.x - lo.x ) * 0.5f + 300.0f, 0.1f, ( hi.z - lo.z ) * 0.5f + 300.0f } );
        m_deepMesh = deep.build().front();
        // A colony: a mat of lobes, arms running out from it with beads of light on them.
        MeshBuilder blob, beads;
        blob.blob( place( { 0.0f, 0.0f, 0.0f } ), { 0.5f, 0.16f, 0.5f }, 0.3f, 3u, 6 );
        for ( int i = 0; i < 9; ++i )
        {
            const float a = i * 0.698f + 0.25f * sinf( i * 2.1f ), r = 0.55f + 0.2f * sinf( i * 3.7f );
            blob.blob( place( { cosf( a ) * r, 0.02f * ( i % 3 ), sinf( a ) * r }, { 0.0f, a, 0.0f } ),
                       { 0.34f, 0.11f, 0.26f }, 0.35f, 10u + i, 5 );
            std::vector<Vector3> arm;
            std::vector<float>   thick;
            for ( int k = 0; k <= 7; ++k )
            {
                const float out = 0.6f + k * 0.16f, turn = a + 0.32f * sinf( k * 0.9f + i );
                arm.push_back( { cosf( turn ) * out, -0.02f * k, sinf( turn ) * out } );
                thick.push_back( 0.045f - 0.005f * k );
                if ( k % 2 == i % 2 ) beads.blob( place( arm.back() ), { 0.055f, 0.05f, 0.055f }, 0.0f, 1u, 3 );
            }
            blob.tube( arm, thick, 5 );
            beads.blob( place( { cosf( a ) * r * 0.9f, 0.1f, sinf( a ) * r * 0.9f } ), { 0.09f, 0.04f, 0.07f }, 0.0f,
                        1u, 3 );
        }
        m_colonyMesh = blob.build().front();
        m_colonyNodes = beads.build().front();
        for ( int i = 0; i < ( m_level.m_keys.count( "crust" ) ? 0 : Colonies ); ++i )
            m_colonies.push_back( { lo.x - 20.0f + rnd() * ( hi.x - lo.x + 40.0f ), -0.9f - rnd() * 0.6f,
                                    lo.z - 20.0f + rnd() * ( hi.z - lo.z + 40.0f ), rnd() * 6.283f } );
        // They crowd where the plan has a field of them, and are gone where it says the sea has run dry.
        for ( const Level::RoleRect &a : m_level.m_roles )
        {
            const Vector3 p = m_level.centre( a.m_r0, a.m_c0 ), q = m_level.centre( a.m_r1, a.m_c1 );
            if ( a.m_role == "leuchtfeld" )
                for ( int i = 0; i < 16; ++i )
                    m_colonies.push_back(
                        { Lerp( p.x, q.x, rnd() ), -0.8f - rnd() * 0.5f, Lerp( p.z, q.z, rnd() ), rnd() * 6.283f } );
            else if ( a.m_role == "trockenfeld" )
                m_colonies.erase(
                    std::remove_if(
                        m_colonies.begin(), m_colonies.end(), [&]( const Vector4 &k )
                        { return k.x > p.x - 6.0f && k.x < q.x + 6.0f && k.z > p.z - 6.0f && k.z < q.z + 6.0f; } ),
                    m_colonies.end() );
        }
    }
    // Clouds below: balloons the size of quarters hang about the refinery, on cables.
    if ( m_level.m_below == "clouds" )
    {
        // One is an egg of eighteen gores under a net of ropes, a ring platform with lamps hanging from it. (They float
        // lower than the decks: over them they stood between the camera and the hero.)
        MeshBuilder  balloon, ropes, lamps;
        const float  Half = 1.25f, Wide = 0.86f;
        const Matrix up = MatrixIdentity();
        balloon.blob( up, { Wide, Half * 0.8f, Wide }, 0.0f, 1u, 16 );
        for ( int i = 0; i < 18; ++i )
        {
            const float          a = i * 2.0f * PI / 18.0f;
            std::vector<Vector3> line;
            for ( int k = 0; k <= 12; ++k )
            {
                const float t = PI * k / 12.0f, r = Wide * 1.012f * sinf( t );
                line.push_back( { cosf( a ) * r, Half * 0.812f * cosf( t ), sinf( a ) * r } );
            }
            ropes.tube( line, std::vector<float>( line.size(), i % 6 ? 0.007f : 0.02f ), 4 );
            if ( i % 3 == 0 )
                ropes.tube( { { cosf( a ) * Wide * 0.6f, -Half * 0.66f, sinf( a ) * Wide * 0.6f },
                              { cosf( a ) * 0.42f, -1.7f, sinf( a ) * 0.42f } },
                            { 0.01f, 0.01f }, 4 );
        }
        for ( float y : { 0.0f, 0.45f, 0.72f } )
        {
            std::vector<Vector3> ring;
            for ( int i = 0; i <= 28; ++i )
            {
                const float a = i * 2.0f * PI / 28.0f, r = Wide * 1.012f * sqrtf( 1.0f - y * y );
                ring.push_back( { cosf( a ) * r, Half * 0.812f * y, sinf( a ) * r } );
            }
            ropes.tube( ring, std::vector<float>( ring.size(), y == 0.0f ? 0.03f : 0.009f ), 4 );
        }
        ropes.cylinder( place( { 0.0f, Half * 0.79f, 0.0f } ), 0.13f, 0.05f, 20 );
        ropes.lathe( place( { 0.0f, -1.78f, 0.0f } ),
                     { { 0.2f, 0.0f }, { 0.56f, 0.0f }, { 0.56f, 0.08f }, { 0.2f, 0.08f } }, 20 );
        lamps.cylinder( place( { 0.0f, Half * 0.84f, 0.0f } ), 0.035f, 0.03f, 10 );
        for ( int i = 0; i < 6; ++i )
            lamps.box( place( { cosf( i * PI / 3.0f ) * 0.57f, -1.72f, sinf( i * PI / 3.0f ) * 0.57f } ),
                       { 0.02f, 0.02f, 0.02f } );
        m_balloonMesh = balloon.build().front();
        m_balloonRopes = ropes.build().front();
        m_balloonLamps = lamps.build().front();
        for ( int i = 0, t = 0; i < 14 && t < 200; ++t )
        {
            const Vector3 p = { ( rnd() * 1.4f - 0.2f ) * m_level.cols() * CellSize, -26.0f - rnd() * 22.0f,
                                ( rnd() * 1.4f - 0.2f ) * m_level.rows() * CellSize };
            const float   size = 6.0f + rnd() * 5.0f;
            bool          apart = true;
            for ( const Vector4 &b : m_balloons )
                apart = apart && Vector2Distance( { b.x, b.z }, { p.x, p.z } ) > 1.6f * ( b.w + size );
            if ( !apart ) continue;
            m_balloons.push_back( { p.x, p.y, p.z, size } );
            ++i;
        }
    }
    // A river of star matter through the sky: blobs along a great arc far off.
    if ( m_level.m_plasma )
    {
        MeshBuilder blob;
        blob.roundedBox( place( { 0.0f, 0.0f, 0.0f } ), { 1.0f, 1.0f, 1.0f }, 0.9f, 3 );
        m_plasmaMesh = blob.build().front();
    }
    if ( !m_movers.empty() )
    {
        MeshBuilder block;
        block.roundedBox( place( { 0.0f, 1.9f, 0.0f } ), { 0.85f, 1.9f, 0.85f }, 0.25f, 2 );
        m_moverMesh = block.build().front();
        MeshBuilder seam;
        seam.box( place( { 0.0f, 1.9f, 0.0f } ), { 0.87f, 0.03f, 0.87f } );
        seam.box( place( { 0.0f, 3.0f, 0.0f } ), { 0.87f, 0.02f, 0.87f } );
        m_moverSeam = seam.build().front();
    }
    if ( !m_geysers.empty() || !m_coils.empty() )
    {
        MeshBuilder vent;
        vent.lathe( place( { 0.0f, 0.0f, 0.0f } ),
                    { { 0.0f, 0.02f }, { 0.55f, 0.02f }, { 0.9f, 0.18f }, { 1.15f, 0.0f } }, 20 );
        m_ventMesh = vent.build().front();
        MeshBuilder coil;
        coil.cylinder( place( { 0.0f, 0.0f, 0.0f } ), 0.7f, 0.4f, 16 );
        coil.cylinder( place( { 0.0f, 0.4f, 0.0f } ), 0.25f, 3.2f, 12 );
        for ( float y : { 1.2f, 2.0f, 2.8f } )
            coil.lathe( place( { 0.0f, y, 0.0f } ),
                        { { 0.3f, 0.0f }, { 0.75f, 0.0f }, { 0.75f, 0.25f }, { 0.3f, 0.25f } }, 20 );
        m_coilMesh = coil.build().front();
        MeshBuilder core;
        core.cylinder( place( { 0.0f, 0.5f, 0.0f } ), 0.31f, 3.0f, 12 );
        m_coilCore = core.build().front();
    }
    // Someone who shows only once something has happened (the beaten boss, the ship's computer at the end).
    for ( NpcState &n : m_npcs )
    {
        auto after = m_level.m_npcAfter.find( m_level.m_npcs[n.m_def].m_id );
        n.m_hidden = after != m_level.m_npcAfter.end() && !m_fired.count( after->second );
    }
}

void Game::rebuildGlass()
{
    if ( m_glassMesh.vertexCount > 0 ) Ledger::book().free( m_glassMesh );
    m_glassMesh = {};
    if ( m_level.m_glass.empty() ) return;
    MeshBuilder glass;
    // A moon's crust: slabs, their tops a grid of metres (25 corners a slab: one mesh holds 2600 of them) with the
    // occlusion at the rock's foot baked in.
    bool crust = m_level.m_keys.count( "crust" ) > 0 && m_level.m_glass.size() * 25 < 65000;
    for ( auto rc : m_level.m_glass )
    {
        Vector3 p = m_level.centre( rc.first, rc.second );
        if ( crust )
            glass.slab( p.x - CellSize * 0.5f, p.z - CellSize * 0.5f, CellSize, -0.5f, 0.0f, 2 );
        else if ( m_level.m_keys.count( "crust" ) )
            glass.box( place( { p.x, -0.25f, p.z } ), { CellSize * 0.5f, 0.25f, CellSize * 0.5f } );   // a slab
        else
            glass.box( place( { p.x, -0.02f, p.z } ), { CellSize * 0.5f, 0.02f, CellSize * 0.5f } );
    }
    if ( crust ) m_level.shadeOcclusion( glass );
    m_glassMesh = glass.build().front();
    // The open water: under every cell without a floor, a wide margin round the place.
    for ( Mesh &m : m_seaMeshes ) Ledger::book().free( m );
    m_seaMeshes.clear();
    if ( !m_level.m_ice || m_level.m_keys.count( "crust" ) ) return;
    MeshBuilder     sea;
    constexpr float Level = -0.42f, Margin = 70.0f;
    auto            water = [&]( float x0, float z0, float x1, float z1 )
    { sea.quad( { x0, Level, z1 }, { x1, Level, z1 }, { x1, Level, z0 }, { x0, Level, z0 } ); };
    const float wide = m_level.cols() * CellSize, deep = m_level.rows() * CellSize;
    water( -Margin, -Margin, wide + Margin, 0.0f ), water( -Margin, deep, wide + Margin, deep + Margin );
    water( -Margin, 0.0f, 0.0f, deep ), water( wide, 0.0f, wide + Margin, deep );
    for ( int r = 0; r < m_level.rows(); ++r )
        for ( int c = 0; c < m_level.cols(); )
        {
            int to = c;
            while ( to < m_level.cols() &&
                    ( m_level.cell( r, to ).m_kind == CellE::VOID || m_level.cell( r, to ).m_kind == CellE::GRATE ) )
                ++to;
            if ( to > c ) water( c * CellSize, r * CellSize, to * CellSize, ( r + 1 ) * CellSize );
            c = to + 1;
        }
    m_seaMeshes = sea.build();
}

void Game::closeCrust( Vector3 p, float radius )
{
    // Else a capsule or the last safe spot on cut crust drops the hero back in, again and again.
    bool closed = false;
    for ( auto it = m_regrow.begin(); it != m_regrow.end(); )
    {
        Vector3 q = m_level.centre( it->m_r, it->m_c );
        if ( Vector2Distance( { p.x, p.z }, { q.x, q.z } ) > radius )
        {
            ++it;
            continue;
        }
        m_level.setGlass( it->m_r, it->m_c );
        m_level.m_glass.push_back( { it->m_r, it->m_c } );
        m_iceHp[it->m_r * 1000 + it->m_c] = 2.0f;
        it = m_regrow.erase( it );
        closed = true;
    }
    if ( closed ) rebuildGlass();
}

void Game::crackIce( Vector3 p, float radius, float amount )
{
    if ( !m_level.m_ice || p.y > 2.5f ) return;
    bool broke = false;
    for ( auto it = m_iceHp.begin(); it != m_iceHp.end(); )
    {
        int     r = it->first / 1000, c = it->first % 1000;
        Vector3 q = m_level.centre( r, c );
        if ( Vector2Distance( { p.x, p.z }, { q.x, q.z } ) > radius )
        {
            ++it;
            continue;
        }
        it->second -= amount;
        if ( it->second > 0.0f )
        {
            ++it;
            continue;
        }
        // The pane goes: shards, a splash, open water where one stood.
        m_level.setVoid( r, c );
        if ( m_crust ) m_regrow.push_back( { r, c, 30.0f } );
        for ( size_t i = 0; i < m_level.m_glass.size(); ++i )
            if ( m_level.m_glass[i].first == r && m_level.m_glass[i].second == c )
            {
                m_level.m_glass.erase( m_level.m_glass.begin() + (long)i );
                break;
            }
        for ( int k = 0; k < 10; ++k )
            m_particles.push_back( { Vector3Add( q, { ( rnd() - 0.5f ) * 1.6f, 0.1f, ( rnd() - 0.5f ) * 1.6f } ),
                                     { ( rnd() - 0.5f ) * 3.0f, 2.0f + rnd() * 3.0f, ( rnd() - 0.5f ) * 3.0f },
                                     1.0f,
                                     1.0f,
                                     0.06f,
                                     { 215, 240, 255, 230 },
                                     0 } );
        it = m_iceHp.erase( it );
        broke = true;
    }
    if ( broke )
    {
        rebuildGlass();
        m_audio.play( SfxE::BURST, p, m_camTarget, 0.7f );
        fire( "icebreak" );
    }
}

Vector3 Game::drift( Vector3 p, Vector3 v ) const
{
    // What bends a shot in flight: the drum's spin, the wind (harder in a gust), the coils' fields.
    Vector3 a = coriolis( v );
    if ( m_level.m_windStrength > 0.0f )
        a = Vector3Add( a, Vector3Scale( m_level.m_windDir, m_level.m_windStrength * ( 1.0f + 2.0f * m_gust ) ) );
    for ( const Vector3 &c : m_coils )
    {
        Vector3 to = { c.x - p.x, 0.0f, c.z - p.z };
        float   d = Vector3Length( to );
        if ( d < CoilReach && d > 0.5f ) a = Vector3Add( a, Vector3Scale( to, fminf( 14.0f, 60.0f / ( d * d ) ) / d ) );
    }
    return a;
}

bool Game::heroLit() const
{
    // In the dark one is seen from afar only where the place's own lamps shine.
    for ( const LevelLight &l : m_level.m_lights )
        if ( Vector2Distance( { l.m_pos.x, l.m_pos.z }, { m_pos.x, m_pos.z } ) < 5.0f ) return true;
    return false;
}

float Game::sightRange() const
{
    return m_level.m_dark && !heroLit() ? DarkSight : 13.0f;
}

void Game::updateElements( float dt )
{
    int r, c;
    m_level.cellOf( m_pos, r, c );
    // The suit's need: warmth outdoors in the cold (indoors too where everything is cold), the dose out in the open by
    // the star, the day side's heat and the night side's frost; heaters, shields and the twilight between set it right.
    m_metering = false;
    if ( !m_level.m_meter.empty() )
    {
        bool post = false;
        for ( const Vector3 &p : m_airPosts )
            post = post || Vector2Distance( { p.x, p.z }, { m_pos.x, m_pos.z } ) < 2.4f;
        bool drain = false;
        if ( m_level.m_meter == "warmth" )
            drain = m_level.outdoor( r, c ) || m_level.m_meterIndoor;
        else if ( m_level.m_meter == "dose" )
            drain = exposed( m_pos );
        else
        {
            // "shadow": the shield's shadow sweeps; out of it, in the open, the star burns on both sides.
            bool shadow = m_level.m_meter == "shadow";
            m_meterHot = c < m_level.m_bandHot || shadow;
            drain = c < m_level.m_bandHot || c > m_level.m_bandCold;
            if ( shadow ) drain = drain && m_level.outdoor( r, c );
        }
        m_metering = drain && !post;
        float refill = post ? 25.0f : ( m_level.m_meter == "dose" ? 3.0f : 12.0f );
        if ( m_dead )
            m_oxygen = m_oxygenMax;
        else if ( m_metering && !m_finished && m_scene == 0 && !m_talk )
        {
            m_oxygen = fmaxf( 0.0f, m_oxygen - dt * ( m_flareState == 2 ? 3.0f : 1.0f ) );
            if ( m_oxygen <= 0.0f )
            {
                m_hurtBy = m_level.m_meter == "dose" ? "rad" : ( m_meterHot ? "heat" : "cold" );
                drainHero( 6.0f * harm( m_difficulty ) * dt );
            }
            if ( m_oxygen < m_oxygenMax * 0.25f ) fire( "lowmeter" );
        }
        else
            m_oxygen = fminf( m_oxygenMax, m_oxygen + refill * dt );
    }

    // Wind: gusts come with a warning; they push the enemies (off an edge, if they stand by one), the hero's boots
    // hold, and what flies is bent harder.
    if ( m_level.m_gusts > 0.0f && !m_finished && m_scene == 0 )
    {
        m_gustT += dt;
        if ( m_gustState == 0 && m_gustT > m_gustTimer )
            m_gustState = 1, m_gustT = 0.0f, fire( "gustwarn" );
        else if ( m_gustState == 1 && m_gustT > GustWarn )
            m_gustState = 2, m_gustT = 0.0f, fire( "gust" ), m_audio.play( SfxE::THRUST, m_pos, m_camTarget, 0.6f );
        else if ( m_gustState == 2 && m_gustT > GustTime )
            m_gustState = 0, m_gustT = 0.0f, m_gustTimer = m_level.m_gusts * ( 0.8f + 0.4f * rnd() );
        float want = m_gustState == 2 ? 1.0f : 0.0f;
        m_gust += ( want - m_gust ) * fminf( 1.0f, dt * 3.0f );
        if ( m_gust > 0.05f )
        {
            Vector3 push = Vector3Scale( m_level.m_windDir, GustPush * m_gust );
            m_vel = Vector3Add( m_vel, Vector3Scale( push, dt * ( m_block > 0.5f ? 0.2f : 0.8f ) ) );
            for ( Foe &f : m_foes )
            {
                if ( !f.m_alive || f.m_hidden || f.m_kind == FoeE::HEAVY || f.m_kind == FoeE::TAXATOR ||
                     f.m_elite == 2 || f.m_kind == FoeE::SHELL )
                    continue;
                f.m_pos = Vector3Add( f.m_pos, Vector3Scale( push, dt ) );
                if ( groundAt( f.m_pos ) < -100.0f && f.m_kind != FoeE::DRONE ) f.m_ground = false;
            }
            // Streaks of the wind, and loose stuff in it: faint lines along it (phase F3: as steam, kind 1, each grew
            // to a ball of 40 cm in its 0.8 s and, lit and bright, glowed as one of Hesper's white balls in the air).
            if ( rnd() < dt * 40.0f )
            {
                Vector3 at =
                    Vector3Add( m_pos, { ( rnd() - 0.5f ) * 30.0f, 0.5f + rnd() * 4.0f, ( rnd() - 0.5f ) * 30.0f } );
                m_particles.push_back( { at,
                                         Vector3Scale( m_level.m_windDir, 18.0f + rnd() * 8.0f ),
                                         0.8f,
                                         0.8f,
                                         0.012f,
                                         { 230, 222, 205, 40 },
                                         4 } );
            }
        }
    }

    // On the ice: the last safe place; a fall through into the ocean brings one back there, cold and hurt.
    if ( m_level.m_ice && !m_dead )
    {
        bool solid = m_ground;
        for ( int dr = -1; dr <= 1 && solid; ++dr )
            for ( int dc = -1; dc <= 1 && solid; ++dc ) solid = m_level.cell( r + dr, c + dc ).m_kind != CellE::VOID;
        if ( solid ) m_safeSpot = m_pos;
        if ( m_pos.y < -0.9f )
        {
            for ( int k = 0; k < 14; ++k )
                m_particles.push_back(
                    { Vector3Add( m_pos, { ( rnd() - 0.5f ) * 1.2f, 1.0f, ( rnd() - 0.5f ) * 1.2f } ),
                      { ( rnd() - 0.5f ) * 2.0f, 3.0f + rnd() * 3.0f, ( rnd() - 0.5f ) * 2.0f },
                      1.0f,
                      1.0f,
                      0.05f,
                      { 200, 230, 255, 220 },
                      0 } );
            m_audio.play( SfxE::SIZZLE, m_pos, m_camTarget, 0.8f );
            m_hurtBy = "cold";
            drainHero( hpMax() * DunkHarm );
            m_oxygen *= 0.6f;
            m_pos = m_safeSpot;
            closeCrust( m_pos, 3.2f );
            m_vel = { 0.0f, 0.0f, 0.0f };
            m_invuln = fmaxf( m_invuln, 1.2f );
            m_path.clear();
            m_planTimer = 0.0f;
            fire( "dunk" );
        }
    }

    // Geysers: a hiss, then a column of frozen nitrogen that burns and throws one up.
    for ( Geyser &g : m_geysers )
    {
        g.m_t -= dt;
        if ( g.m_state == 0 && g.m_t <= 0.0f )
            g.m_state = 1, g.m_t = 1.4f;
        else if ( g.m_state == 1 && g.m_t <= 0.0f )
        {
            g.m_state = 2, g.m_t = 2.2f;
            m_audio.play( SfxE::BURST, g.m_pos, m_camTarget, 0.8f );
        }
        else if ( g.m_state == 2 && g.m_t <= 0.0f )
            g.m_state = 0, g.m_t = 4.0f + rnd() * 4.0f;
        if ( g.m_state == 0 ) continue;
        float rate = g.m_state == 1 ? 10.0f : 70.0f;
        if ( rnd() < dt * rate )
            m_particles.push_back(
                { Vector3Add( g.m_pos, { ( rnd() - 0.5f ) * 0.6f, 0.35f, ( rnd() - 0.5f ) * 0.6f } ),
                  { ( rnd() - 0.5f ) * 1.5f, g.m_state == 1 ? 1.5f : 9.0f + rnd() * 5.0f, ( rnd() - 0.5f ) * 1.5f },
                  g.m_state == 1 ? 0.6f : 1.1f,
                  g.m_state == 1 ? 0.6f : 1.1f,
                  g.m_state == 1 ? 0.04f : 0.12f,
                  { 225, 240, 255, 90 },
                  1 } );
        if ( g.m_state != 2 ) continue;
        if ( Vector2Distance( { g.m_pos.x, g.m_pos.z }, { m_pos.x, m_pos.z } ) < GeyserReach && m_pos.y < 4.0f )
        {
            m_hurtBy = "geyser";
            drainHero( GeyserHarm * harm( m_difficulty ) * dt );
            if ( m_ground ) m_vel.y = 6.0f, m_ground = false;
        }
        for ( Foe &f : m_foes )
            if ( f.m_alive && !f.m_hidden &&
                 Vector2Distance( { g.m_pos.x, g.m_pos.z }, { f.m_pos.x, f.m_pos.z } ) < GeyserReach )
            {
                f.m_hp -= GeyserHarm * 2.0f * dt;
                if ( f.m_hp <= 0.0f ) killFoe( f, true );
            }
    }

    // The wandering components glide to and fro; they push whoever is in the way, and crush one against a wall.
    for ( Mover &mv : m_movers )
    {
        mv.m_t += mv.m_dir * 0.6f * dt / mv.m_len;
        if ( mv.m_t > 1.0f ) mv.m_t = 1.0f, mv.m_dir = -1.0f;
        if ( mv.m_t < 0.0f ) mv.m_t = 0.0f, mv.m_dir = 1.0f;
        Vector3 p = Vector3Lerp( mv.m_a, mv.m_b, mv.m_t );
        float   hx = 0.9f, hz = 0.9f;
        if ( fabsf( m_pos.x - p.x ) < hx + HeroRadius && fabsf( m_pos.z - p.z ) < hz + HeroRadius && m_pos.y < 3.6f )
        {
            Vector3 before = m_pos;
            pushOutRect( m_pos, HeroRadius, p.x - hx, p.x + hx, p.z - hz, p.z + hz );
            m_level.collide( m_pos, HeroRadius, StepUp );
            // An edge over nothing holds like a wall: who stands at it is caught, not shoved off into the void.
            if ( m_ground && groundAt( m_pos ) < -100.0f ) m_pos = before;
            // Pushed back in by a wall: caught between.
            if ( fabsf( m_pos.x - p.x ) < hx + HeroRadius * 0.6f && fabsf( m_pos.z - p.z ) < hz + HeroRadius * 0.6f )
            {
                m_hurtBy = "crushed";
                drainHero( 35.0f * harm( m_difficulty ) * dt );
                fire( "crushed" );
            }
        }
        for ( Foe &f : m_foes )
            if ( f.m_alive && !f.m_hidden && fabsf( f.m_pos.x - p.x ) < hx + 0.5f &&
                 fabsf( f.m_pos.z - p.z ) < hz + 0.5f )
                pushOutRect( f.m_pos, 0.5f, p.x - hx, p.x + hx, p.z - hz, p.z + hz );
    }

    // The coils pull at the suit's metal (a little; they do more to shots).
    for ( const Vector3 &cp : m_coils )
    {
        Vector3 to = { cp.x - m_pos.x, 0.0f, cp.z - m_pos.z };
        float   d = Vector3Length( to );
        if ( d < 7.0f && d > 1.2f ) m_vel = Vector3Add( m_vel, Vector3Scale( to, 1.6f * dt / d ) );
    }

    // In the dark the hero's lamp is all the light he brings.
    if ( m_level.m_dark && !m_dead )
    {
        Vector3     ahead = { sinf( m_yaw ) * 2.0f, 2.4f, cosf( m_yaw ) * 2.0f };
        const float lasts = fmaxf( dt, 0.001f ) * 1.5f;   // (time stands still in a photo: never by a life of nothing)
        m_flashes.push_back( { Vector3Add( m_pos, ahead ), { 3.2f, 3.0f, 2.6f }, LampRange, lasts, lasts } );
    }

    // The guard keeps sending men while the hero is on board.
    int most = (int)m_level.num( "pressuremax", 0, 0.0f );
    if ( m_level.m_pressure > 0.0f && !m_finished && !m_dead && !bossFight() && !m_fired.count( "bossdead" ) &&
         ( most <= 0 || m_squads < most ) )
    {
        m_pressureT += dt;
        m_clock = fmaxf( 0.0f, m_clock - dt );
        if ( m_pressureT > m_level.m_pressure * ( m_clock > 0.0f ? 1.0f : 0.6f ) )
        {
            m_pressureT = 0.0f;
            // Where they come from: a free cell some way off, behind the hero's back if there is one.
            for ( int t = 0; t < 40; ++t )
            {
                float   a = rnd() * 6.283f, d = 13.0f + rnd() * 8.0f;
                Vector3 p = { m_pos.x + cosf( a ) * d, 0.0f, m_pos.z + sinf( a ) * d };
                int     pr, pc;
                m_level.cellOf( p, pr, pc );
                if ( !m_level.walkable( pr, pc ) || m_level.cell( pr, pc ).m_kind == CellE::DOOR ) continue;
                p = m_level.centre( pr, pc );
                int n = 2 + m_level.m_area / 5;
                if ( m_level.word( "squad" ) == "drones" )
                {
                    // The Collegium sends drones, not men.
                    for ( int k = 0; k < n + 1; ++k )
                        m_summons.push_back( { FoeE::DRONE, Vector3Add( p, { ( rnd() - 0.5f ) * 2.0f, 1.8f,
                                                                             ( rnd() - 0.5f ) * 2.0f } ) } );
                    fire( "reinforce" );
                    ++m_squads;
                    break;
                }
                ++m_squads;
                for ( int k = 0; k < n; ++k )
                    m_summons.push_back(
                        { k == 0 ? FoeE::SHIELD : ( k % 2 ? FoeE::GUNNER : FoeE::BATON ),
                          Vector3Add( p, { ( rnd() - 0.5f ) * 1.5f, 0.0f, ( rnd() - 0.5f ) * 1.5f } ) } );
                fire( "reinforce" );
                break;
            }
        }
    }

    // People who show once their moment has come.
    for ( NpcState &n : m_npcs )
        if ( n.m_hidden )
        {
            auto after = m_level.m_npcAfter.find( m_level.m_npcs[n.m_def].m_id );
            if ( after == m_level.m_npcAfter.end() || !m_fired.count( after->second ) ) continue;
            n.m_hidden = false;
            // Placed by the level (a written one) or where the boss fell (a generated one).
            const Npc &def = m_level.m_npcs[n.m_def];
            if ( def.m_row < 0 )
            {
                n.m_pos = Vector3Add( m_bossAt, { 1.2f + 3.2f * m_appeared, 0.0f, 1.2f } );
                ++m_appeared;
                // On floor one can reach: the nearest open cell (a boss may fall over a shaft or by cover).
                int nr, nc, best = -1;
                m_level.cellOf( n.m_pos, nr, nc );
                for ( int d = 0; d <= 8 && best < 0; ++d )
                    for ( int dr = -d; dr <= d && best < 0; ++dr )
                        for ( int dc = -d; dc <= d && best < 0; ++dc )
                        {
                            int rr = nr + dr, cc = nc + dc;
                            if ( std::max( abs( dr ), abs( dc ) ) != d || !m_level.walkable( rr, cc ) ) continue;
                            CellE k = m_level.cell( rr, cc ).m_kind;
                            if ( k != CellE::FLOOR && k != CellE::GRATE && k != CellE::GLASS ) continue;
                            if ( m_level.cell( rr, cc ).m_height != 0.0f ) continue;
                            best = rr * m_level.cols() + cc;
                        }
                if ( best >= 0 ) n.m_pos = m_level.centre( best / m_level.cols(), best % m_level.cols() );
                n.m_pos.y = fmaxf( 0.0f, groundAt( n.m_pos ) );
                n.m_figure.m_pos = n.m_pos;
            }
            fire( "appear." + def.m_id );
        }

    // The act's end: the boss down, a call (two ships), seven seconds, then everything goes white.
    if ( m_level.m_whiteout == "collegium" && m_fired.count( "bossdead" ) )
    {
        fire( "collegiumcall" );
        m_collegiumT += dt;
        if ( m_collegiumT > 7.0f ) fire( m_level.m_whiteout );
    }
    if ( !m_level.m_whiteout.empty() && m_fired.count( m_level.m_whiteout ) && !m_talk )
    {
        m_whiteT += dt;
        // Once all is white, the act's film (once); the words come after it.
        if ( m_whiteT > 5.5f && !m_fired.count( "endfilm" ) )
        {
            m_fired.insert( "endfilm" );
            startFilm( m_level.word( "endfilm" ) );
        }
        if ( m_whiteT > 11.0f && !m_finished )
        {
            runEvent( m_level.m_endFlag );   // kept: the people of the next hub know the act is over
            m_finished = true;
        }
    }

    // Lightning in the clouds below: a flash deep down now and then.
    if ( m_level.m_below == "clouds" && rnd() < dt * 0.25f )
    {
        Vector3 at =
            Vector3Add( m_pos, { ( rnd() - 0.5f ) * 60.0f, -25.0f - rnd() * 20.0f, ( rnd() - 0.5f ) * 60.0f } );
        m_flashes.push_back( { at, { 60.0f, 60.0f, 80.0f }, 60.0f, 0.18f, 0.18f } );
        m_lightning = 0.25f;
    }
    m_lightning = fmaxf( 0.0f, m_lightning - dt );
}

void Game::poseElements( std::vector<Drawable> &out )
{
    Drawable d;
    d.m_spotShadow = d.m_sunShadow = false;
    // The colonies under the ice: slow pulses of green and blue light, each in its own rhythm; the dark sea floor.
    if ( m_level.m_ice )
    {
        Drawable floor;
        floor.m_mesh = m_deepMesh;
        floor.m_transform = MatrixIdentity();
        floor.m_surface = S_CAVERN;   // matte and nearly black: the lamps must not light the sea's floor
        if ( m_level.m_keys.count( "crust" ) )
        {
            // Under a peeled moon's crust its inside glows.
            float pulse = 0.85f + 0.15f * sinf( m_time * 0.9f );
            floor.m_surface = S_GLOW;
            floor.m_emissive = { 4.0f * pulse, 1.1f * pulse, 0.18f * pulse, 0.0f };
            out.push_back( floor );
            floor.m_emissive = { -1.0f, 0.0f, 0.0f, 0.0f };
            floor.m_surface = S_CAVERN;
        }
        else
            floor.m_emissive = { 0.0012f, 0.005f, 0.008f, 0.0f };
        floor.m_spotShadow = floor.m_sunShadow = false;
        out.push_back( floor );
        for ( const Vector4 &k : m_colonies )
        {
            float pulse = 0.55f + 0.45f * sinf( m_time * 0.6f + k.w );
            float size = 1.3f + fmodf( k.w * 37.0f, 1.5f );
            d.m_mesh = m_colonyMesh;
            d.m_surface = S_GLOW;
            d.m_transform = MatrixMultiply(
                MatrixMultiply( MatrixScale( size, size * 0.5f, size * 1.15f ), MatrixRotateY( k.w * 3.0f ) ),
                MatrixTranslate( k.x, k.y, k.z ) );
            d.m_emissive = { 0.03f * pulse, 0.36f * pulse, 0.32f * pulse, 0.0f };
            out.push_back( d );
            d.m_mesh = m_colonyNodes;
            d.m_emissive = { 0.8f * pulse, 6.0f * pulse, 4.6f * pulse, 0.0f };
            out.push_back( d );
        }
        // Cracks in panes that took a blast: dark lines across.
        for ( const auto &ice : m_iceHp )
        {
            if ( ice.second >= IceHp ) continue;
            Vector3 q = m_level.centre( ice.first / 1000, ice.first % 1000 );
            d.m_mesh = m_ring;
            d.m_surface = S_GLOW;
            d.m_transform = MatrixMultiply( MatrixScale( 1.2f, 1.0f, 1.2f ), MatrixTranslate( q.x, 0.03f, q.z ) );
            d.m_emissive = { 0.6f, 0.9f, 1.1f, 0.0f };
            out.push_back( d );
        }
    }
    // Balloons over the refinery.
    for ( const Vector4 &b : m_balloons )
    {
        // (They ride the storm: up and down, a little to and fro.)
        const float sway = m_time * 0.21f + b.w * 3.0f;
        Drawable    bd;
        bd.m_transform = MatrixMultiply(
            MatrixMultiply( MatrixScale( b.w, b.w, b.w ),
                            MatrixRotateXYZ( { 0.05f * sinf( sway ), b.w, 0.06f * cosf( sway * 0.8f ) } ) ),
            MatrixTranslate( b.x + 1.2f * sinf( sway * 0.7f ), b.y + 0.9f * sinf( sway * 1.3f ), b.z ) );
        bd.m_spotShadow = bd.m_sunShadow = false;
        bd.m_mesh = m_balloonMesh;
        bd.m_surface = S_CLOTH;
        out.push_back( bd );
        bd.m_mesh = m_balloonRopes;
        bd.m_surface = S_DARK;
        out.push_back( bd );
        bd.m_mesh = m_balloonLamps;
        bd.m_surface = S_GLOW;
        const float blink = 0.25f + 0.75f * powf( 0.5f + 0.5f * sinf( m_time * 1.7f + b.w * 9.0f ), 8.0f );
        bd.m_emissive = { 7.0f * blink, 1.2f * blink, 0.3f * blink, 0.0f };
        out.push_back( bd );
    }
    // The star's river: a great arc of glowing matter, far off and slow.
    if ( m_level.m_plasma )
        for ( int i = 0; i < 40; ++i )
        {
            float   t = i / 39.0f, a = -1.2f + 2.4f * t;
            Vector3 p = { m_pos.x + sinf( a ) * 700.0f, -120.0f + cosf( a * 1.3f ) * 260.0f,
                          m_pos.z - 600.0f + t * 50.0f };
            float   flow = 0.8f + 0.2f * sinf( m_time * 2.0f - i * 0.5f );
            d.m_mesh = m_plasmaMesh;
            d.m_surface = S_GLOW;
            d.m_transform = MatrixMultiply( MatrixScale( 45.0f, 30.0f, 45.0f ), MatrixTranslate( p.x, p.y, p.z ) );
            d.m_emissive = { 9.0f * flow, 4.0f * flow, 1.2f * flow, 0.0f };
            out.push_back( d );
        }
    // The wandering components: black, a seam of light round them.
    for ( const Mover &mv : m_movers )
    {
        Vector3  p = Vector3Lerp( mv.m_a, mv.m_b, mv.m_t );
        Drawable md;
        md.m_mesh = m_moverMesh;
        md.m_surface = S_DARK;
        md.m_transform = MatrixTranslate( p.x, 0.0f, p.z );
        out.push_back( md );
        md.m_mesh = m_moverSeam;
        md.m_surface = S_GLOW;
        float pulse = 0.6f + 0.4f * sinf( m_time * 0.7f + p.x );
        md.m_emissive = { 0.3f * pulse, 1.4f * pulse, 2.2f * pulse, 0.0f };
        md.m_spotShadow = md.m_sunShadow = false;
        out.push_back( md );
    }
    // Vents and coils.
    for ( const Geyser &g : m_geysers )
    {
        d.m_mesh = m_ventMesh;
        d.m_surface = S_ROCK;
        d.m_emissive = { -1.0f, 0.0f, 0.0f, 0.0f };
        d.m_transform = MatrixTranslate( g.m_pos.x, 0.0f, g.m_pos.z );
        out.push_back( d );
        if ( g.m_state == 0 ) continue;
        d.m_mesh = m_ring;
        d.m_surface = S_GLOW;
        d.m_transform = MatrixMultiply( MatrixScale( GeyserReach / 0.78f, 1.0f, GeyserReach / 0.78f ),
                                        MatrixTranslate( g.m_pos.x, 0.05f, g.m_pos.z ) );
        float w = g.m_state == 1 ? 0.6f + 0.4f * sinf( m_time * 25.0f ) : 1.0f;
        d.m_emissive = { 1.5f * w, 2.5f * w, 4.0f * w, 0.0f };
        out.push_back( d );
    }
    for ( const Vector3 &cp : m_coils )
    {
        Drawable cd;
        cd.m_mesh = m_coilMesh;
        cd.m_surface = S_METAL;
        cd.m_transform = MatrixTranslate( cp.x, 0.0f, cp.z );
        out.push_back( cd );
        cd.m_mesh = m_coilCore;
        cd.m_surface = S_GLOW;
        float hum = 0.75f + 0.25f * sinf( m_time * 9.0f + cp.x );
        cd.m_emissive = { 0.6f * hum, 1.6f * hum, 4.5f * hum, 0.0f };
        cd.m_spotShadow = cd.m_sunShadow = false;
        out.push_back( cd );
    }
}

void Game::drawSea( Gfx & ) {}

void Game::drawElementsHud( int w, int h, float s )
{
    auto text = [&]( const char *t, float x, float y, float size, Color col, bool centre )
    {
        Vector2 m = MeasureTextEx( m_font, t, size * s, 1.0f );
        Vector2 p = { centre ? x - m.x * 0.5f : x, y };
        DrawTextEx( m_font, t, { p.x + 2.0f * s, p.y + 2.0f * s }, size * s, 1.0f,
                    { 0, 0, 0, (unsigned char)( col.a * 0.8f ) } );
        DrawTextEx( m_font, t, p, size * s, 1.0f, col );
    };
    if ( !m_level.m_meter.empty() )
    {
        // The suit's warmth, dose or temperature over the hero's panel (red and blinking when it runs out).
        float x = 34.0f * s, y = h - 214.0f * s, bw = 266.0f * s;
        float f = Clamp( m_oxygen / m_oxygenMax, 0.0f, 1.0f );
        bool  low = f < 0.25f;
        Color full = m_level.m_meter == "dose"     ? Color{ 150, 230, 90, 255 }
                     : m_level.m_meter == "warmth" ? Color{ 255, 170, 80, 255 }
                     : m_meterHot                  ? Color{ 255, 120, 60, 255 }
                                                   : Color{ 120, 190, 255, 255 };
        Color c = low ? ( fmodf( m_time, 0.6f ) < 0.3f ? Color{ 255, 70, 60, 255 } : Color{ 140, 30, 25, 255 } ) : full;
        const char *name = m_level.m_meter == "dose"     ? "hud.dose"
                           : m_level.m_meter == "warmth" ? "hud.warmth"
                                                         : ( m_meterHot ? "hud.heat" : "hud.frost" );
        text( TextFormat( "%s  %s", tr( name ), m_metering ? "" : tr( "hud.safe" ) ), x, y - 24.0f * s, 18,
              { 235, 220, 200, 230 }, false );
        DrawRectangle( (int)x, (int)y, (int)bw, (int)( 9 * s ), { 30, 20, 15, 200 } );
        DrawRectangle( (int)x, (int)y, (int)( bw * f ), (int)( 9 * s ), c );
    }
    if ( m_gustState == 1 )
        text( tr( "hud.gustwarn" ), w * 0.5f, h * 0.16f, 34, { 230, 220, 190, 255 }, true );
    else if ( m_gustState == 2 )
        text( tr( "hud.gust" ), w * 0.5f, h * 0.16f, 34, { 255, 235, 190, 255 }, true );
    if ( m_level.m_pressure > 0.0f && !m_finished && m_level.m_whiteout == "collegium" )
    {
        int left = (int)m_clock;
        text( TextFormat( tr( "hud.clock" ), left / 60, left % 60 ), w * 0.5f, 92.0f * s, 22,
              m_clock > 0.0f ? Color{ 200, 220, 255, 220 } : Color{ 255, 90, 70, 255 }, true );
    }
    if ( m_lightning > 0.0f ) DrawRectangle( 0, 0, w, h, { 220, 225, 255, (unsigned char)( 120 * m_lightning ) } );
}

}   // namespace spaceopera
