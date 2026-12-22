/**
 * @file LevelShip.cpp
 * @brief   The larger things of a ship's rooms (sets/ship.txt): what one knows a room by from its door. The bridge's
 *          screens, its pilots' desk, plotting table and captain's place; the reactor, the algae tanks, the outer lock.
 * @details Pieces like those of Level::piece (LevelSets.cpp), in the same frame: x along the wall, z out into the room.
 *          The screens' pictures are drawn by tools/make_screens.py. Whoever works at a desk here looks north, towards
 *          -z: so one sees over their shoulder what they see.
 * @author  Rene Weller
 */
#include "Level.h"
#include "Rig.h"

#include <raymath.h>

#include <cmath>
#include <string>
#include <vector>

namespace spaceopera
{

bool Level::shipPiece( const std::string &name, unsigned v, unsigned h, Vector3 at, float yaw, DressKit &kit )
{
    const Vector3 F = { sinf( yaw ), 0.0f, cosf( yaw ) }, R = { F.z, 0.0f, -F.x }, U = { 0.0f, 1.0f, 0.0f };
    const Color   Steel = { 150, 154, 158, 255 }, Dark = { 50, 54, 60, 255 }, Iron = { 98, 102, 106, 255 };
    const Color   Hull = { 122, 132, 140, 255 }, Black = { 24, 25, 28, 255 }, Cushion = { 46, 52, 62, 255 };
    const Color   Orange = { 206, 104, 44, 255 }, Yellow = { 214, 166, 58, 255 };
    const Vector4 Red = { 5.0f, 0.4f, 0.2f, 0.0f }, Green = { 0.4f, 4.0f, 0.6f, 0.0f },
                  Amber = { 4.6f, 2.5f, 0.8f, 0.0f }, Cold = { 0.7f, 2.4f, 3.4f, 0.0f };

    auto P = [&]( float x, float y, float z )
    {
        return Vector3Add(
            at, Vector3Add( Vector3Scale( R, x ), Vector3Add( Vector3Scale( U, y ), Vector3Scale( F, z ) ) ) );
    };
    // A frame at a point, turned by `spin`, leaning by `lean` (positive: its top towards +z).
    auto M = [&]( float x, float y, float z, float spin = 0.0f, float lean = 0.0f )
    {
        const Vector3 f = { sinf( yaw + spin ), 0.0f, cosf( yaw + spin ) };
        const Matrix  m = frame( { f.z, 0.0f, -f.x }, U, f, P( x, y, z ) );
        return lean == 0.0f ? m : MatrixMultiply( MatrixRotateX( lean ), m );
    };
    auto lieZ = [&]( float x, float y, float z ) { return frame( R, F, Vector3Negate( U ), P( x, y, z ) ); };
    auto rnd = [&]( unsigned i )
    {
        unsigned q = ( h + 1u ) * 374761393u + i * 668265263u;
        q = ( q ^ ( q >> 13 ) ) * 1274126177u;
        return ( ( q ^ ( q >> 16 ) ) & 0xffffu ) / 65535.0f;
    };
    auto box = [&]( MeshBuilder &b, Color k, const Matrix &m, float hx, float hy, float hz )
    {
        b.m_color = k;
        b.box( m, { hx, hy, hz } );
    };
    auto soft = [&]( MeshBuilder &b, Color k, const Matrix &m, float hx, float hy, float hz, float round )
    {
        b.m_color = k;
        b.roundedBox( m, { hx, hy, hz }, round, 3 );
    };
    auto cyl = [&]( MeshBuilder &b, Color k, float x, float y, float z, float radius, float height, int sides = 16 )
    {
        b.m_color = k;
        b.cylinder( M( x, y, z ), radius, height, sides );
    };
    auto pipe = [&]( MeshBuilder &b, Color k, const std::vector<Vector3> &path, float radius )
    {
        std::vector<Vector3> world;
        for ( const Vector3 &q : path ) world.push_back( P( q.x, q.y, q.z ) );
        b.m_color = k;
        b.tube( world, std::vector<float>( path.size(), radius ), 8 );
    };
    // A piece of a level ring, from angle a0 to a1 (0: +x, a quarter turn: +z).
    auto arc = [&]( MeshBuilder &b, Color k, float x, float y, float z, float r, float a0, float a1, float thick )
    {
        std::vector<Vector3> path;
        const int            n = std::max( 3, (int)( fabsf( a1 - a0 ) * 5.0f ) );
        for ( int i = 0; i <= n; ++i )
        {
            const float a = a0 + ( a1 - a0 ) * i / n;
            path.push_back( { x + r * cosf( a ), y, z + r * sinf( a ) } );
        }
        pipe( b, k, path, thick );
    };
    auto glow = [&]( float x, float y, float z, Vector3 half, Vector4 colour )
    {
        const Vector3 world = { fabsf( R.x ) * half.x + fabsf( F.x ) * half.z, half.y,
                                fabsf( R.z ) * half.x + fabsf( F.z ) * half.z };
        kit.m_glows.push_back( { P( x, y, z ), world, colour } );
    };
    // A round column of light: boxes set through one another.
    auto column = [&]( float x, float y, float z, float r, float half, Vector4 colour )
    {
        for ( Vector2 q :
              { Vector2{ 0.96f, 0.36f }, Vector2{ 0.8f, 0.62f }, Vector2{ 0.62f, 0.8f }, Vector2{ 0.36f, 0.96f } } )
            glow( x, y, z, { r * q.x, half, r * q.y }, colour );
    };
    auto light = [&]( float x, float y, float z, const char *colour, float strength, float reach, float flicker = 0.0f )
    { m_lights.push_back( { P( x, y, z ), Vector3Scale( lampColour( colour ), strength ), reach, flicker } ); };
    auto block = [&]( float x, float z, float radius ) { m_props.push_back( { P( x, 0.0f, z ), radius } ); };
    // A picture on a frame's face: standing (its front is +z) or lying (its top, the upper edge away from +z).
    auto show = [&]( const std::string &what, const Matrix &m, float x, float hw, float hh, float lift, bool lies )
    {
        const float s[4][2] = { { -1, 1 }, { 1, 1 }, { 1, -1 }, { -1, -1 } };
        Vector3     corner[4];
        for ( int i = 0; i < 4; ++i )
        {
            const Vector3 q = lies ? Vector3{ x + s[i][0] * hw, lift, -s[i][1] * hh }
                                   : Vector3{ x + s[i][0] * hw, s[i][1] * hh, lift };
            corner[i] = Vector3Transform( q, m );
        }
        display( what, corner );
    };
    auto board = [&]( unsigned n ) { return "b" + std::to_string( 1 + n % 5 ); };
    // A couch one is strapped into, looking towards -z.
    auto seat = [&]( float x, float y, float z, float spin, float k )
    {
        const Matrix base = M( x, y, z, spin );
        auto         in = [&]( float px, float py, float pz, float lean = 0.0f )
        {
            return MatrixMultiply( MatrixMultiply( MatrixRotateX( lean ), MatrixTranslate( px * k, py * k, pz * k ) ),
                                   base );
        };
        kit.m_metal.m_color = Iron;
        kit.m_metal.cylinder( base, 0.24f * k, 0.05f * k, 16 );
        kit.m_metal.cylinder( base, 0.07f * k, 0.42f * k, 10 );
        soft( kit.m_enamel, Hull, in( 0.0f, 0.44f, 0.02f ), 0.3f * k, 0.05f * k, 0.3f * k, 0.04f * k );
        soft( kit.m_enamel, Hull, in( 0.0f, 0.95f, 0.36f, 0.2f ), 0.3f * k, 0.5f * k, 0.05f * k, 0.04f * k );
        soft( kit.m_cloth, Cushion, in( 0.0f, 0.53f, 0.0f ), 0.25f * k, 0.06f * k, 0.27f * k, 0.05f * k );
        soft( kit.m_cloth, Cushion, in( 0.0f, 0.92f, 0.28f, 0.2f ), 0.24f * k, 0.4f * k, 0.07f * k, 0.05f * k );
        soft( kit.m_cloth, Cushion, in( 0.0f, 1.42f, 0.4f, 0.2f ), 0.15f * k, 0.1f * k, 0.07f * k, 0.05f * k );
        box( kit.m_cloth, Orange, in( 0.0f, 0.95f, 0.417f, 0.2f ), 0.05f * k, 0.46f * k, 0.006f );
        for ( float s : { -1.0f, 1.0f } )
            soft( kit.m_metal, Dark, in( s * 0.34f, 0.72f, 0.0f ), 0.05f * k, 0.035f * k, 0.25f * k, 0.03f * k );
    };
    // A desk's stretch: its cabinet, its sloped top with one or two pictures.
    auto desk = [&]( float x, float z, float spin, float hw, unsigned first, int pictures )
    {
        soft( kit.m_enamel, Hull, M( x, 0.36f, z, spin ), hw, 0.36f, 0.26f, 0.04f );
        box( kit.m_metal, Dark, MatrixMultiply( MatrixTranslate( 0.0f, 0.0f, 0.27f ), M( x, 0.3f, z, spin ) ),
             hw * 0.94f, 0.22f, 0.006f );
        const Matrix top = M( x, 0.94f, z + 0.02f, spin, 0.62f );
        box( kit.m_metal, Dark, top, hw, 0.04f, 0.44f );
        const float each = ( hw - 0.05f ) / pictures;
        for ( int i = 0; i < pictures; ++i )
            show( board( first + i ), top, -hw + 0.05f + each * ( 2 * i + 1 ), each - 0.03f, 0.36f, 0.046f, true );
    };

    if ( name == "mainscreen" )
    {
        // The wall of screens the whole bridge looks at: the way ahead, the ship herself, the long scan.
        struct Panel
        {
            const char *m_what;
            float       m_x, m_z, m_spin, m_w, m_h;
        };
        for ( const Panel &p :
              { Panel{ "nav", 0.0f, 0.55f, 0.0f, 2.62f, 1.12f }, Panel{ "ship", -4.24f, 1.2f, 0.42f, 1.62f, 1.06f },
                Panel{ "scan", 4.24f, 1.2f, -0.42f, 1.62f, 1.06f } } )
        {
            const Matrix m = M( p.m_x, 1.78f, p.m_z, p.m_spin, -0.38f );
            box( kit.m_metal, Dark, m, p.m_w + 0.09f, p.m_h + 0.09f, 0.07f );
            for ( float s : { -1.0f, 1.0f } )
                box( kit.m_enamel, Hull, MatrixMultiply( MatrixTranslate( s * ( p.m_w + 0.05f ), 0.0f, 0.03f ), m ),
                     0.05f, p.m_h + 0.12f, 0.1f );
            show( p.m_what, m, 0.0f, p.m_w, p.m_h, 0.078f, false );
            soft( kit.m_enamel, Hull, M( p.m_x, 0.27f, p.m_z + 0.18f, p.m_spin ), p.m_w + 0.1f, 0.27f, 0.42f, 0.05f );
            light( p.m_x * 0.85f, 1.7f, p.m_z + 1.7f, "cold", 3.4f, 6.0f );
        }
        for ( int i = 0; i < 40; ++i )
        {
            const float x = -2.5f + i * 0.128f;
            glow( x, 0.56f, 1.02f, { 0.02f, 0.012f, 0.02f }, i % 7 == 0 ? Red : ( i % 3 ? Cold : Amber ) );
        }
        for ( int i = -5; i <= 5; ++i ) block( (float)i, abs( i ) > 2 ? 1.2f : 0.6f, 0.62f );
    }
    else if ( name == "pilots" )
    {
        // Two at one curved desk, pilot and co-pilot, the screens before them.
        for ( int i = -2; i <= 2; ++i )
        {
            const float a = i * 0.42f, x = 3.4f * sinf( a ), z = 2.35f - 3.4f * cosf( a );
            desk( x, z, -a, 0.74f, (unsigned)( i + 2 ), 1 );
            block( x, z, 0.6f );
        }
        for ( float s : { -1.0f, 1.0f } )
        {
            seat( s * 0.95f, 0.0f, 0.72f, 0.0f, 1.0f );
            block( s * 0.95f, 0.75f, 0.38f );
        }
        // Between them the levers for the thrust.
        soft( kit.m_enamel, Hull, M( 0.0f, 0.34f, 0.45f ), 0.2f, 0.34f, 0.4f, 0.05f );
        for ( float s : { -0.08f, 0.08f } )
        {
            pipe( kit.m_metal, Steel, { { s, 0.66f, 0.4f }, { s, 0.88f, 0.24f } }, 0.02f );
            soft( kit.m_cloth, Orange, M( s, 0.9f, 0.23f ), 0.045f, 0.04f, 0.04f, 0.03f );
        }
        // A line of light in the deck round them, as at the edge of a pool.
        for ( int i = 0; i <= 26; ++i )
        {
            const float a = 0.2f + ( PI - 0.4f ) * i / 26.0f;
            glow( 3.5f * cosf( a ), 0.012f, 1.55f * sinf( a ), { 0.07f, 0.006f, 0.03f }, Cold );
        }
        light( 0.0f, 1.7f, 0.3f, "cold", 3.4f, 5.4f );
    }
    else if ( name == "watch" )
    {
        // A watch-stander's place: two boards on the sloped desk, two over it, a couch.
        desk( 0.0f, 0.42f, 0.0f, 0.94f, v, 2 );
        const Matrix hood = M( 0.0f, 1.56f, 0.14f, 0.0f, -0.3f );
        box( kit.m_enamel, Hull, hood, 0.96f, 0.35f, 0.06f );
        for ( float s : { -1.0f, 1.0f } )
        {
            show( board( v + ( s < 0.0f ? 2 : 3 ) ), hood, s * 0.46f, 0.43f, 0.28f, 0.067f, false );
            box( kit.m_metal, Iron, M( s * 0.8f, 1.1f, 0.12f ), 0.04f, 0.2f, 0.04f );
        }
        seat( 0.0f, 0.0f, 1.28f, 0.0f, 0.95f );
        light( 0.0f, 1.6f, 1.0f, v % 3 == 1 ? "amber" : "cold", 1.5f, 3.2f );
        block( -0.45f, 0.4f, 0.5f );
        block( 0.45f, 0.4f, 0.5f );
        block( 0.0f, 1.3f, 0.34f );
    }
    else if ( name == "plot" )
    {
        // The plotting table: where everyone is, and over it the world they are falling towards.
        cyl( kit.m_metal, Dark, 0.0f, 0.0f, 0.0f, 1.1f, 0.62f, 32 );
        cyl( kit.m_enamel, Hull, 0.0f, 0.6f, 0.0f, 1.62f, 0.16f, 40 );
        for ( int i = 0; i < 6; ++i )
        {
            const float a = i * PI / 3.0f;
            box( kit.m_enamel, Hull, M( 1.15f * cosf( a ), 0.3f, 1.15f * sinf( a ), PI * 0.5f - a ), 0.09f, 0.3f,
                 0.2f );
        }
        show( "plot", M( 0.0f, 0.77f, 0.0f ), 0.0f, 1.5f, 1.5f, 0.002f, true );
        arc( kit.m_metal, Steel, 0.0f, 0.79f, 0.0f, 1.57f, 0.0f, 2.0f * PI, 0.035f );
        show( "holo", M( 0.0f, 1.78f, -0.25f, 0.0f, -0.85f ), 0.0f, 1.25f, 1.25f, 0.0f, false );
        light( 0.0f, 1.5f, 0.0f, "cold", 4.2f, 6.5f );
        block( 0.0f, 0.0f, 1.62f );
    }
    else if ( name == "captain" )
    {
        // The captain's place on its step: over the heads of all the others onto the screens, boards on both sides.
        cyl( kit.m_enamel, Hull, 0.0f, 0.0f, 0.0f, 1.94f, 0.13f, 44 );
        cyl( kit.m_metal, Dark, 0.0f, 0.13f, 0.0f, 1.62f, 0.14f, 44 );
        for ( int i = 0; i < 30; ++i )
        {
            const float a = i * 2.0f * PI / 30.0f;
            glow( 1.64f * cosf( a ), 0.19f, 1.64f * sinf( a ), { 0.045f, 0.02f, 0.045f }, Amber );
        }
        seat( 0.0f, 0.27f, 0.12f, 0.0f, 1.3f );
        for ( float s : { -1.0f, 1.0f } )
        {
            const Matrix top = M( s * 0.98f, 1.15f, -0.28f, -s * 0.5f, 0.55f );
            box( kit.m_metal, Iron, M( s * 0.98f, 0.66f, -0.28f, -s * 0.5f ), 0.07f, 0.42f, 0.07f );
            box( kit.m_metal, Dark, top, 0.42f, 0.035f, 0.32f );
            show( board( s < 0.0f ? 0u : 4u ), top, 0.0f, 0.39f, 0.27f, 0.04f, true );
        }
        // A rail behind, open to both sides.
        for ( float y : { 0.75f, 1.2f } ) arc( kit.m_metal, Steel, 0.0f, y, 0.0f, 1.5f, 0.75f, PI - 0.75f, 0.03f );
        for ( int i = 0; i < 4; ++i )
        {
            const float a = 0.75f + ( PI - 1.5f ) * i / 3.0f;
            cyl( kit.m_metal, Iron, 1.5f * cosf( a ), 0.27f, 1.5f * sinf( a ), 0.03f, 0.93f, 8 );
        }
        // The way to it from the door, marked in the deck.
        for ( int i = 0; i < 12; ++i )
            for ( float s : { -1.0f, 1.0f } )
                glow( s * 1.1f, 0.012f, 2.3f + i * 0.42f, { 0.03f, 0.006f, 0.1f }, Amber );
        light( 0.0f, 2.3f, -0.4f, "soft", 3.0f, 5.0f );
        light( 0.0f, 2.3f, 3.6f, "cold", 2.4f, 5.5f );
        block( 0.0f, 0.0f, 1.75f );
    }
    else if ( name == "airlock" )
    {
        // The outer lock: a round door as heavy as a safe's, its wheel, the lamps that say whether there is air.
        box( kit.m_metal, Iron, M( 0.0f, 1.55f, 0.06f ), 1.9f, 1.55f, 0.08f );
        kit.m_hazard.m_color = WHITE;
        kit.m_hazard.cylinder( lieZ( 0.0f, 1.5f, 0.1f ), 1.45f, 0.14f, 40 );
        kit.m_metal.m_color = Dark;
        kit.m_metal.cylinder( lieZ( 0.0f, 1.5f, 0.1f ), 1.24f, 0.17f, 40 );
        kit.m_metal.m_color = Steel;
        kit.m_metal.cylinder( lieZ( 0.0f, 1.5f, 0.1f ), 1.1f, 0.24f, 40 );
        for ( int i = 0; i < 3; ++i )
            box( kit.m_enamel, Hull, MatrixMultiply( MatrixRotateZ( i * PI / 3.0f ), M( 0.0f, 1.5f, 0.35f ) ), 1.02f,
                 0.07f, 0.04f );
        for ( int i = 0; i < 12; ++i )
        {
            const float a = i * PI / 6.0f;
            kit.m_metal.m_color = Iron;
            kit.m_metal.cylinder( lieZ( 1.17f * cosf( a ), 1.5f + 1.17f * sinf( a ), 0.2f ), 0.055f, 0.1f, 10 );
        }
        kit.m_enamel.m_color = Orange;
        kit.m_enamel.cylinder( lieZ( 0.0f, 1.5f, 0.34f ), 0.16f, 0.18f, 18 );
        std::vector<Vector3> wheel;
        for ( int i = 0; i <= 20; ++i )
            wheel.push_back( { 0.46f * cosf( i * PI / 10.0f ), 1.5f + 0.46f * sinf( i * PI / 10.0f ), 0.5f } );
        pipe( kit.m_enamel, Orange, wheel, 0.035f );
        for ( int i = 0; i < 3; ++i )
        {
            const float a = i * PI / 3.0f + 0.3f, x = 0.46f * cosf( a ), y = 0.46f * sinf( a );
            pipe( kit.m_enamel, Orange, { { -x, 1.5f - y, 0.5f }, { x, 1.5f + y, 0.5f } }, 0.025f );
        }
        for ( float s : { -1.0f, 1.0f } )
        {
            glow( s * 1.62f, 2.72f, 0.2f, { 0.12f, 0.12f, 0.08f }, Red );
            light( s * 1.6f, 2.5f, 0.9f, "red", 1.6f, 4.0f );
        }
        box( kit.m_metal, Dark, M( 1.68f, 1.3f, 0.18f ), 0.16f, 0.26f, 0.05f );
        glow( 1.68f, 1.42f, 0.24f, { 0.06f, 0.03f, 0.01f }, Green );
        glow( 1.68f, 1.26f, 0.24f, { 0.06f, 0.03f, 0.01f }, Red );
        box( kit.m_hazard, WHITE, M( 0.0f, 0.012f, 1.75f ), 1.9f, 0.006f, 0.13f );
        light( 0.0f, 2.4f, 1.8f, "white", 2.6f, 5.0f );
        for ( float x : { -1.3f, -0.45f, 0.45f, 1.3f } ) block( x, 0.2f, 0.45f );
    }
    else if ( name == "algae" )
    {
        // What the crew breathes: algae in four glass columns, lit through, the bubbles rising in them.
        for ( int i = 0; i < 4; ++i )
        {
            const float x = -1.5f + i;
            cyl( kit.m_enamel, Hull, x, 0.0f, 0.0f, 0.46f, 0.36f, 24 );
            column( x, 1.2f, 0.0f, 0.37f, 0.84f,
                    Vector4Scale( { 0.10f, 0.92f, 0.20f, 0.0f }, 0.8f + 0.5f * rnd( i ) ) );
            for ( int k = 0; k < 7; ++k )
                glow( x - 0.22f + 0.44f * rnd( 20 + i * 9 + k ), 0.55f + 1.3f * rnd( 60 + i * 9 + k ), 0.36f,
                      { 0.022f, 0.022f, 0.01f }, { 1.2f, 3.6f, 1.4f, 0.0f } );
            for ( int k = 0; k < 4; ++k )
            {
                const float a = PI * 0.25f + k * PI * 0.5f;
                pipe( kit.m_metal, Steel,
                      { { x + 0.41f * cosf( a ), 0.3f, 0.41f * sinf( a ) },
                        { x + 0.41f * cosf( a ), 2.1f, 0.41f * sinf( a ) } },
                      0.022f );
            }
            cyl( kit.m_enamel, Hull, x, 2.04f, 0.0f, 0.44f, 0.16f, 24 );
            pipe( kit.m_metal, Steel, { { x, 2.2f, 0.0f }, { x, 2.42f, 0.0f } }, 0.07f );
            block( x, 0.0f, 0.5f );
        }
        pipe( kit.m_enamel, Hull, { { -1.9f, 2.45f, 0.0f }, { 1.9f, 2.45f, 0.0f } }, 0.1f );
        for ( float s : { -1.0f, 1.0f } ) light( s * 0.7f, 1.3f, 1.3f * s, "green", 3.0f, 5.5f );
    }
    else if ( name == "reactor" )
    {
        // The heart of the engine room: a column of hot light in its cage, magnets round it, a rail to keep off.
        cyl( kit.m_metal, Dark, 0.0f, 0.0f, 0.0f, 1.95f, 0.2f, 44 );
        cyl( kit.m_enamel, Hull, 0.0f, 0.2f, 0.0f, 1.2f, 0.3f, 36 );
        column( 0.0f, 1.5f, 0.0f, 0.6f, 1.02f, { 5.2f, 2.5f, 0.75f, 0.0f } );
        for ( float y : { 0.62f, 1.18f, 1.76f, 2.34f } )
            arc( kit.m_metal, Steel, 0.0f, y, 0.0f, 0.9f, 0.0f, 2.0f * PI, 0.075f );
        for ( int i = 0; i < 8; ++i )
        {
            const float a = i * PI * 0.25f + PI * 0.125f, c = cosf( a ), s = sinf( a );
            pipe( kit.m_metal, Iron, { { 0.98f * c, 0.4f, 0.98f * s }, { 0.98f * c, 2.5f, 0.98f * s } }, 0.045f );
            soft( kit.m_enamel, i % 2 ? Orange : Hull, M( 1.48f * c, 0.62f, 1.48f * s, PI * 0.5f - a ), 0.26f, 0.42f,
                  0.24f, 0.06f );
            glow( 1.48f * c, 1.055f, 1.48f * s, { 0.09f, 0.012f, 0.09f }, Amber );
        }
        cyl( kit.m_enamel, Hull, 0.0f, 2.48f, 0.0f, 1.08f, 0.2f, 36 );
        cyl( kit.m_metal, Dark, 0.0f, 2.68f, 0.0f, 0.62f, 0.12f, 28 );
        for ( int i = 0; i < 24; ++i )
        {
            // (Seen from above it is its lid one sees: the light comes out round it.)
            const float q = i * PI / 12.0f;
            glow( 0.78f * cosf( q ), 2.69f, 0.78f * sinf( q ), { 0.075f, 0.02f, 0.075f }, { 5.2f, 2.5f, 0.75f, 0.0f } );
        }
        for ( int i = 0; i < 4; ++i )
        {
            const float a = i * PI * 0.5f + PI * 0.25f, c = cosf( a ), s = sinf( a );
            pipe( kit.m_metal, Steel,
                  { { 0.9f * c, 2.58f, 0.9f * s },
                    { 1.5f * c, 2.56f, 1.5f * s },
                    { 1.84f * c, 2.3f, 1.84f * s },
                    { 1.9f * c, 1.8f, 1.9f * s },
                    { 1.9f * c, 0.1f, 1.9f * s } },
                  0.12f );
            // The rail, open where one steps up to it.
            const float a0 = i * PI * 0.5f + 0.28f, a1 = ( i + 1 ) * PI * 0.5f - 0.28f;
            for ( float y : { 0.55f, 1.02f } ) arc( kit.m_enamel, Yellow, 0.0f, y, 0.0f, 2.62f, a0, a1, 0.035f );
            for ( int k = 0; k < 3; ++k )
            {
                const float q = a0 + ( a1 - a0 ) * k / 2.0f;
                cyl( kit.m_enamel, Yellow, 2.62f * cosf( q ), 0.0f, 2.62f * sinf( q ), 0.035f, 1.04f, 8 );
                box( kit.m_hazard, WHITE, M( 2.3f * cosf( q ), 0.012f, 2.3f * sinf( q ), PI * 0.5f - q ), 0.42f, 0.006f,
                     0.1f );
            }
        }
        light( 0.0f, 2.0f, 1.7f, "fire", 3.4f, 8.0f );
        light( 0.0f, 2.0f, -1.7f, "amber", 5.0f, 8.0f );
        block( 0.0f, 0.0f, 2.5f );
    }
    else if ( name == "gantry" )
    {
        // The crane that swings the cans from hold to hold, one of them on its hooks.
        for ( float x : { -2.5f, 2.5f } )
            for ( float z : { -1.5f, 1.5f } )
            {
                box( kit.m_enamel, Yellow, M( x, 1.5f, z ), 0.12f, 1.5f, 0.12f );
                box( kit.m_hazard, WHITE, M( x, 0.35f, z ), 0.17f, 0.35f, 0.17f );
                block( x, z, 0.32f );
            }
        for ( float z : { -1.5f, 1.5f } ) box( kit.m_enamel, Yellow, M( 0.0f, 3.0f, z ), 2.7f, 0.13f, 0.11f );
        for ( float x : { -2.5f, 2.5f } ) box( kit.m_enamel, Yellow, M( x, 2.95f, 0.0f ), 0.1f, 0.1f, 1.5f );
        box( kit.m_enamel, Hull, M( 0.0f, 3.02f, 0.0f ), 0.42f, 0.16f, 1.6f );
        soft( kit.m_enamel, Orange, M( 0.0f, 3.05f, 0.0f ), 0.36f, 0.22f, 0.36f, 0.06f );
        for ( float x : { -1.05f, 1.05f } )
            for ( float z : { -0.6f, 0.6f } )
                pipe( kit.m_metal, Black, { { x * 0.35f, 2.9f, z * 0.4f }, { x, 1.9f, z } }, 0.022f );
        piece( "can", v, h, P( 0.0f, 0.42f, -1.1f ), yaw, kit );
        for ( float x : { -2.0f, 2.0f } ) box( kit.m_hazard, WHITE, M( x, 0.012f, 0.0f ), 0.1f, 0.006f, 1.5f );
        light( 0.0f, 2.6f, 1.9f, "white", 3.0f, 6.0f );
    }
    else if ( name == "robotarm" )
    {
        // The workshop's arm at its bench, welding at something that has to fly again tomorrow.
        soft( kit.m_enamel, Hull, M( 0.5f, 0.42f, 1.0f ), 1.0f, 0.42f, 0.5f, 0.04f );
        box( kit.m_metal, Steel, M( 0.5f, 0.87f, 1.0f ), 1.08f, 0.03f, 0.56f );
        cyl( kit.m_metal, Dark, -1.15f, 0.0f, 0.75f, 0.4f, 0.16f, 24 );
        cyl( kit.m_enamel, Orange, -1.15f, 0.16f, 0.75f, 0.29f, 0.5f, 22 );
        const Vector3 joint[4] = {
            { -1.15f, 0.78f, 0.75f }, { -0.72f, 1.98f, 0.8f }, { 0.28f, 1.62f, 0.98f }, { 0.36f, 1.18f, 1.0f }
        };
        for ( int i = 0; i < 3; ++i )
        {
            pipe( kit.m_enamel, Orange, { joint[i], joint[i + 1] }, 0.13f - 0.03f * i );
            kit.m_metal.m_color = Dark;
            kit.m_metal.blob( M( joint[i].x, joint[i].y, joint[i].z ),
                              { 0.2f - 0.035f * i, 0.2f - 0.035f * i, 0.2f - 0.035f * i }, 0.0f, h, 10 );
        }
        soft( kit.m_metal, Iron, M( 0.42f, 1.0f, 1.0f, 0.25f ), 0.42f, 0.1f, 0.2f, 0.05f );
        cyl( kit.m_metal, Dark, 0.95f, 0.9f, 1.12f, 0.16f, 0.2f, 18 );
        glow( 0.36f, 1.13f, 1.0f, { 0.035f, 0.035f, 0.035f }, { 6.0f, 9.0f, 12.0f, 0.0f } );
        light( 0.4f, 1.5f, 1.3f, "cold", 3.4f, 4.6f, 0.8f );
        block( -1.1f, 0.75f, 0.45f );
        block( 0.05f, 1.0f, 0.62f );
        block( 0.95f, 1.0f, 0.62f );
    }
    else if ( name == "manifest" )
    {
        // The office's board: three thousand on it, who is sold in amber.
        const Matrix m = M( 0.0f, 1.72f, 0.26f, 0.0f, -0.24f );
        box( kit.m_metal, Dark, m, 1.62f, 0.86f, 0.06f );
        show( "cargo", m, 0.0f, 1.54f, 0.78f, 0.067f, false );
        soft( kit.m_enamel, Hull, M( 0.0f, 0.4f, 0.3f ), 1.6f, 0.4f, 0.26f, 0.04f );
        light( 0.0f, 1.7f, 1.3f, "cold", 2.2f, 4.2f );
        block( -0.9f, 0.3f, 0.5f );
        block( 0.0f, 0.3f, 0.5f );
        block( 0.9f, 0.3f, 0.5f );
    }
    else if ( name == "counter" )
    {
        // Where one signs for a load: a long counter, a board on it, papers, a chair behind.
        soft( kit.m_enamel, Hull, M( 0.0f, 0.48f, 0.2f ), 1.6f, 0.48f, 0.3f, 0.04f );
        box( kit.m_metal, Steel, M( 0.0f, 0.98f, 0.2f ), 1.68f, 0.03f, 0.38f );
        box( kit.m_cloth, Orange, M( 0.0f, 0.62f, 0.503f ), 1.5f, 0.06f, 0.006f );
        const Matrix top = M( -0.75f, 1.16f, 0.12f, PI, 0.75f );
        box( kit.m_metal, Dark, top, 0.42f, 0.025f, 0.28f );
        const Matrix front = M( 0.85f, 1.16f, 0.12f, 0.0f, 0.75f );
        box( kit.m_metal, Dark, front, 0.42f, 0.025f, 0.28f );
        show( board( v + 1 ), front, 0.0f, 0.39f, 0.25f, 0.03f, true );
        for ( int i = 0; i < 4; ++i )
            box( kit.m_cloth, { 218, 214, 200, 255 },
                 M( -0.1f + 0.18f * rnd( i ), 1.018f + i * 0.006f, 0.22f, rnd( i + 5 ) - 0.5f ), 0.11f, 0.003f, 0.15f );
        seat( -0.3f, 0.0f, -0.62f, PI, 0.9f );
        light( 0.0f, 1.9f, 0.3f, "soft", 2.0f, 3.8f );
        for ( float x : { -1.1f, 0.0f, 1.1f } ) block( x, 0.2f, 0.6f );
        block( -0.3f, -0.6f, 0.32f );
    }
    else if ( name == "camwall" )
    {
        // The guards' eyes: six cameras on the wall, a desk under them.
        const Matrix m = M( 0.0f, 1.95f, 0.26f, 0.0f, -0.28f );
        box( kit.m_metal, Dark, m, 1.62f, 0.88f, 0.06f );
        show( "cams", m, 0.0f, 1.52f, 0.8f, 0.067f, false );
        desk( 0.0f, 0.75f, 0.0f, 1.5f, 1u, 3 );
        seat( 0.0f, 0.0f, 1.62f, 0.0f, 0.95f );
        light( 0.0f, 1.8f, 1.5f, "cold", 2.0f, 4.4f );
        for ( float x : { -1.0f, 0.0f, 1.0f } ) block( x, 0.7f, 0.58f );
        block( 0.0f, 1.65f, 0.34f );
    }
    else if ( name == "brig" )
    {
        // A cell: bars on three sides, a bunk behind them, the lock shut.
        const float W = 1.75f, D = 2.9f;
        for ( int i = 0; i <= 17; ++i )
        {
            const float x = -W + i * 2.0f * W / 17.0f;
            cyl( kit.m_metal, Steel, x, 0.0f, D, 0.026f, 2.3f, 6 );
        }
        for ( float s : { -1.0f, 1.0f } )
        {
            for ( int i = 0; i < 14; ++i ) cyl( kit.m_metal, Steel, s * W, 0.0f, 0.15f + i * 0.205f, 0.026f, 2.3f, 6 );
            for ( float y : { 0.05f, 1.15f, 2.3f } )
                box( kit.m_metal, Iron, M( s * W, y, D * 0.5f ), 0.045f, 0.045f, D * 0.5f );
            box( kit.m_metal, Iron, M( s * W, 1.18f, D ), 0.07f, 1.18f, 0.07f );
            box( kit.m_metal, Iron, M( 0.3f + s * 0.52f, 1.15f, D ), 0.05f, 1.15f, 0.05f );
        }
        for ( float y : { 0.05f, 1.15f, 2.3f } ) box( kit.m_metal, Iron, M( 0.0f, y, D ), W, 0.045f, 0.045f );
        box( kit.m_metal, Dark, M( 0.98f, 1.15f, D + 0.03f ), 0.14f, 0.2f, 0.08f );
        glow( 0.98f, 1.24f, D + 0.12f, { 0.05f, 0.03f, 0.01f }, Red );
        box( kit.m_metal, Iron, M( -0.4f, 0.44f, 0.55f ), 1.05f, 0.04f, 0.42f );
        soft( kit.m_cloth, { 128, 122, 108, 255 }, M( -0.4f, 0.54f, 0.55f ), 1.0f, 0.07f, 0.38f, 0.05f );
        soft( kit.m_cloth, { 88, 96, 104, 255 }, M( -0.05f, 0.62f, 0.56f, 0.12f ), 0.6f, 0.06f, 0.36f, 0.05f );
        cyl( kit.m_enamel, Hull, 1.25f, 0.0f, 0.5f, 0.22f, 0.42f, 16 );
        light( 0.0f, 2.1f, 1.6f, "white", 1.6f, 3.6f );
        block( 0.0f, 1.0f, 1.8f );
        block( 0.0f, 1.55f, 1.8f );
    }
    else if ( name == "optable" )
    {
        // The operating table under its lamp, an arch that looks through whoever lies on it, a monitor.
        const Color White = { 206, 212, 214, 255 };
        soft( kit.m_enamel, Hull, M( 0.0f, 0.36f, 0.0f ), 0.26f, 0.36f, 0.42f, 0.06f );
        soft( kit.m_enamel, White, M( 0.0f, 0.8f, 0.0f ), 0.46f, 0.06f, 1.02f, 0.05f );
        soft( kit.m_cloth, { 92, 140, 146, 255 }, M( 0.0f, 0.9f, 0.05f ), 0.4f, 0.06f, 0.9f, 0.05f );
        soft( kit.m_cloth, White, M( 0.0f, 0.99f, -0.72f ), 0.25f, 0.05f, 0.16f, 0.05f );
        std::vector<Vector3> arch;
        for ( int i = 0; i <= 12; ++i )
        {
            const float a = PI * i / 12.0f;
            arch.push_back( { 0.78f * cosf( a ), 0.62f + 0.82f * sinf( a ), 0.35f } );
            if ( i > 1 && i < 11 )
                glow( 0.78f * cosf( a ), 0.62f + 0.82f * sinf( a ), 0.45f, { 0.045f, 0.03f, 0.02f },
                      { 0.6f, 3.4f, 3.0f, 0.0f } );
        }
        pipe( kit.m_enamel, White, arch, 0.09f );
        cyl( kit.m_metal, Iron, -1.35f, 0.0f, -0.9f, 0.2f, 0.06f, 18 );
        pipe( kit.m_enamel, White,
              { { -1.35f, 0.0f, -0.9f }, { -1.35f, 2.2f, -0.9f }, { -1.0f, 2.42f, -0.8f }, { -0.45f, 2.3f, -0.62f } },
              0.045f );
        kit.m_enamel.m_color = White;
        kit.m_enamel.cylinder( M( -0.4f, 2.1f, -0.6f, 0.0f, 0.35f ), 0.44f, 0.1f, 28 );
        for ( int i = 0; i < 6; ++i )
        {
            const float a = i * PI / 3.0f;
            glow( -0.4f + 0.27f * cosf( a ), 2.085f, -0.6f + 0.27f * sinf( a ), { 0.06f, 0.012f, 0.06f },
                  { 7.0f, 7.6f, 8.0f, 0.0f } );
        }
        const Matrix m = M( 1.3f, 1.5f, -0.75f, -0.45f, -0.3f );
        cyl( kit.m_metal, Iron, 1.3f, 0.0f, -0.8f, 0.035f, 1.4f, 8 );
        cyl( kit.m_metal, Iron, 1.3f, 0.0f, -0.8f, 0.24f, 0.05f, 16 );
        box( kit.m_metal, Dark, m, 0.5f, 0.35f, 0.04f );
        show( "med", m, 0.0f, 0.46f, 0.31f, 0.046f, false );
        box( kit.m_metal, Steel, M( 1.3f, 0.78f, 0.55f ), 0.28f, 0.02f, 0.4f );
        for ( float x : { 1.06f, 1.54f } )
            for ( float z : { 0.2f, 0.9f } ) cyl( kit.m_metal, Iron, x, 0.0f, z, 0.018f, 0.78f, 6 );
        for ( int i = 0; i < 5; ++i )
            box( kit.m_metal, Steel, M( 1.14f + i * 0.075f, 0.81f, 0.5f, 0.1f * ( i % 3 ) ), 0.01f, 0.006f, 0.12f );
        light( -0.1f, 1.9f, 0.3f, "white", 4.0f, 5.0f );
        block( 0.0f, -0.55f, 0.55f );
        block( 0.0f, 0.5f, 0.6f );
        block( 1.3f, -0.75f, 0.32f );
        block( 1.3f, 0.55f, 0.42f );
        block( -1.35f, -0.9f, 0.25f );
    }
    else if ( name == "range" )
    {
        // The galley's stove in the middle: hot plates, pots, something chopped on a board.
        soft( kit.m_enamel, Hull, M( 0.0f, 0.44f, 0.0f ), 1.45f, 0.44f, 0.55f, 0.04f );
        box( kit.m_metal, Steel, M( 0.0f, 0.9f, 0.0f ), 1.5f, 0.03f, 0.6f );
        for ( int i = 0; i < 6; ++i )
        {
            const float x = -1.1f + ( i % 3 ) * 0.56f, z = i < 3 ? -0.27f : 0.27f;
            cyl( kit.m_metal, Black, x, 0.925f, z, 0.21f, 0.014f, 24 );
            if ( i == 1 || i == 3 || i == 5 )
            {
                cyl( kit.m_enamel, i == 3 ? Orange : Steel, x, 0.95f, z, 0.17f, 0.24f, 22 );
                cyl( kit.m_cloth, i == 1 ? Color{ 176, 92, 44, 255 } : Color{ 196, 168, 92, 255 }, x, 1.15f, z, 0.155f,
                     0.045f, 20 );
            }
            else
                for ( float r : { 0.07f, 0.14f } )
                    for ( int k = 0; k < 10; ++k )
                        glow( x + r * cosf( k * PI / 5.0f ), 0.944f, z + r * sinf( k * PI / 5.0f ),
                              { 0.02f, 0.006f, 0.02f }, { 5.0f, 1.1f, 0.2f, 0.0f } );
        }
        soft( kit.m_cloth, { 206, 200, 184, 255 }, M( 0.92f, 0.945f, 0.05f, 0.1f ), 0.32f, 0.018f, 0.22f, 0.015f );
        for ( int i = 0; i < 9; ++i )
        {
            kit.m_cloth.m_color = i % 3 ? Color{ 108, 156, 66, 255 } : Color{ 206, 92, 40, 255 };
            kit.m_cloth.blob( M( 0.7f + 0.44f * rnd( i ), 0.985f, -0.08f + 0.28f * rnd( i + 12 ) ),
                              { 0.045f, 0.035f, 0.045f }, 0.2f, h + i, 5 );
        }
        light( -0.5f, 1.8f, 0.7f, "amber", 2.8f, 4.6f );
        light( 0.8f, 1.8f, -0.7f, "soft", 2.0f, 4.0f );
        for ( float x : { -0.95f, 0.0f, 0.95f } ) block( x, 0.0f, 0.66f );
    }
    else if ( name == "planter" )
    {
        // Something green in the ring: a trough, a lamp over it that is kinder than the ship's.
        soft( kit.m_enamel, Hull, M( 0.0f, 0.24f, 0.32f ), 0.92f, 0.24f, 0.26f, 0.05f );
        box( kit.m_rock, { 70, 56, 44, 255 }, M( 0.0f, 0.47f, 0.32f ), 0.84f, 0.02f, 0.19f );
        for ( int i = 0; i < 9; ++i )
        {
            const float x = -0.74f + i * 0.185f, q = rnd( i );
            kit.m_cloth.m_color = q > 0.6f ? Color{ 112, 156, 74, 255 } : Color{ 70, 124, 62, 255 };
            kit.m_cloth.blob( M( x, 0.6f + 0.14f * q, 0.28f + 0.1f * rnd( i + 20 ) ),
                              { 0.15f, 0.16f + 0.2f * q, 0.15f }, 0.4f, h + i * 7, 6 );
        }
        box( kit.m_metal, Dark, M( 0.0f, 1.86f, 0.24f ), 0.8f, 0.03f, 0.08f );
        glow( 0.0f, 1.825f, 0.24f, { 0.74f, 0.01f, 0.05f }, { 4.4f, 3.6f, 3.2f, 0.0f } );
        light( 0.0f, 1.6f, 0.7f, "soft", 1.8f, 3.2f );
        block( -0.45f, 0.32f, 0.45f );
        block( 0.45f, 0.32f, 0.45f );
    }
    else
        return false;
    for ( MeshBuilder *b : { &kit.m_metal, &kit.m_enamel, &kit.m_cloth, &kit.m_rock, &kit.m_hazard } )
        b->m_color = WHITE;
    return true;
}

}   // namespace spaceopera
