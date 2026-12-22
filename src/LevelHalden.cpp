/**
 * @file LevelHalden.cpp
 * @brief   What Halden's last settlement and its transit camp are known by (sets/halden.txt): the lander with its ramp,
 *          the freight scale, the wind pump, the farmhouse with its sealed door, the kitchen garden under foil, the
 *          well, the trailer heaped with household goods, the burnt-out house, the notice board, the hound kennels, the
 *          camp's gate with its counting desk, the numbered container dwellings, the delousing tent, the roll-call mast,
 *          the frozen tanks, the transmitter mast and the flamethrowers' fuel depot.
 * @details Built with a piece's frame (LevelPieces.h). Plum dust, a low sun in the west, black cold in the east: what
 *          people built is corrugated polymer and pressed metal, patched.
 * @author  Rene Weller
 */
#include "LevelPieces.h"

namespace spaceopera
{

bool Level::PieceFrame::halden( const std::string &name, unsigned v )
{
    const Color   Plum = { 126, 92, 110, 255 }, Sand = { 201, 138, 90, 255 }, Teal = { 72, 150, 164, 255 },
                  Cream = { 214, 198, 170, 255 }, Slate = { 72, 70, 84, 255 }, Olive = { 104, 116, 68, 255 },
                  Rusty = { 148, 80, 54, 255 }, Frost = { 208, 226, 238, 255 }, Char = { 34, 30, 30, 255 },
                  Leaf = { 86, 134, 72, 255 }, Signal = { 226, 108, 44, 255 }, White2 = { 226, 222, 214, 255 };
    const Vector4 Warm = { 6.0f, 3.6f, 1.4f, 0.0f }, White = { 5.6f, 5.8f, 6.0f, 0.0f },
                  Ember = { 7.0f, 1.6f, 0.3f, 0.0f }, Cool = { 0.6f, 2.2f, 2.8f, 0.0f };
    MeshBuilder  &metal = m_kit.m_metal, &enamel = m_kit.m_enamel, &cloth = m_kit.m_cloth;
    m_painted = true;

    // A number as seven-segment strokes on a face: centre x, y, z, its height.
    auto digit = [&]( int n, float x, float y, float z, float h, Color k )
    {
        static const unsigned char Strokes[10] = { 0x3f, 0x06, 0x5b, 0x4f, 0x66, 0x6d, 0x7d, 0x07, 0x7f, 0x6f };
        const float                w = h * 0.28f, t = h * 0.07f, q = h * 0.25f;
        const float                at[7][4] = { { 0.0f, h * 0.5f, w, t },  { w, q, t, q },   { w, -q, t, q },
                                                { 0.0f, -h * 0.5f, w, t }, { -w, -q, t, q }, { -w, q, t, q },
                                                { 0.0f, 0.0f, w, t } };
        for ( int i = 0; i < 7; ++i )
            if ( Strokes[n % 10] & ( 1 << i ) )
                box( enamel, k, place( x + at[i][0], y + at[i][1], z ), at[i][2], at[i][3], 0.008f );
    };
    // A tag with its string: what the clearers hang on everything they take.
    auto tag = [&]( float x, float y, float z, float spin )
    {
        box( enamel, Signal, place( x, y, z, spin ), 0.11f, 0.15f, 0.012f );
        box( enamel, White2, place( x, y - 0.02f, z + 0.014f, spin ), 0.07f, 0.05f, 0.003f );
    };
    // A light post: a pole, its hood, its lamp.
    auto post = [&]( float x, float z, float high, Vector4 lamp = { 5.6f, 5.8f, 6.0f, 0.0f } )
    {
        cyl( metal, Dark, x, 0.0f, z, 0.22f, 0.1f, 12 );
        cyl( metal, Iron, x, 0.0f, z, 0.07f, high, 10 );
        soft( metal, Dark, place( x, high, z + 0.12f, 0.0f, 0.4f ), 0.26f, 0.08f, 0.2f, 0.04f );
        glow( x, high - 0.08f, z + 0.24f, { 0.14f, 0.04f, 0.1f }, lamp );
    };

    if ( name == "hdlander" )
    {
        // The clearers' lander: a fat hull on struts with its ramp down, a light strip up each side, the Concession's
        // stripes. (Built at a smaller size and grown: it has to fill its field.)
        const Mark from = mark();
        for ( float x : { -2.6f, 2.6f } )
            for ( float z : { -1.1f, 0.9f } )
            {
                pipe( metal, Steel, { { x * 0.88f, 1.5f, z * 0.8f }, { x, 0.1f, z } }, 0.11f );
                cyl( metal, Iron, x, 0.0f, z, 0.38f, 0.09f, 18 );
                block( x, z, 0.42f );
            }
        soft( enamel, Slate, place( 0.0f, 2.05f, -0.35f ), 2.9f, 0.75f, 1.05f, 0.4f );
        soft( enamel, Plum, place( 0.0f, 2.9f, -0.35f ), 2.2f, 0.22f, 0.85f, 0.2f );
        soft( enamel, Olive, place( 0.0f, 2.05f, 0.7f ), 2.95f, 0.16f, 0.03f, 0.01f );
        for ( int i = 0; i < 5; ++i )
            box( enamel, Cream, place( -2.2f + i * 0.5f, 1.55f, 0.72f, 0.0f, 0.5f ), 0.09f, 0.2f, 0.012f );
        for ( float s : { -1.0f, 1.0f } )
        {
            drum( metal, Dark, s * 2.95f, 2.05f, -0.35f, 0.55f, 0.7f, PI * 0.5f, 22 );
            glow( s * 3.3f, 2.05f, -0.35f, { 0.02f, 0.3f, 0.3f }, Cool );
            glow( s * 1.05f, 2.45f, 0.72f, { 0.55f, 0.07f, 0.012f }, Warm );
        }
        // The ramp, its treads and the light strips along its edges.
        box( metal, Iron, place( 0.0f, 0.78f, 1.55f, 0.0f, 0.52f ), 1.05f, 0.05f, 0.95f );
        for ( int i = 0; i < 7; ++i )
            box( metal, Steel, place( 0.0f, 0.3f + i * 0.155f, 2.33f - i * 0.27f, 0.0f, 0.52f ), 0.98f, 0.025f, 0.02f );
        for ( float s : { -1.12f, 1.12f } )
        {
            for ( int i = 0; i < 6; ++i )
                glow( s, 0.24f + i * 0.2f, 2.34f - i * 0.34f, { 0.025f, 0.025f, 0.08f }, Ember );
            pipe( metal, Steel, { { s, 0.95f, 2.3f }, { s, 2.0f, 0.75f } }, 0.025f );
            block( s, 1.5f, 0.3f );
        }
        box( metal, Black, place( 0.0f, 1.7f, 0.74f ), 0.95f, 0.45f, 0.012f );
        glow( 0.0f, 1.75f, 0.76f, { 0.8f, 0.36f, 0.006f }, { 1.4f, 1.1f, 0.7f, 0.0f } );
        light( 0.0f, 2.2f, 2.6f, "amber", 6.0f, 6.5f );
        light( -3.0f, 2.4f, 1.6f, "cold", 4.0f, 5.5f );
        light( 3.0f, 2.4f, 1.6f, "cold", 4.0f, 5.5f );
        block( -1.6f, -0.3f, 1.1f );
        block( 0.0f, -0.5f, 1.1f );
        block( 1.6f, -0.3f, 1.1f );
        grow( from, 1.4f );
    }
    else if ( name == "hdscale" )
    {
        // The freight scale: a wide plate on its frame, a tall dial post, the crates the clearers weigh, tagged.
        soft( metal, Dark, place( 0.0f, 0.12f, 0.0f ), 2.1f, 0.12f, 1.4f, 0.05f );
        soft( metal, Iron, place( 0.0f, 0.28f, 0.0f ), 1.9f, 0.05f, 1.2f, 0.02f );
        for ( int i = 0; i < 6; ++i )
            box( metal, Steel, place( -1.5f + i * 0.6f, 0.345f, 0.0f ), 0.02f, 0.008f, 1.15f );
        for ( float z : { -1.25f, 1.25f } ) box( m_kit.m_hazard, WHITE, place( 0.0f, 0.3f, z ), 1.9f, 0.07f, 0.02f );
        const Color c[3] = { Sand, Teal, Plum };
        for ( int i = 0; i < 3; ++i )
        {
            const float x = -1.15f + i * 1.05f, h = 0.34f + 0.12f * ( ( i + v ) % 3 );
            soft( enamel, c[i], place( x, 0.33f + h, -0.1f + 0.2f * ( i % 2 ), 0.1f * i ), 0.42f, h, 0.42f, 0.04f );
            box( metal, Dark, place( x, 0.33f + h, 0.33f + 0.2f * ( i % 2 ) ), 0.04f, h, 0.012f );
            tag( x + 0.2f, 0.34f + h * 1.6f, 0.35f + 0.2f * ( i % 2 ), 0.1f );
        }
        // The dial as big as a wagon wheel on its post, a board of weights beside it.
        cyl( metal, Dark, -2.55f, 0.0f, 0.1f, 0.14f, 1.75f, 14 );
        drum( enamel, Teal, -2.55f, 2.35f, 0.1f, 0.78f, 0.14f, 0.0f, 36 );
        gauge( -2.55f, 2.35f, 0.2f, 0.66f, 0.55f, true );
        soft( metal, Dark, place( 2.55f, 1.05f, 0.1f ), 0.42f, 0.36f, 0.08f, 0.03f );
        show( "hdcount", place( 2.55f, 1.05f, 0.1f ), 0.0f, 0.36f, 0.28f, 0.085f, false );
        cyl( metal, Iron, 2.55f, 0.0f, 0.1f, 0.08f, 0.7f, 10 );
        post( 2.5f, -1.2f, 3.2f );
        light( -0.5f, 2.6f, 1.0f, "amber", 4.4f, 5.6f );
        light( 2.4f, 3.0f, -1.1f, "cold", 4.0f, 5.0f );
        block( 0.0f, 0.0f, 1.5f );
        block( -1.3f, 0.0f, 1.0f );
        block( 1.3f, 0.0f, 1.0f );
        block( -2.55f, 0.1f, 0.3f );
    }
    else if ( name == "hdwind" )
    {
        // The wind pump: a lattice tower, its wheel of slats turned into the hot wind, the cistern at its foot.
        for ( float x : { -1.0f, 1.0f } )
            for ( float z : { -1.0f, 1.0f } )
            {
                pipe( metal, Steel, { { x * 1.05f, 0.0f, z * 1.05f }, { x * 0.34f, 3.7f, z * 0.34f } }, 0.07f );
                pipe( metal, Iron, { { x * 1.05f, 0.0f, z * 1.05f }, { -x * 0.62f, 2.2f, z * 0.62f } }, 0.028f );
            }
        for ( int k = 1; k < 4; ++k )
        {
            const float r = 1.05f - k * 0.19f, y = k * 0.95f;
            for ( float s : { -1.0f, 1.0f } )
            {
                pipe( metal, Iron, { { -r, y, s * r }, { r, y, s * r } }, 0.03f );
                pipe( metal, Iron, { { s * r, y, -r }, { s * r, y, r } }, 0.03f );
            }
        }
        // The wheel, tilted up a little so that the camera looks into it, and its vane.
        const float cy = 4.25f, cz = 0.55f;
        for ( int i = 0; i < 14; ++i )
        {
            const float a = i * PI / 7.0f;
            box( enamel, i % 2 ? Sand : Cream,
                 by( by( place( 0.0f, cy, cz, 0.0f, -0.3f ), 0.0f, 0.0f, 0.0f, a ), 0.0f, 1.0f, 0.0f ), 0.16f, 0.62f,
                 0.022f );
        }
        hoop( metal, Steel, 0.0f, cy, cz + 0.02f, 1.55f, 0.0f, 2.0f * PI, 0.035f );
        drum( metal, Dark, 0.0f, cy, cz + 0.02f, 0.24f, 0.2f, 0.0f, 18 );
        pipe( metal, Iron, { { 0.0f, cy, cz }, { 0.0f, cy, -1.6f } }, 0.05f );
        box( enamel, Plum, place( 0.0f, cy, -1.85f ), 0.03f, 0.5f, 0.42f );
        // The cistern: a corrugated drum, open, water at the top, the pipe up the tower.
        cyl( metal, Iron, 2.05f, 0.0f, 0.35f, 0.9f, 0.95f, 28 );
        for ( int k = 0; k < 3; ++k ) arc( metal, Dark, 2.05f, 0.2f + k * 0.3f, 0.35f, 0.915f, 0.0f, 2.0f * PI, 0.03f );
        glow( 2.05f, 0.98f, 0.35f, { 0.55f, 0.012f, 0.55f }, { 0.12f, 0.55f, 0.8f, 0.0f } );
        pipe( enamel, Teal,
              { { 0.0f, 3.6f, 0.0f }, { 0.0f, 1.35f, 0.0f }, { 1.3f, 1.35f, 0.3f }, { 1.5f, 1.0f, 0.3f } }, 0.08f );
        post( -1.9f, 0.9f, 2.6f );
        light( -1.9f, 2.4f, 1.6f, "amber", 5.0f, 6.0f );
        light( 1.9f, 1.8f, 1.6f, "cold", 3.0f, 4.6f );
        light( 0.0f, 3.4f, 1.6f, "amber", 3.0f, 5.0f );
        block( 0.0f, 0.0f, 1.45f );
        block( 2.05f, 0.35f, 0.95f );
    }
    else if ( name == "hdfarm" )
    {
        // The farmhouse: a long low house of corrugated polymer under a shallow roof, every window warm, and its door
        // barred, sealed, and tagged.
        soft( metal, Dark, place( 0.0f, 0.18f, 0.0f ), 4.6f, 0.18f, 1.05f, 0.05f );
        soft( enamel, Cream, place( 0.0f, 1.5f, -0.1f ), 4.45f, 1.18f, 0.82f, 0.08f );
        for ( int i = 0; i < 22; ++i )
            box( enamel, Sand, place( -4.2f + i * 0.4f, 1.5f, 0.74f ), 0.035f, 1.14f, 0.012f );
        for ( float s : { -1.0f, 1.0f } )
            soft( enamel, Plum, place( 0.0f, 2.95f, -0.1f + s * 0.52f, 0.0f, s * 0.42f ), 4.75f, 0.07f, 0.62f, 0.03f );
        rod( metal, Steel, 0.0f, 3.22f, -0.1f, 0.07f, 9.4f, 10 );
        for ( float x : { -3.35f, -1.85f, 1.85f, 3.35f } )
        {
            box( metal, Dark, place( x, 1.55f, 0.76f ), 0.56f, 0.5f, 0.04f );
            glow( x, 1.55f, 0.81f, { 0.46f, 0.4f, 0.008f }, Warm );
            box( metal, Dark, place( x, 1.55f, 0.83f ), 0.02f, 0.42f, 0.008f );
            box( metal, Dark, place( x, 1.55f, 0.83f ), 0.48f, 0.02f, 0.008f );
            soft( enamel, Teal, place( x, 0.96f, 0.86f ), 0.6f, 0.05f, 0.1f, 0.02f );
            for ( int k = 0; k < 3; ++k ) ball( cloth, Leaf, x - 0.3f + k * 0.3f, 1.1f, 0.88f, { 0.12f, 0.1f, 0.1f } );
        }
        // The door, the bar across it, the seal and the paper.
        soft( enamel, Teal, place( 0.0f, 1.14f, 0.76f ), 0.62f, 0.92f, 0.06f, 0.03f );
        soft( metal, Steel, place( 0.0f, 1.2f, 0.86f, 0.0f, 0.0f ), 0.82f, 0.07f, 0.035f, 0.02f );
        box( enamel, White2, place( 0.0f, 1.55f, 0.84f ), 0.22f, 0.24f, 0.006f );
        for ( int k = 0; k < 4; ++k )
            box( enamel, Slate, place( 0.0f, 1.66f - k * 0.09f, 0.85f ), 0.16f, 0.012f, 0.002f );
        drum( enamel, Signal, 0.12f, 1.36f, 0.86f, 0.09f, 0.02f, 0.0f, 16 );
        digit( 2, -0.14f, 2.14f, 0.83f, 0.26f, Cream );
        digit( 7, 0.14f, 2.14f, 0.83f, 0.26f, Cream );
        soft( metal, Dark, place( 0.0f, 0.12f, 1.2f ), 0.9f, 0.12f, 0.36f, 0.04f );
        // A rain barrel, a lamp over the door.
        cyl( enamel, Plum, -4.75f, 0.0f, 0.6f, 0.45f, 0.95f, 20 );
        glow( 0.0f, 2.46f, 0.82f, { 0.2f, 0.05f, 0.05f }, White );
        light( 0.0f, 2.4f, 1.9f, "amber", 5.0f, 5.6f );
        light( -3.0f, 1.7f, 1.8f, "amber", 4.4f, 5.0f );
        light( 3.0f, 1.7f, 1.8f, "amber", 4.4f, 5.0f );
        // The porch: a roof on posts before the door, its floor of planks, a bench on it.
        soft( metal, Iron, place( 0.0f, 0.1f, 1.75f ), 3.1f, 0.1f, 0.85f, 0.03f );
        soft( enamel, Plum, place( 0.0f, 2.55f, 1.75f, 0.0f, 0.2f ), 3.3f, 0.05f, 0.95f, 0.02f );
        for ( float x : { -3.0f, -1.1f, 1.1f, 3.0f } )
        {
            cyl( metal, Steel, x, 0.2f, 2.45f, 0.07f, 2.2f, 10 );
            block( x, 2.45f, 0.15f );
        }
        soft( enamel, Teal, place( -2.1f, 0.55f, 1.35f ), 0.75f, 0.07f, 0.25f, 0.02f );
        for ( float x : { -2.7f, -1.5f } ) box( metal, Dark, place( x, 0.36f, 1.35f ), 0.05f, 0.16f, 0.2f );
        // The yard: a low fence to both sides, the wood stack, a trough, washing on its line.
        for ( float s : { -1.0f, 1.0f } )
        {
            for ( int i = 0; i < 6; ++i )
            {
                cyl( metal, Rusty, s * 5.1f, 0.0f, 0.4f + i * 0.62f, 0.055f, 0.8f, 8 );
                block( s * 5.1f, 0.4f + i * 0.62f, 0.3f );
            }
            for ( float y : { 0.35f, 0.7f } ) box( metal, Sand, place( s * 5.1f, y, 1.95f ), 0.025f, 0.03f, 1.55f );
        }
        for ( int r = 0; r < 3; ++r )
            for ( int i = 0; i < 6 - r; ++i )
                drum( enamel, r % 2 ? Rusty : Color{ 120, 84, 64, 255 }, 3.5f + i * 0.27f + r * 0.135f,
                      0.13f + r * 0.23f, 3.0f, 0.13f, 0.7f, 0.0f, 10 );
        block( 4.2f, 3.0f, 0.75f );
        soft( metal, Iron, place( -3.9f, 0.32f, 3.0f ), 0.8f, 0.24f, 0.35f, 0.08f );
        glow( -3.9f, 0.57f, 3.0f, { 0.7f, 0.012f, 0.26f }, { 0.1f, 0.45f, 0.65f, 0.0f } );
        block( -3.9f, 3.0f, 0.75f );
        for ( float x : { 2.2f, 4.7f } ) cyl( metal, Steel, x, 0.0f, 1.2f, 0.045f, 1.9f, 8 );
        rod( metal, Steel, 3.45f, 1.85f, 1.2f, 0.01f, 2.5f, 6 );
        for ( int i = 0; i < 4; ++i )
            box( cloth, i % 2 ? Cream : Teal, place( 2.6f + i * 0.55f, 1.45f, 1.2f ), 0.2f, 0.38f, 0.012f );
        block( 3.45f, 1.2f, 0.4f );
        for ( int i = 0; i < 9; ++i ) block( -4.2f + i * 1.05f, 0.0f, 1.05f );
        block( -4.75f, 0.6f, 0.5f );
    }
    else if ( name == "hdtunnel" )
    {
        // The kitchen garden: three raised beds, the foil tunnel over them rolled back on one side, its hoops bare.
        for ( int i = 0; i < 3; ++i )
        {
            const float x = -2.0f + i * 2.0f;
            soft( metal, Iron, place( x, 0.22f, 0.0f ), 0.72f, 0.22f, 1.65f, 0.04f );
            box( enamel, { 92, 62, 56, 255 }, place( x, 0.45f, 0.0f ), 0.66f, 0.03f, 1.6f );
            for ( int k = 0; k < 9; ++k )
                for ( float s : { -0.34f, 0.0f, 0.34f } )
                {
                    const float z = -1.4f + k * 0.35f, r = 0.1f + 0.08f * rnd( k * 3 + i + (int)( s * 9 ) + 5 );
                    ball( cloth, rnd( k + i * 11 ) > 0.86f ? Sand : Leaf, x + s, 0.5f + r * 0.6f, z, { r, r * 0.8f, r },
                          0.4f, 6 );
                }
            block( x, 0.0f, 0.85f );
        }
        for ( int i = 0; i < 6; ++i )
        {
            const float          z = -1.75f + i * 0.7f;
            std::vector<Vector3> hoopPath;
            for ( int k = 0; k <= 12; ++k )
            {
                const float a = PI * k / 12.0f;
                hoopPath.push_back( { -3.0f * cosf( a ), 0.35f + 1.55f * sinf( a ), z } );
            }
            pipe( metal, Steel, hoopPath, 0.035f );
        }
        for ( float a : { 0.45f, 0.85f, 1.5f, 2.3f, 2.7f } )
            pipe( metal, Iron,
                  { { -3.0f * cosf( a ), 0.35f + 1.55f * sinf( a ), -1.75f },
                    { -3.0f * cosf( a ), 0.35f + 1.55f * sinf( a ), 1.75f } },
                  0.016f );
        // The foil on the far side, in strips (a whole skin would hide the beds).
        for ( int k = 0; k < 5; ++k )
        {
            const float a = 2.25f + k * 0.2f;
            box(
                enamel, k % 2 ? Frost : Color{ 184, 200, 220, 255 },
                by( place( 0.0f, 0.35f, 0.0f ), -3.0f * cosf( a ), 1.55f * sinf( a ), 0.0f, -( a - PI * 0.5f ) * 0.8f ),
                0.012f, 0.26f, 1.7f );
        }
        drum( enamel, Frost, -2.9f, 0.55f, 0.0f, 0.2f, 3.4f, PI * 0.5f, 18 );
        cyl( enamel, Teal, 3.45f, 0.0f, 1.0f, 0.3f, 0.45f, 16 );
        pipe( metal, Steel, { { 3.7f, 0.4f, 1.0f }, { 3.95f, 0.65f, 1.0f } }, 0.03f );
        for ( float x : { -1.0f, 1.0f } ) glow( x, 1.82f, 0.0f, { 0.09f, 0.03f, 0.5f }, { 3.8f, 1.6f, 4.0f, 0.0f } );
        light( -1.0f, 2.0f, 0.4f, "soft", 3.4f, 4.4f );
        light( 1.0f, 2.0f, 0.4f, "soft", 3.4f, 4.4f );
        light( 2.8f, 2.2f, 1.8f, "amber", 3.0f, 4.4f );
    }
    else if ( name == "hdwell" )
    {
        // The well: a ring of set stone, its windlass under a little roof, the bucket on its chain.
        cyl( metal, Dark, 0.0f, 0.0f, 0.0f, 1.45f, 0.08f, 30 );
        for ( int i = 0; i < 16; ++i )
        {
            const float a = i * PI / 8.0f;
            for ( int k = 0; k < 2; ++k )
                soft( enamel, ( i + k ) % 3 ? Color{ 156, 126, 132, 255 } : Color{ 180, 150, 140, 255 },
                      place( 0.95f * cosf( a + k * 0.2f ), 0.22f + k * 0.34f, 0.95f * sinf( a + k * 0.2f ),
                             -( a + k * 0.2f ) ),
                      0.19f, 0.15f, 0.22f, 0.06f );
        }
        hoop( metal, Iron, 0.0f, 0.0f, 0.0f, 0.001f, 0.0f, 0.1f, 0.001f );
        arc( metal, Steel, 0.0f, 0.82f, 0.0f, 0.95f, 0.0f, 2.0f * PI, 0.06f );
        glow( 0.0f, 0.4f, 0.0f, { 0.55f, 0.012f, 0.55f }, { 0.04f, 0.28f, 0.45f, 0.0f } );
        for ( float s : { -1.15f, 1.15f } ) box( metal, Dark, place( s, 1.2f, 0.0f ), 0.09f, 1.2f, 0.09f );
        rod( metal, Iron, 0.0f, 1.75f, 0.0f, 0.13f, 2.4f, 14 );
        for ( int i = 0; i < 6; ++i ) rod( metal, Sand, -0.3f + i * 0.12f, 1.75f, 0.0f, 0.17f, 0.07f, 14 );
        wheel( Teal, 1.45f, 1.75f, 0.0f, 0.34f );
        for ( float s : { -1.0f, 1.0f } )
            soft( enamel, Plum, place( 0.0f, 2.62f, s * 0.38f, 0.0f, s * 0.6f ), 1.4f, 0.05f, 0.5f, 0.02f );
        pipe( metal, Steel, { { 0.2f, 1.6f, 0.0f }, { 0.2f, 1.05f, 0.0f } }, 0.012f );
        lathe( metal, Iron, 0.2f, 0.78f, 0.0f, { { 0.0f, 0.0f }, { 0.17f, 0.0f }, { 0.22f, 0.3f }, { 0.2f, 0.3f } },
               16 );
        for ( float x : { -1.8f, -2.2f } ) cyl( enamel, Teal, x, 0.0f, 0.9f - ( x + 2.0f ) * 0.8f, 0.24f, 0.4f, 16 );
        // The trough it fills, and the hand cart with its cans.
        soft( metal, Iron, place( -2.55f, 0.34f, -0.5f ), 0.42f, 0.26f, 1.1f, 0.08f );
        glow( -2.55f, 0.61f, -0.5f, { 0.32f, 0.012f, 1.0f }, { 0.1f, 0.45f, 0.65f, 0.0f } );
        pipe( metal, Steel, { { -1.0f, 0.95f, -0.2f }, { -1.9f, 0.9f, -0.45f }, { -2.35f, 0.7f, -0.5f } }, 0.05f );
        block( -2.55f, -0.5f, 0.7f );
        soft( enamel, Rusty, place( 2.7f, 0.62f, 0.8f ), 0.85f, 0.06f, 0.55f, 0.02f );
        for ( float s : { -1.0f, 1.0f } )
        {
            box( enamel, Sand, place( 2.7f, 0.84f, 0.8f + s * 0.52f ), 0.85f, 0.18f, 0.03f );
            std::vector<Vector3> rim;
            for ( int i = 0; i <= 20; ++i )
                rim.push_back( { 2.6f + 0.42f * cosf( i * PI / 10.0f ), 0.43f + 0.42f * sinf( i * PI / 10.0f ),
                                 0.8f + s * 0.66f } );
            pipe( metal, Dark, rim, 0.05f );
            pipe( metal, Steel, { { 3.5f, 0.66f, 0.8f + s * 0.4f }, { 4.3f, 0.45f, 0.8f + s * 0.4f } }, 0.035f );
        }
        for ( int i = 0; i < 3; ++i )
        {
            cyl( enamel, i == 1 ? Cream : Teal, 2.25f + i * 0.45f, 0.68f, 0.8f, 0.19f, 0.5f, 14 );
            cyl( metal, Steel, 2.25f + i * 0.45f, 1.18f, 0.8f, 0.07f, 0.07f, 8 );
        }
        block( 2.7f, 0.8f, 0.85f );
        post( 1.9f, -0.8f, 2.8f );
        light( 1.9f, 2.6f, 0.0f, "amber", 5.0f, 5.6f );
        light( -1.0f, 1.6f, 1.6f, "cold", 2.6f, 4.0f );
        block( 0.0f, 0.0f, 1.25f );
    }
    else if ( name == "hdtrailer" )
    {
        // The crawler's trailer: tracks, a flat bed, a mountain of household goods with a numbered tag on each.
        for ( float s : { -1.0f, 1.0f } )
        {
            soft( metal, Dark, place( 0.0f, 0.34f, s * 1.0f ), 2.6f, 0.34f, 0.24f, 0.24f );
            for ( int i = 0; i < 7; ++i )
                drum( metal, Steel, -2.1f + i * 0.7f, 0.34f, s > 0 ? 1.27f : -1.33f, 0.22f, 0.06f, 0.0f, 16 );
        }
        soft( metal, Iron, place( 0.0f, 0.78f, 0.0f ), 2.7f, 0.08f, 1.15f, 0.03f );
        for ( float s : { -1.0f, 1.0f } )
            box( m_kit.m_hazard, WHITE, place( s * 2.72f, 0.78f, 0.0f ), 0.02f, 0.09f, 1.15f );
        pipe( metal, Steel, { { -2.7f, 0.78f, 0.0f }, { -3.7f, 0.5f, 0.0f } }, 0.08f );
        // The goods: beds, a stove, bundles, chairs' legs in the air, a clock.
        soft( cloth, Sand, place( -1.55f, 1.05f, -0.35f, 0.1f ), 0.95f, 0.18f, 0.7f, 0.12f );
        soft( cloth, Plum, place( -1.5f, 1.38f, -0.3f, -0.15f ), 0.85f, 0.14f, 0.62f, 0.1f );
        soft( enamel, Cream, place( 0.0f, 1.25f, -0.55f ), 0.45f, 0.4f, 0.4f, 0.05f );
        for ( float x : { -0.2f, 0.2f } ) drum( metal, Dark, x, 1.66f, -0.45f, 0.13f, 0.03f, 0.0f, 14 );
        soft( enamel, Teal, place( 1.1f, 1.3f, -0.4f, 0.3f ), 0.5f, 0.44f, 0.5f, 0.05f );
        soft( enamel, Rusty, place( 2.1f, 1.14f, 0.3f, -0.2f ), 0.42f, 0.28f, 0.55f, 0.04f );
        for ( int i = 0; i < 6; ++i )
        {
            const float x = -0.5f + i * 0.45f + 0.1f * rnd( i ), z = 0.5f - 0.1f * ( i % 2 );
            ball( cloth,
                  i % 3 == 0   ? Olive
                  : i % 3 == 1 ? Sand
                               : Slate,
                  x, 1.14f + 0.1f * ( i % 3 ), z, { 0.34f, 0.26f, 0.3f }, 0.3f, 8 );
            tag( x, 1.28f + 0.1f * ( i % 3 ), z + 0.34f, 0.2f * rnd( i + 9 ) );
        }
        // Chairs upside down on top, a lamp shade, a child's wheeled horse.
        for ( float x : { -0.7f, 1.5f } )
        {
            soft( enamel, Cream, place( x, 1.8f, -0.45f, 0.4f ), 0.28f, 0.04f, 0.28f, 0.02f );
            for ( float dx : { -0.22f, 0.22f } )
                for ( float dz : { -0.22f, 0.22f } )
                    box( metal, Steel, place( x + dx, 2.07f, -0.45f + dz ), 0.025f, 0.25f, 0.025f );
        }
        cyl( cloth, Sand, 0.55f, 1.72f, -0.1f, 0.24f, 0.28f, 14 );
        soft( enamel, Signal, place( 2.0f, 1.66f, -0.3f ), 0.3f, 0.16f, 0.1f, 0.05f );
        for ( float x : { 1.8f, 2.2f } ) drum( metal, Dark, x, 1.5f, -0.18f, 0.1f, 0.04f, 0.0f, 12 );
        for ( float x : { -1.55f, 0.0f, 1.1f, 2.1f } ) tag( x, 1.56f + ( x > 0 ? 0.1f : 0.0f ), 0.12f, 0.1f );
        pipe( cloth, Signal,
              { { -2.4f, 0.9f, 1.1f }, { -1.2f, 1.9f, 0.0f }, { 0.4f, 1.9f, -0.2f }, { 2.4f, 0.9f, 1.1f } }, 0.03f );
        post( 3.4f, -0.9f, 3.2f );
        light( 3.2f, 3.0f, 0.2f, "amber", 6.0f, 6.0f );
        light( -1.6f, 2.6f, 1.6f, "amber", 4.0f, 5.0f );
        for ( int i = 0; i < 6; ++i ) block( -2.4f + i * 0.95f, 0.0f, 1.25f );
    }
    else if ( name == "hdburnt" )
    {
        // What the flamethrowers leave: a house's charred walls, the fallen roof beams, embers that still glow.
        box( enamel, Char, place( 0.0f, 0.03f, 0.0f ), 3.3f, 0.02f, 2.3f );
        for ( int i = 0; i < 16; ++i )
        {
            const float x = -3.0f + i * 0.4f, h = 0.55f + 0.9f * rnd( i ) + ( i < 3 || i > 12 ? 0.6f : 0.0f );
            soft( enamel, i % 2 ? Char : Color{ 54, 42, 40, 255 }, place( x, h * 0.5f, -1.9f, 0.04f * rnd( i + 3 ) ),
                  0.18f, h * 0.5f, 0.12f, 0.03f );
            if ( rnd( i + 30 ) > 0.55f ) glow( x, h - 0.08f, -1.76f, { 0.1f, 0.03f, 0.012f }, Ember );
        }
        for ( float s : { -3.1f, 3.1f } )
            for ( int i = 0; i < 6; ++i )
            {
                const float h = 0.4f + 0.95f * rnd( i + (int)( s * 5 ) + 70 ) * ( 1.0f - i * 0.1f );
                soft( enamel, Char, place( s, h * 0.5f, -1.6f + i * 0.55f ), 0.13f, h * 0.5f, 0.24f, 0.03f );
            }
        // Fallen beams.
        const float beam[5][4] = { { -2.4f, -1.2f, 0.4f, 1.0f },
                                   { -0.4f, -1.6f, -1.4f, 0.9f },
                                   { 1.2f, -1.3f, 2.6f, 1.4f },
                                   { 0.6f, 0.6f, -1.5f, 0.3f },
                                   { -1.4f, 0.9f, 1.9f, 0.55f } };
        for ( const auto &b : beam )
            pipe( enamel, Char, { { b[0], b[3], b[1] }, { b[0] + b[2], 0.14f, b[1] + 1.3f } }, 0.13f );
        // The stove and its chimney still stand; a bed's iron frame.
        cyl( metal, Iron, -2.2f, 0.0f, -0.9f, 0.45f, 0.8f, 18 );
        pipe( metal, Iron, { { -2.2f, 0.8f, -0.9f }, { -2.2f, 3.2f, -0.9f } }, 0.13f );
        for ( float x : { 1.2f, 2.5f } )
            for ( float z : { -0.6f, 0.8f } ) cyl( metal, Steel, x, 0.0f, z, 0.04f, 0.5f, 6 );
        for ( float z : { -0.6f, 0.8f } ) rod( metal, Steel, 1.85f, 0.5f, z, 0.04f, 1.4f, 8 );
        for ( int i = 0; i < 6; ++i ) rod( metal, Iron, 1.85f, 0.42f, -0.45f + i * 0.23f, 0.02f, 1.3f, 6 );
        for ( int i = 0; i < 26; ++i )
        {
            const float x = -2.8f + 5.6f * rnd( i + 100 ), z = -1.5f + 3.0f * rnd( i + 140 );
            if ( i % 3 == 0 )
                glow( x, 0.09f, z, { 0.08f, 0.03f, 0.08f }, Ember );
            else
                ball( enamel, i % 2 ? Char : Color{ 92, 84, 82, 255 }, x, 0.1f, z, { 0.22f, 0.1f, 0.2f }, 0.6f, 6 );
        }
        light( -1.0f, 0.7f, -0.4f, "red", 5.0f, 5.2f, 0.25f );
        light( 1.8f, 0.6f, 0.4f, "red", 3.6f, 4.4f, 0.3f );
        light( 0.0f, 3.0f, 1.8f, "amber", 3.0f, 6.0f );
        for ( int i = 0; i < 6; ++i ) block( -2.9f + i * 1.15f, -1.85f, 0.55f );
        block( -2.2f, -0.9f, 0.55f );
        block( 1.85f, 0.1f, 0.8f );
    }
    else if ( name == "hdboard" )
    {
        // The notice board: the clearing order in large print on a lit board under a hood, papers over papers.
        for ( float x : { -1.85f, 1.85f } )
        {
            cyl( metal, Dark, x, 0.0f, 0.25f, 0.1f, 2.75f, 12 );
            block( x, 0.25f, 0.2f );
        }
        soft( metal, Dark, place( 0.0f, 1.75f, 0.2f ), 1.82f, 0.94f, 0.07f, 0.03f );
        show( "hdboard", place( 0.0f, 1.8f, 0.2f ), 0.0f, 1.3f, 0.82f, 0.085f, false );
        soft( enamel, Plum, place( 0.0f, 2.86f, 0.4f, 0.0f, 0.28f ), 2.05f, 0.05f, 0.36f, 0.02f );
        glow( 0.0f, 2.74f, 0.55f, { 1.6f, 0.03f, 0.04f }, White );
        for ( int i = 0; i < 9; ++i )
        {
            const float x = ( i % 2 ? 1.0f : -1.0f ) * ( 1.48f + 0.15f * rnd( i ) ), y = 1.12f + ( i / 2 ) * 0.32f;
            box( enamel, i % 3 ? White2 : Cream, place( x, y, 0.29f + i * 0.003f, 0.0f ), 0.14f, 0.17f, 0.004f );
            box( enamel, Slate, place( x, y + 0.06f, 0.3f + i * 0.003f ), 0.09f, 0.012f, 0.002f );
        }
        soft( metal, Iron, place( 0.0f, 0.55f, 0.36f ), 1.0f, 0.04f, 0.18f, 0.02f );
        light( 0.0f, 2.5f, 1.4f, "cold", 5.0f, 5.4f );
        light( -2.4f, 1.4f, 1.0f, "amber", 2.4f, 3.6f );
        for ( float x : { -1.0f, 0.0f, 1.0f } ) block( x, 0.2f, 0.5f );
    }
    else if ( name == "hdkennel" )
    {
        // The hounds' kennels: five barred boxes under one roof, straw of shredded foil, bowls, chains, eyes in two.
        soft( metal, Dark, place( 0.0f, 0.12f, 0.85f ), 4.1f, 0.12f, 0.9f, 0.04f );
        for ( int i = 0; i < 6; ++i )
        {
            const float x = -4.0f + i * 1.6f;
            box( enamel, Olive, place( x, 0.85f, 0.75f ), 0.07f, 0.75f, 0.75f );
            block( x, 0.9f, 0.3f );
        }
        box( enamel, Slate, place( 0.0f, 0.85f, 0.05f ), 4.0f, 0.75f, 0.05f );
        soft( enamel, Olive, place( 0.0f, 1.74f, 0.38f, 0.0f, 0.14f ), 4.2f, 0.07f, 0.55f, 0.03f );
        for ( int i = 0; i < 12; ++i )
            box( enamel, Slate, place( -3.85f + i * 0.7f, 1.83f, 0.38f, 0.0f, 0.14f ), 0.04f, 0.02f, 0.55f );
        rod( metal, Iron, 0.0f, 1.56f, 1.52f, 0.045f, 8.1f, 8 );
        for ( int i = 0; i < 5; ++i )
        {
            const float x = -3.2f + i * 1.6f;
            for ( int k = -4; k <= 4; ++k )
                if ( !( i == 2 && k < 2 ) ) cyl( metal, Steel, x + k * 0.16f, 0.22f, 1.52f, 0.025f, 1.4f, 6 );
            rod( metal, Iron, x, 1.0f, 1.53f, 0.03f, 1.45f, 8 );
            digit( i + 1, x, 1.7f, 1.56f, 0.2f, Cream );
            for ( int k = 0; k < 5; ++k )
                ball( cloth, Frost, x - 0.45f + 0.22f * k, 0.27f, 0.7f + 0.35f * rnd( i * 7 + k ),
                      { 0.2f, 0.06f, 0.16f }, 0.7f, 6 );
            if ( i == 1 || i == 4 )
                for ( float e : { -0.1f, 0.1f } ) glow( x + e, 0.72f, 0.2f, { 0.035f, 0.02f, 0.012f }, Red );
            lathe( metal, Iron, x + 0.3f, 0.02f, 2.05f, { { 0.0f, 0.02f }, { 0.2f, 0.0f }, { 0.26f, 0.12f } }, 14 );
        }
        pipe( metal, Steel, { { -0.3f, 0.3f, 1.5f }, { -0.5f, 0.06f, 1.9f }, { -0.15f, 0.05f, 2.3f } }, 0.035f );
        hoop( metal, Signal, -0.15f, 0.16f, 2.3f, 0.14f, 0.0f, 2.0f * PI, 0.03f );
        // The run before them: wire on posts to both sides and along the front, a gate left open, bones.
        for ( float s : { -1.0f, 1.0f } )
        {
            for ( int i = 0; i < 5; ++i )
            {
                cyl( metal, Iron, s * 4.35f, 0.0f, 1.8f + i * 0.6f, 0.045f, 1.3f, 8 );
                block( s * 4.35f, 1.8f + i * 0.6f, 0.3f );
            }
            for ( float y : { 0.4f, 0.75f, 1.1f } )
                box( metal, Steel, place( s * 4.35f, y, 3.0f ), 0.012f, 0.012f, 1.2f );
            for ( int i = 0; i < 4; ++i )
            {
                const float x = s * ( 4.35f - i * 0.75f );
                cyl( metal, Iron, x, 0.0f, 4.2f, 0.045f, 1.0f, 8 );
                block( x, 4.2f, 0.3f );
            }
            for ( float y : { 0.35f, 0.65f, 0.95f } ) rod( metal, Steel, s * 3.2f, y, 4.2f, 0.012f, 2.3f, 6 );
        }
        for ( int i = 0; i < 9; ++i )
        {
            const float x = -3.4f + 6.8f * rnd( i + 40 ), z = 2.3f + 1.6f * rnd( i + 60 );
            pipe( enamel, Cream, { { x, 0.05f, z }, { x + 0.28f, 0.05f, z + 0.12f * ( i % 3 - 1 ) } }, 0.035f );
            ball( enamel, Cream, x, 0.06f, z, { 0.06f, 0.05f, 0.06f }, 0.0f, 5 );
        }
        post( -4.6f, 1.8f, 2.8f );
        post( 4.6f, 1.8f, 2.8f );
        light( -3.0f, 2.3f, 2.2f, "amber", 4.4f, 5.4f );
        light( 3.0f, 2.3f, 2.2f, "amber", 4.4f, 5.4f );
        for ( int i = 0; i < 7; ++i ) block( -3.6f + i * 1.2f, 0.55f, 0.85f );
    }
    else if ( name == "hdgate" )
    {
        // The camp's gate: two tall posts, a fence of wire either side, a boom barrier and the counting desk with its
        // number.
        for ( float s : { -1.0f, 1.0f } )
        {
            soft( metal, Dark, place( s * 2.1f, 1.7f, -0.6f ), 0.2f, 1.7f, 0.2f, 0.04f );
            glow( s * 2.1f, 3.5f, -0.6f, { 0.14f, 0.08f, 0.14f }, White );
            for ( int i = 0; i < 5; ++i )
            {
                const float x = s * ( 2.5f + i * 0.62f );
                cyl( metal, Iron, x, 0.0f, -0.6f, 0.05f, 2.4f, 8 );
                for ( int k = 0; k < 6; ++k )
                    rod( metal, Steel, x + s * 0.31f, 0.3f + k * 0.4f, -0.6f, 0.012f, 0.62f, 6 );
                hoop( metal, Steel, x + s * 0.31f, 2.45f, -0.6f, 0.2f, 0.0f, 2.0f * PI, 0.012f );
                block( x, -0.6f, 0.35f );
            }
            block( s * 2.1f, -0.6f, 0.3f );
        }
        rod( metal, Dark, 0.0f, 3.3f, -0.6f, 0.1f, 4.3f, 10 );
        soft( enamel, Plum, place( 0.0f, 2.95f, -0.6f ), 1.4f, 0.26f, 0.05f, 0.02f );
        digit( 3, -0.3f, 2.95f, -0.53f, 0.34f, Cream );
        digit( 1, 0.3f, 2.95f, -0.53f, 0.34f, Cream );
        // The boom, up on one side.
        soft( metal, Dark, place( -1.85f, 0.55f, 0.1f ), 0.2f, 0.55f, 0.2f, 0.04f );
        for ( int i = 0; i < 8; ++i )
            box( enamel, i % 2 ? Signal : Cream,
                 by( place( -1.85f, 1.05f, 0.1f ), 0.17f + i * 0.34f, i * 0.14f, 0.0f, 0.39f ), 0.19f, 0.055f, 0.055f );
        // The desk under its hood, the screen with the count.
        soft( enamel, Slate, place( 1.55f, 0.5f, 0.9f ), 0.95f, 0.5f, 0.38f, 0.05f );
        soft( enamel, Cream, place( 1.55f, 1.04f, 0.9f ), 1.02f, 0.04f, 0.45f, 0.02f );
        soft( metal, Dark, place( 1.25f, 1.34f, 0.72f, 0.0f, -0.25f ), 0.34f, 0.24f, 0.03f, 0.02f );
        show( "hdcount", place( 1.25f, 1.34f, 0.72f, 0.0f, -0.25f ), 0.0f, 0.3f, 0.21f, 0.035f, false );
        for ( int i = 0; i < 4; ++i ) tag( 1.75f + i * 0.13f, 1.1f, 1.02f, 0.3f * i );
        for ( float x : { 0.85f, 2.25f } ) cyl( metal, Steel, x, 1.08f, 1.15f, 0.03f, 1.0f, 8 );
        soft( enamel, Plum, place( 1.55f, 2.15f, 0.8f, 0.0f, 0.18f ), 1.15f, 0.05f, 0.62f, 0.02f );
        light( 1.4f, 1.9f, 1.3f, "white", 4.0f, 4.6f );
        light( -2.1f, 3.2f, 0.6f, "white", 4.4f, 6.0f );
        light( 2.1f, 3.2f, 0.6f, "white", 4.4f, 6.0f );
        block( 1.55f, 0.9f, 0.9f );
        block( -1.85f, 0.1f, 0.3f );
    }
    else if ( name == "hddwell" || name == "hddwell1" )
    {
        // A row of container dwellings: each its colour, its door, its number, a lamp, a chimney pipe.
        // (Where three do not fit: one.)
        const bool one = name == "hddwell1";
        for ( int i = one ? 1 : 0; i < ( one ? 2 : 3 ); ++i )
        {
            const float x = -3.1f + i * 3.1f;
            const Color k = i == 0 ? Plum : i == 1 ? Teal : Sand;
            soft( enamel, k, place( x, 1.25f, 0.95f ), 1.45f, 1.15f, 0.92f, 0.07f );
            for ( int r = 0; r < 9; ++r )
                box( enamel, k, place( x - 1.3f + r * 0.325f, 2.42f, 0.95f ), 0.06f, 0.035f, 0.9f );
            box( metal, Dark, place( x, 0.07f, 0.95f ), 1.48f, 0.07f, 0.95f );
            soft( metal, Dark, place( x - 0.55f, 1.05f, 1.88f ), 0.5f, 0.92f, 0.03f, 0.02f );
            box( enamel, Cream, place( x - 0.55f, 1.6f, 1.92f ), 0.34f, 0.2f, 0.008f );
            digit( 2 + i, x - 0.7f, 1.6f, 1.93f, 0.3f, Char );
            digit( 4 + i * 3, x - 0.4f, 1.6f, 1.93f, 0.3f, Char );
            box( metal, Steel, place( x - 0.2f, 1.05f, 1.93f ), 0.035f, 0.1f, 0.02f );
            box( metal, Dark, place( x + 0.65f, 1.55f, 1.9f ), 0.44f, 0.3f, 0.02f );
            glow( x + 0.65f, 1.55f, 1.93f, { 0.36f, 0.22f, 0.008f }, rnd( i + v ) > 0.35f ? White : Cool );
            for ( int b = 0; b < 3; ++b )
                box( metal, Dark, place( x + 0.45f + b * 0.2f, 1.55f, 1.95f ), 0.016f, 0.3f, 0.008f );
            glow( x - 0.55f, 2.15f, 1.94f, { 0.12f, 0.04f, 0.04f }, White );
            pipe( metal, Iron, { { x + 0.9f, 2.4f, 0.6f }, { x + 0.9f, 3.1f, 0.6f } }, 0.09f );
            cyl( metal, Dark, x + 0.9f, 3.1f, 0.6f, 0.18f, 0.08f, 12 );
            soft( metal, Iron, place( x - 0.55f, 0.1f, 2.2f ), 0.56f, 0.08f, 0.28f, 0.02f );
            if ( i != 1 )
                for ( int c = 0; c < 4; ++c )
                    box( cloth, c % 2 ? Cream : Plum, place( x + 0.2f + c * 0.3f, 2.05f, 1.98f ), 0.12f, 0.18f,
                         0.006f );
            for ( int c = 0; c < 3; ++c ) block( x - 1.0f + c, 0.95f, 0.95f );
        }
        // The row behind, set up on stilts with its walkway: the same boxes, the same numbers going on.
        for ( int i = 0; i < ( one ? 0 : 3 ); ++i )
        {
            const float x = -2.6f + i * 3.1f;
            const Color k = i == 0 ? Sand : i == 1 ? Plum : Teal;
            for ( float dx : { -1.25f, 1.25f } ) cyl( metal, Steel, x + dx, 0.0f, -2.2f, 0.08f, 1.5f, 8 );
            soft( enamel, k, place( x, 2.5f, -2.3f ), 1.42f, 1.0f, 0.85f, 0.07f );
            soft( metal, Dark, place( x - 0.55f, 2.3f, -1.43f ), 0.46f, 0.78f, 0.03f, 0.02f );
            box( enamel, Cream, place( x - 0.55f, 2.8f, -1.39f ), 0.32f, 0.19f, 0.008f );
            digit( 5 + i, x - 0.7f, 2.8f, -1.38f, 0.28f, Char );
            digit( 1 + i * 3, x - 0.4f, 2.8f, -1.38f, 0.28f, Char );
            glow( x + 0.65f, 2.7f, -1.43f, { 0.36f, 0.22f, 0.008f }, i == 1 ? Cool : White );
            for ( int c = 0; c < 3; ++c ) block( x - 1.0f + c, -2.3f, 0.9f );
        }
        if ( !one )
        {
            box( metal, Iron, place( 0.5f, 1.46f, -1.15f ), 4.6f, 0.04f, 0.32f );
            rod( metal, Steel, 0.5f, 2.3f, -0.86f, 0.02f, 9.2f, 6 );
            for ( int i = 0; i < 7; ++i ) cyl( metal, Steel, -4.0f + i * 1.5f, 1.5f, -0.86f, 0.02f, 0.8f, 6 );
        }
        light( 0.0f, 2.4f, 2.8f, "white", 3.4f, 5.0f );
        if ( !one )
        {
            rod( metal, Steel, 1.55f, 2.3f, 2.0f, 0.012f, 4.6f, 6 );
            light( -3.1f, 2.4f, 2.8f, "white", 4.4f, 5.2f );
            light( 3.1f, 2.4f, 2.8f, "white", 4.4f, 5.2f );
        }
    }
    else if ( name == "hdtent" )
    {
        // The delousing tent: a ribbed barrel of white polymer on a frame, a cross on its roof, hoses and a drum of
        // powder.
        std::vector<Vector3> front;
        for ( int i = 0; i < 9; ++i )
        {
            const float a = ( i + 0.5f ) * PI / 9.0f, ry = 1.95f, rz = 1.55f;
            box( enamel, i % 2 ? White2 : Color{ 204, 208, 204, 255 },
                 by( place( 0.0f, 0.1f, 0.0f, PI * 0.5f ), -rz * cosf( a ), ry * sinf( a ), 0.0f,
                     -atan2f( rz * sinf( a ), -ry * cosf( a ) ) + PI * 0.5f ),
                 0.34f, 0.04f, 2.2f );
        }
        for ( float x : { -2.2f, -0.75f, 0.75f, 2.2f } )
        {
            std::vector<Vector3> rib;
            for ( int k = 0; k <= 12; ++k )
            {
                const float a = PI * k / 12.0f;
                rib.push_back( { x, 0.12f + 2.0f * sinf( a ), -1.62f * cosf( a ) } );
            }
            pipe( metal, Steel, rib, 0.055f );
        }
        for ( float s : { -2.24f, 2.24f } )
        {
            box( enamel, Color{ 196, 200, 196, 255 }, place( s, 0.9f, 0.0f ), 0.03f, 0.85f, 1.3f );
            box( metal, Black, place( s * 1.014f, 0.75f, 0.0f ), 0.012f, 0.7f, 0.5f );
        }
        for ( float x : { -0.95f, 0.95f } )
        {
            box( enamel, Signal, place( x, 2.14f, 0.0f ), 0.16f, 0.02f, 0.55f );
            box( enamel, Signal, place( x, 2.14f, 0.0f ), 0.55f, 0.022f, 0.16f );
        }
        glow( -2.3f, 0.95f, 0.0f, { 0.012f, 0.5f, 0.3f }, Cool );
        glow( 2.3f, 0.95f, 0.0f, { 0.012f, 0.5f, 0.3f }, Cool );
        cyl( enamel, Teal, -3.0f, 0.0f, 1.2f, 0.42f, 1.05f, 18 );
        cyl( metal, Steel, -3.0f, 1.05f, 1.2f, 0.1f, 0.14f, 10 );
        pipe( cloth, Slate,
              { { -3.0f, 1.1f, 1.2f }, { -2.7f, 0.15f, 1.6f }, { -1.8f, 0.1f, 1.85f }, { -1.0f, 0.6f, 1.75f } },
              0.06f );
        for ( int i = 0; i < 3; ++i )
            soft( cloth, Cream, place( 3.0f, 0.2f + i * 0.2f, 1.0f, 0.2f * i ), 0.44f, 0.09f, 0.34f, 0.06f );
        post( 3.1f, -1.2f, 3.0f );
        light( -2.7f, 1.6f, 0.4f, "white", 4.0f, 4.6f );
        light( 2.7f, 1.6f, 0.4f, "white", 4.0f, 4.6f );
        light( 0.0f, 3.0f, 2.0f, "white", 3.4f, 5.4f );
        for ( int i = 0; i < 4; ++i ) block( -1.7f + i * 1.15f, 0.0f, 1.55f );
        block( -3.0f, 1.2f, 0.45f );
    }
    else if ( name == "hdmast" )
    {
        // The roll-call mast: a tall lattice with a crown of floodlights, painted numbered ranks around it.
        cyl( metal, Dark, 0.0f, 0.0f, 0.0f, 0.62f, 0.3f, 16 );
        truss( metal, Steel, { 0.0f, 0.2f, 0.0f }, { 0.0f, 5.4f, 0.0f }, 0.24f, 0.04f );
        for ( int i = 0; i < 4; ++i )
        {
            const float a = i * PI * 0.5f, x = 0.62f * sinf( a ), z = 0.62f * cosf( a );
            soft( metal, Dark, place( x, 5.45f, z, a, 0.55f ), 0.34f, 0.2f, 0.14f, 0.03f );
            glow( x * 1.25f, 5.36f, z * 1.25f, { 0.14f, 0.1f, 0.14f }, White );
            block( x * 0.8f, z * 0.8f, 0.3f );
        }
        // Horns, and the ranks painted on the ground: a spot for each.
        for ( float s : { -1.0f, 1.0f } )
            lathe( enamel, Sand, s * 0.4f, 3.55f, 0.0f, { { 0.05f, 0.0f }, { 0.28f, 0.34f } }, 14 );
        for ( int r = 0; r < 3; ++r )
            for ( int i = 0; i < 7; ++i )
            {
                const float x = -2.4f + i * 0.8f, z = 1.35f + r * 0.62f;
                box( enamel, Cream, place( x, 0.02f, z ), 0.2f, 0.008f, 0.04f );
                box( enamel, Cream, place( x, 0.02f, z + 0.14f ), 0.04f, 0.008f, 0.14f );
            }
        arc( enamel, Signal, 0.0f, 0.03f, 0.0f, 1.0f, 0.0f, 2.0f * PI, 0.025f );
        light( 0.0f, 4.6f, 2.0f, "white", 8.0f, 9.0f );
        light( -2.2f, 3.0f, 0.4f, "white", 3.4f, 5.0f );
        light( 2.2f, 3.0f, 0.4f, "white", 3.4f, 5.0f );
        block( 0.0f, 0.0f, 0.65f );
    }
    else if ( name == "hdtank" )
    {
        // Two frozen water tanks on stilts, rimed white towards the night, icicles under them.
        for ( float x : { -1.55f, 1.55f } )
        {
            for ( float dx : { -0.75f, 0.75f } )
                for ( float dz : { -0.75f, 0.75f } )
                    pipe( metal, Steel, { { x + dx, 0.0f, dz }, { x + dx * 0.7f, 1.2f, dz * 0.7f } }, 0.07f );
            cyl( metal, Iron, x, 1.15f, 0.0f, 1.18f, 1.6f, 30 );
            for ( int k = 0; k < 3; ++k ) arc( metal, Dark, x, 1.3f + k * 0.62f, 0.0f, 1.2f, 0.0f, 2.0f * PI, 0.045f );
            lathe( enamel, Frost, x, 2.74f, 0.0f, { { 1.2f, 0.0f }, { 0.9f, 0.28f }, { 0.4f, 0.4f }, { 0.0f, 0.42f } },
                   30 );
            for ( int i = 0; i < 22; ++i )
            {
                const float a = i * PI / 11.0f, len = 0.12f + 0.34f * rnd( i + (int)x + 8 );
                cyl( enamel, Frost, x + 1.2f * cosf( a ), 2.74f - len, 1.2f * sinf( a ), 0.035f, len, 5 );
                if ( i % 4 == 0 )
                    ball( enamel, Frost, x + 1.15f * cosf( a ), 1.2f, 1.15f * sinf( a ), { 0.25f, 0.2f, 0.25f }, 0.6f,
                          6 );
            }
            block( x, 0.0f, 1.15f );
        }
        pipe( enamel, Teal,
              { { -1.55f, 1.15f, 0.9f }, { -1.55f, 0.6f, 1.45f }, { 1.55f, 0.6f, 1.45f }, { 1.55f, 1.15f, 0.9f } },
              0.11f );
        wheel( Signal, 0.0f, 0.62f, 1.62f, 0.34f );
        gauge( -0.8f, 0.62f, 1.62f, 0.22f, -0.8f, true );
        for ( int i = 0; i < 16; ++i )
            ball( enamel, Frost, -3.0f + 6.0f * rnd( i + 50 ), 0.06f, -1.4f + 3.0f * rnd( i + 80 ),
                  { 0.45f, 0.09f, 0.35f }, 0.5f, 8 );
        light( 0.0f, 2.4f, 2.0f, "cold", 3.0f, 5.0f );
        light( -3.2f, 1.2f, 0.6f, "cold", 2.4f, 4.0f );
        light( 3.2f, 1.2f, 0.6f, "cold", 2.4f, 4.0f );
    }
    else if ( name == "hdradio" )
    {
        // The transmitter: a guyed lattice mast, two dishes, the cabinet at its foot with its row of lamps.
        cyl( metal, Dark, 0.0f, 0.0f, 0.0f, 0.55f, 0.25f, 14 );
        truss( metal, Signal, { 0.0f, 0.2f, 0.0f }, { 0.0f, 3.0f, 0.0f }, 0.3f, 0.035f );
        truss( metal, Cream, { 0.0f, 3.0f, 0.0f }, { 0.0f, 5.6f, 0.0f }, 0.2f, 0.028f );
        for ( int i = 0; i < 4; ++i )
        {
            const float a = i * PI * 0.5f + PI * 0.25f, x = 2.6f * sinf( a ), z = 2.0f * cosf( a );
            pipe( metal, Steel, { { 0.0f, 4.6f, 0.0f }, { x, 0.05f, z } }, 0.014f );
            cyl( metal, Iron, x, 0.0f, z, 0.16f, 0.12f, 8 );
        }
        for ( float s : { -1.0f, 1.0f } )
        {
            const float y = s > 0 ? 3.5f : 2.45f;
            lathe( enamel, White2, s * 0.55f, y, 0.2f,
                   { { 0.0f, 0.0f }, { 0.32f, 0.04f }, { 0.55f, 0.18f }, { 0.58f, 0.2f }, { 0.0f, 0.08f } }, 24 );
            pipe( metal, Iron, { { 0.0f, y, 0.0f }, { s * 0.55f, y, 0.2f } }, 0.04f );
        }
        glow( 0.0f, 5.72f, 0.0f, { 0.09f, 0.11f, 0.09f }, Cool );
        soft( enamel, Slate, place( 1.9f, 0.8f, -0.4f ), 0.75f, 0.8f, 0.42f, 0.05f );
        show( "cams", place( 1.9f, 1.12f, -0.4f ), 0.0f, 0.55f, 0.32f, 0.43f, false );
        for ( int i = 0; i < 8; ++i )
            glow( 1.35f + i * 0.16f, 0.48f, 0.05f, { 0.04f, 0.04f, 0.012f }, i % 3 ? Cool : White );
        pipe( cloth, Black, { { 1.3f, 0.3f, -0.3f }, { 0.8f, 0.06f, 0.4f }, { 0.2f, 0.2f, 0.2f } }, 0.05f );
        light( 1.8f, 1.6f, 1.2f, "cold", 3.6f, 4.4f );
        light( -1.6f, 2.6f, 1.4f, "cold", 4.4f, 5.6f );
        light( 0.0f, 5.0f, 0.8f, "cold", 3.0f, 5.0f );
        block( 0.0f, 0.0f, 0.6f );
        block( 1.9f, -0.4f, 0.75f );
    }
    else if ( name == "hddepot" )
    {
        // The flamethrowers' fuel: three lying tanks in a bund of metal plate, the racks of flamers, the hazard paint.
        soft( metal, Dark, place( 0.0f, 0.12f, 0.1f ), 3.7f, 0.12f, 1.9f, 0.04f );
        for ( float s : { -1.0f, 1.0f } )
        {
            box( m_kit.m_hazard, WHITE, place( 0.0f, 0.34f, s * 1.95f + 0.1f ), 3.7f, 0.16f, 0.05f );
            box( m_kit.m_hazard, WHITE, place( s * 3.72f, 0.34f, 0.1f ), 0.05f, 0.16f, 1.95f );
        }
        for ( int i = 0; i < 3; ++i )
        {
            const float x = -2.25f + i * 2.25f;
            for ( float dz : { -0.6f, 0.5f } ) box( metal, Iron, place( x, 0.4f, dz - 0.35f ), 0.75f, 0.24f, 0.12f );
            drum( enamel, i == 1 ? Signal : Olive, x, 1.15f, -0.35f, 0.72f, 1.9f, 0.0f, 28 );
            for ( float z : { -0.95f, -0.35f, 0.25f } )
                hoop( metal, Steel, x, 1.15f, z, 0.74f, 0.0f, 2.0f * PI, 0.03f );
            drum( metal, Dark, x, 1.15f, 0.62f, 0.5f, 0.04f, 0.0f, 24 );
            gauge( x, 1.3f, 0.68f, 0.18f, 0.6f, true );
            cyl( metal, Steel, x, 1.82f, -0.35f, 0.14f, 0.2f, 10 );
            block( x, -0.35f, 0.95f );
        }
        pipe( enamel, Rusty,
              { { -2.25f, 2.05f, -0.35f }, { 2.25f, 2.05f, -0.35f }, { 3.1f, 1.6f, -0.35f }, { 3.1f, 0.9f, 1.0f } },
              0.09f );
        // Six flamers on their rack: tank, pipe, nozzle, the pilot light.
        rod( metal, Steel, -1.0f, 1.2f, 1.3f, 0.04f, 3.4f, 8 );
        for ( float x : { -2.7f, 0.7f } ) cyl( metal, Dark, x, 0.2f, 1.3f, 0.05f, 1.0f, 8 );
        for ( int i = 0; i < 6; ++i )
        {
            const float x = -2.45f + i * 0.58f;
            cyl( enamel, Olive, x, 0.3f, 1.42f, 0.13f, 0.55f, 12 );
            pipe( metal, Dark, { { x, 0.85f, 1.42f }, { x + 0.12f, 1.2f, 1.45f }, { x + 0.18f, 1.62f, 1.5f } },
                  0.035f );
            glow( x + 0.19f, 1.66f, 1.51f, { 0.025f, 0.035f, 0.025f }, Cool );
        }
        post( 3.2f, 1.6f, 2.8f, Cool );
        light( 1.8f, 2.4f, 1.8f, "cold", 5.0f, 5.6f );
        light( -2.0f, 2.2f, 1.6f, "cold", 3.0f, 4.6f );
        block( -1.0f, 1.35f, 0.7f );
        block( 0.2f, 1.35f, 0.5f );
        block( -2.2f, 1.35f, 0.5f );
    }
    else if ( name == "hdfuel" )
    {
        // A fuel bowser and its lines across the landing ground.
        soft( metal, Dark, place( -0.4f, 0.22f, 0.0f ), 0.75f, 0.12f, 0.45f, 0.03f );
        drum( enamel, v % 2 ? Olive : Signal, -0.4f, 0.72f, 0.0f, 0.42f, 1.3f, PI * 0.5f, 18 );
        for ( float x : { -0.9f, 0.1f } )
        {
            hoop( metal, Steel, x, 0.72f, 0.0f, 0.001f, 0.0f, 0.1f, 0.001f );
            drum( metal, Dark, x, 0.2f, 0.48f, 0.2f, 0.1f, 0.0f, 12 );
        }
        gauge( -0.4f, 0.8f, 0.44f, 0.14f, 0.3f, true );
        for ( float z : { -0.25f, 0.3f } )
            pipe( cloth, Black,
                  { { 0.25f, 0.6f, z * 0.4f },
                    { 0.65f, 0.08f, z },
                    { 1.1f, 0.07f, z * 2.2f },
                    { 1.6f, 0.07f, z * 1.2f } },
                  0.07f );
        cyl( metal, Iron, 1.65f, 0.0f, 0.3f, 0.14f, 0.28f, 10 );
        glow( 1.65f, 0.32f, 0.3f, { 0.06f, 0.03f, 0.06f }, Cool );
        block( -0.4f, 0.0f, 0.8f );
    }
    else if ( name == "hdreel" )
    {
        // A cable drum on its side cheeks, its end run out over the ground.
        for ( float s : { -0.55f, 0.55f } )
        {
            drum( enamel, Sand, s, 0.72f, 0.0f, 0.72f, 0.09f, PI * 0.5f, 22 );
            drum( metal, Dark, s * 1.12f, 0.72f, 0.0f, 0.16f, 0.05f, PI * 0.5f, 10 );
        }
        drum( cloth, Black, 0.0f, 0.72f, 0.0f, 0.46f, 1.0f, PI * 0.5f, 18 );
        pipe( cloth, Black,
              { { 0.2f, 0.3f, 0.3f }, { 0.4f, 0.06f, 0.9f }, { -0.5f, 0.05f, 1.2f }, { -1.3f, 0.05f, 0.9f } }, 0.06f );
        soft( enamel, Signal, place( -1.35f, 0.14f, 0.9f, 0.5f ), 0.22f, 0.14f, 0.16f, 0.04f );
        block( 0.0f, 0.0f, 0.7f );
    }
    else if ( name == "hdtie" )
    {
        // Tie-down blocks with their rings and chains.
        for ( int i = 0; i < 3; ++i )
        {
            const float x = -0.85f + i * 0.85f, z = 0.25f * ( ( i + (int)v ) % 2 ) - 0.1f;
            soft( metal, Iron, place( x, 0.2f, z, 0.15f * i ), 0.3f, 0.2f, 0.3f, 0.06f );
            box( m_kit.m_hazard, WHITE, place( x, 0.2f, z + 0.31f, 0.15f * i ), 0.27f, 0.08f, 0.01f );
            hoop( metal, Steel, x, 0.52f, z, 0.13f, 0.0f, 2.0f * PI, 0.035f );
        }
        pipe( metal, Steel,
              { { -0.85f, 0.45f, 0.1f }, { -0.4f, 0.04f, 0.6f }, { 0.4f, 0.04f, 0.5f }, { 0.85f, 0.45f, 0.1f } },
              0.03f );
        block( 0.0f, 0.0f, 0.8f );
    }
    else if ( name == "hdline" )
    {
        // A washing line between two leaning posts.
        for ( float x : { -1.3f, 1.3f } )
        {
            pipe( metal, Rusty, { { x * 1.05f, 0.0f, 0.0f }, { x, 1.9f, 0.0f } }, 0.06f );
            box( metal, Rusty, place( x, 1.85f, 0.0f ), 0.04f, 0.035f, 0.25f );
            block( x, 0.0f, 0.2f );
        }
        rod( metal, Steel, 0.0f, 1.82f, 0.0f, 0.01f, 2.6f, 6 );
        const Color c[4] = { Cream, Teal, Plum, White2 };
        for ( int i = 0; i < 4; ++i )
        {
            const float h = 0.26f + 0.16f * rnd( i + (int)v * 5 );
            box( cloth, c[( i + v ) % 4], place( -0.9f + i * 0.6f, 1.8f - h, 0.0f ), 0.22f, h, 0.015f );
        }
        cyl( enamel, Sand, 0.7f, 0.0f, 0.55f, 0.3f, 0.28f, 14 );
    }
    else if ( name == "hdtools" )
    {
        // A barrow of soil, a rack of spades and forks.
        soft( enamel, Teal, place( 0.6f, 0.52f, 0.2f, 0.3f ), 0.55f, 0.2f, 0.38f, 0.1f );
        ball( cloth, Rusty, 0.6f, 0.7f, 0.2f, { 0.45f, 0.16f, 0.3f }, 0.5f, 8 );
        drum( metal, Dark, 1.15f, 0.22f, 0.36f, 0.22f, 0.1f, 0.3f, 14 );
        for ( float z : { 0.0f, 0.45f } )
            pipe( metal, Steel, { { 0.2f, 0.45f, z }, { -0.35f, 0.62f, z - 0.15f } }, 0.035f );
        box( metal, Dark, place( -0.85f, 1.0f, -0.25f ), 0.65f, 0.04f, 0.05f );
        for ( int i = 0; i < 4; ++i )
        {
            const float x = -1.35f + i * 0.33f;
            pipe( enamel, Sand, { { x, 0.25f, 0.05f }, { x, 1.45f, -0.28f } }, 0.03f );
            box( metal, i % 2 ? Steel : Iron, place( x, 0.17f, 0.08f ), i % 2 ? 0.11f : 0.14f, 0.16f, 0.025f );
        }
        block( 0.6f, 0.2f, 0.55f );
        block( -0.85f, -0.1f, 0.55f );
    }
    else if ( name == "hdbench" )
    {
        // A home-made bench with a blanket, a lantern and a cup.
        soft( enamel, Sand, place( 0.0f, 0.48f, 0.0f ), 1.05f, 0.06f, 0.32f, 0.02f );
        soft( enamel, Sand, place( 0.0f, 0.95f, -0.32f, 0.0f, -0.15f ), 1.05f, 0.2f, 0.04f, 0.02f );
        for ( float x : { -0.85f, 0.85f } ) box( metal, Rusty, place( x, 0.24f, 0.0f ), 0.06f, 0.24f, 0.28f );
        soft( cloth, v % 2 ? Teal : Plum, place( -0.45f, 0.58f, 0.02f ), 0.42f, 0.06f, 0.34f, 0.05f );
        cyl( metal, Dark, 0.6f, 0.54f, 0.0f, 0.1f, 0.05f, 10 );
        glow( 0.6f, 0.7f, 0.0f, { 0.07f, 0.1f, 0.07f }, Warm );
        cyl( enamel, White2, 0.25f, 0.54f, 0.1f, 0.06f, 0.12f, 10 );
        light( 0.6f, 1.2f, 0.3f, "amber", 1.6f, 2.6f );
        block( 0.0f, 0.0f, 0.75f );
    }
    else if ( name == "hdplanter" )
    {
        // Two planters of cut drums, something green in them.
        for ( int i = 0; i < 2; ++i )
        {
            const float x = i ? 0.55f : -0.55f, h = i ? 0.55f : 0.4f;
            cyl( enamel, i ? Plum : Teal, x, 0.0f, 0.0f, 0.42f, h, 16 );
            cyl( metal, Steel, x, h, 0.0f, 0.45f, 0.05f, 16 );
            for ( int k = 0; k < 7; ++k )
                ball( cloth, k == 3 ? Sand : Leaf, x + 0.24f * cosf( k * 0.9f ),
                      h + 0.14f + 0.12f * rnd( k + i + (int)v ), 0.24f * sinf( k * 0.9f ), { 0.17f, 0.17f, 0.17f },
                      0.5f, 6 );
        }
        block( 0.0f, 0.0f, 0.85f );
    }
    else if ( name == "hdrubble" )
    {
        // What was thrown out of doors: a chair on its back, broken panels, a split chest.
        soft( enamel, Cream, place( -0.6f, 0.18f, 0.1f, 0.6f ), 0.34f, 0.05f, 0.34f, 0.02f );
        for ( float dx : { -0.25f, 0.25f } )
            pipe( metal, Steel, { { -0.6f + dx, 0.2f, 0.1f }, { -0.6f + dx * 1.4f, 0.75f, 0.45f } }, 0.035f );
        for ( int i = 0; i < 4; ++i )
            box( enamel, i % 2 ? Slate : Rusty,
                 place( 0.2f + 0.35f * i - 0.3f, 0.1f + 0.04f * i, -0.3f + 0.2f * ( i % 2 ), 0.9f * i + v, 0.12f ),
                 0.45f, 0.025f, 0.22f );
        soft( enamel, Teal, place( 0.8f, 0.24f, 0.35f, -0.4f ), 0.4f, 0.24f, 0.28f, 0.04f );
        box( enamel, Teal, place( 0.85f, 0.55f, 0.1f, -0.4f, -0.9f ), 0.4f, 0.03f, 0.28f );
        for ( int i = 0; i < 6; ++i )
            ball( cloth, i % 2 ? Cream : Plum, -1.1f + 2.2f * rnd( i + (int)v ), 0.06f, -0.5f + rnd( i + 20 ),
                  { 0.16f, 0.05f, 0.12f }, 0.6f, 6 );
        block( 0.0f, 0.0f, 0.75f );
    }
    else if ( name == "hdheap" )
    {
        // Confiscated things in a heap under the clearers' tags: pots, a clock, bundles.
        for ( int i = 0; i < 9; ++i )
        {
            const float a = i * 2.4f, r = 0.14f * i * 0.6f, x = r * cosf( a ), z = 0.7f * r * sinf( a ),
                        y = 0.62f - 0.06f * i;
            if ( i % 3 == 0 )
                lathe( metal, Iron, x, y - 0.1f, z,
                       { { 0.0f, 0.0f }, { 0.22f, 0.02f }, { 0.28f, 0.3f }, { 0.24f, 0.32f } }, 14 );
            else
                ball( cloth, i % 3 == 1 ? Sand : Olive, x, y * 0.6f, z, { 0.32f, 0.24f, 0.28f }, 0.4f, 8 );
        }
        drum( enamel, White2, 0.1f, 0.95f, 0.1f, 0.24f, 0.08f, 0.0f, 18 );
        box( metal, Black, place( 0.1f, 1.02f, 0.15f ), 0.012f, 0.1f, 0.004f );
        for ( int i = 0; i < 4; ++i ) tag( -0.6f + 0.4f * i, 0.5f + 0.1f * ( i % 2 ), 0.55f, 0.2f * i );
        block( 0.0f, 0.0f, 0.8f );
    }
    else if ( name == "hdbenches" )
    {
        // Two benches in a row for those who wait, a number on each place.
        for ( float z : { -0.45f, 0.55f } )
        {
            soft( metal, Steel, place( 0.0f, 0.46f, z ), 1.5f, 0.05f, 0.22f, 0.02f );
            for ( float x : { -1.3f, 0.0f, 1.3f } ) box( metal, Dark, place( x, 0.23f, z ), 0.05f, 0.23f, 0.18f );
            for ( int i = 0; i < 4; ++i )
            {
                box( enamel, White2, place( -1.1f + i * 0.73f, 0.52f, z ), 0.14f, 0.006f, 0.14f );
                box( enamel, Slate, place( -1.1f + i * 0.73f, 0.528f, z ), 0.03f, 0.003f, 0.09f );
            }
        }
        block( -0.75f, 0.05f, 0.75f );
        block( 0.75f, 0.05f, 0.75f );
    }
    else if ( name == "hdbasins" )
    {
        // Wash basins on a steel frame, their pipe and taps, a bucket.
        for ( float x : { -1.2f, 1.2f } ) box( metal, Steel, place( x, 0.45f, 0.0f ), 0.05f, 0.45f, 0.25f );
        soft( metal, Iron, place( 0.0f, 0.88f, 0.0f ), 1.35f, 0.07f, 0.34f, 0.03f );
        rod( metal, Steel, 0.0f, 1.35f, -0.26f, 0.04f, 2.6f, 8 );
        for ( int i = 0; i < 3; ++i )
        {
            const float x = -0.85f + i * 0.85f;
            lathe( enamel, White2, x, 0.92f, 0.02f,
                   { { 0.0f, 0.02f }, { 0.25f, 0.04f }, { 0.3f, 0.17f }, { 0.27f, 0.18f } }, 18 );
            pipe( metal, Steel, { { x, 1.35f, -0.26f }, { x, 1.3f, -0.05f }, { x, 1.18f, -0.03f } }, 0.028f );
            glow( x, 1.06f, 0.02f, { 0.12f, 0.004f, 0.12f }, { 0.05f, 0.16f, 0.22f, 0.0f } );
        }
        cyl( metal, Iron, 1.6f, 0.0f, 0.3f, 0.2f, 0.34f, 12 );
        block( -0.7f, 0.0f, 0.65f );
        block( 0.7f, 0.0f, 0.65f );
    }
    else if ( name == "hdblankets" )
    {
        // Folded blankets counted out on two pallets.
        for ( float x : { -0.62f, 0.62f } )
        {
            box( enamel, Sand, place( x, 0.08f, 0.0f ), 0.55f, 0.08f, 0.55f );
            const int n = 3 + (int)( ( v + (unsigned)( x > 0 ) * 3 ) % 4 );
            for ( int i = 0; i < n; ++i )
                soft( cloth, i % 2 ? Olive : Slate, place( x, 0.24f + i * 0.17f, 0.0f, 0.05f * ( i % 3 - 1 ) ), 0.46f,
                      0.085f, 0.4f, 0.06f );
            box( enamel, White2, place( x, 0.24f, 0.42f ), 0.12f, 0.08f, 0.008f );
        }
        block( 0.0f, 0.0f, 0.95f );
    }
    else if ( name == "hdnumbers" )
    {
        // Number posts: where each group stands.
        for ( int i = 0; i < 3; ++i )
        {
            const float x = -1.0f + i * 1.0f;
            cyl( metal, Steel, x, 0.0f, 0.0f, 0.045f, 1.35f, 8 );
            cyl( metal, Dark, x, 0.0f, 0.0f, 0.2f, 0.07f, 10 );
            soft( enamel, Cream, place( x, 1.6f, 0.0f ), 0.3f, 0.28f, 0.04f, 0.02f );
            digit( 1 + ( i + (int)v ) % 9, x, 1.6f, 0.05f, 0.4f, Char );
            box( enamel, White2, place( x, 0.015f, 0.55f ), 0.28f, 0.008f, 0.04f );
            block( x, 0.0f, 0.22f );
        }
    }
    else if ( name == "hdfrost" )
    {
        // Drums rimed white on the side towards the night.
        for ( int i = 0; i < 3; ++i )
        {
            const float x = -0.75f + i * 0.72f, z = i == 1 ? -0.35f : 0.15f;
            cyl( metal, Iron, x, 0.0f, z, 0.34f, 0.95f, 18 );
            for ( float y : { 0.25f, 0.7f } ) arc( metal, Dark, x, y, z, 0.35f, 0.0f, 2.0f * PI, 0.03f );
            lathe( enamel, Frost, x, 0.95f, z, { { 0.35f, 0.0f }, { 0.22f, 0.1f }, { 0.0f, 0.13f } }, 18 );
            for ( int k = 0; k < 6; ++k )
                ball( enamel, Frost, x + 0.34f * cosf( 0.3f + k * 0.45f ), 0.15f + 0.13f * k,
                      z + 0.34f * sinf( 0.3f + k * 0.45f ), { 0.11f, 0.09f, 0.11f }, 0.7f, 6 );
        }
        ball( enamel, Frost, 0.2f, 0.04f, 0.45f, { 1.1f, 0.08f, 0.5f }, 0.5f, 10 );
        block( 0.0f, 0.0f, 1.0f );
    }
    else if ( name == "hdsnow" )
    {
        // A snow fence of slats, the drift banked against it.
        for ( int i = 0; i < 12; ++i )
        {
            const float x = -1.65f + i * 0.3f, h = 0.6f + 0.08f * rnd( i + (int)v );
            box( enamel, i % 2 ? Rusty : Slate, place( x, h, 0.0f, 0.0f, -0.12f ), 0.06f, h, 0.025f );
            ball( enamel, Frost, x, 2.0f * h - 0.03f, -0.08f, { 0.09f, 0.07f, 0.07f }, 0.4f, 5 );
        }
        for ( float y : { 0.35f, 0.95f } ) box( metal, Steel, place( 0.0f, y, -0.06f ), 1.75f, 0.02f, 0.02f );
        for ( int i = 0; i < 6; ++i )
            ball( enamel, Frost, -1.5f + i * 0.6f, 0.05f, -0.45f - 0.1f * ( i % 2 ),
                  { 0.5f, 0.22f + 0.1f * rnd( i + 7 ), 0.4f }, 0.4f, 9 );
        for ( float x : { -1.1f, 0.0f, 1.1f } ) block( x, -0.2f, 0.6f );
    }
    else if ( name == "hdice" )
    {
        // Lumps of ice heaved up out of the ground, a cold gleam in them.
        for ( int i = 0; i < 6; ++i )
        {
            const float a = i * 1.1f + v, x = 0.75f * cosf( a ) * ( i ? 1.0f : 0.0f ),
                        z = 0.55f * sinf( a ) * ( i ? 1.0f : 0.0f ), h = i ? 0.25f + 0.35f * rnd( i + (int)v ) : 0.85f;
            ball( enamel, i % 2 ? Frost : Color{ 160, 196, 224, 255 }, x, h * 0.6f, z, { 0.34f, h, 0.3f }, 0.75f, 5 );
        }
        glow( 0.0f, 0.04f, 0.0f, { 0.9f, 0.008f, 0.6f }, { 0.08f, 0.3f, 0.6f, 0.0f } );
        light( 0.0f, 1.3f, 0.4f, "cold", 1.8f, 3.0f );
        block( 0.0f, 0.0f, 0.95f );
    }
    else if ( name == "hdpost" )
    {
        // A light post by itself, a tagged sack or two at its foot.
        post( 0.0f, 0.0f, 3.2f );
        for ( int i = 0; i < 2; ++i )
        {
            const float x = i ? 0.55f : -0.5f;
            ball( cloth, i ? Sand : Plum, x, 0.26f, 0.2f, { 0.34f, 0.28f, 0.3f }, 0.35f, 8 );
            if ( ( v + i ) % 2 ) tag( x, 0.45f, 0.52f, 0.1f );
        }
        light( 0.0f, 2.9f, 0.5f, "amber", 4.6f, 5.4f );
        block( 0.0f, 0.0f, 0.75f );
    }
    else if ( name == "hdcrates" && v % 3 == 1 )
    {
        // What a family set down and did not take: a chair, rolled bedding, a case, a lamp with its shade.
        soft( enamel, Cream, place( -0.5f, 0.45f, -0.1f, 0.4f ), 0.3f, 0.04f, 0.3f, 0.02f );
        soft( enamel, Cream, place( -0.62f, 0.82f, -0.34f, 0.4f ), 0.3f, 0.36f, 0.035f, 0.02f );
        for ( float x : { -0.72f, -0.28f } )
            for ( float z : { -0.32f, 0.12f } ) box( metal, Steel, place( x, 0.22f, z ), 0.025f, 0.22f, 0.025f );
        drum( cloth, Plum, 0.42f, 0.24f, -0.15f, 0.24f, 0.9f, 0.5f, 16 );
        soft( enamel, Rusty, place( 0.3f, 0.16f, 0.45f, -0.3f ), 0.42f, 0.16f, 0.26f, 0.05f );
        box( metal, Steel, place( 0.3f, 0.34f, 0.45f, -0.3f ), 0.12f, 0.02f, 0.03f );
        cyl( metal, Iron, -0.1f, 0.0f, 0.55f, 0.03f, 0.75f, 8 );
        lathe( cloth, Sand, -0.1f, 0.7f, 0.55f, { { 0.22f, 0.0f }, { 0.11f, 0.26f } }, 14 );
        tag( 0.45f, 0.36f, 0.72f, -0.3f );
        block( 0.0f, 0.0f, 0.85f );
    }
    else if ( name == "hdcrates" && v % 3 == 2 )
    {
        // Water drums and a hand cart.
        for ( int i = 0; i < 2; ++i )
        {
            cyl( enamel, i ? Teal : Slate, -0.55f + i * 0.55f, 0.0f, -0.2f + i * 0.15f, 0.28f, 0.82f, 16 );
            cyl( metal, Steel, -0.55f + i * 0.55f, 0.82f, -0.2f + i * 0.15f, 0.08f, 0.07f, 8 );
        }
        soft( metal, Iron, place( 0.35f, 0.38f, 0.42f, 0.35f ), 0.55f, 0.06f, 0.32f, 0.02f );
        for ( float s : { -0.3f, 0.3f } )
            pipe( metal, Steel, { { -0.1f, 0.42f, 0.42f + s }, { -0.75f, 0.7f, 0.55f + s } }, 0.025f );
        drum( metal, Dark, 0.55f, 0.24f, 0.78f, 0.24f, 0.08f, 0.35f, 16 );
        ball( cloth, Sand, 0.42f, 0.62f, 0.42f, { 0.34f, 0.2f, 0.26f }, 0.3f, 8 );
        tag( 0.42f, 0.66f, 0.7f, 0.2f );
        block( 0.0f, 0.1f, 0.9f );
    }
    else if ( name == "hdcrates" )
    {
        // A stack of goods on a pallet, strapped and tagged.
        box( metal, Iron, place( 0.0f, 0.07f, 0.0f ), 1.0f, 0.06f, 0.6f );
        const Color a[3] = { Teal, Sand, Plum };
        soft( enamel, a[v % 3], place( -0.42f, 0.5f, 0.0f ), 0.48f, 0.36f, 0.48f, 0.04f );
        soft( enamel, a[( v + 1 ) % 3], place( 0.55f, 0.42f, 0.0f, 0.1f ), 0.42f, 0.28f, 0.45f, 0.04f );
        soft( enamel, a[( v + 2 ) % 3], place( -0.3f, 1.12f, 0.0f, -0.15f ), 0.34f, 0.25f, 0.34f, 0.04f );
        for ( float x : { -0.62f, -0.2f } ) box( cloth, Signal, place( x, 0.88f, 0.0f ), 0.035f, 0.012f, 0.5f );
        tag( -0.3f, 1.2f, 0.36f, -0.15f );
        tag( 0.6f, 0.5f, 0.47f, 0.1f );
        block( 0.0f, 0.0f, 0.9f );
    }
    else if ( name == "hdfence" )
    {
        // A stretch of the camp's fence with its coil of wire.
        for ( int i = 0; i < 4; ++i ) cyl( metal, Iron, -1.5f + i * 1.0f, 0.0f, 0.15f, 0.045f, 1.9f, 8 );
        for ( int k = 0; k < 5; ++k ) rod( metal, Steel, 0.0f, 0.25f + k * 0.38f, 0.15f, 0.012f, 3.0f, 6 );
        for ( int i = 0; i < 9; ++i )
            hoop( metal, Steel, -1.4f + i * 0.35f, 1.96f, 0.15f, 0.18f, 0.0f, 2.0f * PI, 0.012f );
        box( enamel, Signal, place( 0.5f, 1.15f, 0.18f ), 0.28f, 0.2f, 0.008f );
        for ( float x : { -1.2f, 0.0f, 1.2f } ) block( x, 0.15f, 0.35f );
    }
    else
        return false;
    return true;
}

}   // namespace spaceopera
