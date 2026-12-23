/**
 * @file LevelRogue.cpp
 * @brief   What the Concession's headquarters on the Wanderer are known by (sets/rogue.txt): the lock with its lamps, the
 *          lander, the traffic desk's radar, a capped geyser, the decay heaters, the dish nobody uses for the sky, the
 *          snow crawler, the guards' wall of screens, the front with its lit windows, the reception, the contracts and
 *          their stamping machine, Director Hale's desk, the list, the archive's stacker.
 * @details Built with a piece's frame (LevelPieces.h). The place is dark: what one is to find has its own lamp.
 * @author  Rene Weller
 */
#include "LevelPieces.h"

namespace spaceopera
{

bool Level::PieceFrame::rogue( const std::string &name, unsigned v )
{
    const Color   Pale = { 214, 216, 218, 255 }, Slate = { 58, 64, 74, 255 }, Signal = { 226, 100, 38, 255 },
                  Brass = { 176, 150, 92, 255 }, Grey = { 124, 130, 138, 255 }, Night = { 34, 38, 46, 255 },
                  Frost = { 222, 232, 242, 255 }, Red2 = { 170, 48, 40, 255 };
    const Vector4 Lit = { 5.2f, 3.9f, 2.2f, 0.0f }, White = { 6.0f, 6.2f, 6.6f, 0.0f },
                  Decay = { 7.0f, 1.5f, 0.35f, 0.0f }, Quiet = { 0.9f, 1.3f, 1.7f, 0.0f };
    MeshBuilder  &metal = m_kit.m_metal, &enamel = m_kit.m_enamel, &cloth = m_kit.m_cloth;
    m_painted = true;

    if ( name == "wlock" )
    {
        // The lock out into the night: a heavy round door, head lamps charging in rows beside it.
        soft( metal, Dark, place( 0.0f, 1.45f, 0.1f ), 1.6f, 1.45f, 0.16f, 0.06f );
        drum( enamel, Grey, 0.0f, 1.42f, 0.24f, 1.22f, 0.14f, 0.0f, 40 );
        hoop( metal, Steel, 0.0f, 1.42f, 0.38f, 1.2f, 0.0f, 2.0f * PI, 0.07f );
        for ( int i = 0; i < 8; ++i )
            soft( metal, Steel,
                  by( by( place( 0.0f, 1.42f, 0.42f ), 0.0f, 0.0f, 0.0f, i * PI / 4.0f ), 0.0f, 0.86f, 0.0f ), 0.08f,
                  0.26f, 0.06f, 0.03f );
        wheel( Signal, 0.0f, 1.42f, 0.66f, 0.38f );
        glow( 0.0f, 2.78f, 0.28f, { 0.6f, 0.05f, 0.03f }, Amber );
        for ( float s : { -1.0f, 1.0f } )
        {
            soft( enamel, Slate, place( s * 2.75f, 1.55f, 0.1f ), 0.95f, 0.8f, 0.1f, 0.04f );
            for ( int i = 0; i < 8; ++i )
            {
                const float x = s * 2.75f - 0.66f + ( i % 4 ) * 0.44f, y = i < 4 ? 1.92f : 1.3f;
                drum( metal, Dark, x, y, 0.2f, 0.15f, 0.12f, 0.0f, 16 );
                if ( ( i + ( s > 0 ? 3 : 0 ) ) % 5 ) glow( x, y, 0.33f, { 0.08f, 0.08f, 0.012f }, White );
                glow( x, y - 0.22f, 0.21f, { 0.05f, 0.012f, 0.01f }, i % 3 ? Green : Amber );
            }
            light( s * 2.6f, 1.7f, 1.2f, "cold", 3.6f, 5.0f );
            block( s * 2.75f, 0.0f, 0.6f );
        }
        block( 0.0f, 0.1f, 0.75f );
    }
    else if ( name == "wlander" )
    {
        // The lander on its four feet, ladder down, its lamps on the snow.
        lathe( metal, Brass, 0.0f, 0.95f, 0.0f, { { 0.9f, 0.0f }, { 1.5f, 0.22f }, { 1.68f, 0.6f } }, 12 );
        lathe( enamel, Signal, 0.0f, 0.95f, 0.0f, { { 1.69f, 0.6f }, { 1.69f, 0.74f } }, 12 );
        lathe( enamel, Slate, 0.0f, 0.95f, 0.0f,
               { { 1.68f, 0.74f }, { 1.5f, 1.1f }, { 0.98f, 1.42f }, { 0.52f, 1.52f }, { 0.0f, 1.54f } }, 12 );
        for ( int i = 0; i < 12; ++i )
        {
            const float a = i * PI / 6.0f + PI / 12.0f;
            if ( i % 3 == 2 ) glow( 1.63f * cosf( a ), 1.72f, 1.63f * sinf( a ), { 0.12f, 0.1f, 0.12f }, Lit );
        }
        cyl( metal, Dark, 0.0f, 0.5f, 0.0f, 0.62f, 0.5f, 24 );
        for ( int i = 0; i < 4; ++i )
        {
            const float a = i * PI * 0.5f + PI * 0.25f, x = 2.35f * cosf( a ), z = 2.0f * sinf( a );
            pipe( metal, Steel, { { x * 0.6f, 1.5f, z * 0.6f }, { x, 0.12f, z } }, 0.09f );
            pipe( metal, Steel, { { x * 0.42f, 0.95f, z * 0.42f }, { x, 0.16f, z } }, 0.05f );
            cyl( metal, Iron, x, 0.02f, z, 0.42f, 0.09f, 20 );
            soft( enamel, Signal, place( x * 0.66f, 1.36f, z * 0.66f, -a ), 0.22f, 0.24f, 0.1f, 0.03f );
            glow( x * 0.72f, 1.02f, z * 0.72f, { 0.08f, 0.05f, 0.08f }, White );
            block( x, z, 0.48f );
        }
        for ( float s : { -0.24f, 0.24f } ) pipe( metal, Steel, { { s, 1.5f, 1.55f }, { s, 0.05f, 2.35f } }, 0.03f );
        for ( int i = 0; i < 6; ++i ) rod( metal, Steel, 0.0f, 0.2f + i * 0.24f, 2.27f - i * 0.132f, 0.022f, 0.48f, 8 );
        for ( float s : { -0.8f, 0.8f } ) ball( enamel, Brass, s, 2.42f, -0.5f, { 0.34f, 0.34f, 0.34f }, 0.0f, 10 );
        cyl( metal, Steel, 0.0f, 2.48f, 0.0f, 0.03f, 0.9f, 8 );
        glow( 0.0f, 3.42f, 0.0f, { 0.05f, 0.07f, 0.05f }, Red );
        light( 0.0f, 0.7f, 2.7f, "cold", 2.4f, 6.0f );
        light( 2.4f, 0.7f, -1.6f, "cold", 1.6f, 5.0f );
        block( 0.0f, 0.0f, 1.6f );
    }
    else if ( name == "wradar" )
    {
        // The traffic desk: a round screen as wide as a person is tall; one ship on it, about to leave.
        drum( metal, Dark, 0.0f, 1.72f, 0.04f, 1.06f, 0.12f, 0.0f, 44 );
        show( "radar12", place( 0.0f, 1.72f, 0.1f ), 0.0f, 0.94f, 0.94f, 0.075f, false );
        hoop( metal, Steel, 0.0f, 1.72f, 0.17f, 1.02f, 0.0f, 2.0f * PI, 0.05f );
        for ( float s : { -1.0f, 1.0f } )
        {
            soft( metal, Dark, place( s * 1.95f, 1.75f, 0.1f ), 0.66f, 0.62f, 0.08f, 0.04f );
            show( board( v + ( s > 0 ? 2 : 0 ) ), place( s * 1.95f, 1.75f, 0.1f ), 0.0f, 0.58f, 0.44f, 0.09f, false );
            desk( s * 1.0f, 1.05f, 0.0f, 0.92f, v + ( s > 0 ? 1 : 3 ), 2 );
            block( s * 0.55f, 1.0f, 0.5f );
            block( s * 1.45f, 1.0f, 0.5f );
        }
        light( 0.0f, 1.9f, 1.6f, "green", 4.0f, 5.4f );
    }
    else if ( name == "wgeyser" )
    {
        // A geyser with a cap on it: the cone it has built itself, a wellhead sunk in, the line that taps it.
        for ( int i = 0; i < 22; ++i )
        {
            const float a = i * 2.399f, d = 1.35f * sqrtf( ( i + 0.5f ) / 22.0f );
            ball( enamel, i % 4 ? Frost : Color{ 176, 196, 220, 255 }, d * cosf( a ), 0.42f * ( 1.0f - d / 1.5f ),
                  d * sinf( a ), { 0.42f, 0.3f, 0.4f }, 0.5f, 6 );
        }
        cyl( metal, Iron, 0.0f, 0.5f, 0.0f, 0.5f, 0.6f, 24 );
        cyl( metal, Steel, 0.0f, 1.08f, 0.0f, 0.64f, 0.12f, 24 );
        for ( int i = 0; i < 8; ++i )
            cyl( metal, Dark, 0.55f * cosf( i * PI / 4.0f ), 1.2f, 0.55f * sinf( i * PI / 4.0f ), 0.05f, 0.08f, 6 );
        cyl( enamel, Signal, 0.0f, 1.2f, 0.0f, 0.26f, 0.72f, 18 );
        arc( enamel, Signal, 0.0f, 2.08f, 0.0f, 0.4f, 0.0f, 2.0f * PI, 0.045f );
        cyl( metal, Steel, 0.0f, 1.9f, 0.0f, 0.05f, 0.2f, 8 );
        gauge( 0.0f, 1.56f, 0.24f, 0.17f, 0.85f, true );
        pipe( enamel, Grey, { { 0.3f, 1.5f, 0.0f }, { 1.3f, 1.5f, 0.0f }, { 1.6f, 1.2f, 0.0f }, { 1.62f, 0.1f, 0.0f } },
              0.12f );
        for ( int i = 0; i < 3; ++i )
            glow( -0.5f + i * 0.5f, 0.86f, 0.62f, { 0.035f, 0.2f, 0.035f }, { 1.3f, 1.7f, 2.2f, 0.0f } );
        light( 0.0f, 2.4f, 1.0f, "cold", 5.0f, 6.0f );
        light( 0.9f, 1.0f, 1.4f, "red", 2.0f, 3.4f );
        block( 0.0f, 0.0f, 1.3f );
        block( 1.6f, 0.0f, 0.3f );
    }
    else if ( name == "wdecay" )
    {
        // The decay works: what is left of ores nobody else wanted, glowing in its fins; the warmth of the whole house.
        soft( metal, Dark, place( 0.0f, 0.2f, 0.0f ), 3.3f, 0.2f, 1.5f, 0.06f );
        for ( int i = 0; i < 3; ++i )
        {
            const float x = -2.2f + i * 2.2f;
            for ( int k = 0; k < 4; ++k ) column( x, 0.66f + k * 0.52f, 0.0f, 0.4f, 0.19f, Decay );
            for ( int k = 0; k < 5; ++k ) cyl( metal, Iron, x, 0.4f + k * 0.52f, 0.0f, 0.66f, 0.1f, 28 );
            for ( int k = 0; k < 12; ++k )
            {
                const float a = k * PI / 6.0f;
                box( metal, Iron, place( x + 0.78f * cosf( a ), 1.44f, 0.78f * sinf( a ), -a ), 0.2f, 1.06f, 0.018f );
            }
            lathe( enamel, Signal, x, 2.5f, 0.0f,
                   { { 0.86f, 0.0f }, { 0.86f, 0.12f }, { 0.4f, 0.34f }, { 0.0f, 0.36f } }, 26 );
            pipe( enamel, Grey, { { x, 2.6f, -0.3f }, { x, 3.0f, -0.7f }, { x, 3.0f, -1.3f } }, 0.15f );
            light( x, 1.5f, 1.4f, "fire", 5.4f, 5.6f, 0.04f );
            block( x, 0.0f, 1.12f );
        }
        for ( float s : { -1.0f, 1.0f } )
        {
            soft( enamel, Yellow, place( s * 1.1f, 0.78f, 1.32f, 0.0f, -0.25f ), 0.3f, 0.3f, 0.04f, 0.02f );
            // The mark for what one should not stand beside for long.
            for ( int k = 0; k < 3; ++k )
                box( enamel, Black,
                     by( by( place( s * 1.1f, 0.78f, 1.37f, 0.0f, -0.25f ), 0.0f, 0.0f, 0.0f, k * 2.094f ), 0.0f, 0.13f,
                         0.0f ),
                     0.075f, 0.07f, 0.004f );
        }
    }
    else if ( name == "wdish" )
    {
        // The great dish, tilted at the stars: they listen for ships with it. Nobody listens to the sky.
        cyl( metal, Dark, 0.0f, 0.0f, 0.0f, 1.35f, 0.2f, 34 );
        lathe( enamel, Grey, 0.0f, 0.2f, 0.0f,
               { { 1.0f, 0.0f }, { 0.7f, 0.5f }, { 0.58f, 1.15f }, { 0.58f, 1.35f }, { 0.0f, 1.35f } }, 28 );
        for ( float s : { -1.0f, 1.0f } )
            soft( enamel, Slate, place( s * 0.72f, 1.6f, 0.0f ), 0.16f, 0.52f, 0.4f, 0.06f );
        // (Turned to one side: seen straight into, it was a clock's white face.)
        const Matrix lean = MatrixMultiply( MatrixMultiply( MatrixRotateX( 0.95f ), MatrixRotateY( 0.85f ) ),
                                            MatrixTranslate( 0.0f, 2.35f, 0.0f ) );
        const Matrix tilt = MatrixMultiply( lean, place( 0.0f, 0.0f, 0.0f ) );
        enamel.m_color = tone( enamel, Color{ 74, 82, 94, 255 } );
        enamel.lathe( tilt,
                      { { 0.0f, 0.0f },
                        { 0.9f, 0.1f },
                        { 1.8f, 0.42f },
                        { 2.6f, 0.92f },
                        { 2.66f, 0.92f },
                        { 1.84f, 0.32f },
                        { 0.9f, 0.0f },
                        { 0.0f, -0.12f } },
                      44 );
        // Its panels: rings and seams that follow the bowl.
        metal.m_color = Steel;
        const float bowl[4][2] = { { 0.0f, 0.02f }, { 0.9f, 0.12f }, { 1.8f, 0.44f }, { 2.6f, 0.94f } };
        for ( int i = 0; i < 16; ++i )
            for ( int k = 0; k < 3; ++k )
            {
                const float   a = i * PI / 8.0f;
                const Vector3 p = Vector3Transform( { bowl[k][0] * cosf( a ), bowl[k][1], bowl[k][0] * sinf( a ) },
                                                    lean ),
                              q = Vector3Transform(
                                  { bowl[k + 1][0] * cosf( a ), bowl[k + 1][1], bowl[k + 1][0] * sinf( a ) }, lean );
                pipe( metal, Iron, { p, q }, 0.014f );
            }
        for ( int k = 1; k < 4; ++k )
            for ( int i = 0; i < 32; ++i )
            {
                const float a = i * PI / 16.0f, b = a + PI / 16.0f, r = bowl[k][0], y = bowl[k][1];
                pipe( metal, k == 3 ? Signal : Iron,
                      { Vector3Transform( { r * cosf( a ), y, r * sinf( a ) }, lean ),
                        Vector3Transform( { r * cosf( b ), y, r * sinf( b ) }, lean ) },
                      k == 3 ? 0.045f : 0.014f );
            }
        const Vector3 focus = Vector3Transform( { 0.0f, 2.1f, 0.0f }, lean );
        for ( int i = 0; i < 4; ++i )
        {
            const float   a = i * PI * 0.5f + 0.5f;
            const Vector3 rim = Vector3Transform( { 2.3f * cosf( a ), 0.74f, 2.3f * sinf( a ) }, lean );
            pipe( metal, Steel, { rim, focus }, 0.035f );
        }
        ball( metal, Dark, focus.x, focus.y, focus.z, { 0.2f, 0.2f, 0.2f } );
        glow( focus.x, focus.y + 0.24f, focus.z, { 0.06f, 0.06f, 0.06f }, Red );
        light( 1.6f, 1.2f, 2.4f, "cold", 2.0f, 6.0f );
        light( -1.9f, 0.6f, 1.6f, "cold", 1.6f, 4.0f );
        soft( enamel, Slate, place( 1.75f, 0.6f, 1.2f, 0.4f ), 0.36f, 0.6f, 0.28f, 0.05f );
        glow( 1.7f, 0.9f, 1.52f, { 0.16f, 0.1f, 0.05f }, Green );
        block( 0.0f, 0.0f, 1.35f );
        block( 1.75f, 1.2f, 0.45f );
    }
    else if ( name == "wcrawler" )
    {
        // The snow crawler: two tracks, a cab full of light, the blade up, a drum of cable behind.
        const Color coat = v % 3 == 0 ? Signal : ( v % 3 == 1 ? Pale : Brass );
        for ( float s : { -1.0f, 1.0f } )
        {
            soft( metal, Dark, place( 0.0f, 0.48f, s * 1.08f ), 2.35f, 0.46f, 0.34f, 0.3f );
            for ( int i = 0; i < 17; ++i )
                box( metal, Iron, place( -2.0f + i * 0.25f, 0.95f, s * 1.08f ), 0.05f, 0.025f, 0.36f );
            for ( int i = 0; i < 6; ++i )
                drum( metal, Steel, -1.8f + i * 0.72f, 0.46f, s > 0 ? 1.4f : -1.46f, 0.27f, 0.06f, 0.0f, 20 );
        }
        soft( enamel, coat, place( -0.2f, 1.02f, 0.0f ), 2.1f, 0.3f, 0.86f, 0.12f );
        soft( enamel, coat, place( 0.85f, 1.78f, 0.0f ), 0.86f, 0.56f, 0.82f, 0.18f );
        for ( float s : { -1.0f, 1.0f } ) glow( 0.85f, 1.9f, s * 0.825f, { 0.58f, 0.24f, 0.012f }, Lit );
        glow( 1.72f, 1.9f, 0.0f, { 0.012f, 0.24f, 0.58f }, Lit );
        for ( int i = 0; i < 4; ++i ) glow( 1.5f, 2.42f, -0.54f + i * 0.36f, { 0.06f, 0.07f, 0.1f }, White );
        box( metal, Dark, place( 0.9f, 2.38f, 0.0f ), 0.7f, 0.04f, 0.7f );
        for ( float s : { -0.7f, 0.7f } ) pipe( metal, Steel, { { 1.8f, 0.9f, s }, { 2.7f, 0.62f, s } }, 0.06f );
        soft( metal, Steel, by( place( 2.85f, 0.62f, 0.0f ), 0.0f, 0.0f, 0.0f, 0.22f ), 0.06f, 0.52f, 1.55f, 0.03f );
        drum( metal, Dark, -1.55f, 1.68f, -0.5f, 0.5f, 1.0f, 0.0f, 26 );
        for ( float s : { -0.55f, 0.55f } ) drum( enamel, Yellow, -1.55f, 1.68f, s - 0.03f, 0.6f, 0.06f, 0.0f, 28 );
        light( 3.0f, 1.8f, 0.6f, "cold", 5.0f, 6.0f );
        light( 0.8f, 2.6f, 1.6f, "amber", 3.6f, 5.0f );
        for ( float x : { -1.8f, -0.6f, 0.6f, 1.8f } ) block( x, 0.0f, 1.3f );
        block( 2.85f, -0.8f, 0.6f );
        block( 2.85f, 0.8f, 0.6f );
    }
    else if ( name == "wguard" )
    {
        // The guards' post: nine views of the dark, long rifles in their rack, a black coat on the hook.
        soft( metal, Dark, place( 0.0f, 1.78f, 0.1f ), 1.75f, 0.92f, 0.09f, 0.04f );
        show( "cams", place( 0.0f, 1.78f, 0.1f ), 0.0f, 1.62f, 0.82f, 0.1f, false );
        desk( -0.85f, 1.05f, 0.0f, 0.82f, v, 2 );
        desk( 0.85f, 1.05f, 0.0f, 0.82f, v + 1, 1 );
        soft( enamel, Night, place( -2.45f, 1.2f, 0.14f ), 0.56f, 1.15f, 0.12f, 0.04f );
        for ( int i = 0; i < 4; ++i )
        {
            const float x = -2.82f + i * 0.25f;
            box( metal, Black, place( x, 1.35f, 0.32f ), 0.03f, 0.8f, 0.04f );
            box( metal, Dark, place( x, 0.62f, 0.33f ), 0.045f, 0.24f, 0.06f );
            box( metal, Steel, place( x, 1.42f, 0.38f ), 0.028f, 0.13f, 0.03f );
            glow( x, 1.6f, 0.385f, { 0.012f, 0.012f, 0.008f }, Red );
        }
        pipe( metal, Steel, { { 2.4f, 2.1f, 0.05f }, { 2.4f, 2.02f, 0.2f } }, 0.02f );
        soft( cloth, Night, place( 2.4f, 1.36f, 0.2f ), 0.3f, 0.68f, 0.12f, 0.08f );
        light( 0.0f, 2.1f, 1.6f, "cold", 4.0f, 5.6f );
        light( -2.4f, 2.0f, 1.0f, "red", 2.2f, 3.4f );
        for ( float x : { -1.2f, -0.4f, 0.4f, 1.2f } ) block( x, 1.0f, 0.5f );
        block( -2.45f, 0.2f, 0.5f );
        block( 2.4f, 0.1f, 0.4f );
    }
    else if ( name == "wfront" )
    {
        // The house itself: a dark front on its plinth, every window warm, someone behind some; the Concession's mark
        // over the door.
        soft( metal, Night, place( 0.0f, 0.24f, 0.0f ), 6.1f, 0.24f, 1.1f, 0.05f );
        soft( enamel, Slate, place( 0.0f, 1.95f, -0.1f ), 5.9f, 1.75f, 0.85f, 0.08f );
        soft( metal, Dark, place( 0.0f, 3.76f, -0.1f ), 6.05f, 0.1f, 1.0f, 0.04f );
        for ( int r = 0; r < 2; ++r )
            for ( int i = 0; i < 9; ++i )
            {
                const float x = -5.04f + i * 1.26f, y = 1.3f + r * 1.35f;
                if ( r == 0 && i > 2 && i < 6 ) continue;
                soft( metal, Dark, place( x, y, 0.77f ), 0.5f, 0.48f, 0.05f, 0.03f );
                const bool dim = rnd( i + r * 9 ) > 0.72f;
                glow( x, y, 0.825f, { 0.42f, 0.4f, 0.01f },
                      dim ? Vector4{ 0.9f, 0.66f, 0.36f, 0.0f } : Vector4{ 3.0f, 2.2f, 1.2f, 0.0f } );
                box( metal, Dark, place( x, y, 0.845f ), 0.018f, 0.4f, 0.01f );
                if ( !dim && rnd( i + r * 9 + 40 ) > 0.62f )
                {
                    box( metal, Black, place( x + 0.16f, y - 0.16f, 0.842f ), 0.1f, 0.24f, 0.006f );
                    drum( metal, Black, x + 0.16f, y + 0.15f, 0.836f, 0.075f, 0.012f, 0.0f, 12 );
                }
            }
        // The door, its canopy.
        soft( metal, Dark, place( 0.0f, 1.25f, 0.8f ), 1.35f, 1.05f, 0.1f, 0.05f );
        for ( float s : { -0.6f, 0.6f } ) glow( s, 1.2f, 0.91f, { 0.52f, 0.86f, 0.01f }, { 2.0f, 1.6f, 1.0f, 0.0f } );
        soft( metal, Dark, place( 0.0f, 2.36f, 1.05f ), 1.9f, 0.06f, 0.5f, 0.03f );
        glow( 0.0f, 2.28f, 1.1f, { 1.5f, 0.02f, 0.05f }, White );
        show( "siegel12", place( 0.0f, 2.95f, 0.76f ), 0.0f, 0.5f, 0.5f, 0.02f, false );
        light( -4.0f, 1.8f, 2.2f, "amber", 6.0f, 6.5f );
        light( 0.0f, 2.0f, 2.4f, "soft", 6.0f, 6.0f );
        light( 4.0f, 1.8f, 2.2f, "amber", 6.0f, 6.5f );
        for ( int i = 0; i < 11; ++i ) block( -5.5f + i * 1.1f, 0.0f, 1.05f );
    }
    else if ( name == "wreception" )
    {
        // Reception: a long curved desk, the Concordance's seal on the lit wall behind it, everything clean.
        soft( enamel, Pale, place( 0.0f, 1.72f, 0.07f ), 2.9f, 1.05f, 0.06f, 0.03f );
        for ( float s : { -1.0f, 1.0f } ) glow( s * 2.98f, 1.72f, 0.1f, { 0.03f, 1.0f, 0.03f }, White );
        show( "siegel12", place( 0.0f, 1.86f, 0.07f ), 0.0f, 0.78f, 0.78f, 0.07f, false );
        for ( int i = 0; i < 9; ++i )
        {
            const float a = ( i - 4 ) * 0.2f, x = 3.1f * sinf( a ), z = 1.75f - 2.2f * ( 1.0f - cosf( a ) );
            soft( enamel, Slate, place( x, 0.52f, z, a ), 0.34f, 0.52f, 0.2f, 0.03f );
            soft( enamel, Pale, place( x, 1.08f, z - 0.05f, a ), 0.37f, 0.035f, 0.32f, 0.02f );
            glow( x, 0.12f, z + 0.2f, { 0.24f, 0.02f, 0.03f }, Quiet );
            block( x, z, 0.42f );
        }
        someone( cloth, Night, { 196, 156, 128, 255 }, -0.5f, 0.0f, 0.72f );
        soft( metal, Dark, place( 0.55f, 1.3f, 1.6f, 0.0f, -0.2f ), 0.26f, 0.19f, 0.02f, 0.02f );
        light( 0.0f, 2.3f, 1.2f, "soft", 4.6f, 6.0f );
        block( -0.5f, 0.72f, 0.4f );
    }
    else if ( name == "wstamper" )
    {
        // The contracts: they come down the belt, and the machine stamps each, with every regret that is due.
        soft( metal, Dark, place( 0.0f, 0.42f, 0.0f ), 2.9f, 0.42f, 0.46f, 0.05f );
        box( m_kit.m_cloth, { 38, 40, 44, 255 }, place( 0.0f, 0.86f, 0.0f ), 2.85f, 0.025f, 0.38f );
        for ( int i = 0; i < 8; ++i )
        {
            const float x = -2.55f + i * 0.7f;
            if ( i == 4 ) continue;
            box( enamel, { 236, 234, 222, 255 }, place( x, 0.895f, 0.0f, 0.1f * ( rnd( i ) - 0.5f ) ), 0.2f, 0.008f,
                 0.27f );
            for ( int k = 0; k < 4; ++k )
                box( enamel, Grey, place( x - 0.02f, 0.906f, -0.17f + k * 0.075f ), 0.12f, 0.002f, 0.012f );
            if ( i > 4 ) box( enamel, Red2, place( x + 0.06f, 0.908f, 0.17f, 0.3f ), 0.09f, 0.002f, 0.045f );
        }
        for ( float s : { -1.0f, 1.0f } )
            soft( enamel, Slate, place( 0.25f, 1.4f, s * 0.6f ), 0.42f, 1.0f, 0.12f, 0.04f );
        soft( enamel, Slate, place( 0.25f, 2.3f, 0.0f ), 0.5f, 0.26f, 0.74f, 0.06f );
        cyl( metal, Steel, 0.25f, 1.25f, 0.0f, 0.1f, 0.85f, 14 );
        soft( enamel, Red2, place( 0.25f, 1.16f, 0.0f ), 0.27f, 0.1f, 0.3f, 0.03f );
        show( "vertrag12", place( 0.25f, 2.3f, 0.0f ), 0.0f, 0.42f, 0.2f, 0.745f, false );
        soft( metal, Steel, place( 3.05f, 0.62f, 0.0f ), 0.34f, 0.05f, 0.42f, 0.02f );
        for ( int i = 0; i < 9; ++i )
            box( enamel, { 230, 228, 214, 255 },
                 place( 3.05f, 0.69f + i * 0.03f, 0.0f, 0.3f * ( rnd( i + 9 ) - 0.5f ) ), 0.2f, 0.012f, 0.27f );
        light( 0.25f, 1.7f, 1.3f, "red", 2.4f, 3.6f );
        light( -1.4f, 2.4f, 1.0f, "cold", 3.6f, 5.4f );
        for ( float x : { -2.4f, -1.2f, 0.0f, 1.2f, 2.4f } ) block( x, 0.0f, 0.72f );
    }
    else if ( name == "wfiles" )
    {
        // Contract cabinets to the ceiling: rows of drawers with lit tabs; one stands open.
        for ( int i = 0; i < 4; ++i )
        {
            const float x = -1.5f + i * 1.0f;
            soft( enamel, i % 2 ? Slate : Grey, place( x, 1.3f, 0.36f ), 0.49f, 1.3f, 0.34f, 0.03f );
            for ( int k = 0; k < 6; ++k )
            {
                const float y = 0.26f + k * 0.42f, out = i == 2 && k == 2 ? 0.36f : 0.0f;
                soft( enamel, Pale, place( x, y, 0.71f + out ), 0.44f, 0.18f, 0.02f, 0.015f );
                box( metal, Dark, place( x, y - 0.06f, 0.75f + out ), 0.13f, 0.018f, 0.02f );
                glow( x, y + 0.08f, 0.735f + out, { 0.1f, 0.025f, 0.006f }, rnd( i * 7 + k ) > 0.8f ? Red : Quiet );
                if ( out > 0.0f ) box( enamel, Grey, place( x, y - 0.02f, 0.86f ), 0.42f, 0.15f, 0.18f );
            }
        }
        for ( float x : { -1.4f, -0.5f, 0.5f, 1.4f } ) block( x, 0.35f, 0.55f );
    }
    else if ( name == "whale" )
    {
        // The director's room: a plain desk of metal, behind it the only picture in the house, a pit head at Grauweide
        // where she went down at fourteen. A hundred names under the lamp.
        soft( metal, Dark, place( 0.0f, 1.78f, 0.1f ), 1.75f, 0.92f, 0.07f, 0.04f );
        show( "grauweide", place( 0.0f, 1.78f, 0.1f ), 0.0f, 1.66f, 0.83f, 0.08f, false );
        soft( enamel, Slate, place( 0.0f, 0.76f, 1.7f ), 1.35f, 0.045f, 0.55f, 0.03f );
        for ( float s : { -1.0f, 1.0f } )
            soft( enamel, Slate, place( s * 1.1f, 0.36f, 1.7f ), 0.2f, 0.36f, 0.48f, 0.03f );
        soft( metal, Dark, place( -0.75f, 1.06f, 1.55f, 0.3f, -0.12f ), 0.34f, 0.22f, 0.025f, 0.02f );
        for ( int i = 0; i < 3; ++i )
            box( enamel, { 236, 234, 222, 255 }, place( 0.35f + 0.04f * i, 0.815f + i * 0.01f, 1.75f, 0.1f * i ), 0.17f,
                 0.005f, 0.23f );
        pipe( metal, Brass, { { 0.95f, 0.8f, 1.6f }, { 0.95f, 1.3f, 1.55f }, { 0.62f, 1.4f, 1.62f } }, 0.02f );
        lathe( enamel, Brass, 0.55f, 1.26f, 1.64f, { { 0.15f, 0.0f }, { 0.05f, 0.14f }, { 0.0f, 0.15f } }, 16 );
        glow( 0.55f, 1.25f, 1.64f, { 0.08f, 0.012f, 0.08f }, Lit );
        seat( 0.0f, 0.0f, 0.85f, PI, 0.9f );
        // A miner's lamp on the shelf, polished.
        soft( enamel, Grey, place( 2.4f, 1.1f, 0.2f ), 0.42f, 0.04f, 0.2f, 0.02f );
        cyl( metal, Brass, 2.4f, 1.14f, 0.2f, 0.11f, 0.3f, 14 );
        glow( 2.4f, 1.3f, 0.32f, { 0.05f, 0.07f, 0.012f }, Lit );
        light( 0.4f, 1.6f, 2.3f, "amber", 4.4f, 5.0f );
        light( 0.0f, 2.2f, 1.0f, "soft", 3.0f, 4.6f );
        for ( float x : { -1.0f, 0.0f, 1.0f } ) block( x, 1.7f, 0.62f );
        block( 0.0f, 0.8f, 0.45f );
    }
    else if ( name == "wlist" )
    {
        // Forty thousand, sorted by performance. One line is red; a rail keeps one from touching the glass.
        soft( metal, Night, place( 0.0f, 1.82f, 0.12f ), 3.9f, 1.28f, 0.1f, 0.05f );
        show( "liste12", place( 0.0f, 1.82f, 0.12f ), 0.0f, 3.74f, 1.17f, 0.115f, false );
        for ( float x : { -3.6f, -1.2f, 1.2f, 3.6f } )
        {
            cyl( metal, Steel, x, 0.0f, 1.15f, 0.045f, 0.95f, 12 );
            block( x, 1.15f, 0.14f );
        }
        rod( metal, Steel, 0.0f, 0.95f, 1.15f, 0.035f, 7.3f, 10 );
        for ( float s : { -1.0f, 1.0f } )
        {
            soft( enamel, Slate, place( s * 4.5f, 1.35f, 0.3f ), 0.42f, 1.35f, 0.28f, 0.05f );
            for ( int i = 0; i < 10; ++i )
                glow( s * 4.5f, 0.4f + i * 0.21f, 0.59f, { 0.28f, 0.02f, 0.012f },
                      rnd( i + (int)( s * 20 ) + 40 ) > 0.2f ? Quiet : Amber );
            block( s * 4.5f, 0.3f, 0.55f );
        }
        light( -2.0f, 1.9f, 1.7f, "cold", 5.0f, 6.0f );
        light( 2.0f, 1.9f, 1.7f, "cold", 5.0f, 6.0f );
        for ( float x : { -3.0f, -1.5f, 0.0f, 1.5f, 3.0f } ) block( x, 0.0f, 0.6f );
    }
    else if ( name == "warchive" )
    {
        // The head of the archive: a wall of boxes to the ceiling, the stacker crane on its mast before them, one box out
        // on its forks and lit: place 212.
        for ( int i = 0; i < 9; ++i )
            soft( metal, Dark, place( -7.6f + i * 1.9f, 1.55f, 0.55f ), 0.07f, 1.55f, 0.55f, 0.03f );
        for ( int k = 0; k < 5; ++k ) box( metal, Dark, place( 0.0f, 0.06f + k * 0.76f, 0.55f ), 7.6f, 0.035f, 0.55f );
        const Color box4[4] = { Slate, Grey, { 92, 84, 70, 255 }, { 74, 88, 98, 255 } };
        for ( int i = 0; i < 8; ++i )
            for ( int k = 0; k < 4; ++k )
                for ( int j = 0; j < 3; ++j )
                {
                    const int n = i * 12 + k * 3 + j;
                    if ( ( i == 4 && k == 2 && j == 1 ) || rnd( n ) > 0.92f ) continue;
                    const float x = -6.65f + i * 1.9f + ( j - 1 ) * 0.56f, y = 0.38f + k * 0.76f;
                    soft( enamel, box4[(int)( rnd( n + 200 ) * 3.99f )], place( x, y, 0.6f ), 0.25f, 0.27f, 0.44f,
                          0.02f );
                    glow( x, y + 0.08f, 1.045f, { 0.09f, 0.03f, 0.006f }, Quiet );
                }
        // The crane.
        for ( float s : { -0.55f, 0.55f } )
            box( metal, Steel, place( 0.0f, 0.03f, 2.15f + s * 0.0f ), 7.6f, 0.03f, 0.05f );
        soft( enamel, Signal, place( 1.0f, 0.28f, 2.15f ), 0.95f, 0.2f, 0.36f, 0.05f );
        for ( float s : { -0.6f, 0.6f } ) box( enamel, Signal, place( 1.0f + s, 1.75f, 2.15f ), 0.08f, 1.35f, 0.1f );
        box( enamel, Signal, place( 1.0f, 3.1f, 2.15f ), 0.72f, 0.09f, 0.14f );
        soft( metal, Dark, place( 1.0f, 1.62f, 2.2f ), 0.66f, 0.07f, 0.4f, 0.02f );
        soft( enamel, Pale, place( 1.0f, 1.98f, 2.1f ), 0.27f, 0.28f, 0.44f, 0.03f );
        glow( 1.0f, 2.02f, 2.56f, { 0.18f, 0.12f, 0.008f }, Red );
        light( 1.0f, 2.4f, 3.2f, "red", 4.0f, 4.6f );
        light( -5.0f, 2.4f, 2.6f, "cold", 5.0f, 6.5f );
        light( 5.4f, 2.4f, 2.6f, "cold", 5.0f, 6.5f );
        light( 0.0f, 2.8f, 2.4f, "cold", 3.6f, 6.0f );
        for ( int i = 0; i < 14; ++i ) block( -7.15f + i * 1.1f, 0.5f, 0.75f );
        block( 0.6f, 2.15f, 0.5f );
        block( 1.4f, 2.15f, 0.5f );
    }
    else if ( name == "wmast" )
    {
        // A light on its mast on the plain: a cone on the snow one had better not stand in.
        cyl( metal, Dark, 0.0f, 0.0f, 0.0f, 0.42f, 0.14f, 16 );
        truss( metal, Steel, { 0.0f, 0.1f, 0.0f }, { 0.0f, 4.0f, 0.0f }, 0.13f, 0.028f );
        soft( metal, Dark, place( 0.0f, 4.05f, 0.16f, 0.0f, 0.5f ), 0.52f, 0.16f, 0.2f, 0.04f );
        for ( int i = 0; i < 3; ++i ) glow( -0.3f + i * 0.3f, 3.9f, 0.3f, { 0.1f, 0.05f, 0.09f }, White );
        glow( 0.0f, 4.32f, 0.0f, { 0.05f, 0.07f, 0.05f }, Red );
        light( 0.0f, 3.6f, 1.4f, "cold", 7.0f, 8.0f );
        block( 0.0f, 0.0f, 0.42f );
    }
    else if ( name == "wfuel" )
    {
        // Casks of what the heaters burn, in a pit of water that shines blue.
        soft( metal, Dark, place( 0.0f, 0.3f, 0.0f ), 1.8f, 0.3f, 1.0f, 0.05f );
        glow( 0.0f, 0.6f, 0.0f, { 1.62f, 0.015f, 0.82f }, { 0.12f, 0.9f, 2.4f, 0.0f } );
        for ( int i = 0; i < 8; ++i )
        {
            const float x = -1.2f + ( i % 4 ) * 0.8f, z = i < 4 ? -0.4f : 0.4f;
            cyl( metal, Steel, x, 0.36f, z, 0.24f, 0.34f, 18 );
            cyl( enamel, Yellow, x, 0.7f, z, 0.12f, 0.05f, 12 );
        }
        for ( float z : { -1.0f, 1.0f } )
            box( m_kit.m_hazard, WHITE, place( 0.0f, 0.5f, z * 1.012f ), 1.7f, 0.09f, 0.006f );
        light( 0.0f, 1.3f, 0.0f, "cold", 5.0f, 5.4f );
        for ( float x : { -1.2f, 0.0f, 1.2f } ) block( x, 0.0f, 0.98f );
    }
    else
        return false;
    return true;
}

}   // namespace spaceopera
