/**
 * @file LevelRefinery.cpp
 * @brief   What Hesper's refinery in the clouds is known by (sets/refinery.txt): the harness lock, the cloud skiff on
 *          its chains, the wind station, the columns beside their deck, the compressor, balloon seventeen on its
 *          cables, the burners that keep it hot, the valve tree, the table for twelve, the seventeen gauges, the
 *          spheres, the loading arm with its tanker, the lightning mast.
 * @details Built with a piece's frame (LevelPieces.h). What hangs beside a platform lies at negative z (LevelOpen.cpp).
 * @author  Rene Weller
 */
#include "LevelPieces.h"

namespace spaceopera
{

bool Level::PieceFrame::refinery( const std::string &name, unsigned v )
{
    const Color   Pale = { 214, 208, 194, 255 }, Slate = { 66, 68, 74, 255 }, Signal = { 220, 92, 36, 255 },
                  Rust = { 158, 70, 42, 255 }, Sand = { 186, 158, 112, 255 }, Teal = { 58, 116, 118, 255 },
                  Grey = { 132, 130, 126, 255 }, Copper = { 190, 112, 66, 255 };
    const Vector4 Lit = { 4.8f, 3.6f, 2.0f, 0.0f }, Flame = { 1.0f, 3.0f, 9.0f, 0.0f },
                  Core = { 6.0f, 7.0f, 9.0f, 0.0f };
    MeshBuilder  &metal = m_kit.m_metal, &enamel = m_kit.m_enamel, &cloth = m_kit.m_cloth, &grate = m_kit.m_grate;
    m_painted = true;

    // A column: courses, a walkway round it, a ladder, its gauge glass.
    auto tower = [&]( float x, float z, float foot, float r, float high, Color k )
    {
        lathe( enamel, k, x, foot, z,
               { { r * 0.8f, 0.0f },
                 { r, 0.3f },
                 { r, high * 0.62f },
                 { r * 0.78f, high * 0.67f },
                 { r * 0.78f, high * 0.94f },
                 { r * 0.4f, high },
                 { 0.0f, high * 1.01f } },
               30 );
        for ( int i = 0; i < 6; ++i ) cyl( metal, Dark, x, foot + 0.4f + i * high * 0.105f, z, r * 1.035f, 0.07f, 30 );
        for ( float y : { high * 0.62f, high * 0.3f } )
        {
            arc( metal, Iron, x, foot + y, z, r + 0.32f, 0.0f, 2.0f * PI, 0.05f );
            arc( enamel, Yellow, x, foot + y + 0.62f, z, r + 0.42f, 0.0f, 2.0f * PI, 0.025f );
            for ( int i = 0; i < 12; ++i )
            {
                const float a = i * PI / 6.0f;
                pipe( enamel, Yellow,
                      { { x + ( r + 0.42f ) * cosf( a ), foot + y, z + ( r + 0.42f ) * sinf( a ) },
                        { x + ( r + 0.42f ) * cosf( a ), foot + y + 0.62f, z + ( r + 0.42f ) * sinf( a ) } },
                      0.018f );
            }
        }
        for ( float s : { -0.16f, 0.16f } )
            box( metal, Steel, place( x + r * 0.5f + s, foot + high * 0.33f, z + r * 0.98f ), 0.02f, high * 0.33f,
                 0.02f );
        for ( int i = 0; i < 12; ++i )
            box( metal, Steel, place( x + r * 0.5f, foot + 0.3f + i * high * 0.05f, z + r * 0.98f ), 0.16f, 0.015f,
                 0.015f );
        for ( int i = 0; i < 5; ++i )
            glow( x - r * 0.3f, foot + 0.6f + i * high * 0.09f, z + r * 1.0f, { 0.07f, 0.14f, 0.03f },
                  i < 3 ? Vector4{ 5.0f, 2.2f, 0.5f, 0.0f } : Vector4{ 0.5f, 0.24f, 0.08f, 0.0f } );
        glow( x, foot + high * 1.03f, z, { 0.06f, 0.08f, 0.06f }, Red );
    };
    // A burner of blue flame.
    auto flame = [&]( float x, float y, float z, float r )
    {
        for ( int i = 0; i < 9; ++i )
        {
            const float a = i * 2.0f * PI / 9.0f;
            glow( x + r * cosf( a ), y + 0.14f, z + r * sinf( a ), { 0.03f, 0.14f + 0.06f * rnd( i ), 0.03f }, Flame );
        }
        glow( x, y + 0.2f, z, { r * 0.4f, 0.16f, r * 0.4f }, Core );
    };

    if ( name == "hharness" )
    {
        // The lock out to the decks: a door with a wind gauge over it, harnesses with their lines on a rail.
        soft( metal, Dark, place( 0.0f, 1.4f, 0.1f ), 1.45f, 1.4f, 0.16f, 0.06f );
        soft( enamel, Signal, place( 0.0f, 1.2f, 0.24f ), 1.05f, 1.16f, 0.09f, 0.1f );
        box( m_kit.m_hazard, WHITE, place( 0.0f, 0.42f, 0.335f ), 1.0f, 0.13f, 0.005f );
        glow( 0.0f, 1.72f, 0.335f, { 0.36f, 0.16f, 0.01f }, { 1.6f, 0.75f, 0.24f, 0.0f } );
        wheel( Pale, 0.0f, 1.12f, 0.5f, 0.24f );
        gauge( 0.0f, 2.62f, 0.3f, 0.3f, 0.75f, true );
        for ( float s : { -1.0f, 1.0f } )
        {
            rod( metal, Steel, s * 2.75f, 2.0f, 0.32f, 0.035f, 2.0f, 10 );
            for ( int i = 0; i < 3; ++i )
            {
                const float x = s * 2.75f - 0.66f + i * 0.66f;
                const Color k = i % 2 ? Yellow : Signal;
                for ( float d : { -0.13f, 0.13f } ) box( cloth, k, place( x + d, 1.55f, 0.32f ), 0.035f, 0.44f, 0.05f );
                for ( float y : { 1.72f, 1.32f, 1.1f } ) box( cloth, k, place( x, y, 0.33f ), 0.17f, 0.035f, 0.06f );
                hoop( cloth, Pale, x, 0.8f, 0.36f, 0.16f, 0.0f, 2.0f * PI, 0.03f );
                soft( metal, Dark, place( x, 0.1f, 0.34f ), 0.15f, 0.1f, 0.19f, 0.03f );
            }
            block( s * 2.4f, 0.2f, 0.5f );
            block( s * 3.2f, 0.2f, 0.5f );
        }
        block( 0.0f, 0.0f, 0.6f );
        light( 0.0f, 2.3f, 1.3f, "amber", 3.6f, 5.5f );
    }
    else if ( name == "hskiff" )
    {
        // The cloud skiff lashed to the landing deck: a flat hull, two shrouded fans, chains to the ring bolts.
        soft( enamel, Pale, place( 0.0f, 0.78f, 0.0f ), 2.6f, 0.34f, 0.86f, 0.26f );
        soft( enamel, Signal, place( 0.0f, 0.62f, 0.0f ), 2.66f, 0.12f, 0.9f, 0.1f );
        soft( metal, Black, place( 1.35f, 1.16f, 0.0f, 0.0f ), 0.82f, 0.3f, 0.58f, 0.22f );
        glow( 1.4f, 1.22f, 0.585f, { 0.5f, 0.1f, 0.01f }, { 0.9f, 1.2f, 1.3f, 0.0f } );
        soft( enamel, Slate, place( -1.2f, 1.16f, 0.0f ), 1.0f, 0.12f, 0.6f, 0.05f );
        for ( float s : { -1.0f, 1.0f } )
        {
            box( enamel, Pale, place( -0.6f, 0.9f, s * 1.15f ), 0.42f, 0.06f, 0.5f );
            lathe( enamel, Signal, -0.6f, 0.68f, s * 1.95f,
                   { { 0.72f, 0.0f },
                     { 0.86f, 0.06f },
                     { 0.86f, 0.42f },
                     { 0.76f, 0.48f },
                     { 0.72f, 0.42f },
                     { 0.7f, 0.06f } },
                   30 );
            cyl( metal, Black, -0.6f, 0.72f, s * 1.95f, 0.7f, 0.05f, 26 );
            for ( int i = 0; i < 6; ++i )
                box( metal, Steel,
                     MatrixMultiply( MatrixRotateX( 0.35f ),
                                     by( place( -0.6f, 0.92f, s * 1.95f, i * PI / 3.0f ), 0.36f, 0.0f, 0.0f ) ),
                     0.32f, 0.012f, 0.09f );
            cyl( metal, Dark, -0.6f, 0.84f, s * 1.95f, 0.15f, 0.2f, 14 );
            box( metal, Iron, place( 0.0f, 0.1f, s * 0.6f ), 1.7f, 0.05f, 0.06f );
            for ( float x : { -1.2f, 1.2f } ) box( metal, Iron, place( x, 0.3f, s * 0.58f ), 0.05f, 0.2f, 0.05f );
            for ( float x : { -2.3f, 2.3f } )
            {
                pipe( metal, Steel, { { x, 0.7f, s * 0.7f }, { x * 1.32f, 0.04f, s * 1.5f } }, 0.03f );
                hoop( metal, Iron, x * 1.32f, 0.03f, s * 1.5f, 0.11f, 0.0f, PI, 0.028f );
            }
            glow( 2.62f, 0.8f, s * 0.5f, { 0.03f, 0.08f, 0.14f }, Lit );
        }
        box( enamel, Signal, place( -2.45f, 1.5f, 0.0f ), 0.3f, 0.46f, 0.04f );
        for ( float x : { -1.9f, -0.6f, 0.7f, 1.9f } ) block( x, 0.0f, 1.0f );
        for ( float s : { -1.95f, 1.95f } ) block( -0.6f, s, 0.85f );
        light( 1.8f, 2.4f, 1.4f, "amber", 3.0f, 5.0f );
    }
    else if ( name == "hweather" )
    {
        // The wind station: the storm on its screen, pressure drums, the cups of the anemometer turning on the roof duct.
        soft( metal, Dark, place( 0.0f, 1.72f, 0.1f ), 1.5f, 0.86f, 0.09f, 0.04f );
        show( "sturm7", place( 0.0f, 1.72f, 0.1f ), 0.0f, 1.38f, 0.76f, 0.1f, false );
        desk( -0.9f, 1.0f, 0.0f, 0.85f, v, 2 );
        desk( 0.9f, 1.0f, 0.0f, 0.85f, v + 2, 1 );
        for ( int i = 0; i < 3; ++i ) gauge( -2.35f + 0.0f * i, 2.3f - i * 0.62f, 0.12f, 0.24f, 0.8f - i * 0.5f, true );
        for ( int i = 0; i < 2; ++i )
        {
            const float y = 1.95f - i * 0.75f;
            soft( enamel, Slate, place( 2.35f, y - 0.28f, 0.24f ), 0.42f, 0.05f, 0.22f, 0.02f );
            rod( enamel, { 236, 230, 210, 255 }, 2.35f, y, 0.26f, 0.2f, 0.62f, 22 );
            box( metal, { 200, 60, 40, 255 }, by( place( 2.35f, y, 0.47f ), 0.0f, 0.0f, 0.0f, 0.3f ), 0.28f, 0.01f,
                 0.004f );
        }
        for ( float x : { -1.2f, -0.4f, 0.4f, 1.2f } ) block( x, 0.95f, 0.5f );
        light( 0.0f, 2.2f, 1.6f, "teal", 3.6f, 5.5f );
    }
    else if ( name == "hcolumns" )
    {
        // Three columns hang on brackets beside the deck, deep into the clouds; what boils in them shows in the glasses.
        tower( -3.6f, -2.5f, -3.6f, 1.15f, 8.6f, Rust );
        tower( 0.0f, -2.9f, -4.0f, 1.5f, 10.2f, Sand );
        tower( 3.6f, -2.5f, -3.6f, 1.15f, 7.8f, Teal );
        for ( float x : { -3.6f, 0.0f, 3.6f } )
            for ( float s : { -0.8f, 0.8f } ) box( metal, Iron, place( x + s, 0.0f, -0.75f ), 0.1f, 0.12f, 0.95f );
        pipe( enamel, Pale, { { -3.6f, 3.9f, -1.5f }, { -2.2f, 3.9f, -1.2f }, { -1.4f, 3.4f, -1.4f } }, 0.17f );
        pipe( enamel, Copper, { { 1.4f, 2.4f, -1.5f }, { 2.4f, 2.4f, -1.2f }, { 3.6f, 2.9f, -1.4f } }, 0.17f );
        pipe( enamel, Pale, { { -4.6f, 0.6f, 0.5f }, { 4.6f, 0.6f, 0.5f } }, 0.13f );
        for ( float x : { -4.4f, -2.2f, 0.0f, 2.2f, 4.4f } )
            box( metal, Dark, place( x, 0.24f, 0.5f ), 0.07f, 0.24f, 0.12f );
        for ( float x : { -3.2f, 0.9f, 3.0f } )
        {
            rod( metal, Steel, x, 0.6f, 0.5f, 0.2f, 0.12f, 16 );
            wheel( Signal, x + 0.35f, 0.86f, 0.86f, 0.2f );
            block( x, 0.55f, 0.4f );
        }
        for ( float x : { -4.4f, -1.8f, 1.8f, 4.4f } ) block( x, 0.5f, 0.35f );
        light( -3.6f, 2.6f, -0.3f, "fire", 5.0f, 6.0f, 0.05f );
        light( 0.0f, 3.2f, -0.2f, "amber", 6.0f, 7.0f );
        light( 3.6f, 2.4f, -0.3f, "fire", 4.0f, 6.0f, 0.05f );
    }
    else if ( name == "hcompressor" )
    {
        // The great compressor: a flywheel taller than a person, three cylinders in line, rods between.
        soft( metal, Dark, place( 0.0f, 0.18f, 0.0f ), 3.3f, 0.18f, 1.15f, 0.05f );
        drum( metal, Iron, -2.35f, 1.42f, -0.26f, 1.2f, 0.5f, 0.0f, 40 );
        drum( enamel, Signal, -2.35f, 1.42f, 0.25f, 1.14f, 0.03f, 0.0f, 40 );
        drum( metal, Dark, -2.35f, 1.42f, 0.275f, 0.84f, 0.02f, 0.0f, 36 );
        for ( int i = 0; i < 5; ++i )
            box( metal, Steel,
                 by( by( place( -2.35f, 1.42f, 0.3f ), 0.0f, 0.0f, 0.0f, i * 2.0f * PI / 5.0f + 0.2f ), 0.0f, 0.5f,
                     0.0f ),
                 0.075f, 0.44f, 0.03f );
        drum( metal, Steel, -2.35f, 1.42f, 0.3f, 0.2f, 0.16f, 0.0f, 18 );
        for ( int i = 0; i < 3; ++i )
        {
            const float x = -0.45f + i * 1.45f;
            cyl( enamel, i == 1 ? Sand : Teal, x, 0.34f, 0.0f, 0.55f, 1.35f, 26 );
            for ( int k = 0; k < 5; ++k ) cyl( metal, Dark, x, 0.6f + k * 0.2f, 0.0f, 0.6f, 0.05f, 26 );
            cyl( metal, Steel, x, 1.69f, 0.0f, 0.42f, 0.14f, 22 );
            for ( int k = 0; k < 6; ++k )
                cyl( metal, Dark, x + 0.32f * cosf( k * PI / 3.0f ), 1.83f, 0.32f * sinf( k * PI / 3.0f ), 0.045f,
                     0.06f, 6 );
            pipe( enamel, Copper, { { x, 1.8f, -0.1f }, { x, 2.35f, -0.25f }, { x, 2.4f, -0.75f } }, 0.12f );
            gauge( x, 1.16f, 0.62f, 0.17f, rnd( i ) * 1.4f - 0.5f, true );
        }
        rod( enamel, Pale, 1.0f, 2.4f, -0.78f, 0.17f, 4.6f, 18 );
        rod( metal, Steel, -1.4f, 1.42f, 0.0f, 0.09f, 1.3f, 12 );
        glow( 2.95f, 0.55f, 1.16f, { 0.14f, 0.05f, 0.01f }, Green );
        for ( float x : { -2.8f, -1.8f, -0.8f, 0.3f, 1.4f, 2.6f } ) block( x, 0.0f, 1.12f );
        light( -1.4f, 2.6f, 1.4f, "amber", 4.0f, 6.0f );
        light( 2.0f, 2.4f, 1.2f, "teal", 2.6f, 5.0f );
    }
    else if ( name == "hballoon" )
    {
        // Balloon seventeen beside its platform: a skin of gores as high as a house, its number, cables to the deck.
        const float z = -8.4f, y = 0.4f, r = 5.6f;
        const Color skin[2] = { { 178, 132, 84, 255 }, { 160, 112, 70, 255 } };
        const int   gores = 20;
        for ( int g = 0; g < 2; ++g )
        {
            cloth.m_color = skin[g];
            for ( int i = g; i < gores; i += 2 )
                cloth.lathe( place( 0.0f, y - r * 1.05f, z ),
                             { { 0.35f, 0.0f },
                               { r * 0.42f, r * 0.2f },
                               { r * 0.75f, r * 0.56f },
                               { r * 0.95f, r * 0.98f },
                               { r, r * 1.3f },
                               { r * 0.93f, r * 1.62f },
                               { r * 0.72f, r * 1.9f },
                               { r * 0.4f, r * 2.08f },
                               { 0.2f, r * 2.14f } },
                             3, i * 2.0f * PI / gores, ( i + 1 ) * 2.0f * PI / gores );
        }
        for ( float h : { 0.98f, 1.62f } )
            arc( metal, Dark, 0.0f, y - r * 1.05f + r * h, z, r * ( h < 1.0f ? 0.965f : 0.945f ), 0.0f, 2.0f * PI,
                 0.06f );
        cyl( metal, Iron, 0.0f, y - r * 1.05f + r * 2.12f, z, 0.7f, 0.16f, 24 );
        glow( 0.0f, y + r * 1.13f, z, { 0.1f, 0.1f, 0.1f }, Red );
        show( "ballon17", place( 0.0f, y + 1.6f, z, 0.0f, -0.12f ), 0.0f, 1.7f, 1.2f, r * 1.02f, false );
        for ( float x : { -5.0f, -1.7f, 1.7f, 5.0f } )
        {
            const float at = x * 0.86f;
            pipe( metal, Dark,
                  { { x, 0.4f, 0.4f }, { at, y + 0.2f, z + sqrtf( std::max( 0.0f, r * r - at * at ) ) * 0.98f } },
                  0.045f );
            soft( metal, Iron, place( x, 0.2f, 0.5f ), 0.26f, 0.2f, 0.26f, 0.05f );
            wheel( Yellow, x, 0.62f, 0.9f, 0.2f );
            block( x, 0.5f, 0.48f );
        }
        // Its throat below, hot.
        glow( 0.0f, y - r * 1.05f, z, { 0.9f, 0.05f, 0.9f }, { 5.0f, 2.0f, 0.5f, 0.0f } );
        light( 0.0f, 3.4f, -0.6f, "amber", 8.0f, 9.0f );
        light( -4.0f, 1.0f, -1.6f, "fire", 5.0f, 7.0f, 0.1f );
        light( 4.0f, 1.0f, -1.6f, "fire", 5.0f, 7.0f, 0.1f );
    }
    else if ( name == "hburners" )
    {
        // The heating works: three burners under their hoods, blue; the hot gas goes up in ducts as thick as a person.
        for ( int i = 0; i < 3; ++i )
        {
            const float x = -2.6f + i * 2.6f;
            soft( metal, Dark, place( x, 0.34f, 0.95f ), 1.05f, 0.34f, 0.85f, 0.06f );
            cyl( metal, Iron, x, 0.68f, 0.95f, 0.66f, 0.08f, 28 );
            flame( x, 0.76f, 0.95f, 0.44f );
            lathe( metal, Iron, x, 1.62f, 0.95f,
                   { { 0.95f, 0.0f },
                     { 0.92f, 0.1f },
                     { 0.46f, 0.7f },
                     { 0.44f, 1.5f },
                     { 0.36f, 1.5f },
                     { 0.38f, 0.72f },
                     { 0.84f, 0.1f } },
                   28 );
            for ( float s : { -0.92f, 0.92f } ) box( metal, Iron, place( x + s, 1.2f, 0.95f ), 0.045f, 0.55f, 0.1f );
            pipe( enamel, Copper,
                  { { x - 0.6f, 0.4f, 1.85f },
                    { x - 0.6f, 0.4f, 2.1f },
                    { x + 0.6f, 0.4f, 2.1f },
                    { x + 0.6f, 0.4f, 1.85f } },
                  0.07f );
            gauge( x, 0.36f, 1.83f, 0.17f, 0.2f + 0.3f * i, true );
            light( x, 1.4f, 1.9f, "cold", 4.0f, 5.0f, 0.12f );
            block( x, 0.95f, 1.1f );
        }
        for ( float x : { -1.3f, 1.3f } ) soft( enamel, Signal, place( x, 0.9f, 0.3f ), 0.2f, 0.9f, 0.24f, 0.04f );
    }
    else if ( name == "hvalves" )
    {
        // The valve tree: where the lines of seventeen balloons meet; wheels of three colours, one long lever.
        soft( metal, Dark, place( 0.0f, 0.1f, 0.0f ), 1.7f, 0.1f, 0.8f, 0.04f );
        for ( int i = -1; i <= 1; ++i )
        {
            const float x = i * 1.15f;
            const Color k = i == 0 ? Signal : i < 0 ? Teal : Yellow;
            cyl( enamel, i == 0 ? Sand : Grey, x, 0.2f, 0.0f, 0.2f, 1.7f, 18 );
            for ( float y : { 0.5f, 1.15f, 1.72f } ) cyl( metal, Steel, x, y, 0.0f, 0.29f, 0.08f, 18 );
            wheel( k, x, 0.88f, 0.52f, 0.36f );
            arc( enamel, k, x, 2.12f, 0.0f, 0.34f, 0.0f, 2.0f * PI, 0.035f );
            cyl( metal, Steel, x, 1.9f, 0.0f, 0.05f, 0.24f, 8 );
            block( x, 0.0f, 0.72f );
        }
        rod( enamel, Sand, 0.0f, 1.46f, 0.0f, 0.15f, 3.6f, 16 );
        for ( float s : { -1.75f, 1.75f } )
            pipe( enamel, Sand, { { s, 1.46f, 0.0f }, { s * 1.08f, 1.3f, 0.0f }, { s * 1.1f, -0.02f, 0.0f } }, 0.15f );
        light( 0.0f, 2.6f, 1.2f, "amber", 3.0f, 5.0f );
    }
    else if ( name == "htwelve" )
    {
        // Where the twelve live: a table bolted down with twelve places and twelve mugs, their names' lamps on the wall.
        soft( enamel, Slate, place( 0.0f, 0.78f, 0.0f ), 3.4f, 0.05f, 0.5f, 0.04f );
        for ( float x : { -2.4f, 0.0f, 2.4f } ) box( metal, Dark, place( x, 0.38f, 0.0f ), 0.09f, 0.38f, 0.3f );
        const Color mug[4] = { Signal, Teal, Yellow, Pale };
        for ( int i = 0; i < 12; ++i )
        {
            const float x = -2.85f + ( i % 6 ) * 1.14f, s = i < 6 ? -1.0f : 1.0f;
            cyl( metal, Iron, x, 0.0f, s * 0.92f, 0.05f, 0.42f, 8 );
            cyl( cloth, i == 7 ? Signal : Color{ 78, 82, 88, 255 }, x, 0.42f, s * 0.92f, 0.23f, 0.08f, 18 );
            cyl( enamel, mug[( i * 5 + 1 ) % 4], x + 0.24f, 0.83f, s * 0.26f, 0.06f, 0.13f, 12 );
            cyl( enamel, Pale, x - 0.04f, 0.83f, s * 0.26f, 0.17f, 0.02f, 18 );
            if ( i % 3 != 1 ) cyl( enamel, Sand, x - 0.04f, 0.845f, s * 0.26f, 0.1f, 0.03f, 12 );
        }
        cyl( metal, Steel, 0.0f, 0.83f, 0.0f, 0.24f, 0.3f, 20 );
        for ( float x : { -2.6f, -1.3f, 0.0f, 1.3f, 2.6f } ) block( x, 0.0f, 0.95f );
        light( 0.0f, 2.4f, 0.0f, "soft", 4.4f, 6.0f );
    }
    else if ( name == "hnames" )
    {
        // Twelve hooks, twelve lamps, a strip of tape under each; eleven burn.
        soft( enamel, Grey, place( 0.0f, 1.75f, 0.07f ), 2.8f, 0.62f, 0.06f, 0.03f );
        for ( int i = 0; i < 12; ++i )
        {
            const float x = -2.53f + i * 0.46f;
            glow( x, 2.18f, 0.14f, { 0.06f, 0.04f, 0.012f }, i == 7 ? Red : Green );
            box( cloth, { 236, 230, 208, 255 }, place( x, 2.0f, 0.135f ), 0.17f, 0.045f, 0.004f );
            pipe( metal, Steel, { { x, 1.82f, 0.13f }, { x, 1.72f, 0.26f } }, 0.016f );
            if ( i != 7 )
                soft( cloth, i % 3 ? ( i % 2 ? Signal : Teal ) : Yellow, place( x, 1.34f, 0.2f ), 0.16f, 0.36f, 0.08f,
                      0.05f );
        }
        soft( enamel, Slate, place( 0.0f, 0.42f, 0.42f ), 2.7f, 0.05f, 0.24f, 0.03f );
        for ( float x : { -2.2f, 0.0f, 2.2f } ) box( metal, Dark, place( x, 0.18f, 0.42f ), 0.05f, 0.18f, 0.16f );
        light( 0.0f, 2.3f, 1.2f, "soft", 3.0f, 5.0f );
        for ( float x : { -2.2f, -0.8f, 0.8f, 2.2f } ) block( x, 0.36f, 0.4f );
    }
    else if ( name == "hgauges" )
    {
        // The control room: a gauge for every balloon that carries the refinery. Sixteen stand in the green. The last
        // is larger, and in the red.
        soft( enamel, Slate, place( -1.1f, 1.72f, 0.1f ), 3.5f, 1.06f, 0.1f, 0.05f );
        for ( int i = 0; i < 16; ++i )
        {
            const float x = -4.1f + ( i % 8 ) * 0.86f, y = i < 8 ? 2.24f : 1.4f;
            gauge( x, y, 0.2f, 0.29f, 0.1f + 0.5f * ( rnd( i ) - 0.5f ) );
            glow( x, y - 0.41f, 0.21f, { 0.09f, 0.025f, 0.012f }, Green );
        }
        soft( enamel, { 116, 34, 28, 255 }, place( 3.75f, 1.72f, 0.12f ), 1.1f, 1.12f, 0.13f, 0.06f );
        gauge( 3.75f, 1.84f, 0.26f, 0.74f, -0.92f, true );
        glow( 3.75f, 0.84f, 0.27f, { 0.42f, 0.07f, 0.02f }, Red );
        for ( int i = 0; i < 3; ++i )
        {
            desk( -3.4f + i * 2.1f, 1.25f, 0.0f, 0.9f, v + i, 2 );
            block( -3.9f + i * 2.1f, 1.25f, 0.5f );
            block( -2.9f + i * 2.1f, 1.25f, 0.5f );
        }
        // Its chair stands empty before it; the switch is under a cover.
        seat( 3.75f, 0.0f, 1.75f, 0.0f, 0.95f );
        soft( enamel, Yellow, place( 2.72f, 0.5f, 1.2f ), 0.22f, 0.5f, 0.22f, 0.04f );
        soft( enamel, Signal, place( 2.72f, 1.06f, 1.2f ), 0.14f, 0.07f, 0.14f, 0.03f );
        block( 3.75f, 1.75f, 0.5f );
        block( 2.72f, 1.2f, 0.32f );
        block( 3.75f, 0.1f, 0.7f );
        light( -1.8f, 2.4f, 1.6f, "green", 3.0f, 6.0f );
        light( 3.75f, 2.2f, 1.6f, "red", 4.6f, 4.6f, 0.15f );
    }
    else if ( name == "hspheres" )
    {
        // Three spheres of what the clouds gave, on their legs beside the deck, white with cold round the waist.
        const Color k[3] = { Pale, Sand, Pale };
        for ( int i = 0; i < 3; ++i )
        {
            const float x = -4.6f + i * 4.6f, y = 1.1f, z = -2.9f, r = 1.95f;
            ball( enamel, k[i], x, y, z, { r, r, r }, 0.0f, 16 );
            arc( metal, Dark, x, y, z, r * 1.01f, 0.0f, 2.0f * PI, 0.09f );
            arc( enamel, i == 1 ? Signal : Teal, x, y + r * 0.55f, z, r * 0.85f, 0.0f, 2.0f * PI, 0.05f );
            for ( int l = 0; l < 6; ++l )
            {
                const float a = l * PI / 3.0f;
                pipe( metal, Iron,
                      { { x + r * cosf( a ), y, z + r * sinf( a ) },
                        { x + r * 1.06f * cosf( a ), -3.6f, z + r * 1.06f * sinf( a ) } },
                      0.1f );
            }
            cyl( metal, Steel, x, y + r * 0.98f, z, 0.34f, 0.16f, 18 );
            glow( x, y + r + 0.26f, z, { 0.06f, 0.07f, 0.06f }, Red );
            show( i == 1 ? "helium3" : "deuterium", place( x, y + 0.5f, z, 0.0f, -0.2f ), 0.0f, 0.5f, 0.5f, r * 1.0f,
                  false );
            pipe( enamel, Copper, { { x, y - 0.4f, z + r * 0.95f }, { x, 0.5f, -0.4f }, { x, 0.42f, 0.45f } }, 0.12f );
            wheel( Signal, x, 0.72f, 0.8f, 0.22f );
            soft( metal, Dark, place( x, 0.26f, 0.5f ), 0.3f, 0.26f, 0.2f, 0.04f );
            block( x, 0.5f, 0.5f );
            light( x, 2.8f, -0.2f, i == 1 ? "amber" : "cold", 4.6f, 6.0f );
        }
        for ( float x : { -2.3f, 2.3f } )
            truss( metal, Iron, { x - 1.0f, 1.6f, -1.6f }, { x + 1.0f, 1.6f, -1.6f }, 0.12f, 0.025f );
    }
    else if ( name == "hloader" )
    {
        // The loading arm, a tanker of the clouds at its end: a long hull that floats, the hose in its flank.
        cyl( metal, Dark, 0.0f, 0.0f, 0.95f, 0.85f, 0.2f, 28 );
        cyl( enamel, Yellow, 0.0f, 0.2f, 0.95f, 0.42f, 2.1f, 24 );
        cyl( metal, Steel, 0.0f, 2.3f, 0.95f, 0.52f, 0.24f, 24 );
        truss( enamel, Yellow, { 0.0f, 2.66f, 1.7f }, { 0.0f, 3.1f, -5.0f }, 0.24f, 0.045f );
        soft( metal, Dark, place( 0.0f, 2.62f, 1.95f ), 0.5f, 0.42f, 0.34f, 0.05f );
        for ( float x : { -0.3f, 0.3f } )
            pipe( cloth, x < 0.0f ? Copper : Slate,
                  { { x, 0.4f, 0.4f },
                    { x, 2.4f, 0.3f },
                    { x, 2.75f, -1.5f },
                    { x, 2.95f, -4.6f },
                    { x, 2.2f, -5.6f },
                    { x, 1.3f, -6.0f } },
                  0.13f );
        const float y = 0.6f, z = -8.4f;
        ball( enamel, Pale, -0.6f, y, z, { 7.2f, 2.15f, 2.3f }, 0.0f, 20 );
        for ( float x : { -4.4f, -2.0f, 0.6f, 3.2f } )
        {
            const float          r = 2.18f * sqrtf( std::max( 0.0f, 1.0f - ( x + 0.6f ) * ( x + 0.6f ) / 51.8f ) );
            std::vector<Vector3> ring;
            for ( int i = 0; i <= 30; ++i )
                ring.push_back(
                    { x, y + r * 0.995f * sinf( i * PI / 15.0f ), z + r * 1.065f * cosf( i * PI / 15.0f ) } );
            pipe( enamel, x == -2.0f ? Signal : Grey, ring, 0.06f );
        }
        for ( float s : { -1.0f, 1.0f } ) box( enamel, Signal, place( -7.2f, y + s * 1.2f, z ), 0.9f, 0.9f, 0.07f );
        box( enamel, Signal, place( -7.2f, y, z ), 0.9f, 0.07f, 1.7f );
        soft( metal, Dark, place( 0.0f, y + 0.62f, z + 2.3f ), 0.6f, 0.5f, 0.24f, 0.06f );
        soft( enamel, Slate, place( 1.0f, y - 2.1f, z ), 1.9f, 0.42f, 0.8f, 0.2f );
        for ( int i = 0; i < 5; ++i ) glow( -0.4f + i * 0.7f, y - 2.05f, z + 0.81f, { 0.2f, 0.12f, 0.012f }, Lit );
        glow( 6.6f, y, z, { 0.08f, 0.08f, 0.08f }, Green );
        show( "helium3", place( 3.0f, y + 0.55f, z, 0.0f, -0.25f ), 0.0f, 0.62f, 0.62f, 2.14f, false );
        for ( float x : { -4.4f, 4.4f } )
            pipe( metal, Dark, { { x, 0.3f, 0.3f }, { x * 0.9f, y + 0.4f, z + 1.7f } }, 0.035f );
        light( 0.0f, 3.6f, -4.4f, "amber", 7.0f, 8.0f );
        light( 3.4f, 2.8f, -5.0f, "cold", 5.0f, 7.0f );
        block( 0.0f, 0.95f, 0.9f );
        for ( float x : { -4.4f, 4.4f } )
        {
            soft( metal, Iron, place( x, 0.2f, 0.4f ), 0.24f, 0.2f, 0.2f, 0.04f );
            block( x, 0.4f, 0.35f );
        }
    }
    else if ( name == "hmast" )
    {
        // The lightning mast: a lattice as high as a house, rings about its head, a blue glow that never goes out.
        truss( metal, Steel, { 0.0f, -2.5f, -1.4f }, { 0.0f, 6.4f, -1.4f }, 0.42f, 0.06f );
        for ( float x : { -1.4f, 1.4f } ) pipe( metal, Iron, { { x, 0.1f, 0.3f }, { 0.0f, 3.6f, -1.2f } }, 0.05f );
        for ( int i = 0; i < 3; ++i )
            arc( metal, Copper, 0.0f, 5.4f + i * 0.42f, -1.4f, 1.0f - i * 0.24f, 0.0f, 2.0f * PI, 0.07f );
        glow( 0.0f, 6.75f, -1.4f, { 0.07f, 0.4f, 0.07f }, { 3.0f, 4.4f, 9.0f, 0.0f } );
        for ( int i = 0; i < 8; ++i )
            glow( cosf( i * PI / 4.0f ) * 1.05f, 5.42f + 0.1f * ( i % 3 ), -1.4f + sinf( i * PI / 4.0f ) * 1.05f,
                  { 0.03f, 0.09f, 0.03f }, { 2.0f, 3.2f, 8.0f, 0.0f } );
        for ( int i = 0; i < 4; ++i )
            lathe( enamel, Pale, -0.75f + i * 0.5f, 0.1f, 0.5f,
                   { { 0.2f, 0.0f },
                     { 0.1f, 0.12f },
                     { 0.2f, 0.24f },
                     { 0.1f, 0.36f },
                     { 0.2f, 0.48f },
                     { 0.08f, 0.6f },
                     { 0.0f, 0.62f } },
                   16 );
        pipe( metal, Copper, { { -0.75f, 0.74f, 0.5f }, { 0.75f, 0.74f, 0.5f }, { 0.5f, 1.4f, -0.8f } }, 0.045f );
        light( 0.0f, 4.6f, 0.4f, "cold", 7.0f, 9.0f, 0.25f );
        for ( float x : { -0.8f, 0.0f, 0.8f } ) block( x, 0.5f, 0.45f );
    }
    else if ( name == "hcatwalk" )
    {
        // The run of lines along the narrow deck, seventeen of them, thin and thick; a drip tray, a red lamp at each flange.
        for ( float x : { -2.7f, 0.0f, 2.7f } )
        {
            box( metal, Dark, place( x, 0.75f, 0.5f ), 0.07f, 0.75f, 0.07f );
            for ( float y : { 0.36f, 0.86f, 1.36f } ) box( metal, Dark, place( x, y, 0.55f ), 0.06f, 0.04f, 0.42f );
        }
        const Color k[5] = { Rust, Sand, Teal, Pale, Copper };
        for ( int i = 0; i < 9; ++i )
        {
            const float r = 0.08f + 0.05f * rnd( i ), y = 0.4f + ( i / 3 ) * 0.5f + r, z = 0.26f + ( i % 3 ) * 0.3f;
            rod( enamel, k[( i + v ) % 5], 0.0f, y, z, r, 7.9f, 14 );
            for ( float x : { -1.5f, 1.4f } ) rod( metal, Steel, x + 0.3f * rnd( i + 9 ), y, z, r * 1.5f, 0.09f, 14 );
        }
        grate.m_color = WHITE;
        glow( 1.42f, 1.72f, 0.5f, { 0.05f, 0.05f, 0.05f }, Red );
        for ( float x : { -3.2f, -1.9f, -0.6f, 0.6f, 1.9f, 3.2f } ) block( x, 0.5f, 0.55f );
    }
    else
        return false;
    return true;
}

}   // namespace spaceopera
