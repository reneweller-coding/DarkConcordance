/**
 * @file LevelShip.cpp
 * @brief   The larger things of a ship's rooms (sets/ship.txt): what one knows a room by from its door. The bridge's
 *          screens, its pilots' desk, plotting table and captain's place; the reactor, the algae tanks, the outer lock.
 * @details Built with a piece's frame (LevelPieces.h). The screens' pictures are drawn by tools/make_screens.py. Whoever
 *          works at a desk here looks north, towards -z: so one sees over their shoulder what they see.
 * @author  Rene Weller
 */
#include "LevelPieces.h"

namespace spaceopera
{

void Level::PieceFrame::seat( float x, float y, float z, float spin, float k )
{
    const Matrix base = place( x, y, z, spin );
    auto         in = [&]( float px, float py, float pz, float lean = 0.0f )
    {
        return MatrixMultiply( MatrixMultiply( MatrixRotateX( lean ), MatrixTranslate( px * k, py * k, pz * k ) ),
                               base );
    };
    m_kit.m_metal.m_color = Iron;
    m_kit.m_metal.cylinder( base, 0.24f * k, 0.05f * k, 16 );
    m_kit.m_metal.cylinder( base, 0.07f * k, 0.42f * k, 10 );
    soft( m_kit.m_enamel, Hull, in( 0.0f, 0.44f, 0.02f ), 0.3f * k, 0.05f * k, 0.3f * k, 0.04f * k );
    soft( m_kit.m_enamel, Hull, in( 0.0f, 0.95f, 0.36f, 0.2f ), 0.3f * k, 0.5f * k, 0.05f * k, 0.04f * k );
    soft( m_kit.m_cloth, Cushion, in( 0.0f, 0.53f, 0.0f ), 0.25f * k, 0.06f * k, 0.27f * k, 0.05f * k );
    soft( m_kit.m_cloth, Cushion, in( 0.0f, 0.92f, 0.28f, 0.2f ), 0.24f * k, 0.4f * k, 0.07f * k, 0.05f * k );
    soft( m_kit.m_cloth, Cushion, in( 0.0f, 1.42f, 0.4f, 0.2f ), 0.15f * k, 0.1f * k, 0.07f * k, 0.05f * k );
    box( m_kit.m_cloth, Orange, in( 0.0f, 0.95f, 0.417f, 0.2f ), 0.05f * k, 0.46f * k, 0.006f );
    for ( float s : { -1.0f, 1.0f } )
        soft( m_kit.m_metal, Dark, in( s * 0.34f, 0.72f, 0.0f ), 0.05f * k, 0.035f * k, 0.25f * k, 0.03f * k );
}

void Level::PieceFrame::desk( float x, float z, float spin, float hw, unsigned first, int pictures )
{
    soft( m_kit.m_enamel, Hull, place( x, 0.36f, z, spin ), hw, 0.36f, 0.26f, 0.04f );
    box( m_kit.m_metal, Dark, MatrixMultiply( MatrixTranslate( 0.0f, 0.0f, 0.27f ), place( x, 0.3f, z, spin ) ),
         hw * 0.94f, 0.22f, 0.006f );
    const Matrix top = place( x, 0.94f, z + 0.02f, spin, 0.62f );
    box( m_kit.m_metal, Dark, top, hw, 0.04f, 0.44f );
    const float each = ( hw - 0.05f ) / pictures;
    for ( int i = 0; i < pictures; ++i )
        show( board( first + i ), top, -hw + 0.05f + each * ( 2 * i + 1 ), each - 0.03f, 0.36f, 0.046f, true );
}

void Level::PieceFrame::someone( Color coat, float x, float y, float z, float spin, bool sit )
{
    extra( sit ? Extra::PoseE::SIT : Extra::PoseE::STAND, coat, place( x, y, z, spin ) );
}

bool Level::PieceFrame::ship( const std::string &name, unsigned v )
{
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
            const Matrix m = place( p.m_x, 1.78f, p.m_z, p.m_spin, -0.38f );
            box( m_kit.m_metal, Dark, m, p.m_w + 0.09f, p.m_h + 0.09f, 0.07f );
            for ( float s : { -1.0f, 1.0f } )
                box( m_kit.m_enamel, Hull, MatrixMultiply( MatrixTranslate( s * ( p.m_w + 0.05f ), 0.0f, 0.03f ), m ),
                     0.05f, p.m_h + 0.12f, 0.1f );
            show( p.m_what, m, 0.0f, p.m_w, p.m_h, 0.078f, false );
            soft( m_kit.m_enamel, Hull, place( p.m_x, 0.27f, p.m_z + 0.18f, p.m_spin ), p.m_w + 0.1f, 0.27f, 0.42f,
                  0.05f );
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
        soft( m_kit.m_enamel, Hull, place( 0.0f, 0.34f, 0.45f ), 0.2f, 0.34f, 0.4f, 0.05f );
        for ( float s : { -0.08f, 0.08f } )
        {
            pipe( m_kit.m_metal, Steel, { { s, 0.66f, 0.4f }, { s, 0.88f, 0.24f } }, 0.02f );
            soft( m_kit.m_cloth, Orange, place( s, 0.9f, 0.23f ), 0.045f, 0.04f, 0.04f, 0.03f );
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
        const Matrix hood = place( 0.0f, 1.56f, 0.14f, 0.0f, -0.3f );
        box( m_kit.m_enamel, Hull, hood, 0.96f, 0.35f, 0.06f );
        for ( float s : { -1.0f, 1.0f } )
        {
            show( board( v + ( s < 0.0f ? 2 : 3 ) ), hood, s * 0.46f, 0.43f, 0.28f, 0.067f, false );
            box( m_kit.m_metal, Iron, place( s * 0.8f, 1.1f, 0.12f ), 0.04f, 0.2f, 0.04f );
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
        cyl( m_kit.m_metal, Dark, 0.0f, 0.0f, 0.0f, 1.1f, 0.62f, 32 );
        cyl( m_kit.m_enamel, Hull, 0.0f, 0.6f, 0.0f, 1.62f, 0.16f, 40 );
        for ( int i = 0; i < 6; ++i )
        {
            const float a = i * PI / 3.0f;
            box( m_kit.m_enamel, Hull, place( 1.15f * cosf( a ), 0.3f, 1.15f * sinf( a ), PI * 0.5f - a ), 0.09f, 0.3f,
                 0.2f );
        }
        show( "plot", place( 0.0f, 0.77f, 0.0f ), 0.0f, 1.5f, 1.5f, 0.002f, true );
        arc( m_kit.m_metal, Steel, 0.0f, 0.79f, 0.0f, 1.57f, 0.0f, 2.0f * PI, 0.035f );
        show( "holo", place( 0.0f, 1.78f, -0.25f, 0.0f, -0.85f ), 0.0f, 1.25f, 1.25f, 0.0f, false );
        light( 0.0f, 1.5f, 0.0f, "cold", 4.2f, 6.5f );
        block( 0.0f, 0.0f, 1.62f );
    }
    else if ( name == "captain" )
    {
        // The captain's place on its step: over the heads of all the others onto the screens, boards on both sides.
        cyl( m_kit.m_enamel, Hull, 0.0f, 0.0f, 0.0f, 1.94f, 0.13f, 44 );
        cyl( m_kit.m_metal, Dark, 0.0f, 0.13f, 0.0f, 1.62f, 0.14f, 44 );
        for ( int i = 0; i < 30; ++i )
        {
            const float a = i * 2.0f * PI / 30.0f;
            glow( 1.64f * cosf( a ), 0.19f, 1.64f * sinf( a ), { 0.045f, 0.02f, 0.045f }, Amber );
        }
        seat( 0.0f, 0.27f, 0.12f, 0.0f, 1.3f );
        for ( float s : { -1.0f, 1.0f } )
        {
            const Matrix top = place( s * 0.98f, 1.15f, -0.28f, -s * 0.5f, 0.55f );
            box( m_kit.m_metal, Iron, place( s * 0.98f, 0.66f, -0.28f, -s * 0.5f ), 0.07f, 0.42f, 0.07f );
            box( m_kit.m_metal, Dark, top, 0.42f, 0.035f, 0.32f );
            show( board( s < 0.0f ? 0u : 4u ), top, 0.0f, 0.39f, 0.27f, 0.04f, true );
        }
        // A rail behind, open to both sides.
        for ( float y : { 0.75f, 1.2f } ) arc( m_kit.m_metal, Steel, 0.0f, y, 0.0f, 1.5f, 0.75f, PI - 0.75f, 0.03f );
        for ( int i = 0; i < 4; ++i )
        {
            const float a = 0.75f + ( PI - 1.5f ) * i / 3.0f;
            cyl( m_kit.m_metal, Iron, 1.5f * cosf( a ), 0.27f, 1.5f * sinf( a ), 0.03f, 0.93f, 8 );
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
        box( m_kit.m_metal, Iron, place( 0.0f, 1.55f, 0.06f ), 1.9f, 1.55f, 0.08f );
        m_kit.m_hazard.m_color = WHITE;
        m_kit.m_hazard.cylinder( lieZ( 0.0f, 1.5f, 0.1f ), 1.45f, 0.14f, 40 );
        m_kit.m_metal.m_color = Dark;
        m_kit.m_metal.cylinder( lieZ( 0.0f, 1.5f, 0.1f ), 1.24f, 0.17f, 40 );
        m_kit.m_metal.m_color = Steel;
        m_kit.m_metal.cylinder( lieZ( 0.0f, 1.5f, 0.1f ), 1.1f, 0.24f, 40 );
        for ( int i = 0; i < 3; ++i )
            box( m_kit.m_enamel, Hull, MatrixMultiply( MatrixRotateZ( i * PI / 3.0f ), place( 0.0f, 1.5f, 0.35f ) ),
                 1.02f, 0.07f, 0.04f );
        for ( int i = 0; i < 12; ++i )
        {
            const float a = i * PI / 6.0f;
            m_kit.m_metal.m_color = Iron;
            m_kit.m_metal.cylinder( lieZ( 1.17f * cosf( a ), 1.5f + 1.17f * sinf( a ), 0.2f ), 0.055f, 0.1f, 10 );
        }
        m_kit.m_enamel.m_color = Orange;
        m_kit.m_enamel.cylinder( lieZ( 0.0f, 1.5f, 0.34f ), 0.16f, 0.18f, 18 );
        std::vector<Vector3> wheel;
        for ( int i = 0; i <= 20; ++i )
            wheel.push_back( { 0.46f * cosf( i * PI / 10.0f ), 1.5f + 0.46f * sinf( i * PI / 10.0f ), 0.5f } );
        pipe( m_kit.m_enamel, Orange, wheel, 0.035f );
        for ( int i = 0; i < 3; ++i )
        {
            const float a = i * PI / 3.0f + 0.3f, x = 0.46f * cosf( a ), y = 0.46f * sinf( a );
            pipe( m_kit.m_enamel, Orange, { { -x, 1.5f - y, 0.5f }, { x, 1.5f + y, 0.5f } }, 0.025f );
        }
        for ( float s : { -1.0f, 1.0f } )
        {
            glow( s * 1.62f, 2.72f, 0.2f, { 0.12f, 0.12f, 0.08f }, Red );
            light( s * 1.6f, 2.5f, 0.9f, "red", 1.6f, 4.0f );
        }
        box( m_kit.m_metal, Dark, place( 1.68f, 1.3f, 0.18f ), 0.16f, 0.26f, 0.05f );
        glow( 1.68f, 1.42f, 0.24f, { 0.06f, 0.03f, 0.01f }, Green );
        glow( 1.68f, 1.26f, 0.24f, { 0.06f, 0.03f, 0.01f }, Red );
        box( m_kit.m_hazard, WHITE, place( 0.0f, 0.012f, 1.75f ), 1.9f, 0.006f, 0.13f );
        light( 0.0f, 2.4f, 1.8f, "white", 2.6f, 5.0f );
        for ( float x : { -1.3f, -0.45f, 0.45f, 1.3f } ) block( x, 0.2f, 0.45f );
    }
    else if ( name == "algae" )
    {
        // What the crew breathes: algae in four glass columns, lit through, the bubbles rising in them.
        for ( int i = 0; i < 4; ++i )
        {
            const float x = -1.5f + i;
            cyl( m_kit.m_enamel, Hull, x, 0.0f, 0.0f, 0.46f, 0.36f, 24 );
            column( x, 1.2f, 0.0f, 0.37f, 0.84f,
                    Vector4Scale( { 0.10f, 0.92f, 0.20f, 0.0f }, 0.8f + 0.5f * rnd( i ) ) );
            for ( int k = 0; k < 7; ++k )
                glow( x - 0.22f + 0.44f * rnd( 20 + i * 9 + k ), 0.55f + 1.3f * rnd( 60 + i * 9 + k ), 0.36f,
                      { 0.022f, 0.022f, 0.01f }, { 1.2f, 3.6f, 1.4f, 0.0f } );
            for ( int k = 0; k < 4; ++k )
            {
                const float a = PI * 0.25f + k * PI * 0.5f;
                pipe( m_kit.m_metal, Steel,
                      { { x + 0.41f * cosf( a ), 0.3f, 0.41f * sinf( a ) },
                        { x + 0.41f * cosf( a ), 2.1f, 0.41f * sinf( a ) } },
                      0.022f );
            }
            cyl( m_kit.m_enamel, Hull, x, 2.04f, 0.0f, 0.44f, 0.16f, 24 );
            pipe( m_kit.m_metal, Steel, { { x, 2.2f, 0.0f }, { x, 2.42f, 0.0f } }, 0.07f );
            block( x, 0.0f, 0.5f );
        }
        pipe( m_kit.m_enamel, Hull, { { -1.9f, 2.45f, 0.0f }, { 1.9f, 2.45f, 0.0f } }, 0.1f );
        for ( float s : { -1.0f, 1.0f } ) light( s * 0.7f, 1.3f, 1.3f * s, "green", 3.0f, 5.5f );
    }
    else if ( name == "reactor" )
    {
        // The heart of the engine room: a column of hot light in its cage, magnets round it, a rail to keep off.
        cyl( m_kit.m_metal, Dark, 0.0f, 0.0f, 0.0f, 1.95f, 0.2f, 44 );
        cyl( m_kit.m_enamel, Hull, 0.0f, 0.2f, 0.0f, 1.2f, 0.3f, 36 );
        column( 0.0f, 1.5f, 0.0f, 0.6f, 1.02f, { 5.2f, 2.5f, 0.75f, 0.0f } );
        for ( float y : { 0.62f, 1.18f, 1.76f, 2.34f } )
            arc( m_kit.m_metal, Steel, 0.0f, y, 0.0f, 0.9f, 0.0f, 2.0f * PI, 0.075f );
        for ( int i = 0; i < 8; ++i )
        {
            const float a = i * PI * 0.25f + PI * 0.125f, c = cosf( a ), s = sinf( a );
            pipe( m_kit.m_metal, Iron, { { 0.98f * c, 0.4f, 0.98f * s }, { 0.98f * c, 2.5f, 0.98f * s } }, 0.045f );
            soft( m_kit.m_enamel, i % 2 ? Orange : Hull, place( 1.48f * c, 0.62f, 1.48f * s, PI * 0.5f - a ), 0.26f,
                  0.42f, 0.24f, 0.06f );
            glow( 1.48f * c, 1.055f, 1.48f * s, { 0.09f, 0.012f, 0.09f }, Amber );
        }
        cyl( m_kit.m_enamel, Hull, 0.0f, 2.48f, 0.0f, 1.08f, 0.2f, 36 );
        cyl( m_kit.m_metal, Dark, 0.0f, 2.68f, 0.0f, 0.62f, 0.12f, 28 );
        for ( int i = 0; i < 24; ++i )
        {
            // (Seen from above it is its lid one sees: the light comes out round it.)
            const float q = i * PI / 12.0f;
            glow( 0.78f * cosf( q ), 2.69f, 0.78f * sinf( q ), { 0.075f, 0.02f, 0.075f }, { 5.2f, 2.5f, 0.75f, 0.0f } );
        }
        for ( int i = 0; i < 4; ++i )
        {
            const float a = i * PI * 0.5f + PI * 0.25f, c = cosf( a ), s = sinf( a );
            pipe( m_kit.m_metal, Steel,
                  { { 0.9f * c, 2.58f, 0.9f * s },
                    { 1.5f * c, 2.56f, 1.5f * s },
                    { 1.84f * c, 2.3f, 1.84f * s },
                    { 1.9f * c, 1.8f, 1.9f * s },
                    { 1.9f * c, 0.1f, 1.9f * s } },
                  0.12f );
            // The rail, open where one steps up to it.
            const float a0 = i * PI * 0.5f + 0.28f, a1 = ( i + 1 ) * PI * 0.5f - 0.28f;
            for ( float y : { 0.55f, 1.02f } ) arc( m_kit.m_enamel, Yellow, 0.0f, y, 0.0f, 2.62f, a0, a1, 0.035f );
            for ( int k = 0; k < 3; ++k )
            {
                const float q = a0 + ( a1 - a0 ) * k / 2.0f;
                cyl( m_kit.m_enamel, Yellow, 2.62f * cosf( q ), 0.0f, 2.62f * sinf( q ), 0.035f, 1.04f, 8 );
                box( m_kit.m_hazard, WHITE, place( 2.3f * cosf( q ), 0.012f, 2.3f * sinf( q ), PI * 0.5f - q ), 0.42f,
                     0.006f, 0.1f );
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
                box( m_kit.m_enamel, Yellow, place( x, 1.5f, z ), 0.12f, 1.5f, 0.12f );
                box( m_kit.m_hazard, WHITE, place( x, 0.35f, z ), 0.17f, 0.35f, 0.17f );
                block( x, z, 0.32f );
            }
        for ( float z : { -1.5f, 1.5f } ) box( m_kit.m_enamel, Yellow, place( 0.0f, 3.0f, z ), 2.7f, 0.13f, 0.11f );
        for ( float x : { -2.5f, 2.5f } ) box( m_kit.m_enamel, Yellow, place( x, 2.95f, 0.0f ), 0.1f, 0.1f, 1.5f );
        box( m_kit.m_enamel, Hull, place( 0.0f, 3.02f, 0.0f ), 0.42f, 0.16f, 1.6f );
        soft( m_kit.m_enamel, Orange, place( 0.0f, 3.05f, 0.0f ), 0.36f, 0.22f, 0.36f, 0.06f );
        for ( float x : { -1.05f, 1.05f } )
            for ( float z : { -0.6f, 0.6f } )
                pipe( m_kit.m_metal, Black, { { x * 0.35f, 2.9f, z * 0.4f }, { x, 1.9f, z } }, 0.022f );
        m_level.piece( "can", v, m_seed, spot( 0.0f, 0.42f, -1.1f ), m_yaw, m_kit );
        for ( float x : { -2.0f, 2.0f } ) box( m_kit.m_hazard, WHITE, place( x, 0.012f, 0.0f ), 0.1f, 0.006f, 1.5f );
        light( 0.0f, 2.6f, 1.9f, "white", 3.0f, 6.0f );
    }
    else if ( name == "robotarm" )
    {
        // The workshop's arm at its bench, welding at something that has to fly again tomorrow.
        soft( m_kit.m_enamel, Hull, place( 0.5f, 0.42f, 1.0f ), 1.0f, 0.42f, 0.5f, 0.04f );
        box( m_kit.m_metal, Steel, place( 0.5f, 0.87f, 1.0f ), 1.08f, 0.03f, 0.56f );
        cyl( m_kit.m_metal, Dark, -1.15f, 0.0f, 0.75f, 0.4f, 0.16f, 24 );
        cyl( m_kit.m_enamel, Orange, -1.15f, 0.16f, 0.75f, 0.29f, 0.5f, 22 );
        const Vector3 joint[4] = {
            { -1.15f, 0.78f, 0.75f }, { -0.72f, 1.98f, 0.8f }, { 0.28f, 1.62f, 0.98f }, { 0.36f, 1.18f, 1.0f }
        };
        for ( int i = 0; i < 3; ++i )
        {
            pipe( m_kit.m_enamel, Orange, { joint[i], joint[i + 1] }, 0.13f - 0.03f * i );
            m_kit.m_metal.m_color = Dark;
            m_kit.m_metal.blob( place( joint[i].x, joint[i].y, joint[i].z ),
                                { 0.2f - 0.035f * i, 0.2f - 0.035f * i, 0.2f - 0.035f * i }, 0.0f, m_seed, 10 );
        }
        soft( m_kit.m_metal, Iron, place( 0.42f, 1.0f, 1.0f, 0.25f ), 0.42f, 0.1f, 0.2f, 0.05f );
        cyl( m_kit.m_metal, Dark, 0.95f, 0.9f, 1.12f, 0.16f, 0.2f, 18 );
        glow( 0.36f, 1.13f, 1.0f, { 0.035f, 0.035f, 0.035f }, { 6.0f, 9.0f, 12.0f, 0.0f } );
        light( 0.4f, 1.5f, 1.3f, "cold", 3.4f, 4.6f, 0.8f );
        block( -1.1f, 0.75f, 0.45f );
        block( 0.05f, 1.0f, 0.62f );
        block( 0.95f, 1.0f, 0.62f );
    }
    else if ( name == "manifest" )
    {
        // The office's board: three thousand on it, who is sold in amber.
        const Matrix m = place( 0.0f, 1.72f, 0.26f, 0.0f, -0.24f );
        box( m_kit.m_metal, Dark, m, 1.62f, 0.86f, 0.06f );
        show( "cargo", m, 0.0f, 1.54f, 0.78f, 0.067f, false );
        soft( m_kit.m_enamel, Hull, place( 0.0f, 0.4f, 0.3f ), 1.6f, 0.4f, 0.26f, 0.04f );
        light( 0.0f, 1.7f, 1.3f, "cold", 2.2f, 4.2f );
        block( -0.9f, 0.3f, 0.5f );
        block( 0.0f, 0.3f, 0.5f );
        block( 0.9f, 0.3f, 0.5f );
    }
    else if ( name == "counter" )
    {
        // Where one signs for a load: a long counter, a board on it, papers, a chair behind.
        soft( m_kit.m_enamel, Hull, place( 0.0f, 0.48f, 0.2f ), 1.6f, 0.48f, 0.3f, 0.04f );
        box( m_kit.m_metal, Steel, place( 0.0f, 0.98f, 0.2f ), 1.68f, 0.03f, 0.38f );
        box( m_kit.m_cloth, Orange, place( 0.0f, 0.62f, 0.503f ), 1.5f, 0.06f, 0.006f );
        const Matrix top = place( -0.75f, 1.16f, 0.12f, PI, 0.75f );
        box( m_kit.m_metal, Dark, top, 0.42f, 0.025f, 0.28f );
        const Matrix front = place( 0.85f, 1.16f, 0.12f, 0.0f, 0.75f );
        box( m_kit.m_metal, Dark, front, 0.42f, 0.025f, 0.28f );
        show( board( v + 1 ), front, 0.0f, 0.39f, 0.25f, 0.03f, true );
        for ( int i = 0; i < 4; ++i )
            box( m_kit.m_cloth, { 218, 214, 200, 255 },
                 place( -0.1f + 0.18f * rnd( i ), 1.018f + i * 0.006f, 0.22f, rnd( i + 5 ) - 0.5f ), 0.11f, 0.003f,
                 0.15f );
        seat( -0.3f, 0.0f, -0.62f, PI, 0.9f );
        light( 0.0f, 1.9f, 0.3f, "soft", 2.0f, 3.8f );
        for ( float x : { -1.1f, 0.0f, 1.1f } ) block( x, 0.2f, 0.6f );
        block( -0.3f, -0.6f, 0.32f );
    }
    else if ( name == "camwall" )
    {
        // The guards' eyes: six cameras on the wall, a desk under them.
        const Matrix m = place( 0.0f, 1.95f, 0.26f, 0.0f, -0.28f );
        box( m_kit.m_metal, Dark, m, 1.62f, 0.88f, 0.06f );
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
            cyl( m_kit.m_metal, Steel, x, 0.0f, D, 0.026f, 2.3f, 6 );
        }
        for ( float s : { -1.0f, 1.0f } )
        {
            for ( int i = 0; i < 14; ++i )
                cyl( m_kit.m_metal, Steel, s * W, 0.0f, 0.15f + i * 0.205f, 0.026f, 2.3f, 6 );
            for ( float y : { 0.05f, 1.15f, 2.3f } )
                box( m_kit.m_metal, Iron, place( s * W, y, D * 0.5f ), 0.045f, 0.045f, D * 0.5f );
            box( m_kit.m_metal, Iron, place( s * W, 1.18f, D ), 0.07f, 1.18f, 0.07f );
            box( m_kit.m_metal, Iron, place( 0.3f + s * 0.52f, 1.15f, D ), 0.05f, 1.15f, 0.05f );
        }
        for ( float y : { 0.05f, 1.15f, 2.3f } ) box( m_kit.m_metal, Iron, place( 0.0f, y, D ), W, 0.045f, 0.045f );
        box( m_kit.m_metal, Dark, place( 0.98f, 1.15f, D + 0.03f ), 0.14f, 0.2f, 0.08f );
        glow( 0.98f, 1.24f, D + 0.12f, { 0.05f, 0.03f, 0.01f }, Red );
        box( m_kit.m_metal, Iron, place( -0.4f, 0.44f, 0.55f ), 1.05f, 0.04f, 0.42f );
        soft( m_kit.m_cloth, { 128, 122, 108, 255 }, place( -0.4f, 0.54f, 0.55f ), 1.0f, 0.07f, 0.38f, 0.05f );
        soft( m_kit.m_cloth, { 88, 96, 104, 255 }, place( -0.05f, 0.62f, 0.56f, 0.12f ), 0.6f, 0.06f, 0.36f, 0.05f );
        cyl( m_kit.m_enamel, Hull, 1.25f, 0.0f, 0.5f, 0.22f, 0.42f, 16 );
        light( 0.0f, 2.1f, 1.6f, "white", 1.6f, 3.6f );
        block( 0.0f, 1.0f, 1.8f );
        block( 0.0f, 1.55f, 1.8f );
    }
    else if ( name == "optable" )
    {
        // The operating table under its lamp, an arch that looks through whoever lies on it, a monitor.
        const Color White = { 206, 212, 214, 255 };
        soft( m_kit.m_enamel, Hull, place( 0.0f, 0.36f, 0.0f ), 0.26f, 0.36f, 0.42f, 0.06f );
        soft( m_kit.m_enamel, White, place( 0.0f, 0.8f, 0.0f ), 0.46f, 0.06f, 1.02f, 0.05f );
        soft( m_kit.m_cloth, { 92, 140, 146, 255 }, place( 0.0f, 0.9f, 0.05f ), 0.4f, 0.06f, 0.9f, 0.05f );
        soft( m_kit.m_cloth, White, place( 0.0f, 0.99f, -0.72f ), 0.25f, 0.05f, 0.16f, 0.05f );
        std::vector<Vector3> arch;
        for ( int i = 0; i <= 12; ++i )
        {
            const float a = PI * i / 12.0f;
            arch.push_back( { 0.78f * cosf( a ), 0.62f + 0.82f * sinf( a ), 0.35f } );
            if ( i > 1 && i < 11 )
                glow( 0.78f * cosf( a ), 0.62f + 0.82f * sinf( a ), 0.45f, { 0.045f, 0.03f, 0.02f },
                      { 0.6f, 3.4f, 3.0f, 0.0f } );
        }
        pipe( m_kit.m_enamel, White, arch, 0.09f );
        cyl( m_kit.m_metal, Iron, -1.35f, 0.0f, -0.9f, 0.2f, 0.06f, 18 );
        pipe( m_kit.m_enamel, White,
              { { -1.35f, 0.0f, -0.9f }, { -1.35f, 2.2f, -0.9f }, { -1.0f, 2.42f, -0.8f }, { -0.45f, 2.3f, -0.62f } },
              0.045f );
        m_kit.m_enamel.m_color = White;
        m_kit.m_enamel.cylinder( place( -0.4f, 2.1f, -0.6f, 0.0f, 0.35f ), 0.44f, 0.1f, 28 );
        for ( int i = 0; i < 6; ++i )
        {
            const float a = i * PI / 3.0f;
            glow( -0.4f + 0.27f * cosf( a ), 2.085f, -0.6f + 0.27f * sinf( a ), { 0.06f, 0.012f, 0.06f },
                  { 7.0f, 7.6f, 8.0f, 0.0f } );
        }
        const Matrix m = place( 1.3f, 1.5f, -0.75f, -0.45f, -0.3f );
        cyl( m_kit.m_metal, Iron, 1.3f, 0.0f, -0.8f, 0.035f, 1.4f, 8 );
        cyl( m_kit.m_metal, Iron, 1.3f, 0.0f, -0.8f, 0.24f, 0.05f, 16 );
        box( m_kit.m_metal, Dark, m, 0.5f, 0.35f, 0.04f );
        show( "med", m, 0.0f, 0.46f, 0.31f, 0.046f, false );
        box( m_kit.m_metal, Steel, place( 1.3f, 0.78f, 0.55f ), 0.28f, 0.02f, 0.4f );
        for ( float x : { 1.06f, 1.54f } )
            for ( float z : { 0.2f, 0.9f } ) cyl( m_kit.m_metal, Iron, x, 0.0f, z, 0.018f, 0.78f, 6 );
        for ( int i = 0; i < 5; ++i )
            box( m_kit.m_metal, Steel, place( 1.14f + i * 0.075f, 0.81f, 0.5f, 0.1f * ( i % 3 ) ), 0.01f, 0.006f,
                 0.12f );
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
        soft( m_kit.m_enamel, Hull, place( 0.0f, 0.44f, 0.0f ), 1.45f, 0.44f, 0.55f, 0.04f );
        box( m_kit.m_metal, Steel, place( 0.0f, 0.9f, 0.0f ), 1.5f, 0.03f, 0.6f );
        for ( int i = 0; i < 6; ++i )
        {
            const float x = -1.1f + ( i % 3 ) * 0.56f, z = i < 3 ? -0.27f : 0.27f;
            cyl( m_kit.m_metal, Black, x, 0.925f, z, 0.21f, 0.014f, 24 );
            if ( i == 1 || i == 3 || i == 5 )
            {
                cyl( m_kit.m_enamel, i == 3 ? Orange : Steel, x, 0.95f, z, 0.17f, 0.24f, 22 );
                cyl( m_kit.m_cloth, i == 1 ? Color{ 176, 92, 44, 255 } : Color{ 196, 168, 92, 255 }, x, 1.15f, z,
                     0.155f, 0.045f, 20 );
            }
            else
                for ( float r : { 0.07f, 0.14f } )
                    for ( int k = 0; k < 10; ++k )
                        glow( x + r * cosf( k * PI / 5.0f ), 0.944f, z + r * sinf( k * PI / 5.0f ),
                              { 0.02f, 0.006f, 0.02f }, { 5.0f, 1.1f, 0.2f, 0.0f } );
        }
        soft( m_kit.m_cloth, { 206, 200, 184, 255 }, place( 0.92f, 0.945f, 0.05f, 0.1f ), 0.32f, 0.018f, 0.22f,
              0.015f );
        for ( int i = 0; i < 9; ++i )
        {
            m_kit.m_cloth.m_color = i % 3 ? Color{ 108, 156, 66, 255 } : Color{ 206, 92, 40, 255 };
            m_kit.m_cloth.blob( place( 0.7f + 0.44f * rnd( i ), 0.985f, -0.08f + 0.28f * rnd( i + 12 ) ),
                                { 0.045f, 0.035f, 0.045f }, 0.2f, m_seed + i, 5 );
        }
        light( -0.5f, 1.8f, 0.7f, "amber", 2.8f, 4.6f );
        light( 0.8f, 1.8f, -0.7f, "soft", 2.0f, 4.0f );
        for ( float x : { -0.95f, 0.0f, 0.95f } ) block( x, 0.0f, 0.66f );
    }
    else if ( name == "planter" )
    {
        // Something green in the ring: a trough, a lamp over it that is kinder than the ship's.
        soft( m_kit.m_enamel, Hull, place( 0.0f, 0.24f, 0.32f ), 0.92f, 0.24f, 0.26f, 0.05f );
        box( m_kit.m_rock, { 70, 56, 44, 255 }, place( 0.0f, 0.47f, 0.32f ), 0.84f, 0.02f, 0.19f );
        for ( int i = 0; i < 9; ++i )
        {
            const float x = -0.74f + i * 0.185f, q = rnd( i );
            m_kit.m_cloth.m_color = q > 0.6f ? Color{ 112, 156, 74, 255 } : Color{ 70, 124, 62, 255 };
            m_kit.m_cloth.blob( place( x, 0.6f + 0.14f * q, 0.28f + 0.1f * rnd( i + 20 ) ),
                                { 0.15f, 0.16f + 0.2f * q, 0.15f }, 0.4f, m_seed + i * 7, 6 );
        }
        box( m_kit.m_metal, Dark, place( 0.0f, 1.86f, 0.24f ), 0.8f, 0.03f, 0.08f );
        glow( 0.0f, 1.825f, 0.24f, { 0.74f, 0.01f, 0.05f }, { 4.4f, 3.6f, 3.2f, 0.0f } );
        light( 0.0f, 1.6f, 0.7f, "soft", 1.8f, 3.2f );
        block( -0.45f, 0.32f, 0.45f );
        block( 0.45f, 0.32f, 0.45f );
    }
    else if ( name == "cabindoor" )
    {
        // Somebody's front door on a corridor: a sliding hatch in its frame with a number and a name, the lamp that
        // says whether they are in, and what they keep before it (1: shoes, 2: a child's drawings, 3: a pot of green).
        const Color leaf = v % 4 == 1   ? Color{ 118, 138, 140, 255 }
                           : v % 4 == 2 ? Color{ 156, 132, 92, 255 }
                           : v % 4 == 3 ? Color{ 104, 128, 108, 255 }
                                        : Color{ 134, 122, 116, 255 };
        box( m_kit.m_metal, Dark, place( 0.0f, 1.08f, 0.03f ), 0.6f, 1.08f, 0.03f );
        for ( float x : { -0.6f, 0.6f } ) soft( m_kit.m_metal, Iron, place( x, 1.1f, 0.07f ), 0.07f, 1.12f, 0.07f, 0.03f );
        soft( m_kit.m_metal, Iron, place( 0.0f, 2.2f, 0.09f ), 0.72f, 0.09f, 0.1f, 0.03f );
        soft( m_kit.m_metal, Steel, place( 0.0f, 0.04f, 0.12f ), 0.6f, 0.04f, 0.13f, 0.02f );
        soft( m_kit.m_enamel, leaf, place( 0.0f, 1.09f, 0.07f ), 0.52f, 1.0f, 0.03f, 0.03f );
        for ( float y : { 0.62f, 1.62f } ) soft( m_kit.m_enamel, leaf, place( 0.0f, y, 0.1f ), 0.4f, 0.36f, 0.015f, 0.03f );
        soft( m_kit.m_metal, Steel, place( 0.4f, 1.1f, 0.13f ), 0.035f, 0.13f, 0.025f, 0.02f );
        box( m_kit.m_enamel, { 222, 220, 208, 255 }, place( -0.1f, 1.76f, 0.119f ), 0.16f, 0.1f, 0.004f );
        for ( int i = 0; i < 3; ++i )
            box( m_kit.m_metal, Black, place( -0.2f + i * 0.1f, 1.76f, 0.124f ), 0.012f + 0.02f * rnd( i ), 0.055f, 0.003f );
        box( m_kit.m_metal, { 206, 168, 84, 255 }, place( 0.86f, 1.42f, 0.03f ), 0.12f, 0.05f, 0.01f );
        glow( 0.86f, 1.24f, 0.045f, { 0.03f, 0.03f, 0.01f }, rnd( 7 ) > 0.4f ? Green : Red );
        glow( 0.0f, 2.105f, 0.13f, { 0.34f, 0.01f, 0.03f }, { 3.4f, 2.5f, 1.6f, 0.0f } );
        light( 0.0f, 1.95f, 0.45f, "soft", 1.1f, 2.4f );
        if ( v % 4 == 1 )
            for ( int i = 0; i < 4; ++i )
                soft( m_kit.m_cloth, i < 2 ? Color{ 92, 60, 44, 255 } : Color{ 58, 66, 84, 255 },
                      place( -0.98f + 0.13f * i + ( i > 1 ? 0.07f : 0.0f ), 0.07f, 0.24f, 0.1f * ( rnd( i ) - 0.5f ) ),
                      0.05f, 0.06f, 0.14f, 0.035f );
        else if ( v % 4 == 2 )
            for ( int i = 0; i < 5; ++i )
            {
                const float x = -0.3f + 0.3f * ( i % 3 ), y = 0.62f + 0.34f * ( i / 3 ) + 0.05f * rnd( i );
                box( m_kit.m_cloth, { 232, 226, 206, 255 }, place( x, y, 0.12f ), 0.12f, 0.09f, 0.003f );
                box( m_kit.m_cloth,
                     i % 3 == 0   ? Color{ 214, 92, 60, 255 }
                     : i % 3 == 1 ? Color{ 70, 120, 176, 255 }
                                  : Color{ 226, 178, 62, 255 },
                     place( x + 0.03f, y - 0.01f, 0.124f ), 0.05f, 0.04f, 0.003f );
            }
        else if ( v % 4 == 3 )
        {
            soft( m_kit.m_enamel, Hull, place( -0.92f, 0.16f, 0.22f ), 0.15f, 0.16f, 0.15f, 0.05f );
            for ( int i = 0; i < 5; ++i )
            {
                m_kit.m_cloth.m_color = i % 2 ? Color{ 84, 138, 74, 255 } : Color{ 112, 156, 74, 255 };
                m_kit.m_cloth.blob( place( -1.0f + 0.05f * i, 0.42f + 0.1f * rnd( i ), 0.18f + 0.08f * rnd( i + 9 ) ),
                                    { 0.1f, 0.16f, 0.1f }, 0.4f, m_seed + i * 7, 6 );
            }
        }
    }
    else if ( name == "officedoor" )
    {
        // An office's door on a corridor: a pane of frosted glass, lit where somebody works late (even variants), its
        // plate, a lamp for "free" or "engaged", a slot for papers.
        const bool lit = v % 2 == 0;
        for ( float x : { -0.62f, 0.62f } ) box( m_kit.m_metal, Steel, place( x, 1.1f, 0.05f ), 0.045f, 1.1f, 0.05f );
        box( m_kit.m_metal, Steel, place( 0.0f, 2.22f, 0.05f ), 0.665f, 0.045f, 0.05f );
        soft( m_kit.m_enamel, { 176, 182, 182, 255 }, place( 0.0f, 0.52f, 0.05f ), 0.57f, 0.5f, 0.03f, 0.02f );
        box( m_kit.m_enamel, { 196, 210, 212, 255 }, place( 0.0f, 1.6f, 0.04f ), 0.56f, 0.55f, 0.012f );
        if ( lit ) glow( 0.0f, 1.6f, 0.056f, { 0.5f, 0.5f, 0.004f }, { 1.05f, 0.92f, 0.7f, 0.0f } );
        for ( float y : { 1.04f, 2.16f } ) box( m_kit.m_metal, Steel, place( 0.0f, y, 0.06f ), 0.57f, 0.025f, 0.03f );
        box( m_kit.m_metal, Dark, place( 0.0f, 1.6f, 0.066f ), 0.012f, 0.55f, 0.01f );
        soft( m_kit.m_metal, Dark, place( 0.44f, 0.98f, 0.12f ), 0.09f, 0.025f, 0.03f, 0.02f );
        box( m_kit.m_metal, Dark, place( -0.1f, 0.78f, 0.084f ), 0.18f, 0.03f, 0.006f );
        box( m_kit.m_enamel, { 232, 230, 220, 255 }, place( 0.92f, 1.6f, 0.02f ), 0.2f, 0.13f, 0.012f );
        for ( int i = 0; i < 3; ++i )
            box( m_kit.m_metal, Black, place( 0.92f - 0.05f * rnd( i ), 1.67f - i * 0.06f, 0.034f ), 0.13f - 0.05f * rnd( i ), 0.012f, 0.003f );
        glow( 0.92f, 1.36f, 0.035f, { 0.12f, 0.025f, 0.01f }, lit ? Red : Green );
        if ( lit ) light( 0.0f, 1.7f, 0.6f, "soft", 1.0f, 2.4f );
    }
    else
        return false;
    return true;
}

}   // namespace spaceopera
