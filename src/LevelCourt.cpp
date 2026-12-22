/**
 * @file LevelCourt.cpp
 * @brief   What the rooms of the public hearing are known by (sets/court.txt): a station's council deck. The archons'
 *          bench with its figures of light, the board with today's petitions, the scanners at the way in; the stage
 *          where four tenths of a second are played again as three hours; the witnesses' shells, the table with the
 *          freight papers, the rack the drones come from; at the end the thirty on their tiers, nine green, the others
 *          amber.
 * @details Built with a piece's frame (LevelPieces.h).
 * @author  Rene Weller
 */
#include "LevelPieces.h"

namespace spaceopera
{

bool Level::PieceFrame::court( const std::string &name, unsigned v )
{
    const Color   Slate = { 58, 66, 78, 255 }, Night = { 34, 38, 46, 255 }, Pale = { 206, 208, 204, 255 },
                  Blue = { 70, 104, 142, 255 }, Film = { 232, 228, 210, 255 }, Gold = { 204, 162, 84, 255 },
                  Grey = { 128, 136, 144, 255 }, Teal = { 66, 128, 130, 255 }, Rust = { 176, 74, 52, 255 },
                  Skin = { 194, 154, 126, 255 };
    const Vector4 Archon = { 0.5f, 1.7f, 2.7f, 0.0f }, Ochre = { 2.9f, 1.7f, 0.5f, 0.0f },
                  Lilac = { 1.6f, 0.9f, 2.9f, 0.0f }, Mint = { 0.5f, 2.6f, 1.1f, 0.0f },
                  White = { 3.4f, 3.7f, 3.9f, 0.0f }, Core = { 0.6f, 2.2f, 3.6f, 0.0f };
    MeshBuilder  &metal = m_kit.m_metal, &enamel = m_kit.m_enamel, &cloth = m_kit.m_cloth;

    // An archon as people get to see one: a figure of slices of light on a plate.
    auto figure = [&]( float x, float y, float z, float s, Vector4 k )
    {
        static const float slice[][3] = { { 0.12f, 0.13f, 0.1f },  { 0.33f, 0.15f, 0.11f }, { 0.54f, 0.16f, 0.11f },
                                          { 0.75f, 0.15f, 0.1f },  { 0.96f, 0.18f, 0.11f }, { 1.17f, 0.23f, 0.12f },
                                          { 1.36f, 0.21f, 0.11f }, { 1.6f, 0.085f, 0.09f }, { 1.74f, 0.075f, 0.08f } };
        cyl( metal, Dark, x, y, z, 0.27f * s, 0.05f * s, 18 );
        for ( const auto &q : slice ) glow( x, y + q[0] * s, z, { q[1] * s, 0.06f * s, q[2] * s }, k );
    };
    // A moulded seat on its foot, looking towards -z when spin is 0.
    auto shell = [&]( float x, float z, float spin, Color k )
    {
        const Matrix m = place( x, 0.0f, z, spin );
        box( metal, Iron, by( m, 0.0f, 0.2f, 0.0f ), 0.04f, 0.2f, 0.04f );
        soft( enamel, k, by( m, 0.0f, 0.43f, 0.0f ), 0.23f, 0.04f, 0.22f, 0.03f );
        soft( enamel, k, by( m, 0.0f, 0.72f, 0.22f ), 0.23f, 0.26f, 0.035f, 0.03f );
    };

    m_painted = true;
    if ( name == "archonbench" )
    {
        // Three archons behind their desk on a step, the evidence on the screens beside them.
        box( enamel, Slate, place( 0.0f, 0.12f, 1.25f ), 3.85f, 0.12f, 1.25f );
        box( enamel, Night, place( 0.0f, 0.3f, 0.8f ), 3.3f, 0.07f, 0.8f );
        glow( 0.0f, 0.19f, 2.51f, { 3.7f, 0.02f, 0.012f }, Archon );
        for ( int i = 0; i < 7; ++i )
            soft( enamel, i % 2 ? Slate : Blue, place( -3.3f + i * 1.1f, 1.55f, 0.08f ), 0.51f, 1.45f, 0.07f, 0.05f );
        hoop( enamel, Gold, 0.0f, 2.52f, 0.22f, 0.46f, 0.0f, 2.0f * PI, 0.045f );
        glow( 0.0f, 2.52f, 0.2f, { 0.26f, 0.025f, 0.02f }, Ochre );
        glow( 0.0f, 2.52f, 0.2f, { 0.025f, 0.26f, 0.02f }, Ochre );
        const Vector4 light3[] = { Ochre, Archon, Ochre };
        for ( int k = 0; k < 3; ++k )
        {
            const float x = ( k - 1 ) * 1.95f, z = k == 1 ? 1.55f : 1.75f;
            soft( enamel, Night, place( x, 0.72f, z ), 0.92f, 0.44f, 0.26f, 0.05f );
            soft( enamel, Pale, place( x, 1.18f, z + 0.03f ), 0.98f, 0.04f, 0.36f, 0.03f );
            box( enamel, Gold, place( x, 0.78f, z + 0.265f ), 0.3f, 0.09f, 0.01f );
            glow( x, 0.5f, z + 0.27f, { 0.84f, 0.018f, 0.01f }, light3[k] );
            figure( x, 0.37f, z - 0.7f, k == 1 ? 1.16f : 1.02f, light3[k] );
            light( x, 1.7f, z + 0.9f, k == 1 ? "cold" : "soft", 2.4f, 4.4f );
        }
        for ( float s : { -1.0f, 1.0f } )
        {
            const Matrix m = place( s * 3.25f, 2.15f, 0.3f, -s * 0.16f, -0.1f );
            box( metal, Dark, m, 0.66f, 0.46f, 0.05f );
            show( "evidence", m, 0.0f, 0.62f, 0.4f, 0.056f, false );
        }
        for ( int i = 0; i < 9; ++i ) block( -3.4f + i * 0.85f, 1.25f, 0.8f );
    }
    else if ( name == "petition" )
    {
        // Where the one stands who has something to say: a rail, two microphones, the freight papers.
        cyl( enamel, Slate, 0.0f, 0.0f, 0.0f, 0.95f, 0.1f, 36 );
        arc( enamel, Gold, 0.0f, 0.102f, 0.0f, 0.86f, 0.0f, 2.0f * PI, 0.018f );
        arc( metal, Steel, 0.0f, 1.0f, 0.0f, 0.78f, PI * 0.86f, PI * 2.14f, 0.035f );
        for ( float a : { 0.9f, 1.25f, 1.5f, 1.75f, 2.1f } )
            pipe( metal, Steel,
                  { { 0.78f * cosf( a * PI ), 0.1f, 0.78f * sinf( a * PI ) },
                    { 0.78f * cosf( a * PI ), 1.0f, 0.78f * sinf( a * PI ) } },
                  0.022f );
        soft( enamel, Pale, place( 0.0f, 1.02f, -0.5f, 0.0f, 0.16f ), 0.44f, 0.03f, 0.22f, 0.02f );
        for ( float s : { -1.0f, 1.0f } )
        {
            pipe( metal, Dark, { { s * 0.3f, 1.05f, -0.62f }, { s * 0.26f, 1.3f, -0.6f }, { s * 0.2f, 1.38f, -0.46f } },
                  0.012f );
            ball( metal, Black, s * 0.19f, 1.39f, -0.43f, { 0.035f, 0.035f, 0.05f }, 0.0f, 8 );
        }
        for ( int i = 0; i < 4; ++i )
            box( enamel, Film,
                 place( 0.04f * i - 0.04f, 1.06f + 0.012f * i, -0.44f, 0.2f * ( rnd( i ) - 0.5f ), 0.16f ), 0.13f,
                 0.005f, 0.17f );
        light( 0.0f, 2.7f, 0.1f, "white", 4.0f, 4.0f );
        block( 0.0f, -0.55f, 0.45f );
    }
    else if ( name == "tiers" )
    {
        // Two rows of seats on their steps, for those who came to watch.
        for ( int row = 0; row < 2; ++row )
        {
            const float z = -0.5f + row * 1.0f, y = 0.06f + row * 0.16f;
            box( enamel, Slate, place( 0.0f, y * 0.5f, z + 0.1f ), 1.9f, y * 0.5f, 0.5f );
            glow( 0.0f, y - 0.02f, z - 0.41f, { 1.8f, 0.012f, 0.01f }, Archon );
            for ( int i = 0; i < 4; ++i )
            {
                const Color  k = ( i + row * 3 + (int)( v % 3u ) ) % 5 ? Blue : Teal;
                const Matrix m = place( -1.35f + i * 0.9f, y, z );
                box( metal, Iron, by( m, 0.0f, 0.18f, 0.0f ), 0.05f, 0.18f, 0.12f );
                soft( enamel, k, by( m, 0.0f, 0.41f, 0.0f ), 0.34f, 0.05f, 0.27f, 0.04f );
                soft( enamel, k, by( m, 0.0f, 0.72f, 0.28f ), 0.34f, 0.28f, 0.045f, 0.04f );
                soft( metal, Dark, by( m, 0.41f, 0.58f, 0.04f ), 0.035f, 0.03f, 0.2f, 0.02f );
            }
        }
        for ( float x : { -1.4f, -0.45f, 0.45f, 1.4f } )
            for ( float z : { -0.4f, 0.55f } ) block( x, z, 0.5f );
    }
    else if ( name == "agenda" )
    {
        // The board with today's petitions, on four sides, over a round bench.
        cyl( enamel, Slate, 0.0f, 0.0f, 0.0f, 0.86f, 0.36f, 40 );
        lathe( enamel, Blue, 0.0f, 0.0f, 0.0f,
               { { 0.8f, 0.36f }, { 1.4f, 0.36f }, { 1.45f, 0.4f }, { 1.42f, 0.46f }, { 0.8f, 0.46f } }, 40 );
        glow( 0.0f, 0.04f, 0.0f, { 0.9f, 0.02f, 0.9f }, Archon );
        cyl( enamel, Slate, 0.0f, 0.46f, 0.0f, 0.34f, 0.9f, 28 );
        for ( int i = 0; i < 4; ++i )
            pipe( metal, Steel,
                  { { 0.5f * ( i % 2 ? 1.0f : -1.0f ), 2.6f, 0.5f * ( i / 2 ? 1.0f : -1.0f ) },
                    { 0.5f * ( i % 2 ? 1.0f : -1.0f ), 3.2f, 0.5f * ( i / 2 ? 1.0f : -1.0f ) } },
                  0.025f );
        box( metal, Dark, place( 0.0f, 1.98f, 0.0f ), 1.02f, 0.64f, 1.02f );
        for ( int i = 0; i < 4; ++i )
        {
            const Matrix m = place( 0.0f, 1.98f, 0.0f, i * PI * 0.5f );
            show( "agenda", m, 0.0f, 0.96f, 0.58f, 1.028f, false );
        }
        for ( float s : { -1.0f, 1.0f } )
        {
            glow( 0.0f, 1.98f + s * 0.655f, 1.02f, { 1.02f, 0.015f, 0.02f }, Archon );
            glow( s * 1.02f, 1.98f - 0.655f, 0.0f, { 0.02f, 0.015f, 1.02f }, Archon );
        }
        light( 0.0f, 1.5f, 1.9f, "cold", 3.2f, 5.5f );
        light( 0.0f, 2.8f, 0.0f, "soft", 2.4f, 6.0f );
        block( 0.0f, 0.0f, 1.3f );
    }
    else if ( name == "scangates" )
    {
        // Three arches one walks through, the belt the bags go along. One has found something.
        const int caught = (int)( v % 3u );
        for ( int i = 0; i < 3; ++i )
        {
            const float   x = -2.25f + i * 1.42f;
            const Vector4 k = i == caught ? Red : Mint;
            for ( float s : { -1.0f, 1.0f } )
            {
                soft( enamel, Pale, place( x + s * 0.56f, 1.1f, 0.0f ), 0.09f, 1.1f, 0.34f, 0.05f );
                glow( x + s * 0.465f, 1.1f, 0.0f, { 0.008f, 0.95f, 0.04f }, k );
                box( metal, Dark, place( x + s * 0.56f, 0.08f, 0.0f ), 0.12f, 0.08f, 0.38f );
                block( x + s * 0.56f, 0.0f, 0.2f );
            }
            soft( enamel, Slate, place( x, 2.3f, 0.0f ), 0.66f, 0.14f, 0.36f, 0.05f );
            glow( x, 2.3f, 0.365f, { 0.2f, 0.06f, 0.01f }, k );
            for ( float s : { -1.0f, 1.0f } )
                box( enamel, Gold, place( x + s * 0.12f, 0.004f, 0.75f, s * 0.75f ), 0.03f, 0.004f, 0.2f );
        }
        light( -2.25f + caught * 1.42f, 1.8f, 0.7f, "red", 2.4f, 3.4f );
        soft( enamel, Slate, place( 2.3f, 0.34f, 0.0f ), 0.42f, 0.34f, 0.98f, 0.04f );
        box( metal, Black, place( 2.3f, 0.7f, 0.0f ), 0.33f, 0.02f, 0.98f );
        soft( enamel, Pale, place( 2.3f, 1.08f, -0.1f ), 0.46f, 0.36f, 0.42f, 0.08f );
        box( metal, Black, place( 2.3f, 0.96f, 0.325f ), 0.3f, 0.2f, 0.006f );
        glow( 2.3f, 1.34f, 0.33f, { 0.2f, 0.025f, 0.008f }, Ochre );
        soft( cloth, Rust, place( 2.26f, 0.86f, 0.68f, 0.2f ), 0.2f, 0.14f, 0.13f, 0.05f );
        light( 1.6f, 2.4f, 1.0f, "white", 2.6f, 4.6f );
        block( 2.3f, -0.5f, 0.5f );
        block( 2.3f, 0.5f, 0.5f );
    }
    else if ( name == "replaystage" )
    {
        // Four tenths of a second, played again for people as three hours: three figures made for it, three cameras.
        const float x0 = -1.2f, z0 = -0.35f;
        cyl( enamel, Slate, x0, 0.0f, z0, 1.6f, 0.14f, 44 );
        cyl( enamel, Pale, x0, 0.14f, z0, 1.42f, 0.03f, 44 );
        for ( int i = 0; i < 28; ++i )
            glow( x0 + 1.52f * cosf( i * PI / 14.0f ), 0.15f, z0 + 1.52f * sinf( i * PI / 14.0f ),
                  { 0.05f, 0.012f, 0.05f }, White );
        figure( x0 - 0.7f, 0.17f, z0 + 0.1f, 0.98f, Ochre );
        figure( x0, 0.17f, z0 - 0.45f, 1.04f, Archon );
        figure( x0 + 0.7f, 0.17f, z0 + 0.1f, 0.98f, Lilac );
        for ( float s : { -1.0f, 1.0f } )
            pipe( metal, Steel,
                  { { x0 + s * 1.5f, 0.0f, z0 - 1.0f }, { x0 + s * 1.5f, 2.7f, z0 - 1.0f }, { x0, 2.85f, z0 - 1.0f } },
                  0.05f );
        arc( metal, Steel, x0, 2.72f, z0, 1.3f, PI, 2.0f * PI, 0.05f );
        for ( int i = 0; i < 5; ++i )
        {
            const float a = PI + ( i + 0.5f ) * PI / 5.0f, x = x0 + 1.3f * cosf( a ), z = z0 + 1.3f * sinf( a );
            cyl( metal, Black, x, 2.42f, z, 0.12f, 0.24f, 14 );
            glow( x, 2.41f, z, { 0.08f, 0.012f, 0.08f }, White );
        }
        const float cam[][3] = { { -2.55f, 1.35f, 0.62f }, { -1.1f, 1.65f, 0.0f }, { 0.35f, 1.3f, -0.62f } };
        for ( int i = 0; i < 3; ++i )
        {
            const float  x = cam[i][0], z = cam[i][1];
            const Matrix m = place( x, 1.32f, z, PI + cam[i][2] );
            for ( int k = 0; k < 3; ++k )
                pipe( metal, Dark,
                      { { x + 0.3f * cosf( k * 2.1f ), 0.0f, z + 0.3f * sinf( k * 2.1f ) }, { x, 1.18f, z } }, 0.018f );
            soft( enamel, Night, m, 0.13f, 0.13f, 0.24f, 0.03f );
            box( metal, Black, by( m, 0.0f, 0.0f, 0.3f ), 0.07f, 0.07f, 0.1f );
            glow( x, 1.49f, z, { 0.035f, 0.02f, 0.035f }, i == (int)( v % 3u ) ? Red : Amber );
            block( x, z, 0.24f );
        }
        // Whoever directs it, and what goes out.
        const Matrix wall = place( 2.0f, 1.72f, -0.75f, 0.0f, -0.12f );
        box( metal, Dark, wall, 0.86f, 0.54f, 0.05f );
        show( "replay", wall, 0.0f, 0.8f, 0.48f, 0.056f, false );
        for ( float s : { -1.0f, 1.0f } )
            box( metal, Iron, place( 2.0f + s * 0.6f, 0.6f, -0.78f ), 0.04f, 0.62f, 0.04f );
        desk( 2.0f, 0.0f, 0.0f, 0.86f, v, 2 );
        seat( 2.0f, 0.0f, 0.98f, 0.0f, 0.92f );
        light( x0, 2.3f, z0 + 0.6f, "white", 5.0f, 5.0f );
        light( 2.0f, 1.5f, 0.6f, "cold", 1.8f, 3.4f );
        block( x0, z0, 1.5f );
        for ( float x : { 1.55f, 2.45f } ) block( x, -0.2f, 0.55f );
    }
    else if ( name == "booths" )
    {
        // The interpreters: three booths a step up behind their panes, a lamp over the one that is on the air.
        box( enamel, Slate, place( 0.0f, 0.3f, 0.8f ), 2.95f, 0.3f, 0.78f );
        for ( int k = 0; k < 3; ++k )
        {
            const float x = ( k - 1 ) * 1.96f;
            const bool  on = k == (int)( v % 3u );
            for ( float s : { -1.0f, 1.0f } )
                soft( enamel, Grey, place( x + s * 0.92f, 1.55f, 0.78f ), 0.05f, 0.95f, 0.74f, 0.03f );
            soft( cloth, k == 1 ? Color{ 70, 92, 116, 255 } : Color{ 92, 84, 104, 255 }, place( x, 1.55f, 0.1f ), 0.88f,
                  0.95f, 0.08f, 0.06f );
            soft( enamel, Slate, place( x, 2.52f, 0.78f ), 0.97f, 0.06f, 0.8f, 0.03f );
            soft( enamel, Night, place( x, 0.86f, 1.42f ), 0.9f, 0.27f, 0.1f, 0.03f );
            soft( enamel, Pale, place( x, 1.14f, 1.3f ), 0.88f, 0.025f, 0.24f, 0.02f );
            someone( cloth, on ? Color{ 170, 88, 58, 255 } : Color{ 78, 96, 112, 255 }, Skin, x, 1.02f, 0.62f, 0.0f,
                     true );
            hoop( metal, Black, x, 1.9f, 0.64f, 0.13f, 0.0f, PI, 0.018f );
            pipe( metal, Dark, { { x + 0.3f, 1.16f, 1.3f }, { x + 0.24f, 1.4f, 1.2f }, { x + 0.12f, 1.44f, 1.1f } },
                  0.012f );
            glow( x, 2.4f, 0.9f, { 0.6f, 0.012f, 0.03f }, White );
            soft( metal, Dark, place( x, 2.74f, 1.3f ), 0.3f, 0.12f, 0.06f, 0.03f );
            glow( x, 2.74f, 1.365f, { 0.22f, 0.06f, 0.008f }, on ? Red : Vector4{ 0.7f, 0.12f, 0.08f, 0.0f } );
            for ( int i = 0; i <= k; ++i )
                glow( x - 0.09f * k + 0.18f * i, 0.84f, 1.53f, { 0.045f, 0.045f, 0.008f }, Ochre );
            light( x, 2.1f, 1.1f, on ? "soft" : "cold", 2.2f, 3.0f );
            block( x, 0.75f, 0.95f );
        }
    }
    else if ( name == "witnesspods" )
    {
        // Who was brought as a witness: three from Kael, one from Halden, a core from Hesper. Four shells, a cradle.
        box( enamel, Slate, place( 0.0f, 0.05f, 0.5f ), 2.95f, 0.05f, 0.5f );
        for ( int i = 0; i < 5; ++i )
        {
            const float x = -2.36f + i * 1.18f;
            const Color k = i == 3 ? Rust : Teal;
            soft( enamel, k, place( x, 1.08f, 0.14f ), 0.52f, 1.0f, 0.07f, 0.06f );
            for ( float s : { -1.0f, 1.0f } )
                soft( enamel, k, place( x + s * 0.5f, 1.08f, 0.44f ), 0.045f, 1.0f, 0.34f, 0.04f );
            soft( enamel, k, place( x, 2.06f, 0.46f, 0.0f, 0.1f ), 0.54f, 0.05f, 0.38f, 0.04f );
            glow( x, 1.98f, 0.5f, { 0.32f, 0.012f, 0.04f }, White );
            for ( int n = 0; n <= i; ++n )
                glow( x - 0.06f * i + 0.12f * n, 2.17f, 0.83f, { 0.035f, 0.035f, 0.008f }, i == 4 ? Core : Ochre );
            if ( i < 4 )
            {
                soft( enamel, Pale, place( x, 0.4f, 0.44f ), 0.42f, 0.06f, 0.32f, 0.05f );
                soft( cloth, { 74, 82, 94, 255 }, place( x, 0.5f, 0.44f ), 0.38f, 0.05f, 0.28f, 0.04f );
                soft( cloth, { 74, 82, 94, 255 }, place( x, 0.95f, 0.24f, 0.0f, -0.1f ), 0.36f, 0.36f, 0.05f, 0.04f );
            }
            else
            {
                cyl( enamel, Pale, x, 0.1f, 0.46f, 0.3f, 0.72f, 24 );
                cyl( metal, Dark, x, 0.82f, 0.46f, 0.15f, 0.34f, 14 );
                glow( x, 1.18f, 0.46f, { 0.09f, 0.02f, 0.09f }, Core );
                for ( float s : { -1.0f, 1.0f } ) cyl( metal, Steel, x + s * 0.22f, 0.82f, 0.46f, 0.014f, 0.5f, 6 );
                arc( metal, Steel, x, 1.32f, 0.46f, 0.22f, 0.0f, 2.0f * PI, 0.014f );
            }
            block( x, 0.45f, 0.58f );
        }
        // What they left: a jacket, a cup.
        soft( cloth, Orange, place( -2.36f, 0.6f, 0.5f, 0.4f ), 0.26f, 0.05f, 0.2f, 0.04f );
        cyl( enamel, Pale, 0.28f, 0.1f, 0.9f, 0.045f, 0.1f, 12 );
        light( -1.6f, 1.7f, 1.4f, "soft", 2.8f, 4.2f );
        light( 2.2f, 1.5f, 1.3f, "cold", 2.4f, 3.6f );
    }
    else if ( name == "exhibits" )
    {
        // The evidence on its lit table: freight papers in rows with their numbers, a core, a glass on an arm.
        for ( float sx : { -1.0f, 1.0f } )
            for ( float sz : { -1.0f, 1.0f } )
                box( metal, Iron, place( sx * 1.2f, 0.36f, sz * 0.7f ), 0.05f, 0.36f, 0.05f );
        soft( enamel, Slate, place( 0.0f, 0.76f, 0.0f ), 1.5f, 0.07f, 0.95f, 0.04f );
        glow( 0.0f, 0.832f, 0.0f, { 1.4f, 0.004f, 0.85f }, { 0.75f, 0.95f, 1.05f, 0.0f } );
        for ( int r = 0; r < 3; ++r )
            for ( int c = 0; c < 6; ++c )
            {
                const unsigned i = r * 6 + c;
                if ( rnd( i ) > 0.86f || ( c > 3 && r < 2 ) ) continue;
                const float x = -1.16f + c * 0.45f, z = -0.55f + r * 0.52f;
                box( enamel, Film, place( x, 0.842f, z, 0.16f * ( rnd( i + 40 ) - 0.5f ) ), 0.15f, 0.004f, 0.19f );
                box( enamel, Slate, place( x - 0.02f, 0.848f, z - 0.06f ), 0.09f, 0.002f, 0.012f );
                box( enamel, Slate, place( x - 0.03f, 0.848f, z ), 0.08f, 0.002f, 0.012f );
                box( enamel, Yellow, place( x + 0.17f, 0.9f, z + 0.16f, 0.0f, -0.3f ), 0.045f, 0.055f, 0.005f );
            }
        cyl( enamel, Night, 0.9f, 0.83f, -0.36f, 0.32f, 0.08f, 28 );
        cyl( metal, Dark, 0.9f, 0.91f, -0.36f, 0.13f, 0.32f, 14 );
        glow( 0.9f, 1.25f, -0.36f, { 0.085f, 0.02f, 0.085f }, Core );
        for ( int i = 0; i < 4; ++i )
            cyl( metal, Steel, 0.9f + 0.27f * cosf( i * PI * 0.5f + 0.8f ), 0.9f,
                 -0.36f + 0.27f * sinf( i * PI * 0.5f + 0.8f ), 0.012f, 0.55f, 6 );
        arc( metal, Steel, 0.9f, 1.45f, -0.36f, 0.27f, 0.0f, 2.0f * PI, 0.014f );
        pipe( metal, Steel, { { -1.4f, 0.8f, -0.85f }, { -1.4f, 1.7f, -0.85f }, { -0.7f, 1.75f, -0.3f } }, 0.02f );
        arc( metal, Steel, -0.55f, 1.62f, -0.16f, 0.2f, 0.0f, 2.0f * PI, 0.028f );
        glow( -0.55f, 1.63f, -0.16f, { 0.13f, 0.008f, 0.13f }, White );
        for ( float x : { -0.7f, 0.5f } )
        {
            cyl( metal, Iron, x, 0.0f, 1.4f, 0.05f, 0.46f, 10 );
            cyl( enamel, Blue, x, 0.46f, 1.4f, 0.21f, 0.07f, 22 );
            block( x, 1.4f, 0.22f );
        }
        light( 0.0f, 2.2f, 0.3f, "white", 4.4f, 4.6f );
        for ( float x : { -0.95f, 0.0f, 0.95f } ) block( x, 0.0f, 0.85f );
    }
    else if ( name == "filewall" )
    {
        // Shelves on rails, a wheel at each: what was ever petitioned, on film, in boxes.
        const Color label[] = { Rust, Blue, Gold, Teal };
        box( metal, Iron, place( 0.0f, 0.04f, 0.45f ), 1.98f, 0.04f, 0.5f );
        for ( int i = 0; i < 4; ++i )
        {
            const float x = -1.5f + i * 1.0f, z = i == (int)( v % 4u ) ? 0.52f : 0.42f;
            box( enamel, Slate, place( x, 1.2f, z - 0.32f ), 0.46f, 1.12f, 0.04f );
            for ( float s : { -1.0f, 1.0f } )
                box( enamel, Slate, place( x + s * 0.45f, 1.2f, z ), 0.025f, 1.12f, 0.34f );
            for ( int k = 0; k < 6; ++k )
            {
                const float y = 0.12f + k * 0.44f;
                box( enamel, Grey, place( x, y, z ), 0.45f, 0.016f, 0.33f );
                if ( k == 5 ) break;
                for ( int n = 0; n < 4; ++n )
                {
                    const unsigned q = i * 24 + k * 4 + n;
                    if ( rnd( q ) > 0.88f ) continue;
                    soft( enamel, rnd( q + 100 ) > 0.5f ? Color{ 176, 176, 164, 255 } : Color{ 142, 150, 154, 255 },
                          place( x - 0.315f + n * 0.21f, y + 0.19f, z + 0.04f * rnd( q + 200 ) ), 0.092f, 0.165f, 0.28f,
                          0.012f );
                    box( enamel, label[( i + (int)( rnd( q + 300 ) * 1.4f ) ) % 4],
                         place( x - 0.315f + n * 0.21f, y + 0.25f, z + 0.286f + 0.04f * rnd( q + 200 ) ), 0.05f, 0.05f,
                         0.004f );
                }
            }
            if ( i % 2 == 0 )
            {
                hoop( metal, Steel, x + 0.5f, 1.15f, z + 0.46f, 0.2f, 0.0f, 2.0f * PI, 0.02f );
                for ( int k = 0; k < 3; ++k )
                    box( metal, Steel, by( place( x + 0.5f, 1.15f, z + 0.46f ), 0.0f, 0.0f, 0.0f, k * PI / 3.0f ),
                         0.19f, 0.012f, 0.012f );
                pipe( metal, Iron, { { x + 0.5f, 1.15f, z + 0.3f }, { x + 0.5f, 1.15f, z + 0.46f } }, 0.03f );
            }
            block( x, 0.4f, 0.55f );
        }
        light( 0.0f, 2.3f, 1.3f, "soft", 2.0f, 3.8f );
    }
    else if ( name == "ringtable" )
    {
        // Where the delegations bargain: a ring of a table, the Rim in light in its middle; one chair needs no chair.
        lathe( enamel, Night, 0.0f, 0.0f, 0.0f, { { 0.5f, 0.0f }, { 0.55f, 0.0f }, { 0.4f, 0.3f }, { 0.0f, 0.34f } },
               30 );
        lathe( enamel, Pale, 0.0f, 0.0f, 0.0f,
               { { 0.82f, 0.68f },
                 { 1.28f, 0.68f },
                 { 1.32f, 0.72f },
                 { 1.28f, 0.77f },
                 { 0.82f, 0.77f },
                 { 0.8f, 0.72f },
                 { 0.82f, 0.68f } },
               44 );
        for ( int i = 0; i < 4; ++i )
            box( metal, Iron,
                 place( 1.05f * cosf( i * PI * 0.5f + 0.4f ), 0.34f, 1.05f * sinf( i * PI * 0.5f + 0.4f ) ), 0.06f,
                 0.34f, 0.06f );
        for ( int i = 0; i < 8; ++i )
        {
            const float a = i * PI * 0.25f + PI * 0.125f, x = cosf( a ), z = sinf( a );
            if ( i == 5 )
                figure( 1.68f * x, 0.0f, 1.68f * z, 0.94f, Lilac );
            else
                shell( 1.66f * x, 1.66f * z, PI * 0.5f - a, i % 2 ? Blue : Rust );
            box( metal, Black, place( 1.05f * x, 0.776f, 1.05f * z, PI * 0.5f - a ), 0.15f, 0.006f, 0.11f );
            if ( i % 3 == 0 )
                cyl( enamel, Teal, 1.16f * cosf( a + 0.22f ), 0.77f, 1.16f * sinf( a + 0.22f ), 0.04f, 0.09f, 12 );
        }
        // The Rim: a star, five worlds on their ways, one of them struck out.
        column( 0.0f, 1.0f, 0.0f, 0.09f, 0.09f, Ochre );
        for ( int i = 0; i < 5; ++i )
        {
            const float r = 0.24f + i * 0.1f, a = 1.1f + i * 2.2f;
            for ( int k = 0; k < 14; ++k )
                glow( r * cosf( k * PI / 7.0f ), 1.0f, r * sinf( k * PI / 7.0f ), { 0.008f, 0.004f, 0.008f }, Archon );
            glow( r * cosf( a ), 1.0f, r * sinf( a ), { 0.035f, 0.035f, 0.035f }, i == 3 ? Red : Archon );
        }
        light( 0.0f, 1.7f, 0.4f, "cold", 3.4f, 4.2f );
        light( 0.0f, 2.7f, 0.0f, "soft", 2.6f, 4.8f );
        block( 0.0f, 0.0f, 1.3f );
    }
    else if ( name == "dronerack" )
    {
        // Where the hall's guard hangs and loads. Three have been sent for.
        box( metal, Dark, place( 0.0f, 1.45f, 0.08f ), 2.95f, 1.45f, 0.08f );
        for ( int i = 0; i <= 4; ++i ) box( enamel, Slate, place( -2.4f + i * 1.1f, 1.4f, 0.42f ), 0.05f, 1.4f, 0.4f );
        for ( float y : { 0.1f, 1.42f, 2.76f } ) box( enamel, Slate, place( -0.2f, y, 0.42f ), 2.25f, 0.05f, 0.4f );
        for ( int i = 0; i < 8; ++i )
        {
            const float x = -1.85f + ( i % 4 ) * 1.1f, y = i / 4 ? 2.02f : 0.68f;
            const bool  gone = i == (int)( v % 8u ) || i == (int)( ( v / 8u ) % 8u ) || i == 5;
            glow( x, y + 0.6f, 0.62f, { 0.4f, 0.015f, 0.02f }, gone ? Red : Mint );
            box( metal, Iron, place( x, y + 0.42f, 0.4f ), 0.1f, 0.18f, 0.06f );
            if ( gone )
            {
                pipe( metal, Black,
                      { { x, y + 0.3f, 0.42f }, { x + 0.1f, y - 0.1f, 0.6f }, { x + 0.26f, y - 0.42f, 0.7f } }, 0.02f );
                continue;
            }
            ball( enamel, Pale, x, y, 0.46f, { 0.25f, 0.21f, 0.25f }, 0.0f, 12 );
            arc( metal, Dark, x, y, 0.46f, 0.36f, 0.0f, 2.0f * PI, 0.045f );
            for ( float s : { -1.0f, 1.0f } )
                pipe( metal, Dark, { { x + s * 0.12f, y - 0.16f, 0.6f }, { x + s * 0.12f, y - 0.22f, 0.86f } },
                      0.025f );
            glow( x, y + 0.02f, 0.72f, { 0.06f, 0.03f, 0.012f }, Red );
        }
        // The order for it on the console beside.
        const Matrix m = place( 2.5f, 1.32f, 0.5f, -0.1f, -0.25f );
        soft( enamel, Slate, place( 2.5f, 0.5f, 0.42f ), 0.3f, 0.5f, 0.24f, 0.04f );
        box( metal, Dark, m, 0.34f, 0.3f, 0.04f );
        show( "b3", m, 0.0f, 0.3f, 0.25f, 0.046f, false );
        for ( int i = 0; i < 9; ++i )
            box( m_kit.m_hazard, WHITE, place( -2.2f + i * 0.5f, 0.004f, 1.12f ), 0.25f, 0.004f, 0.08f );
        light( -1.0f, 1.5f, 1.5f, "green", 2.2f, 4.0f );
        light( 1.2f, 2.3f, 1.4f, "red", 2.0f, 3.6f );
        light( 0.0f, 2.8f, 1.7f, "white", 2.4f, 5.0f );
        for ( int i = 0; i < 7; ++i ) block( -2.55f + i * 0.85f, 0.35f, 0.55f );
    }
    else if ( name == "plenum" )
    {
        // The thirty on their three tiers: nine for stopping it at once, the others for looking into it. How they
        // voted stands on both sides.
        const int   seats[] = { 12, 10, 8 };
        const float gap[] = { 0.98f, 1.04f, 1.1f };
        int         n = 0;
        for ( int t = 0; t < 3; ++t )
        {
            const float y = 0.2f + t * 0.58f, z = 3.1f - t * 1.05f, half = seats[t] * gap[t] * 0.5f + 0.25f;
            box( enamel, t % 2 ? Night : Slate, place( 0.0f, y * 0.5f, z * 0.5f ), half, y * 0.5f, z * 0.5f + 0.5f );
            glow( 0.0f, y - 0.05f, z + 0.51f, { half - 0.05f, 0.018f, 0.012f }, Archon );
            for ( int i = 0; i < seats[t]; ++i, ++n )
            {
                const float   x = ( i - ( seats[t] - 1 ) * 0.5f ) * gap[t];
                const bool    stop = n % 10 == 2 || n % 10 == 5 || n % 10 == 8;
                const Vector4 k = stop ? Mint : Ochre;
                figure( x, y, z - 0.08f, 0.68f, k );
                soft( enamel, Night, place( x, y + 0.2f, z + 0.34f ), 0.36f, 0.2f, 0.08f, 0.04f );
                glow( x, y + 0.24f, z + 0.425f, { 0.2f, 0.035f, 0.008f }, k );
            }
        }
        for ( float s : { -1.0f, 1.0f } )
        {
            const Matrix m = place( s * 6.65f, 2.2f, 0.7f, -s * 0.25f, -0.12f );
            box( metal, Dark, m, 1.12f, 0.74f, 0.06f );
            show( "vote", m, 0.0f, 1.06f, 0.67f, 0.066f, false );
            for ( float x : { -0.7f, 0.7f } )
                box( metal, Iron, place( s * 6.65f + x, 0.75f, 0.62f ), 0.05f, 0.75f, 0.05f );
            light( s * 6.4f, 1.8f, 2.2f, "cold", 3.0f, 5.5f );
            light( s * 3.0f, 2.6f, 4.0f, "soft", 3.2f, 6.5f );
        }
        hoop( enamel, Gold, 0.0f, 2.7f, 0.16f, 0.4f, 0.0f, 2.0f * PI, 0.04f );
        light( 0.0f, 2.2f, 4.2f, "cold", 3.6f, 6.5f );
        for ( int i = 0; i < 9; ++i )
            for ( float z : { 0.9f, 2.7f } ) block( -6.4f + i * 1.6f, z, 0.95f );
    }
    else
        return false;
    return true;
}

}   // namespace spaceopera
