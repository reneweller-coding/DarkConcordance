/**
 * @file LevelMill.cpp
 * @brief   What the Mill's halls are known by (sets/mill.txt): the slag cars, the gun that misses on purpose, the jaws
 *          moons go into, the spinning drums' stand; the tap and its stream, the moulds cooling from white to dark, the
 *          ladle on its hook, the rolls; the board that counts penalties in years; the overseers' windows, the port on
 *          the small sun, the furnace of hall 3.
 * @details Built with a piece's frame (LevelPieces.h). Everything hot is a glow with its lamp, so it lights its room.
 * @author  Rene Weller
 */
#include "LevelPieces.h"

namespace spaceopera
{

bool Level::PieceFrame::mill( const std::string &name, unsigned v )
{
    const Color   Soot = { 52, 48, 46, 255 }, Brick = { 118, 70, 50, 255 }, Slag = { 74, 62, 56, 255 },
                  Rust = { 168, 82, 44, 255 }, Pale = { 208, 204, 192, 255 }, Slate = { 66, 70, 76, 255 },
                  Grey = { 128, 132, 134, 255 }, Shell = { 214, 206, 190, 255 }, Leaf = { 96, 158, 72, 255 },
                  Suit = { 94, 104, 120, 255 }, Skin = { 196, 156, 128, 255 };
    const Vector4 Melt = { 8.0f, 3.2f, 0.7f, 0.0f }, Hot = { 6.4f, 1.9f, 0.3f, 0.0f },
                  Ember = { 3.2f, 0.6f, 0.1f, 0.0f }, Dull = { 1.1f, 0.16f, 0.04f, 0.0f },
                  Warm = { 4.6f, 3.2f, 1.7f, 0.0f };
    MeshBuilder  &metal = m_kit.m_metal, &enamel = m_kit.m_enamel, &cloth = m_kit.m_cloth, &rock = m_kit.m_rock;

    // A round pool of metal: strips across it.
    auto pool = [&]( float x, float y, float z, float r, Vector4 k )
    {
        for ( int i = -3; i <= 3; ++i )
        {
            const float at = i * r / 3.5f, half = sqrtf( std::max( 0.02f, r * r - at * at ) );
            glow( x, y, z + at, { half, 0.02f, r / 7.0f + 0.004f }, k );
        }
    };
    // A dial, its needle at `at` (-1 .. 1).
    auto dial = [&]( float x, float y, float z, float r, float at )
    {
        drum( metal, Dark, x, y, z, r * 1.14f, 0.05f, 0.0f, 26 );
        drum( enamel, Pale, x, y, z + 0.04f, r, 0.02f, 0.0f, 26 );
        box( enamel, Rust, by( by( place( x, y, z + 0.066f ), 0.0f, 0.0f, 0.0f, -at * 2.0f ), 0.0f, r * 0.36f, 0.0f ),
             r * 0.05f, r * 0.42f, 0.004f );
        for ( int i = -2; i <= 2; ++i )
            box( enamel, i == 2 ? Rust : Soot,
                 by( by( place( x, y, z + 0.064f ), 0.0f, 0.0f, 0.0f, -i * 0.95f ), 0.0f, r * 0.86f, 0.0f ), r * 0.04f,
                 r * 0.09f, 0.003f );
    };
    // A person behind a pane, a cup in their hand: they look out and do nothing.
    auto watcher = [&]( float x, float z, Color k, float turn )
    {
        someone( cloth, k, Skin, x, 0.0f, z, turn );
        cyl( enamel, Pale, x + 0.26f, 1.02f, z + 0.16f, 0.04f, 0.1f, 10 );
    };

    m_painted = true;
    if ( name == "slagcars" )
    {
        // Two cars with tipping bowls on their rails; the one still glows.
        for ( float z : { -0.55f, 0.55f } )
        {
            box( metal, Steel, place( 0.0f, 0.09f, z ), 2.95f, 0.05f, 0.035f );
            box( metal, Iron, place( 0.0f, 0.02f, z ), 2.95f, 0.02f, 0.11f );
        }
        for ( int i = 0; i < 9; ++i )
            box( metal, Dark, place( -2.7f + i * 0.675f, 0.02f, 0.0f ), 0.09f, 0.025f, 0.85f );
        for ( int c = 0; c < 2; ++c )
        {
            const float x = c ? 1.45f : -1.5f;
            const bool  hot = c == 0;
            box( enamel, Slate, place( x, 0.52f, 0.0f ), 1.12f, 0.1f, 0.5f );
            for ( float sx : { -0.75f, 0.75f } )
                for ( float sz : { -0.55f, 0.55f } )
                    drum( metal, Iron, x + sx, 0.33f, sz - 0.04f, 0.22f, 0.08f, 0.0f, 22 );
            for ( float s : { -1.0f, 1.0f } )
            {
                box( enamel, Rust, place( x + s * 0.98f, 0.98f, 0.0f ), 0.06f, 0.42f, 0.2f );
                drum( metal, Steel, x + s * 0.98f, 1.24f, -0.12f, 0.13f, 0.24f, PI * 0.5f, 16 );
                soft( metal, Dark, place( x + s * 1.2f, 0.5f, 0.0f ), 0.08f, 0.07f, 0.16f, 0.03f );
            }
            lathe( metal, Iron, x, 0.66f, 0.0f,
                   { { 0.12f, 0.0f },
                     { 0.46f, 0.1f },
                     { 0.72f, 0.42f },
                     { 0.84f, 0.86f },
                     { 0.9f, 0.88f },
                     { 0.9f, 0.96f },
                     { 0.76f, 0.96f },
                     { 0.72f, 0.8f } },
                   34 );
            if ( hot )
                pool( x, 1.5f, 0.0f, 0.72f, Melt );
            else
                for ( int i = 0; i < 9; ++i )
                    ball( rock, Slag, x + 0.42f * cosf( i * 2.4f ) * rnd( i ), 1.44f, 0.42f * sinf( i * 2.4f ),
                          { 0.24f, 0.16f, 0.22f }, 0.5f, 6 );
            block( x - 0.5f, 0.0f, 0.72f );
            block( x + 0.5f, 0.0f, 0.72f );
        }
        for ( int i = 0; i < 6; ++i )
            ball( rock, Slag, -2.6f + 5.2f * rnd( i + 40 ), 0.05f, 0.95f + 0.4f * rnd( i + 50 ),
                  { 0.14f, 0.09f, 0.12f }, 0.5f, 5 );
        light( -1.5f, 2.1f, 0.3f, "fire", 6.0f, 6.0f, 0.12f );
        light( 1.6f, 2.4f, 1.2f, "amber", 2.4f, 4.4f );
    }
    else if ( name == "gunmount" )
    {
        // Gun 1.204: forty-one misses in a row. The holes are all round the target, none in it.
        cyl( enamel, Slate, 0.0f, 0.0f, 0.35f, 1.2f, 0.12f, 36 );
        for ( int i = 0; i < 12; ++i )
            cyl( metal, Steel, 1.08f * cosf( i * PI / 6.0f ), 0.12f, 0.35f + 1.08f * sinf( i * PI / 6.0f ), 0.05f,
                 0.05f, 8 );
        lathe( metal, Iron, 0.0f, 0.12f, 0.35f,
               { { 0.8f, 0.0f }, { 0.7f, 0.2f }, { 0.5f, 0.5f }, { 0.5f, 0.66f }, { 0.0f, 0.66f } }, 30 );
        const Matrix m = place( 0.0f, 1.14f, 0.35f, PI + 0.16f );
        soft( enamel, Rust, m, 0.52f, 0.38f, 0.6f, 0.1f );
        soft( enamel, Slate, by( m, 0.0f, 0.42f, -0.1f ), 0.32f, 0.12f, 0.36f, 0.06f );
        for ( float s : { -1.0f, 1.0f } )
        {
            box( metal, Dark, by( m, s * 0.24f, 0.02f, 0.95f ), 0.09f, 0.09f, 0.5f );
            box( metal, Steel, by( m, s * 0.24f, 0.02f, 1.6f ), 0.05f, 0.05f, 0.3f );
            soft( enamel, Yellow, by( m, s * 0.62f, -0.06f, -0.1f ), 0.12f, 0.24f, 0.32f, 0.04f );
        }
        glow( 0.0f, 1.62f, 0.72f, { 0.09f, 0.05f, 0.05f }, Red );
        // The plate it is to hit, and everything it hit instead.
        box( metal, Iron, place( 0.0f, 1.45f, -1.86f ), 1.85f, 1.42f, 0.06f );
        for ( float r : { 0.62f, 0.4f, 0.18f } )
            drum( enamel, r == 0.4f ? Pale : Rust, 0.0f, 1.45f, -1.8f + 0.01f * ( 0.62f - r ), r, 0.02f, 0.0f, 32 );
        for ( int i = 0; i < 30; ++i )
        {
            const float a = i * 2.399f, r = 0.78f + 0.62f * rnd( i );
            const float x = r * cosf( a ) * 1.15f, y = 1.45f + r * sinf( a ) * 0.92f;
            drum( metal, Black, x, y, -1.79f, 0.045f + 0.02f * rnd( i + 40 ), 0.012f, 0.0f, 9 );
            if ( i % 9 == 0 ) glow( x, y, -1.775f, { 0.018f, 0.018f, 0.006f }, Hot );
        }
        for ( int i = 0; i < 16; ++i )
        {
            const float x = 1.05f + 0.6f * rnd( i + 60 ), z = 0.6f + 0.9f * rnd( i + 80 );
            enamel.m_color = tone( enamel, Color{ 206, 162, 84, 255 } );
            enamel.cylinder( lieX( x, 0.045f, z ), 0.035f, 0.17f, 8 );
        }
        soft( enamel, Yellow, place( -1.4f, 0.24f, 1.0f, 0.3f ), 0.34f, 0.24f, 0.24f, 0.04f );
        light( 0.0f, 2.5f, -0.9f, "white", 4.2f, 4.4f );
        light( 0.0f, 1.9f, 1.4f, "red", 2.4f, 3.8f );
        block( 0.0f, 0.35f, 1.1f );
        block( 0.0f, -0.8f, 0.5f );
        for ( float x : { -1.4f, 0.0f, 1.4f } ) block( x, -1.85f, 0.55f );
        block( -1.4f, 1.0f, 0.36f );
    }
    else if ( name == "jawcrusher" )
    {
        // What is left of a moon goes in at the top; two flywheels taller than anyone, the jaws, the belt with grit.
        box( enamel, Slate, place( 0.0f, 0.14f, 0.0f ), 1.75f, 0.14f, 1.5f );
        for ( float s : { -1.0f, 1.0f } )
        {
            box( enamel, Rust, place( s * 1.15f, 1.2f, -0.2f ), 0.14f, 1.0f, 1.05f );
            // The flywheels: on their axle along x.
            metal.m_color = Iron;
            metal.cylinder( lieX( s > 0.0f ? 1.5f : -1.72f, 1.32f, -0.35f ), 1.12f, 0.22f, 40 );
            enamel.m_color = tone( enamel, Yellow );
            enamel.cylinder( lieX( s > 0.0f ? 1.715f : -1.745f, 1.32f, -0.35f ), 0.94f, 0.03f, 40 );
            metal.m_color = Dark;
            metal.cylinder( lieX( s > 0.0f ? 1.74f : -1.8f, 1.32f, -0.35f ), 0.26f, 0.06f, 20 );
        }
        metal.m_color = Steel;
        metal.cylinder( lieX( -1.5f, 1.32f, -0.35f ), 0.13f, 3.0f, 16 );
        // The jaws, their teeth.
        const Matrix fixed = place( 0.0f, 1.25f, -0.95f, 0.0f, 0.2f ), swing = place( 0.0f, 1.25f, 0.25f, 0.0f, -0.3f );
        box( metal, Iron, fixed, 1.0f, 0.95f, 0.12f );
        box( metal, Iron, swing, 1.0f, 0.95f, 0.12f );
        for ( int i = 0; i < 8; ++i )
        {
            box( metal, Steel, by( fixed, -0.875f + i * 0.25f, 0.0f, 0.15f ), 0.06f, 0.88f, 0.05f );
            box( metal, Steel, by( swing, -0.875f + i * 0.25f, 0.0f, -0.15f ), 0.06f, 0.88f, 0.05f );
        }
        for ( int i = 0; i < 9; ++i )
            ball( rock, Color{ 134, 122, 112, 255 }, -0.75f + 1.5f * rnd( i ), 1.55f + 0.7f * rnd( i + 20 ),
                  -0.6f + 0.45f * rnd( i + 30 ), { 0.3f + 0.1f * rnd( i + 40 ), 0.24f, 0.28f }, 0.5f, 7 );
        for ( float s : { -1.0f, 1.0f } )
            box( enamel, Yellow, MatrixMultiply( MatrixRotateZ( -s * 0.5f ), place( s * 1.2f, 2.42f, -0.35f ) ), 0.05f,
                 0.42f, 0.95f );
        // Out below, on a belt.
        box( metal, Dark, place( 0.0f, 0.42f, 1.3f ), 0.62f, 0.06f, 0.72f );
        for ( float s : { -1.0f, 1.0f } ) box( enamel, Slate, place( s * 0.68f, 0.44f, 1.3f ), 0.05f, 0.13f, 0.72f );
        for ( int i = 0; i < 16; ++i )
            ball( rock, Color{ 124, 112, 102, 255 }, -0.5f + rnd( i + 60 ), 0.53f, 0.7f + 1.2f * rnd( i + 70 ),
                  { 0.1f, 0.07f, 0.09f }, 0.5f, 5 );
        glow( 0.0f, 2.52f, 0.72f, { 0.5f, 0.02f, 0.02f }, Amber );
        light( 0.0f, 2.8f, 0.7f, "amber", 4.4f, 5.4f );
        light( 0.0f, 1.1f, 2.0f, "fire", 2.2f, 3.8f );
        for ( float x : { -1.5f, -0.5f, 0.5f, 1.5f } )
            for ( float z : { -0.7f, 0.5f } ) block( x, z, 0.72f );
        block( 0.0f, 1.45f, 0.65f );
    }
    else if ( name == "spinstand" )
    {
        // The drums' stand: one taken apart on its cradle, how fast the others turn on the dials.
        box( metal, Iron, place( -1.45f, 0.32f, 0.75f ), 1.2f, 0.06f, 0.6f );
        for ( float x : { -2.3f, -0.6f } ) box( enamel, Slate, place( x, 0.16f, 0.75f ), 0.12f, 0.16f, 0.62f );
        metal.m_color = Steel;
        metal.cylinder( lieX( -2.35f, 1.12f, 0.75f ), 0.74f, 1.8f, 40 );
        metal.m_color = Black;
        metal.cylinder( lieX( -0.552f, 1.12f, 0.75f ), 0.62f, 0.01f, 40 );
        for ( float x : { -2.2f, -1.45f, -0.7f } )
        {
            enamel.m_color = tone( enamel, Rust );
            enamel.cylinder( lieX( x - 0.05f, 1.12f, 0.75f ), 0.78f, 0.1f, 40 );
        }
        for ( int i = 0; i < 24; ++i )
        {
            const float a = i * PI / 12.0f;
            for ( float x : { -1.95f, -1.15f } )
                if ( sinf( a ) > -0.6f )
                    box( metal, Black, place( x, 1.12f + 0.735f * sinf( a ), 0.75f + 0.735f * cosf( a ) ), 0.16f, 0.03f,
                         0.03f );
        }
        soft( enamel, Slate, place( 1.6f, 1.2f, 0.32f ), 1.25f, 1.2f, 0.3f, 0.05f );
        for ( int i = 0; i < 3; ++i ) dial( 0.8f + i * 0.8f, 1.78f, 0.62f, 0.32f, -0.3f + 0.45f * i );
        for ( int i = 0; i < 3; ++i )
        {
            glow( 0.8f + i * 0.8f, 1.28f, 0.63f, { 0.12f, 0.03f, 0.01f }, i == 2 ? Red : Amber );
            box( metal, Steel, place( 0.8f + i * 0.8f, 0.92f, 0.68f, 0.0f, 0.5f ), 0.025f, 0.16f, 0.025f );
            ball( enamel, Rust, 0.8f + i * 0.8f, 1.06f, 0.76f, { 0.05f, 0.05f, 0.05f }, 0.0f, 8 );
        }
        for ( int i = 0; i < 12; ++i )
            box( m_kit.m_hazard, WHITE, place( -2.7f + i * 0.49f, 0.004f, 1.6f ), 0.245f, 0.004f, 0.08f );
        light( -1.4f, 2.4f, 1.4f, "white", 3.0f, 4.0f );
        light( 1.6f, 1.9f, 1.4f, "amber", 2.4f, 4.0f );
        for ( int i = 0; i < 7; ++i ) block( -2.5f + i * 0.83f, i < 4 ? 0.7f : 0.3f, 0.6f );
    }
    else if ( name == "tap" )
    {
        // The tap: a hole in the furnace's face, the stream, the runner over the floor; a shield, a lance.
        box( enamel, Brick, place( 0.0f, 1.5f, 0.35f ), 2.6f, 1.5f, 0.35f );
        for ( int i = 0; i < 6; ++i ) box( metal, Iron, place( -2.5f + i * 1.0f, 1.5f, 0.72f ), 0.07f, 1.5f, 0.05f );
        for ( float y : { 0.5f, 2.4f } ) box( metal, Iron, place( 0.0f, y, 0.73f ), 2.6f, 0.07f, 0.05f );
        drum( metal, Dark, 0.0f, 1.62f, 0.7f, 0.72f, 0.16f, 0.0f, 36 );
        drum( enamel, Soot, 0.0f, 1.62f, 0.86f, 0.52f, 0.06f, 0.0f, 32 );
        for ( float r : { 0.34f, 0.24f } ) glow( 0.0f, 1.62f, 0.94f, { r, r * 0.8f, 0.02f }, Melt );
        // The stream: out of the hole, down into the runner.
        for ( int i = 0; i <= 9; ++i )
        {
            const float t = i / 9.0f;
            glow( 0.0f, 1.5f - 1.08f * t * t, 0.95f + 0.72f * t, { 0.13f - 0.03f * t, 0.1f + 0.05f * t, 0.08f }, Melt );
        }
        for ( float s : { -1.0f, 1.0f } ) box( metal, Iron, place( s * 0.4f, 0.2f, 2.75f ), 0.09f, 0.2f, 1.2f );
        box( metal, Dark, place( 0.0f, 0.06f, 2.75f ), 0.36f, 0.06f, 1.2f );
        glow( 0.0f, 0.27f, 2.75f, { 0.3f, 0.03f, 1.18f }, Hot );
        pool( 0.0f, 0.3f, 1.72f, 0.3f, Melt );
        // Whoever stood here stood behind this.
        box( metal, Iron, place( 1.75f, 0.95f, 1.75f, -0.5f ), 0.55f, 0.92f, 0.04f );
        box( metal, Black, place( 1.76f, 1.45f, 1.79f, -0.5f ), 0.22f, 0.08f, 0.02f );
        for ( int i = 0; i < 3; ++i )
            pipe( metal, Steel, { { -1.6f - i * 0.2f, 0.0f, 1.3f }, { -1.75f - i * 0.22f, 2.3f, 0.82f } }, 0.022f );
        dial( -1.5f, 1.75f, 0.76f, 0.3f, 0.7f );
        dial( 1.55f, 1.95f, 0.76f, 0.24f, 0.2f );
        for ( int i = 0; i < 7; ++i )
            glow( 0.5f * ( rnd( i ) - 0.5f ), 0.5f + 0.9f * rnd( i + 10 ), 1.6f + 0.6f * rnd( i + 20 ),
                  { 0.014f, 0.014f, 0.014f }, Melt );
        light( 0.0f, 1.5f, 1.7f, "fire", 8.0f, 7.5f, 0.18f );
        light( 0.0f, 0.8f, 3.2f, "fire", 4.6f, 5.0f, 0.14f );
        for ( float x : { -2.1f, -1.0f, 0.0f, 1.0f, 2.1f } ) block( x, 0.3f, 0.65f );
        for ( float z : { 1.7f, 2.4f, 3.2f, 3.8f } ) block( 0.0f, z, 0.5f );
        block( 1.75f, 1.75f, 0.45f );
    }
    else if ( name == "moulds" )
    {
        // Two rows of moulds on their chain: the first just filled, the last already dark.
        for ( int r = 0; r < 2; ++r )
        {
            const float z = r ? 0.95f : -0.95f;
            for ( float s : { -1.0f, 1.0f } )
                box( metal, Iron, place( 0.0f, 0.32f, z + s * 0.5f ), 2.9f, 0.06f, 0.06f );
            for ( int i = 0; i < 9; ++i ) box( metal, Dark, place( -2.7f + i * 0.675f, 0.18f, z ), 0.05f, 0.18f, 0.5f );
            for ( int i = 0; i < 6; ++i )
            {
                const float   x = -2.4f + i * 0.96f, t = ( r ? 5 - i : i ) / 5.0f * 0.55f + ( r ? 0.45f : 0.0f );
                const Vector4 k = t < 0.18f ? Melt : ( t < 0.4f ? Hot : ( t < 0.7f ? Ember : Dull ) );
                lathe( metal, Iron, x, 0.38f, z,
                       { { 0.36f, 0.0f },
                         { 0.42f, 0.02f },
                         { 0.44f, 0.5f },
                         { 0.48f, 0.52f },
                         { 0.48f, 0.6f },
                         { 0.36f, 0.6f },
                         { 0.34f, 0.44f } },
                       8 );
                pool( x, 0.9f, z, 0.32f, k );
                if ( t < 0.45f && i % 2 == 0 ) light( x, 1.5f, z, "fire", 4.6f * ( 1.0f - t ), 3.8f, 0.1f );
            }
            block( -1.9f, z, 0.75f );
            block( -0.65f, z, 0.75f );
            block( 0.65f, z, 0.75f );
            block( 1.9f, z, 0.75f );
        }
        // The spout that fills them, at the head of the first row.
        pipe( metal, Iron, { { -2.4f, 3.1f, -1.7f }, { -2.4f, 2.5f, -1.5f }, { -2.4f, 2.2f, -1.05f } }, 0.16f );
        glow( -2.4f, 1.55f, -0.95f, { 0.05f, 0.6f, 0.05f }, Melt );
        light( 1.6f, 2.4f, 0.0f, "amber", 2.2f, 5.0f );
    }
    else if ( name == "ladle" )
    {
        // Forty tonnes on one hook: the ladle, full; the beam it came along.
        for ( float s : { -1.0f, 1.0f } ) box( metal, Iron, place( 0.0f, 3.02f, s * 0.42f ), 1.95f, 0.1f, 0.06f );
        soft( enamel, Yellow, place( 0.0f, 2.92f, 0.0f ), 0.5f, 0.16f, 0.52f, 0.04f );
        for ( float s : { -1.0f, 1.0f } )
        {
            pipe( metal, Black, { { s * 0.24f, 2.8f, 0.0f }, { s * 0.24f, 2.56f, 0.0f } }, 0.03f );
            box( enamel, Yellow, place( s * 1.16f, 1.86f, 0.0f ), 0.06f, 0.62f, 0.13f );
            metal.m_color = Steel;
            metal.cylinder( lieX( s > 0.0f ? 0.95f : -1.27f, 1.42f, 0.0f ), 0.13f, 0.32f, 18 );
        }
        box( enamel, Yellow, place( 0.0f, 2.48f, 0.0f ), 1.22f, 0.1f, 0.14f );
        lathe( metal, Iron, 0.0f, 0.62f, 0.0f,
               { { 0.0f, 0.0f },
                 { 0.74f, 0.0f },
                 { 0.8f, 0.08f },
                 { 0.98f, 1.24f },
                 { 1.05f, 1.26f },
                 { 1.05f, 1.38f },
                 { 0.9f, 1.38f },
                 { 0.88f, 1.2f } },
               40 );
        for ( float y : { 0.86f, 1.42f } )
            arc( metal, Dark, 0.0f, y, 0.0f, y < 1.0f ? 0.86f : 0.94f, 0.0f, 2.0f * PI, 0.06f );
        pool( 0.0f, 1.9f, 0.0f, 0.87f, Melt );
        box( metal, Iron, place( 0.0f, 1.9f, 1.08f, 0.0f, 0.4f ), 0.2f, 0.06f, 0.2f );
        glow( 0.0f, 0.95f, 0.9f, { 0.14f, 0.05f, 0.03f }, Ember );
        for ( int i = 0; i < 20; ++i )
        {
            const float a = i * PI / 10.0f;
            box( m_kit.m_hazard, WHITE, place( 1.7f * sinf( a ), 0.004f, 1.7f * cosf( a ), a ), 0.27f, 0.004f, 0.08f );
        }
        for ( int i = 0; i < 6; ++i )
            ball( rock, Slag, 1.2f * ( rnd( i ) - 0.5f ), 0.04f, 1.2f * ( rnd( i + 9 ) - 0.5f ),
                  { 0.16f, 0.06f, 0.14f }, 0.5f, 5 );
        light( 0.0f, 2.5f, 0.6f, "fire", 7.5f, 7.0f, 0.12f );
        light( 0.0f, 0.4f, 0.0f, "fire", 3.0f, 3.6f, 0.1f );
        block( 0.0f, 0.0f, 1.15f );
    }
    else if ( name == "penaltyboard" )
    {
        // Years for every miss. Under the board those it is for: eight cores in their places, a red eye each.
        const Matrix m = place( 0.0f, 2.18f, 0.24f, 0.0f, -0.08f );
        box( metal, Dark, m, 2.86f, 0.78f, 0.07f );
        show( "penalty", m, 0.0f, 2.76f, 0.69f, 0.076f, false );
        soft( enamel, Slate, place( 0.0f, 0.55f, 0.45f ), 2.86f, 0.55f, 0.42f, 0.05f );
        box( metal, Iron, place( 0.0f, 1.12f, 0.45f ), 2.9f, 0.03f, 0.45f );
        for ( int i = 0; i < 8; ++i )
        {
            const float x = -2.45f + i * 0.7f;
            const bool  mute = i == (int)( v % 8u );
            cyl( metal, Dark, x, 1.15f, 0.42f, 0.17f, 0.12f, 18 );
            ball( enamel, Grey, x, 1.33f, 0.42f, { 0.17f, 0.16f, 0.17f }, 0.0f, 12 );
            drum( metal, Black, x, 1.33f, 0.55f, 0.09f, 0.05f, 0.0f, 16 );
            if ( !mute ) glow( x, 1.33f, 0.612f, { 0.045f, 0.045f, 0.01f }, Red );
            soft( metal, Black, place( x, 0.72f, 0.875f ), 0.24f, 0.1f, 0.01f, 0.01f );
            for ( int k = 0; k < 4; ++k )
                if ( !mute && ( k > 0 || rnd( i ) > 0.4f ) )
                    glow( x - 0.15f + k * 0.1f, 0.72f, 0.892f,
                          { 0.03f, rnd( i * 5 + k ) > 0.5f ? 0.055f : 0.035f, 0.005f }, Red );
            pipe( metal, Dark, { { x, 0.95f, 0.88f }, { x, 1.1f, 0.92f }, { x, 1.18f, 0.58f } }, 0.018f );
        }
        light( -1.4f, 1.7f, 1.4f, "red", 3.0f, 4.4f );
        light( 1.4f, 1.7f, 1.4f, "red", 3.0f, 4.4f );
        light( 0.0f, 2.6f, 1.8f, "white", 2.4f, 4.6f );
        for ( int i = 0; i < 7; ++i ) block( -2.6f + i * 0.87f, 0.4f, 0.55f );
    }
    else if ( name == "flats" )
    {
        // The overseers' block: warm windows from the floor up, people behind them with a cup in their hands.
        for ( int i = 0; i <= 4; ++i )
            soft( enamel, Shell, place( -3.84f + i * 1.92f, 1.55f, 0.55f ), 0.12f, 1.55f, 0.55f, 0.04f );
        soft( enamel, Shell, place( 0.0f, 2.86f, 0.55f ), 3.94f, 0.24f, 0.62f, 0.06f );
        soft( enamel, Shell, place( 0.0f, 0.14f, 0.6f ), 3.94f, 0.14f, 0.56f, 0.04f );
        const Color wall[] = {
            { 196, 158, 112, 255 }, { 126, 152, 142, 255 }, { 188, 142, 122, 255 }, { 150, 146, 178, 255 }
        };
        for ( int i = 0; i < 4; ++i )
        {
            const float x = -2.88f + i * 1.92f;
            box( enamel, wall[( i + v ) % 4u], place( x, 1.45f, 0.06f ), 0.86f, 1.2f, 0.04f );
            glow( x, 2.58f, 0.5f, { 0.6f, 0.015f, 0.16f }, Warm );
            light( x, 2.0f, 1.0f, "soft", 3.6f, 4.2f );
            for ( float y : { 1.72f } ) box( metal, Dark, place( x, y, 1.08f ), 0.86f, 0.012f, 0.012f );
            if ( i == (int)( v % 4u ) )
            {
                // Dinner is on the table, nobody at the window.
                soft( enamel, Pale, place( x, 0.86f, 0.55f ), 0.5f, 0.03f, 0.3f, 0.02f );
                box( metal, Iron, place( x, 0.56f, 0.55f ), 0.05f, 0.28f, 0.05f );
                for ( float s : { -0.25f, 0.25f } )
                {
                    cyl( enamel, Shell, x + s, 0.89f, 0.6f, 0.12f, 0.02f, 18 );
                    ball( cloth, Color{ 160, 96, 54, 255 }, x + s, 0.93f, 0.6f, { 0.07f, 0.035f, 0.05f }, 0.2f, 6 );
                }
            }
            else
            {
                watcher( x - 0.12f, 0.6f, i % 2 ? Suit : Color{ 146, 92, 76, 255 }, 0.25f * ( rnd( i ) - 0.5f ) );
                if ( i % 2 == 0 ) someone( cloth, Color{ 176, 160, 132, 255 }, Skin, x + 0.48f, 0.0f, 0.42f, -0.3f );
            }
            // Planters under every other window.
            if ( i % 2 )
            {
                soft( enamel, Color{ 156, 88, 58, 255 }, place( x, 0.24f, 1.42f ), 0.7f, 0.2f, 0.18f, 0.05f );
                for ( int k = 0; k < 7; ++k )
                    ball( cloth, Leaf, x - 0.56f + 0.19f * k, 0.52f + 0.08f * rnd( k + i * 9 ), 1.42f,
                          { 0.13f, 0.14f, 0.13f }, 0.4f, 6 );
                block( x, 1.4f, 0.4f );
                block( x - 0.5f, 1.4f, 0.35f );
                block( x + 0.5f, 1.4f, 0.35f );
            }
        }
        for ( int i = 0; i < 10; ++i ) block( -3.8f + i * 0.845f, 0.55f, 0.62f );
    }
    else if ( name == "sunport" )
    {
        // The port on the hollow in the middle: a small sun that melts moons, behind as much dark glass as there was.
        const float y = 1.62f;
        box( metal, Dark, place( 0.0f, 1.55f, 0.1f ), 3.9f, 1.55f, 0.1f );
        drum( metal, Iron, 0.0f, y, 0.16f, 1.56f, 0.26f, 0.0f, 56 );
        drum( enamel, Color{ 30, 14, 8, 255 }, 0.0f, y, 0.34f, 1.36f, 0.1f, 0.0f, 56 );
        for ( int i = 0; i < 20; ++i )
        {
            const float a = i * PI / 10.0f;
            drum( metal, Steel, 1.46f * cosf( a ), y + 1.46f * sinf( a ), 0.4f, 0.055f, 0.05f, 0.0f, 10 );
        }
        // The sun: its disc, its corona; the far wall it lights in rings.
        for ( float r : { 0.98f, 0.8f, 0.6f, 0.4f } )
            for ( int k = 0; k < 6; ++k )
            {
                // (A disc of upright strips, each as high as the circle there.)
                const float x = r * ( -1.0f + ( k + 0.5f ) / 3.0f );
                glow( x, y, 0.44f + 0.004f * ( 1.0f - r ), { r / 6.0f, sqrtf( std::max( 0.0f, r * r - x * x ) ), 0.008f },
                      Vector4{ 13.0f, 8.6f, 4.2f, 0.0f } );
            }
        for ( int k = 0; k < 2; ++k )
            hoop( enamel,
                  Color{ (unsigned char)( 236 - k * 56 ), (unsigned char)( 128 - k * 34 ),
                         (unsigned char)( 46 - k * 12 ), 255 },
                  0.0f, y, 0.42f, 1.12f + 0.14f * k, 0.0f, 2.0f * PI, 0.03f - 0.006f * k );
        for ( int i = 0; i < 12; ++i )
        {
            const float a = i * PI / 6.0f + 0.13f;
            glow( 1.05f * cosf( a ), y + 1.05f * sinf( a ), 0.44f, { 0.05f, 0.05f, 0.006f }, Hot );
        }
        // The shutters, open, on both sides; a rail to hold on to.
        for ( float s : { -1.0f, 1.0f } )
        {
            for ( int i = 0; i < 4; ++i )
                soft( enamel, i % 2 ? Dark : Slate, place( s * ( 1.95f + i * 0.5f ), y, 0.32f + 0.03f * i ), 0.3f,
                      1.3f - 0.06f * i, 0.04f, 0.03f );
            pipe( metal, Steel,
                  { { s * 0.1f, 1.0f, 1.55f },
                    { s * 2.6f, 1.0f, 1.55f },
                    { s * 2.8f, 0.96f, 1.3f },
                    { s * 2.8f, 0.0f, 1.3f } },
                  0.035f );
            pipe( metal, Steel, { { s * 1.3f, 0.0f, 1.55f }, { s * 1.3f, 1.0f, 1.55f } }, 0.03f );
            block( s * 0.7f, 1.55f, 0.3f );
            block( s * 1.5f, 1.55f, 0.3f );
            block( s * 2.3f, 1.55f, 0.3f );
        }
        light( 0.0f, 1.8f, 1.4f, "fire", 17.0f, 13.0f );
        light( 0.0f, 1.6f, 3.6f, "amber", 11.0f, 11.0f );
        for ( int i = 0; i < 8; ++i ) block( -3.5f + i, 0.25f, 0.6f );
    }
    else if ( name == "rolls" )
    {
        // The rolls: a slab goes in as thick as a chest and comes out as a sheet.
        for ( int i = 0; i < 13; ++i )
        {
            const float x = -2.8f + i * 0.4667f;
            if ( fabsf( x ) < 0.75f ) continue;
            drum( metal, Steel, x, 0.62f, -0.82f, 0.11f, 1.64f, 0.0f, 14 );
        }
        for ( float s : { -1.0f, 1.0f } )
        {
            for ( float z : { -0.9f, 0.9f } ) box( enamel, Slate, place( s * 1.85f, 0.45f, z ), 1.1f, 0.24f, 0.08f );
            for ( float x : { 1.0f, 1.9f, 2.8f } )
                for ( float z : { -0.9f, 0.9f } ) box( metal, Iron, place( s * x, 0.12f, z ), 0.07f, 0.14f, 0.09f );
        }
        for ( float z : { -1.2f, 1.2f } )
        {
            box( enamel, Rust, place( 0.0f, 1.25f, z ), 0.62f, 1.25f, 0.2f );
            box( metal, Black, place( 0.0f, 1.0f, z + ( z > 0.0f ? 0.205f : -0.205f ) ), 0.26f, 0.72f, 0.006f );
            cyl( metal, Steel, 0.0f, 2.5f, z, 0.12f, 0.36f, 16 );
        }
        soft( enamel, Rust, place( 0.0f, 2.42f, 0.0f ), 0.5f, 0.15f, 1.3f, 0.04f );
        for ( float y : { 0.34f, 1.18f, 1.78f } )
            drum( metal, y < 1.7f ? Steel : Iron, 0.0f, y, -1.0f, 0.3f, 2.0f, 0.0f, 28 );
        // The slab before, the sheet after.
        glow( -1.62f, 0.86f, 0.0f, { 1.3f, 0.13f, 0.52f }, Hot );
        glow( 1.62f, 0.78f, 0.0f, { 1.3f, 0.045f, 0.7f }, Ember );
        glow( 0.0f, 0.79f, 0.0f, { 0.4f, 0.06f, 0.6f }, Hot );
        for ( float x : { -0.42f, 0.42f } )
            for ( int i = 0; i < 4; ++i )
                ball( cloth, Color{ 206, 204, 200, 255 }, x, 1.02f + 0.16f * i, 0.5f * ( rnd( i ) - 0.5f ),
                      { 0.14f, 0.1f, 0.3f }, 0.5f, 6 );
        light( -1.6f, 1.6f, 0.6f, "fire", 6.0f, 5.4f, 0.1f );
        light( 1.6f, 1.5f, 0.6f, "fire", 3.4f, 4.6f, 0.08f );
        light( 0.0f, 2.8f, 1.7f, "amber", 2.4f, 4.4f );
        for ( float x : { -2.3f, -1.3f, 0.0f, 1.3f, 2.3f } )
            for ( float z : { -0.5f, 0.5f } ) block( x, z, 0.75f );
    }
    else if ( name == "blastfurnace" )
    {
        // The furnace of hall 3: a shaft, its ring of blast pipes, five eyes; what it gives runs off to both sides.
        const float zc = 1.0f;
        lathe( enamel, Brick, 0.0f, 0.0f, zc,
               { { 2.3f, 0.0f },
                 { 2.3f, 0.3f },
                 { 2.0f, 0.34f },
                 { 1.75f, 1.2f },
                 { 2.1f, 2.1f },
                 { 1.9f, 3.2f },
                 { 0.0f, 3.2f } },
               48 );
        for ( float y : { 0.62f, 1.2f, 2.1f, 2.7f } )
            arc( metal, Iron, 0.0f, y, zc, y < 1.0f ? 1.93f : ( y < 2.0f ? 1.78f : ( y < 2.5f ? 2.12f : 2.02f ) ),
                 -0.3f, PI + 0.3f, 0.07f );
        // The blast ring, its five pipes, an eye on each.
        arc( metal, Steel, 0.0f, 1.72f, zc, 2.42f, -0.2f, PI + 0.2f, 0.17f );
        for ( int i = 0; i < 5; ++i )
        {
            const float a = PI * 0.5f + ( i - 2 ) * 0.55f, x = cosf( a ), z = sinf( a );
            pipe( metal, Iron,
                  { { 2.42f * x, 1.68f, zc + 2.42f * z },
                    { 2.44f * x, 1.12f, zc + 2.44f * z },
                    { 1.8f * x, 0.92f, zc + 1.8f * z } },
                  0.1f );
            ball( metal, Dark, 2.44f * x, 1.12f, zc + 2.44f * z, { 0.15f, 0.15f, 0.15f }, 0.0f, 10 );
            glow( 2.5f * x, 1.12f, zc + 2.56f * z, { 0.07f, 0.07f, 0.05f }, Melt );
            glow( 1.86f * x, 0.92f, zc + 1.86f * z, { 0.12f, 0.09f, 0.1f }, Hot );
        }
        // The tap and its two runners.
        glow( 0.0f, 0.42f, zc + 2.04f, { 0.24f, 0.17f, 0.1f }, Melt );
        for ( float s : { -1.0f, 1.0f } )
        {
            box( metal, Iron, place( s * 3.0f, 0.12f, zc + 2.0f ), 2.7f, 0.12f, 0.07f );
            box( metal, Iron, place( s * 3.0f, 0.12f, zc + 2.6f ), 2.7f, 0.12f, 0.07f );
            glow( s * 3.0f, 0.15f, zc + 2.3f, { 2.7f, 0.025f, 0.22f }, Hot );
            // The stairs to its throat, the wind heaters beside it.
            for ( int k = 0; k < 2; ++k )
            {
                const float x = s * ( 3.35f + k * 1.4f );
                cyl( enamel, k ? Slate : Rust, x, 0.0f, 0.85f, 0.6f, 2.5f, 32 );
                ball( enamel, k ? Slate : Rust, x, 2.5f, 0.85f, { 0.6f, 0.42f, 0.6f }, 0.0f, 12 );
                for ( float y : { 0.5f, 1.4f, 2.2f } ) arc( metal, Iron, x, y, 0.85f, 0.61f, 0.0f, PI, 0.03f );
                block( x, 0.85f, 0.72f );
            }
            pipe( metal, Steel,
                  { { s * 4.75f, 2.1f, 1.4f }, { s * 3.6f, 1.9f, 1.75f }, { s * 2.38f, 1.72f, zc + 0.5f } }, 0.14f );
            dial( s * 3.35f, 1.8f, 1.44f, 0.27f, s * 0.5f );
            light( s * 3.4f, 1.1f, zc + 2.6f, "fire", 5.6f, 6.4f, 0.12f );
            for ( float x : { 1.0f, 2.0f, 3.0f, 4.0f, 5.0f } ) block( s * x, zc + 2.3f, 0.5f );
        }
        box( metal, Dark, place( 0.0f, 0.06f, zc + 2.3f ), 5.7f, 0.05f, 0.24f );
        light( 0.0f, 1.4f, zc + 2.8f, "fire", 9.0f, 9.0f, 0.14f );
        light( 0.0f, 2.8f, zc + 2.2f, "amber", 3.6f, 7.0f );
        block( 0.0f, zc, 2.2f );
        block( 0.0f, zc + 2.0f, 0.8f );
        for ( float s : { -1.0f, 1.0f } ) block( s * 1.6f, zc + 1.5f, 0.8f );
    }
    else
        return false;
    return true;
}

}   // namespace spaceopera
