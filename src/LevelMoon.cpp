/**
 * @file LevelMoon.cpp
 * @brief   What the computing moon's halls are known by (sets/moon.txt), the body of an archon: nobody lives here, no
 *          chair, no cup. The roots of its cooling ribs, dark red; flasks of helium, the ring magnet with what floats
 *          over it; black blocks that think, the membranes it speaks with, the wall of lights of which every fortieth is
 *          out; the menders' bay, the sphere of its defence, the survey of the Rim, the cells of its codes; at the end
 *          what it is.
 * @details Built with a piece's frame (LevelPieces.h).
 * @author  Rene Weller
 */
#include "LevelPieces.h"

namespace spaceopera
{

bool Level::PieceFrame::moon( const std::string &name, unsigned v )
{
    const Color   Night = { 26, 30, 38, 255 }, Slate = { 60, 70, 84, 255 }, Pale = { 206, 214, 218, 255 },
                  Rime = { 214, 230, 238, 255 }, Copper = { 194, 116, 64, 255 }, Blue = { 58, 92, 134, 255 },
                  Grey = { 126, 136, 146, 255 }, Rib = { 92, 30, 24, 255 }, Mirror = { 186, 196, 206, 255 };
    const Vector4 Think = { 0.4f, 1.6f, 3.4f, 0.0f }, Glare = { 1.4f, 3.2f, 4.6f, 0.0f },
                  Dusk = { 2.6f, 0.22f, 0.08f, 0.0f }, Pearl = { 2.4f, 2.7f, 3.0f, 0.0f },
                  Ochre = { 3.2f, 1.9f, 0.6f, 0.0f };
    MeshBuilder  &metal = m_kit.m_metal, &enamel = m_kit.m_enamel, &cloth = m_kit.m_cloth;

    // Rime grown on the floor or on a thing.
    auto rime = [&]( float x, float y, float z, float r, unsigned i )
    { ball( cloth, Rime, x, y, z, { r, 0.045f + 0.03f * rnd( i ), r * 0.7f }, 0.4f, 6 ); };
    // One of the moon's menders folded up: a body like a loaf, an eye, four arms drawn in.
    auto mender = [&]( float x, float y, float z, Vector4 eye )
    {
        soft( enamel, Pale, place( x, y, z ), 0.26f, 0.2f, 0.2f, 0.1f );
        box( enamel, Blue, place( x, y + 0.02f, z + 0.2f ), 0.2f, 0.05f, 0.012f );
        glow( x, y + 0.02f, z + 0.215f, { 0.09f, 0.022f, 0.008f }, eye );
        for ( float s : { -1.0f, 1.0f } )
            for ( int k = 0; k < 2; ++k )
            {
                const float ax = x + s * 0.27f, ay = y - 0.05f + 0.1f * k;
                pipe( metal, Iron,
                      { { ax, ay, z },
                        { ax + s * 0.13f, ay + 0.24f, z + 0.06f },
                        { ax + s * 0.06f, ay - 0.2f, z + 0.2f + 0.05f * k } },
                      0.026f );
            }
    };

    m_painted = true;
    if ( name == "ribroot" )
    {
        // Where the heat of thinking goes: the roots of the ribs outside, dark red; everything else is white with cold.
        box( metal, Dark, place( 0.0f, 1.5f, 0.1f ), 2.95f, 1.5f, 0.1f );
        for ( int i = 0; i < 15; ++i )
        {
            const float x = -2.66f + i * 0.38f, deep = 0.42f + 0.16f * cosf( ( i - 7 ) * 0.4f );
            box( enamel, Rib, place( x, 1.42f, 0.2f + deep * 0.5f ), 0.035f, 1.22f, deep * 0.5f );
            glow( x, 1.42f, 0.21f + deep, { 0.022f, 1.2f, 0.014f }, Dusk );
            glow( x, 0.62f, 0.215f + deep, { 0.026f, 0.38f, 0.014f }, Vector4{ 3.8f, 0.5f, 0.14f, 0.0f } );
        }
        for ( float y : { 0.12f, 2.76f } )
        {
            metal.m_color = Iron;
            metal.cylinder( lieX( -2.9f, y, 0.42f ), 0.14f, 5.8f, 20 );
            for ( int i = 0; i < 5; ++i )
            {
                enamel.m_color = tone( enamel, Copper );
                enamel.cylinder( lieX( -2.5f + i * 1.2f, y, 0.42f ), 0.17f, 0.1f, 20 );
            }
        }
        for ( int i = 0; i < 7; ++i ) rime( -2.6f + i * 0.87f, 2.9f, 0.42f, 0.24f, i );
        light( -1.5f, 1.2f, 1.6f, "red", 4.2f, 5.0f );
        light( 1.5f, 1.2f, 1.6f, "red", 4.2f, 5.0f );
        light( 0.0f, 2.7f, 1.7f, "cold", 2.0f, 5.0f );
        for ( int i = 0; i < 7; ++i ) block( -2.6f + i * 0.87f, 0.4f, 0.52f );
    }
    else if ( name == "dewars" )
    {
        // Loop 4, 0.7 kelvin: three flasks like mirrors, white collars, the lines between them; what boils off sinks.
        box( enamel, Slate, place( 0.0f, 0.1f, 0.0f ), 2.9f, 0.1f, 1.4f );
        for ( int i = 0; i < 3; ++i )
        {
            const float x = -1.9f + i * 1.9f;
            lathe( enamel, Mirror, x, 0.32f, 0.0f,
                   { { 0.0f, 0.0f },
                     { 0.4f, 0.03f },
                     { 0.68f, 0.18f },
                     { 0.8f, 0.46f },
                     { 0.8f, 1.2f },
                     { 0.68f, 1.5f },
                     { 0.4f, 1.66f },
                     { 0.2f, 1.7f },
                     { 0.2f, 1.96f },
                     { 0.0f, 1.96f } },
                   40 );
            for ( float y : { 0.72f, 1.38f } ) arc( enamel, Blue, x, y, 0.0f, 0.815f, 0.0f, 2.0f * PI, 0.035f );
            for ( int k = 0; k < 4; ++k )
                box( metal, Iron,
                     place( x + 0.62f * cosf( k * PI * 0.5f + 0.78f ), 0.3f, 0.62f * sinf( k * PI * 0.5f + 0.78f ) ),
                     0.05f, 0.2f, 0.05f );
            for ( int k = 0; k < 6; ++k )
                ball( cloth, Rime, x + 0.24f * cosf( k * 1.05f ), 2.06f, 0.24f * sinf( k * 1.05f ),
                      { 0.12f, 0.08f, 0.12f }, 0.4f, 6 );
            for ( int k = 0; k < 4; ++k )
                rime( x + 0.9f * cosf( k * 1.6f + i ), 0.22f, 0.8f * sinf( k * 1.6f + i ), 0.34f, k + i * 5 );
            soft( metal, Black, place( x, 1.12f, 0.8f ), 0.15f, 0.2f, 0.04f, 0.02f );
            glow( x, 1.02f + 0.06f * ( i == (int)( v % 3u ) ? 0.0f : 1.0f ), 0.85f,
                  { 0.06f, i == (int)( v % 3u ) ? 0.05f : 0.12f, 0.008f }, i == (int)( v % 3u ) ? Ochre : Glare );
        }
        pipe( enamel, Mirror,
              { { -1.9f, 2.28f, 0.0f }, { -1.9f, 2.56f, 0.0f }, { 1.9f, 2.56f, 0.0f }, { 1.9f, 2.28f, 0.0f } },
              0.085f );
        pipe( enamel, Mirror, { { 0.0f, 2.28f, 0.0f }, { 0.0f, 2.62f, 0.0f }, { 0.0f, 2.7f, -1.4f } }, 0.085f );
        for ( int i = 0; i < 8; ++i )
            ball( cloth, Rime, -1.7f + i * 0.48f, 2.64f, 0.0f, { 0.2f, 0.06f, 0.1f }, 0.4f, 6 );
        glow( 0.0f, 0.12f, 1.41f, { 2.8f, 0.02f, 0.012f }, Think );
        light( -1.0f, 1.5f, 1.8f, "cold", 3.8f, 5.0f );
        light( 1.2f, 2.6f, 0.8f, "white", 2.6f, 4.6f );
        for ( float x : { -1.9f, -0.95f, 0.0f, 0.95f, 1.9f } ) block( x, 0.0f, 0.95f );
    }
    else if ( name == "ringmagnet" )
    {
        // The coil without resistance: a ring as thick as a trunk, wound in copper; over it hangs a block that nothing
        // holds.
        cyl( enamel, Slate, 0.0f, 0.0f, 0.0f, 1.8f, 0.12f, 44 );
        arc( enamel, Mirror, 0.0f, 0.72f, 0.0f, 1.3f, 0.0f, 2.0f * PI, 0.32f );
        for ( int i = 0; i < 20; ++i )
        {
            const float a = i * PI / 10.0f;
            // A winding: a small ring round the large one, seen as a box frame.
            const Matrix m = place( 1.3f * cosf( a ), 0.72f, 1.3f * sinf( a ), -a );
            for ( float s : { -1.0f, 1.0f } )
            {
                box( enamel, Copper, by( m, s * 0.335f, 0.0f, 0.0f ), 0.03f, 0.24f, 0.09f );
                box( enamel, Copper, by( m, 0.0f, s * 0.335f, 0.0f ), 0.24f, 0.03f, 0.09f );
            }
        }
        for ( int i = 0; i < 4; ++i )
        {
            const float a = i * PI * 0.5f + PI * 0.25f, x = 1.3f * cosf( a ), z = 1.3f * sinf( a );
            box( metal, Iron, place( x, 0.24f, z, -a ), 0.16f, 0.16f, 0.12f );
            pipe( enamel, Mirror,
                  { { 1.2f * x, 0.12f, 1.2f * z }, { 1.25f * x, 0.6f, 1.25f * z }, { 1.12f * x, 0.9f, 1.12f * z } },
                  0.06f );
        }
        const Matrix cube = MatrixMultiply( MatrixRotateX( 0.5f ), place( 0.0f, 1.62f, 0.0f, 0.6f ) );
        soft( enamel, Night, cube, 0.36f, 0.36f, 0.36f, 0.04f );
        for ( float s : { -1.0f, 1.0f } )
        {
            box( enamel, Copper, by( cube, 0.0f, s * 0.365f, 0.0f ), 0.26f, 0.006f, 0.26f );
            box( enamel, Copper, by( cube, 0.0f, 0.0f, s * 0.365f ), 0.26f, 0.26f, 0.006f );
        }
        // Its field: rings of light, closer towards the block.
        for ( int k = 0; k < 4; ++k )
        {
            const float y = 1.0f + k * 0.16f, r = 0.78f - k * 0.1f;
            for ( int i = 0; i < 22; ++i )
                glow( r * cosf( i * PI / 11.0f ), y, r * sinf( i * PI / 11.0f ), { 0.02f, 0.008f, 0.02f }, Think );
        }
        for ( int i = 0; i < 8; ++i ) rime( 1.6f * cosf( i * 0.8f ), 0.13f, 1.6f * sinf( i * 0.8f ), 0.3f, i );
        light( 0.0f, 1.2f, 0.0f, "cold", 3.6f, 4.0f );
        light( 0.4f, 2.4f, 1.5f, "cold", 3.2f, 4.6f );
        block( 0.0f, 0.0f, 1.65f );
    }
    else if ( name == "monolith" )
    {
        // One of the blocks it thinks with: black, taller than anyone, light in its seams; nothing on it to press.
        const float h = 1.12f + 0.12f * ( v % 3u );
        box( enamel, Slate, place( 0.0f, 0.06f, 0.0f ), 1.62f, 0.06f, 1.62f );
        soft( enamel, Night, place( 0.0f, 0.16f + h, 0.0f ), 1.42f, h, 1.42f, 0.05f );
        for ( int k = 0; k < 5; ++k )
        {
            const float y = 0.42f + k * ( 2.0f * h - 0.4f ) / 5.0f;
            for ( int c = 0; c < 4; ++c )
            {
                const float q = rnd( k * 9 + c ), x = -1.0f + c * 0.68f;
                if ( q < 0.18f ) continue;
                const float len = 0.09f + 0.2f * q;
                glow( x, y, 1.425f, { len, 0.014f, 0.006f }, q > 0.94f ? Pearl : Think );
                glow( 1.425f, y, x, { 0.006f, 0.014f, len }, Think );
                glow( -1.425f, y, x, { 0.006f, 0.014f, len }, Think );
            }
        }
        for ( float x : { -0.68f, 0.0f, 0.68f } ) glow( x, 0.17f + 2.0f * h, 0.0f, { 0.012f, 0.008f, 1.3f }, Think );
        for ( float z : { -0.68f, 0.68f } ) glow( 0.0f, 0.17f + 2.0f * h, z, { 1.3f, 0.008f, 0.012f }, Think );
        for ( float sx : { -1.0f, 1.0f } )
            for ( float sz : { -1.0f, 1.0f } )
                pipe( enamel, Mirror, { { sx * 1.2f, 0.12f + 2.0f * h, sz * 1.2f }, { sx * 1.2f, 3.2f, sz * 1.2f } },
                      0.05f );
        for ( int i = 0; i < 6; ++i ) rime( -1.5f + 0.6f * i, 0.13f, 1.52f, 0.32f, i );
        light( 0.0f, 1.2f, 2.1f, "cold", 2.8f, 4.2f );
        for ( float x : { -0.75f, 0.75f } )
            for ( float z : { -0.75f, 0.75f } ) block( x, z, 0.95f );
    }
    else if ( name == "voicewall" )
    {
        // What it speaks with, in here from every wall: membranes, the largest as tall as a person, its voice drawn as
        // a line between them.
        soft( enamel, Slate, place( 0.0f, 1.5f, 0.16f ), 2.94f, 1.48f, 0.16f, 0.06f );
        const float cone[][3] = { { -1.95f, 1.62f, 0.86f }, { 1.95f, 1.62f, 0.86f }, { -0.62f, 0.62f, 0.42f },
                                  { 0.62f, 0.62f, 0.42f },  { 0.0f, 2.55f, 0.3f },   { -2.6f, 0.42f, 0.26f },
                                  { 2.6f, 0.42f, 0.26f } };
        for ( const auto &c : cone )
        {
            drum( metal, Iron, c[0], c[1], 0.3f, c[2], 0.07f, 0.0f, 44 );
            for ( int k = 0; k < 4; ++k )
                drum( enamel, k % 2 ? Night : Color{ 46, 56, 70, 255 }, c[0], c[1], 0.372f - 0.02f * k * 0.3f,
                      c[2] * ( 0.9f - 0.2f * k ), 0.006f + 0.01f * k, 0.0f, 40 );
            ball( enamel, Mirror, c[0], c[1], 0.38f, { c[2] * 0.24f, c[2] * 0.24f, 0.08f }, 0.0f, 12 );
            hoop( enamel, Blue, c[0], c[1], 0.38f, c[2] * 0.94f, 0.0f, 2.0f * PI, 0.018f );
        }
        const Matrix m = place( 0.0f, 1.62f, 0.36f );
        box( metal, Black, m, 0.98f, 0.42f, 0.03f );
        show( "voice", m, 0.0f, 0.92f, 0.36f, 0.036f, false );
        for ( float s : { -1.0f, 1.0f } ) light( s * 1.9f, 1.9f, 1.4f, "cold", 2.8f, 4.4f );
        light( 0.0f, 1.5f, 1.2f, "cold", 2.2f, 3.6f );
        for ( int i = 0; i < 7; ++i ) block( -2.6f + i * 0.87f, 0.25f, 0.5f );
    }
    else if ( name == "fortieth" )
    {
        // A light for each child of the Rim. Every fortieth is out.
        soft( enamel, Night, place( 0.0f, 1.5f, 0.12f ), 3.92f, 1.46f, 0.12f, 0.05f );
        int n = 0;
        for ( int r = 0; r < 10; ++r )
            for ( int c = 0; c < 28; ++c, ++n )
            {
                const float x = -3.645f + c * 0.27f, y = 0.32f + r * 0.265f;
                const bool  out = n % 40 == (int)( ( v + (unsigned)( n / 40 ) * 13u ) % 40u );
                if ( out )
                    drum( enamel, Color{ 74, 34, 32, 255 }, x, y, 0.235f, 0.06f, 0.02f, 0.0f, 10 );
                else
                    glow( x, y, 0.25f, { 0.036f, 0.036f, 0.012f }, Vector4{ 2.6f, 1.9f, 0.95f, 0.0f } );
            }
        // Before it, small, on a plate: how often it has counted.
        soft( enamel, Slate, place( 0.0f, 0.5f, 1.35f ), 0.34f, 0.5f, 0.2f, 0.05f );
        soft( metal, Black, place( 0.0f, 1.04f, 1.36f, 0.0f, 0.5f ), 0.34f, 0.03f, 0.22f, 0.02f );
        show( "fortieth", place( 0.0f, 1.075f, 1.37f, 0.0f, 0.5f ), 0.0f, 0.3f, 0.19f, 0.004f, true );
        light( -2.4f, 1.5f, 1.6f, "soft", 3.0f, 5.0f );
        light( 2.4f, 1.5f, 1.6f, "soft", 3.0f, 5.0f );
        light( 0.0f, 2.2f, 2.0f, "cold", 1.8f, 4.4f );
        for ( int i = 0; i < 9; ++i ) block( -3.6f + i * 0.9f, 0.1f, 0.5f );
        block( 0.0f, 1.35f, 0.38f );
    }
    else if ( name == "menderbay" )
    {
        // The menders' berths: two rows of niches, those that are in have folded their arms.
        box( metal, Dark, place( 0.0f, 1.45f, 0.08f ), 2.95f, 1.45f, 0.08f );
        for ( int i = 0; i <= 5; ++i )
            box( enamel, Slate, place( -2.9f + i * 1.16f, 1.42f, 0.42f ), 0.05f, 1.42f, 0.4f );
        for ( float y : { 0.06f, 1.44f, 2.84f } ) box( enamel, Slate, place( 0.0f, y, 0.42f ), 2.95f, 0.05f, 0.4f );
        for ( int i = 0; i < 10; ++i )
        {
            const float x = -2.32f + ( i % 5 ) * 1.16f, y = i / 5 ? 2.12f : 0.7f;
            const bool  out = rnd( i ) < 0.3f;
            glow( x, y + 0.62f, 0.7f, { 0.42f, 0.014f, 0.02f }, out ? Ochre : Think );
            box( metal, Iron, place( x, y - 0.28f, 0.38f ), 0.3f, 0.05f, 0.24f );
            if ( !out ) mender( x, y, 0.42f, Red );
        }
        for ( int i = 0; i < 12; ++i )
            box( enamel, i % 2 ? Pale : Blue, place( -2.7f + i * 0.49f, 0.004f, 1.2f ), 0.22f, 0.004f, 0.06f );
        light( -1.5f, 1.5f, 1.5f, "cold", 3.0f, 4.4f );
        light( 1.5f, 1.5f, 1.5f, "white", 2.6f, 4.4f );
        for ( int i = 0; i < 7; ++i ) block( -2.6f + i * 0.87f, 0.4f, 0.55f );
    }
    else if ( name == "partswall" )
    {
        // Spare arms, wheels, eyes, each by its kind.
        box( enamel, Slate, place( 0.0f, 1.4f, 0.06f ), 1.95f, 1.25f, 0.06f );
        for ( int i = 0; i < 6; ++i )
        {
            const float x = -1.65f + i * 0.36f;
            pipe( metal, Iron, { { x, 2.42f, 0.2f }, { x + 0.05f, 1.95f, 0.26f }, { x - 0.03f, 1.5f, 0.2f } }, 0.04f );
            ball( metal, Dark, x + 0.05f, 1.95f, 0.26f, { 0.07f, 0.07f, 0.07f }, 0.0f, 8 );
            ball( enamel, Blue, x, 2.42f, 0.2f, { 0.075f, 0.075f, 0.075f }, 0.0f, 8 );
        }
        for ( int i = 0; i < 4; ++i )
            hoop( metal, Black, 0.72f + ( i % 2 ) * 0.66f, 2.26f - ( i / 2 ) * 0.62f, 0.2f, 0.23f, 0.0f, 2.0f * PI,
                  0.055f );
        for ( int i = 0; i < 9; ++i )
        {
            const float x = -1.62f + i * 0.4f;
            ball( enamel, Pale, x, 1.12f, 0.24f, { 0.1f, 0.1f, 0.1f }, 0.0f, 10 );
            glow( x, 1.12f, 0.345f, { 0.025f, 0.025f, 0.008f },
                  i % 4 == 1 ? Red : Vector4{ 0.5f, 0.05f, 0.03f, 0.0f } );
        }
        box( metal, Iron, place( 0.0f, 0.96f, 0.26f ), 1.92f, 0.025f, 0.2f );
        for ( int i = 0; i < 4; ++i )
            soft( enamel, i % 2 ? Grey : Slate, place( -1.4f + i * 0.93f, 0.4f, 0.36f ), 0.42f, 0.38f, 0.3f, 0.04f );
        light( 0.0f, 2.2f, 1.2f, "white", 2.0f, 3.6f );
        for ( float x : { -1.4f, -0.47f, 0.47f, 1.4f } ) block( x, 0.3f, 0.5f );
    }
    else if ( name == "warden" )
    {
        // The defence, which obeys nobody: a sphere in its rings, sectors in red; four pylons that must not be passed.
        cyl( enamel, Slate, 0.0f, 0.0f, 0.0f, 1.7f, 0.1f, 44 );
        for ( int i = 0; i < 24; ++i )
            glow( 1.55f * cosf( i * PI / 12.0f ), 0.11f, 1.55f * sinf( i * PI / 12.0f ), { 0.06f, 0.01f, 0.06f },
                  i % 6 < 4 ? Red : Think );
        lathe( metal, Iron, 0.0f, 0.1f, 0.0f,
               { { 0.7f, 0.0f }, { 0.4f, 0.14f }, { 0.22f, 0.42f }, { 0.3f, 0.6f }, { 0.0f, 0.6f } }, 28 );
        ball( enamel, Night, 0.0f, 1.42f, 0.0f, { 0.66f, 0.66f, 0.66f }, 0.0f, 20 );
        for ( int k = 0; k < 7; ++k )
        {
            const float y = -0.45f + k * 0.15f, r = sqrtf( 0.45f - y * y );
            for ( int i = 0; i < 18; ++i )
                if ( rnd( k * 20 + i ) > 0.45f )
                    glow( r * cosf( i * PI / 9.0f ), 1.42f + y, r * sinf( i * PI / 9.0f ), { 0.035f, 0.014f, 0.035f },
                          i % 9 < 3 ? Red : Think );
        }
        arc( enamel, Mirror, 0.0f, 1.42f, 0.0f, 0.98f, 0.0f, 2.0f * PI, 0.045f );
        hoop( enamel, Color{ 176, 60, 48, 255 }, 0.0f, 1.42f, 0.0f, 0.88f, 0.0f, 2.0f * PI, 0.04f );
        for ( int i = 0; i < 4; ++i )
        {
            const float a = i * PI * 0.5f + PI * 0.25f, x = 1.6f * cosf( a ), z = 1.6f * sinf( a );
            soft( enamel, Pale, place( x, 0.7f, z, -a ), 0.09f, 0.6f, 0.09f, 0.04f );
            glow( x, 1.34f, z, { 0.06f, 0.035f, 0.06f }, Red );
            pipe( metal, Black, { { 0.8f * x, 0.1f, 0.8f * z }, { 0.4f * x, 0.16f, 0.4f * z } }, 0.05f );
            block( x, z, 0.2f );
        }
        light( 0.0f, 2.4f, 1.2f, "red", 4.0f, 5.0f );
        light( 0.0f, 1.5f, -1.4f, "cold", 2.6f, 4.0f );
        block( 0.0f, 0.0f, 1.05f );
    }
    else if ( name == "surveymap" )
    {
        // The survey of the Rim, as the one before it left it: every world a light on a stalk, by some of them a mark
        // that says "to be resettled". One has refused to set the others.
        lathe( enamel, Slate, 0.0f, 0.0f, 0.0f,
               { { 1.1f, 0.0f }, { 1.0f, 0.1f }, { 0.9f, 0.6f }, { 1.55f, 0.72f }, { 1.6f, 0.8f }, { 0.0f, 0.82f } },
               48 );
        show( "survey", place( 0.0f, 0.83f, 0.0f ), 0.0f, 1.12f, 1.12f, 0.004f, true );
        arc( enamel, Blue, 0.0f, 0.83f, 0.0f, 1.56f, 0.0f, 2.0f * PI, 0.03f );
        for ( int i = 0; i < 11; ++i )
        {
            const float a = i * 2.399f, r = 0.3f + 0.075f * i, y = 1.12f + 0.55f * rnd( i ), x = r * cosf( a ),
                        z = r * sinf( a );
            const bool  marked = i % 4 == 1;
            cyl( metal, Steel, x, 0.83f, z, 0.008f, y - 0.83f, 6 );
            ball( enamel,
                  marked ? Color{ 156, 62, 48, 255 }
                         : ( i % 2 ? Color{ 112, 146, 158, 255 } : Color{ 176, 146, 104, 255 } ),
                  x, y, z,
                  { 0.075f + 0.04f * rnd( i + 20 ), 0.075f + 0.04f * rnd( i + 20 ), 0.075f + 0.04f * rnd( i + 20 ) },
                  0.0f, 10 );
            if ( marked )
                hoop( enamel, Color{ 222, 74, 54, 255 }, x, y, z, 0.17f, 0.0f, 2.0f * PI, 0.012f );
            else
                glow( x, y + 0.16f, z, { 0.014f, 0.014f, 0.014f }, Glare );
        }
        light( 0.0f, 1.9f, 0.5f, "cold", 4.0f, 4.6f );
        light( 0.0f, 0.6f, 1.9f, "teal", 1.6f, 3.0f );
        block( 0.0f, 0.0f, 1.45f );
    }
    else if ( name == "codevault" )
    {
        // Its codes, a cell to each; one stands open.
        soft( enamel, Slate, place( 0.0f, 1.45f, 0.14f ), 1.95f, 1.42f, 0.14f, 0.05f );
        int n = 0;
        for ( int r = 0; r < 5; ++r )
            for ( int c = 0; c < ( r % 2 ? 5 : 6 ); ++c, ++n )
            {
                const float x = -1.55f + c * 0.62f + ( r % 2 ? 0.31f : 0.0f ), y = 0.4f + r * 0.53f;
                const bool  openCell = r == 2 && c == 3;
                if ( openCell )
                {
                    drum( metal, Black, x, y, 0.28f, 0.29f, 0.02f, 0.0f, 6 );
                    glow( x, y, 0.32f, { 0.075f, 0.16f, 0.05f }, Pearl );
                    glow( x, y, 0.33f, { 0.035f, 0.22f, 0.03f }, Glare );
                    drum( enamel, Mirror, x + 0.42f, y, 0.6f, 0.28f, 0.07f, 1.2f, 6 );
                    continue;
                }
                drum( enamel, n % 5 == 2 ? Blue : Mirror, x, y, 0.28f, 0.285f, 0.07f, 0.0f, 6 );
                drum( metal, Dark, x, y, 0.35f, 0.1f, 0.03f, 0.0f, 16 );
                glow( x, y, 0.385f, { 0.03f, 0.03f, 0.008f }, rnd( n ) > 0.2f ? Think : Red );
            }
        light( 0.31f, 1.5f, 1.2f, "white", 3.4f, 3.8f );
        light( -1.0f, 1.8f, 1.4f, "cold", 2.2f, 3.8f );
        for ( float x : { -1.4f, -0.47f, 0.47f, 1.4f } ) block( x, 0.25f, 0.5f );
    }
    else if ( name == "archoncore" )
    {
        // What it is: a sphere no wider than a small room in three rings, the cold round it, on both sides the blocks
        // rising towards it like the seats of a hall.
        const float zc = 1.75f, y = 1.72f;
        cyl( enamel, Slate, 0.0f, 0.0f, zc, 2.1f, 0.16f, 56 );
        cyl( enamel, Night, 0.0f, 0.16f, zc, 1.2f, 0.12f, 44 );
        ball( enamel, Night, 0.0f, y, zc, { 1.12f, 1.12f, 1.12f }, 0.0f, 28 );
        for ( int k = 0; k < 9; ++k )
        {
            const float b = -1.15f + k * 0.2875f, r = 1.13f * cosf( b );
            const int   m = std::max( 6, (int)( 30 * cosf( b ) ) );
            for ( int i = 0; i < m; ++i )
            {
                const float a = i * 2.0f * PI / m + k * 0.3f, q = rnd( k * 40 + i );
                if ( sinf( a ) < -0.35f || q < 0.3f ) continue;
                glow( r * cosf( a ), y + 1.13f * sinf( b ), zc + r * sinf( a ), { 0.045f, 0.016f, 0.045f },
                      q > 0.86f ? Pearl : Think );
            }
        }
        arc( enamel, Mirror, 0.0f, y, zc, 1.5f, 0.0f, 2.0f * PI, 0.06f );
        hoop( enamel, Blue, 0.0f, y, zc, 1.4f, 0.0f, 2.0f * PI, 0.05f );
        for ( float s : { -1.0f, 1.0f } )
        {
            // A ring that leans.
            std::vector<Vector3> lean;
            for ( int i = 0; i <= 40; ++i )
            {
                const float a = i * PI / 20.0f;
                lean.push_back( { 1.6f * cosf( a ), y + s * 0.9f * sinf( a ), zc + 1.32f * sinf( a ) } );
            }
            pipe( enamel, s < 0.0f ? Mirror : Copper, lean, 0.035f );
            pipe( metal, Iron, { { s * 1.9f, 0.1f, zc }, { s * 1.95f, 1.1f, zc }, { s * 1.5f, y, zc } }, 0.09f );
            for ( int i = 0; i < 4; ++i )
            {
                const float x = s * ( 2.95f + i * 0.86f ), h = 1.3f - i * 0.24f;
                soft( enamel, i % 2 ? Night : Color{ 36, 42, 54, 255 }, place( x, h, 0.72f ), 0.39f, h, 0.6f, 0.04f );
                for ( int k = 0; k < 5 - i / 2; ++k )
                    glow( x, 0.3f + k * 0.44f, 1.325f, { 0.08f + 0.22f * rnd( i * 7 + k ), 0.013f, 0.006f }, Think );
                glow( x, 2.0f * h + 0.005f, 0.72f, { 0.3f, 0.008f, 0.012f }, Think );
                pipe( enamel, Mirror,
                      { { x, 2.0f * h, 0.5f },
                        { x, 2.0f * h + 0.3f, 0.45f },
                        { s * 1.3f, 3.0f, 0.7f },
                        { s * 0.4f, y + 1.2f, zc - 0.2f } },
                      0.04f );
                rime( x, 0.03f, 1.55f, 0.42f, i );
                block( x, 0.7f, 0.62f );
            }
            light( s * 3.6f, 1.6f, 2.4f, "cold", 3.4f, 5.6f );
        }
        light( 0.0f, 1.7f, zc + 2.0f, "cold", 6.0f, 8.0f );
        light( 0.0f, 3.0f, zc + 0.6f, "white", 3.4f, 6.0f );
        block( 0.0f, zc, 2.0f );
    }
    else
        return false;
    return true;
}

}   // namespace spaceopera
