/**
 * @file LevelCentre.cpp
 * @brief   What stands in the middle of a planned room whose floor would else be bare (sets/centre.txt, the lines
 *          "centre" of the roles): suits on their rail, a work island, the armourer's bench, a cabin's table, spare
 *          menders on a pallet, the ring one stands in to be heard, the forty lamps, a conveyor, a heat manifold, a
 *          transformer.
 * @details Built with a piece's frame (LevelPieces.h). All of them are low or slender: one looks and shoots past them.
 * @author  Rene Weller
 */
#include "LevelPieces.h"

namespace spaceopera
{

bool Level::PieceFrame::centre( const std::string &name, unsigned v )
{
    const Color   Slate = { 66, 74, 86, 255 }, Pale = { 206, 210, 208, 255 }, Signal = { 206, 104, 40, 255 },
                  Ochre = { 206, 160, 44, 255 }, Night = { 28, 32, 40, 255 }, Grey = { 126, 134, 142, 255 },
                  Copper = { 194, 116, 64, 255 }, Blue = { 66, 104, 148, 255 }, Mint = { 128, 172, 158, 255 },
                  Ore = { 168, 128, 92, 255 };
    const Vector4 White = { 3.4f, 3.6f, 3.6f, 0.0f }, Warm = { 3.4f, 1.8f, 0.5f, 0.0f },
                  Go = { 0.5f, 3.0f, 1.2f, 0.0f }, Frost = { 0.8f, 2.4f, 4.2f, 0.0f },
                  Alert = { 3.4f, 0.4f, 0.16f, 0.0f };
    MeshBuilder  &metal = m_kit.m_metal, &enamel = m_kit.m_enamel, &cloth = m_kit.m_cloth, &rock = m_kit.m_rock;

    m_painted = true;
    if ( name == "suitrail" )
    {
        // Suits hang back to back on a rail bolted to the deck, boots below them, a lamp over each: green, or not.
        for ( float s : { -1.0f, 1.0f } )
        {
            box( metal, Iron, place( s * 1.86f, 1.12f, 0.0f ), 0.05f, 1.12f, 0.05f );
            box( metal, Dark, place( s * 1.86f, 0.04f, 0.0f ), 0.12f, 0.04f, 0.5f );
        }
        box( metal, Steel, place( 0.0f, 2.2f, 0.0f ), 1.9f, 0.04f, 0.05f );
        box( enamel, Slate, place( 0.0f, 0.12f, 0.0f ), 1.72f, 0.03f, 0.5f );
        for ( int i = 0; i < 6; ++i )
        {
            const float  f = i < 3 ? 1.0f : -1.0f, x = -1.12f + ( i % 3 ) * 1.12f, z = f * 0.3f;
            const Color  coat = ( i + v ) % 3 == 0 ? Signal : ( i + v ) % 3 == 1 ? Pale : Mint;
            const Matrix m = place( x, 0.0f, z, f > 0.0f ? 0.0f : PI );
            if ( rnd( i ) < 0.14f )   // somebody is outside
            {
                box( metal, Steel, by( m, 0.0f, 2.08f, 0.0f ), 0.2f, 0.02f, 0.02f );
                glow( x, 2.28f, z * 0.3f, { 0.03f, 0.03f, 0.03f }, Alert );
                continue;
            }
            soft( enamel, coat, by( m, 0.0f, 1.36f, 0.0f ), 0.25f, 0.34f, 0.17f, 0.09f );
            box( enamel, Slate, by( m, 0.0f, 1.4f, 0.17f ), 0.12f, 0.09f, 0.03f );
            box( enamel, Night, by( m, 0.0f, 1.04f, 0.0f ), 0.24f, 0.03f, 0.165f );
            for ( float s : { -1.0f, 1.0f } )
            {
                soft( enamel, coat, by( m, s * 0.12f, 0.68f, 0.0f ), 0.1f, 0.34f, 0.11f, 0.06f );
                soft( enamel, Night, by( m, s * 0.12f, 0.24f, 0.05f ), 0.1f, 0.09f, 0.17f, 0.05f );
                soft( enamel, coat, by( m, s * 0.33f, 1.24f, 0.02f, s * 0.1f ), 0.08f, 0.36f, 0.09f, 0.06f );
                soft( enamel, Night, by( m, s * 0.37f, 0.84f, 0.03f ), 0.07f, 0.08f, 0.08f, 0.04f );
            }
            ball( enamel, Pale, x, 1.86f, z, { 0.18f, 0.19f, 0.18f }, 0.0f, 10 );
            ball( enamel, Night, x, 1.87f, z + f * 0.05f, { 0.145f, 0.125f, 0.155f }, 0.0f, 10 );
            glow( x, 2.28f, z * 0.3f, { 0.03f, 0.03f, 0.03f }, Go );
        }
        for ( float x : { -1.15f, 0.0f, 1.15f } ) block( x, 0.0f, 0.62f );
        light( 0.0f, 2.7f, 0.9f, "white", 2.0f, 4.0f );
    }
    else if ( name == "workisland" )
    {
        // Two benches back to back, the tools on the wall between them, a lamp along the top; what is being mended.
        soft( enamel, Slate, place( 0.0f, 0.44f, 0.0f ), 1.7f, 0.42f, 0.52f, 0.03f );
        soft( metal, Steel, place( 0.0f, 0.9f, 0.0f ), 1.82f, 0.04f, 0.7f, 0.02f );
        for ( int i = 0; i < 8; ++i )
            box( enamel, i % 4 == (int)( v % 4 ) ? Signal : Grey,
                 place( -1.29f + ( i % 4 ) * 0.86f, 0.46f, i < 4 ? 0.53f : -0.53f ), 0.38f, 0.32f, 0.015f );
        box( enamel, Night, place( 0.0f, 1.3f, 0.0f ), 1.7f, 0.34f, 0.03f );
        for ( int i = 0; i < 11; ++i )
        {
            const float x = -1.52f + i * 0.3f, h = 0.09f + 0.15f * rnd( i );
            for ( float z : { -0.05f, 0.05f } )
                box( i % 3 ? metal : enamel, i % 3 ? Steel : Signal, place( x, 1.36f - 0.1f * rnd( i + 20 ), z ),
                     0.02f + 0.03f * rnd( i + 40 ), h, 0.014f );
        }
        for ( float s : { -1.0f, 1.0f } ) box( metal, Iron, place( s * 1.7f, 1.45f, 0.0f ), 0.03f, 0.55f, 0.03f );
        box( metal, Dark, place( 0.0f, 2.0f, 0.0f ), 1.74f, 0.03f, 0.1f );
        glow( 0.0f, 1.96f, 0.0f, { 1.6f, 0.012f, 0.06f }, White );
        // A pump taken apart, a vice, a drill stand.
        drum( metal, Iron, -0.9f, 1.08f, 0.3f, 0.15f, 0.3f, 0.5f );
        for ( int i = 0; i < 5; ++i )
            cyl( metal, i % 2 ? Copper : Steel, -0.45f + i * 0.13f, 0.94f, 0.42f + 0.1f * rnd( i + 60 ), 0.045f, 0.03f,
                 10 );
        box( enamel, Blue, place( 0.95f, 1.03f, 0.38f ), 0.09f, 0.09f, 0.16f );
        box( metal, Steel, place( 0.95f, 1.14f, 0.38f ), 0.13f, 0.035f, 0.05f );
        cyl( metal, Steel, 0.9f, 0.94f, -0.42f, 0.16f, 0.03f );
        cyl( metal, Steel, 1.04f, 0.94f, -0.34f, 0.025f, 0.62f, 8 );
        soft( enamel, Ochre, place( 0.92f, 1.48f, -0.42f ), 0.1f, 0.13f, 0.16f, 0.03f );
        cyl( metal, Dark, 0.92f, 1.14f, -0.46f, 0.02f, 0.22f, 8 );
        for ( float s : { -1.0f, 1.0f } )
        {
            cyl( metal, Iron, s * 0.5f, 0.0f, s * 1.05f, 0.03f, 0.56f, 8 );
            cyl( enamel, Night, s * 0.5f, 0.55f, s * 1.05f, 0.19f, 0.06f );
        }
        for ( float x : { -1.2f, 0.0f, 1.2f } ) block( x, 0.0f, 0.74f );
        light( 0.0f, 1.8f, 0.7f, "white", 3.0f, 4.4f );
    }
    else if ( name == "armtable" )
    {
        // The armourer's bench: a rifle in its parts on a mat, magazines in a row, two cases of rounds beneath.
        soft( metal, Iron, place( 0.0f, 0.82f, 0.0f ), 0.86f, 0.04f, 0.5f, 0.02f );
        for ( float sx : { -0.76f, 0.76f } )
            for ( float sz : { -0.4f, 0.4f } ) box( metal, Dark, place( sx, 0.4f, sz ), 0.035f, 0.4f, 0.035f );
        box( enamel, Mint, place( 0.0f, 0.866f, 0.06f ), 0.72f, 0.006f, 0.32f );
        box( metal, Dark, place( -0.16f, 0.91f, 0.02f, 0.1f ), 0.34f, 0.035f, 0.05f );
        drum( metal, Iron, 0.42f, 0.9f, -0.06f, 0.025f, 0.4f, PI * 0.5f + 0.1f, 10 );
        box( metal, Dark, place( -0.5f, 0.9f, 0.2f, 0.5f ), 0.12f, 0.03f, 0.06f );
        for ( int i = 0; i < 6; ++i )
            box( metal, i % 5 ? Steel : Copper, place( 0.02f + i * 0.1f, 0.89f, 0.26f ), 0.03f, 0.02f, 0.07f );
        for ( float s : { -1.0f, 1.0f } )
        {
            soft( enamel, s < 0.0f ? Color{ 92, 100, 72, 255 } : Slate, place( s * 0.38f, 0.2f, 0.0f ), 0.32f, 0.2f,
                  0.3f, 0.02f );
            box( enamel, Ochre, place( s * 0.38f, 0.24f, 0.302f ), 0.2f, 0.03f, 0.006f );
        }
        pipe( metal, Iron, { { -0.8f, 0.86f, -0.4f }, { -0.8f, 1.4f, -0.4f }, { -0.4f, 1.55f, -0.2f } }, 0.018f );
        glow( -0.36f, 1.53f, -0.18f, { 0.1f, 0.012f, 0.05f }, White );
        block( -0.4f, 0.0f, 0.52f );
        block( 0.4f, 0.0f, 0.52f );
        light( -0.2f, 1.5f, 0.2f, "white", 1.8f, 3.2f );
    }
    else if ( name == "cabintable" )
    {
        // Bolted down, two stools on arms: a game left in the middle, a cup, a letter read often.
        cyl( metal, Iron, 0.0f, 0.0f, 0.0f, 0.3f, 0.04f );
        cyl( metal, Steel, 0.0f, 0.04f, 0.0f, 0.06f, 0.68f, 12 );
        soft( enamel, Pale, place( 0.0f, 0.75f, 0.0f ), 0.56f, 0.03f, 0.44f, 0.03f );
        for ( float s : { -1.0f, 1.0f } )
        {
            pipe( metal, Iron, { { 0.0f, 0.16f, 0.0f }, { s * 0.5f, 0.16f, 0.0f }, { s * 0.78f, 0.42f, 0.0f } },
                  0.035f );
            soft( enamel, s < 0.0f ? Signal : Mint, place( s * 0.8f, 0.46f, 0.0f ), 0.19f, 0.04f, 0.19f, 0.035f );
        }
        box( enamel, Slate, place( -0.06f, 0.79f, 0.04f, 0.2f ), 0.2f, 0.01f, 0.2f );
        for ( int i = 0; i < 9; ++i )
            cyl( enamel, i % 2 ? Signal : Pale, -0.2f + 0.28f * rnd( i ), 0.8f, -0.1f + 0.28f * rnd( i + 9 ), 0.022f,
                 0.025f, 8 );
        cyl( enamel, Blue, 0.36f, 0.78f, -0.2f, 0.045f, 0.1f, 12 );
        box( enamel, Night, place( 0.34f, 0.79f, 0.2f, -0.3f ), 0.09f, 0.008f, 0.13f );
        glow( 0.34f, 0.8f, 0.2f, { 0.07f, 0.004f, 0.1f }, Frost );
        block( 0.0f, 0.0f, 0.62f );
        light( 0.0f, 1.9f, 0.3f, "soft", 2.0f, 3.6f );
    }
    else if ( name == "partspallet" )
    {
        // Two spare menders strapped to a pallet, their legs folded over them; a crate of eyes.
        for ( float z : { -0.6f, 0.0f, 0.6f } ) box( metal, Dark, place( 0.0f, 0.07f, z ), 1.7f, 0.07f, 0.08f );
        box( metal, Iron, place( 0.0f, 0.17f, 0.0f ), 1.75f, 0.03f, 0.72f );
        for ( int k = 0; k < 2; ++k )
        {
            const float x = -1.05f + k * 1.15f;
            soft( enamel, k ? Grey : Pale, place( x, 0.5f, 0.0f ), 0.42f, 0.24f, 0.5f, 0.14f );
            box( enamel, Night, place( x, 0.52f, 0.49f ), 0.24f, 0.05f, 0.02f );
            for ( float s : { -1.0f, 1.0f } )
                for ( int i = 0; i < 3; ++i )
                    pipe( metal, i == 1 ? Steel : Iron,
                          { { x + s * 0.36f, 0.48f, -0.32f + i * 0.3f },
                            { x + s * 0.5f, 0.98f, -0.3f + i * 0.26f },
                            { x + s * 0.12f, 0.84f, -0.26f + i * 0.24f } },
                          0.03f );
            box( enamel, Ochre, place( x, 0.75f, 0.0f ), 0.05f, 0.012f, 0.6f );
            box( enamel, Ochre, place( x, 0.45f, 0.6f ), 0.05f, 0.3f, 0.008f );
        }
        box( enamel, Slate, place( 1.18f, 0.42f, 0.0f ), 0.42f, 0.22f, 0.5f );
        for ( int i = 0; i < 12; ++i )
        {
            const float ex = 0.92f + ( i % 4 ) * 0.17f, ez = -0.28f + ( i / 4 ) * 0.28f;
            ball( enamel, Pale, ex, 0.66f, ez, { 0.07f, 0.07f, 0.07f }, 0.0f, 6 );
            if ( ( i + v ) % 5 == 0 ) glow( ex, 0.735f, ez, { 0.03f, 0.012f, 0.03f }, Alert );
        }
        for ( float x : { -1.1f, 0.0f, 1.1f } ) block( x, 0.0f, 0.72f );
        light( 0.4f, 1.9f, 1.0f, "cold", 2.4f, 4.2f );
    }
    else if ( name == "callring" )
    {
        // Where one stands to be heard: eight thin arms lean in over a ring of light, a drop of glass hangs from them.
        for ( int i = 0; i < 8; ++i )
        {
            const float a = i * PI / 4.0f + PI / 8.0f, c = cosf( a ), s = sinf( a );
            pipe( metal, Steel,
                  { { 1.5f * c, 0.0f, 1.5f * s },
                    { 1.56f * c, 1.1f, 1.56f * s },
                    { 1.1f * c, 2.0f, 1.1f * s },
                    { 0.34f * c, 2.3f, 0.34f * s } },
                  0.03f );
            soft( enamel, Night, place( 1.5f * c, 0.06f, 1.5f * s, -a ), 0.13f, 0.06f, 0.13f, 0.03f );
            glow( 0.34f * c, 2.27f, 0.34f * s, { 0.025f, 0.025f, 0.025f }, Frost );
        }
        for ( int i = 0; i < 40; ++i )
        {
            const float a = i * PI / 20.0f;
            glow( 1.18f * cosf( a ), 0.02f, 1.18f * sinf( a ), { 0.05f, 0.008f, 0.05f }, White );
        }
        lathe( enamel, Slate, 0.0f, 0.0f, 0.0f,
               { { 0.34f, 0.0f }, { 0.3f, 0.1f }, { 0.08f, 0.18f }, { 0.06f, 0.9f }, { 0.0f, 0.92f } }, 20 );
        ball( enamel, Pale, 0.0f, 1.3f, 0.0f, { 0.3f, 0.42f, 0.3f }, 0.0f, 12 );
        for ( float y : { 1.14f, 1.3f, 1.46f } ) column( 0.0f, y, 0.0f, y == 1.3f ? 0.312f : 0.292f, 0.012f, Frost );
        block( 0.0f, 0.0f, 0.5f );
        for ( int i = 0; i < 4; ++i )
            block( 1.45f * cosf( i * PI * 0.5f + PI / 4.0f ), 1.45f * sinf( i * PI * 0.5f + PI / 4.0f ), 0.3f );
        light( 0.0f, 1.8f, 0.6f, "cold", 5.0f, 7.0f );
    }
    else if ( name == "lampfield" )
    {
        // Forty lamps on stalks, waist-high, the one of them dark: how the archon counted.
        box( enamel, Night, place( 0.0f, 0.05f, 0.0f ), 2.8f, 0.05f, 1.65f );
        const int out = (int)( rnd( 3 ) * 40.0f ) % 40;
        for ( int i = 0; i < 40; ++i )
        {
            const float x = -2.48f + ( i % 10 ) * 0.55f, z = -1.24f + ( i / 10 ) * 0.82f, h = 0.8f;
            cyl( metal, Iron, x, 0.1f, z, 0.016f, h, 6 );
            cyl( enamel, Slate, x, 0.1f + h, z, 0.05f, 0.05f, 10 );
            if ( i == out )
                ball( enamel, Color{ 40, 34, 30, 255 }, x, 0.24f + h, z, { 0.09f, 0.1f, 0.09f }, 0.0f, 6 );
            else
                column( x, 0.24f + h, z, 0.075f, 0.085f, { 3.4f, 2.3f, 1.1f, 0.0f } );
        }
        for ( float x : { -2.1f, -0.7f, 0.7f, 2.1f } )
            for ( float z : { -0.8f, 0.8f } ) block( x, z, 0.8f );
        light( -1.3f, 1.8f, 0.4f, "soft", 4.4f, 6.0f );
        light( 1.3f, 1.8f, 0.4f, "soft", 4.4f, 6.0f );
    }
    else if ( name == "orebelt" )
    {
        // A belt of ore on its trestles: the drum that drives it, the rope one pulls to stop it.
        for ( float x : { -2.4f, 0.0f, 2.4f } )
            for ( float s : { -1.0f, 1.0f } )
            {
                box( enamel, Ochre, place( x, 0.36f, s * 0.44f ), 0.05f, 0.36f, 0.05f );
                box( metal, Dark, place( x, 0.02f, s * 0.44f ), 0.12f, 0.02f, 0.12f );
            }
        for ( float s : { -1.0f, 1.0f } )
        {
            box( enamel, Ochre, place( 0.0f, 0.78f, s * 0.5f ), 2.9f, 0.09f, 0.04f );
            box( enamel, Signal, place( 0.0f, 1.02f, s * 0.56f ), 2.7f, 0.008f, 0.008f );
            drum( metal, Iron, s * 2.8f, 0.8f, -0.44f, 0.12f, 0.88f, 0.0f, 18 );
        }
        box( enamel, Grey, place( 0.0f, 0.87f, 0.0f ), 2.8f, 0.02f, 0.42f );
        for ( int i = 0; i < 14; ++i )
            box( metal, Dark, place( -2.6f + i * 0.4f, 0.893f, 0.0f ), 0.02f, 0.005f, 0.42f );
        for ( int i = 0; i < 26; ++i )
        {
            const float x = -2.6f + 5.2f * rnd( i ), r = 0.07f + 0.12f * rnd( i + 30 );
            ball( rock, Ore, x, 0.89f + r * 0.6f, -0.26f + 0.52f * rnd( i + 60 ), { r, r * 0.8f, r }, 0.5f, 6 );
        }
        soft( enamel, Signal, place( 2.5f, 0.45f, 0.78f ), 0.26f, 0.2f, 0.18f, 0.05f );
        drum( metal, Steel, 2.5f, 0.45f, 0.94f, 0.13f, 0.06f, 0.0f, 16 );
        box( enamel, Night, place( -2.4f, 1.0f, 0.62f ), 0.08f, 0.11f, 0.04f );
        glow( -2.4f, 1.04f, 0.665f, { 0.03f, 0.03f, 0.008f }, Alert );
        for ( int i = 0; i < 5; ++i )
            ball( rock, Ore, -2.0f + 4.0f * rnd( i + 90 ), 0.05f, 0.76f + 0.2f * rnd( i + 95 ), { 0.1f, 0.07f, 0.09f },
                  0.5f, 5 );
        for ( float x : { -2.3f, -1.15f, 0.0f, 1.15f, 2.3f } ) block( x, 0.0f, 0.62f );
        light( 0.0f, 2.3f, 0.8f, "soft", 5.0f, 5.0f );
    }
    else if ( name == "manifold" )
    {
        // Two headers and the bends between them: hot at the one end, white with rime at the other.
        for ( float s : { -1.0f, 1.0f } ) box( metal, Dark, place( s * 1.4f, 0.24f, 0.0f ), 0.07f, 0.24f, 0.5f );
        for ( float z : { -0.42f, 0.42f } )
        {
            enamel.m_color = tone( enamel, z < 0.0f ? Copper : Pale );
            enamel.cylinder( lieX( -1.8f, 0.56f, z ), 0.17f, 3.6f, 18 );
            for ( float x : { -1.8f, 1.8f } )
                ball( enamel, z < 0.0f ? Copper : Pale, x, 0.56f, z, { 0.1f, 0.17f, 0.17f }, 0.0f, 8 );
        }
        for ( int i = 0; i < 9; ++i )
        {
            const float x = -1.52f + i * 0.38f, hot = 1.0f - i / 8.0f;
            const Color k = { (unsigned char)( 120 + 80 * hot ), (unsigned char)( 128 - 30 * hot ),
                              (unsigned char)( 140 - 80 * hot ), 255 };
            pipe( enamel, k,
                  { { x, 0.68f, -0.42f },
                    { x, 1.28f, -0.34f },
                    { x, 1.46f, 0.0f },
                    { x, 1.28f, 0.34f },
                    { x, 0.68f, 0.42f } },
                  0.055f );
            glow( x, 1.52f, 0.0f, { 0.03f, 0.008f, 0.12f }, { 0.3f + 3.4f * hot, 0.35f, 2.6f * ( 1.0f - hot ), 0.0f } );
        }
        for ( float s : { -1.0f, 1.0f } )
        {
            cyl( metal, Steel, s * 1.72f, 0.72f, 0.42f, 0.025f, 0.26f, 8 );
            arc( enamel, s < 0.0f ? Signal : Blue, s * 1.72f, 1.0f, 0.42f, 0.15f, 0.0f, 2.0f * PI, 0.022f );
        }
        ball( cloth, Pale, 1.5f, 0.04f, 0.74f, { 0.44f, 0.05f, 0.24f }, 0.4f, 6 );
        for ( float x : { -1.2f, 0.0f, 1.2f } ) block( x, 0.0f, 0.66f );
        light( -1.4f, 1.9f, 0.6f, "red", 3.0f, 4.4f );
        light( 1.5f, 1.9f, 0.6f, "cold", 2.6f, 4.2f );
    }
    else if ( name == "transformer" )
    {
        // Two finned cabinets, three insulators on each, the bars between them; yellow stripes round the foot.
        box( m_kit.m_hazard, WHITE, place( 0.0f, 0.05f, 0.0f ), 1.9f, 0.05f, 0.72f );
        for ( float s : { -1.0f, 1.0f } )
        {
            const float x = s * 0.92f;
            soft( enamel, s < 0.0f ? Mint : Grey, place( x, 0.72f, 0.0f ), 0.66f, 0.6f, 0.4f, 0.04f );
            for ( int i = 0; i < 9; ++i )
                for ( float z : { -1.0f, 1.0f } )
                    box( enamel, Slate, place( x - 0.56f + i * 0.14f, 0.7f, z * 0.5f ), 0.02f, 0.48f, 0.12f );
            for ( int i = 0; i < 3; ++i )
            {
                const float ix = x - 0.36f + i * 0.36f;
                lathe( enamel, Pale, ix, 1.32f, 0.0f,
                       { { 0.1f, 0.0f },
                         { 0.11f, 0.06f },
                         { 0.06f, 0.1f },
                         { 0.1f, 0.18f },
                         { 0.055f, 0.22f },
                         { 0.09f, 0.3f },
                         { 0.04f, 0.36f },
                         { 0.0f, 0.36f } },
                       14 );
                pipe( metal, Copper,
                      { { ix, 1.68f, 0.0f }, { ix, 1.86f, 0.0f }, { ix * 0.4f, 1.94f + 0.05f * i, 0.0f } }, 0.02f );
            }
            glow( x + 0.42f, 1.1f, 0.405f, { 0.05f, 0.02f, 0.006f }, s < 0.0f ? Go : Warm );
        }
        for ( float x : { -1.2f, 0.0f, 1.2f } ) block( x, 0.0f, 0.74f );
        light( 0.0f, 2.2f, 0.9f, "amber", 3.0f, 4.6f );
    }
    else
        return false;
    return true;
}

}   // namespace spaceopera
