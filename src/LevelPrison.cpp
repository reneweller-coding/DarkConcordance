/**
 * @file LevelPrison.cpp
 * @brief   What the rooms of the Dungeon are known by (sets/prison.txt): the Collegium's prison behind its shield. The
 *          wall one is measured against, the boxes with what one had on, cells, the watch's tower, the lamp over the
 *          table, the walk in a circle; the model that shows where the shadow is; the cell of glass at its end.
 * @details Built with a piece's frame (LevelPieces.h).
 * @author  Rene Weller
 */
#include "LevelPieces.h"

namespace spaceopera
{

bool Level::PieceFrame::prison( const std::string &name, unsigned v )
{
    const Color   Ash = { 108, 112, 116, 255 }, Bone = { 214, 212, 200, 255 }, Night = { 34, 38, 46, 255 },
                  Overall = { 212, 112, 44, 255 }, Blanket = { 96, 110, 122, 255 }, Slate = { 84, 94, 104, 255 },
                  Skin = { 196, 156, 128, 255 }, Grey = { 150, 150, 146, 255 }, Gold = { 220, 172, 78, 255 },
                  Paper = { 230, 224, 204, 255 };
    const Vector4 White = { 5.4f, 5.8f, 6.0f, 0.0f }, Warm = { 5.2f, 3.4f, 1.6f, 0.0f },
                  Sun = { 8.0f, 4.6f, 1.6f, 0.0f };
    MeshBuilder  &metal = m_kit.m_metal, &enamel = m_kit.m_enamel, &cloth = m_kit.m_cloth;

    m_painted = true;
    if ( name == "cellrow" )
    {
        // Three cells side by side: bars, a cot, a pan; whoever sits there has stopped looking up.
        const float D = 1.88f;
        for ( float x : { -2.95f, -1.0f, 1.0f, 2.95f } )
            box( enamel, Ash, place( x, 1.25f, D * 0.5f ), 0.05f, 1.25f, D * 0.5f );
        box( enamel, Ash, place( 0.0f, 2.56f, D * 0.5f ), 2.98f, 0.06f, D * 0.5f + 0.06f );
        box( metal, Iron, place( 0.0f, 0.05f, D ), 2.95f, 0.05f, 0.05f );
        box( metal, Iron, place( 0.0f, 1.2f, D ), 2.95f, 0.03f, 0.035f );
        for ( int i = 0; i < 40; ++i ) cyl( metal, Steel, -2.93f + i * 0.15f, 0.05f, D, 0.02f, 2.46f, 6 );
        const int empty = (int)( v % 4u );
        for ( int k = 0; k < 3; ++k )
        {
            const float x = -1.97f + k * 1.97f;
            soft( enamel, Night, place( x, 2.56f, D + 0.08f ), 0.3f, 0.1f, 0.03f, 0.02f );
            for ( int i = 0; i <= k; ++i )
                glow( x - 0.12f + 0.08f * i, 2.56f, D + 0.115f, { 0.016f, 0.05f, 0.004f }, White );
            soft( metal, Dark, place( x + 0.62f, 1.15f, D + 0.05f ), 0.1f, 0.16f, 0.06f, 0.02f );
            glow( x + 0.62f, 1.22f, D + 0.115f, { 0.035f, 0.02f, 0.004f }, k == empty ? Green : Red );
            box( metal, Iron, place( x - 0.45f, 0.42f, 0.85f ), 0.36f, 0.03f, 0.78f );
            soft( cloth, Grey, place( x - 0.45f, 0.5f, 0.85f ), 0.34f, 0.06f, 0.76f, 0.05f );
            soft( cloth, Blanket, place( x - 0.45f, 0.57f, 1.15f, 0.06f ), 0.36f, 0.05f, 0.42f, 0.04f );
            soft( cloth, Bone, place( x - 0.45f, 0.58f, 0.25f ), 0.24f, 0.05f, 0.14f, 0.05f );
            soft( metal, Steel, place( x + 0.6f, 0.2f, 0.4f ), 0.18f, 0.2f, 0.2f, 0.08f );
            if ( k != empty )
                someone( cloth, Overall, Skin, x - 0.3f, 0.58f, 0.75f, k == 1 ? 1.2f : 0.5f, true );
            else
                for ( int i = 0; i < 14; ++i )   // the days, scratched into the wall over an empty cot
                    box( enamel, Bone,
                         place( x - 0.75f + 0.09f * ( i % 7 ) + 0.04f * ( i / 7 ), 1.55f - 0.3f * ( i / 7 ), 0.06f ),
                         0.008f, 0.1f, 0.004f );
            glow( x, 2.47f, 0.7f, { 0.3f, 0.015f, 0.05f }, White );
            light( x, 2.0f, 1.2f, "white", 1.7f, 3.0f );
        }
        for ( float x : { -2.5f, -1.5f, -0.5f, 0.5f, 1.5f, 2.5f } ) block( x, 0.9f, 0.95f );
    }
    else if ( name == "watchtower" )
    {
        // The watch in the middle of it all: eight screens in a ring under the light that goes round.
        cyl( enamel, Ash, 0.0f, 0.0f, 0.0f, 1.62f, 0.14f, 36 );
        cyl( enamel, Night, 0.0f, 0.14f, 0.0f, 1.12f, 0.82f, 32 );
        arc( m_kit.m_hazard, WHITE, 0.0f, 0.15f, 0.0f, 1.58f, 0.0f, 2.0f * PI, 0.03f );
        for ( int i = 0; i < 8; ++i )
        {
            const float  a = i * PI / 4.0f;
            const Matrix m = place( 1.02f * sinf( a ), 1.18f, 1.02f * cosf( a ), a, -0.45f );
            box( metal, Dark, m, 0.4f, 0.26f, 0.03f );
            show( i % 3 == 0 ? "cams" : board( i + v ), m, 0.0f, 0.36f, 0.22f, 0.035f, false );
        }
        cyl( enamel, Ash, 0.0f, 0.96f, 0.0f, 0.36f, 1.35f, 24 );
        cyl( enamel, Ash, 0.0f, 2.31f, 0.0f, 0.62f, 0.07f, 30 );
        const float turn = 6.28f * rnd( 3 );
        soft( metal, Dark, place( 0.0f, 2.56f, 0.0f, turn ), 0.24f, 0.17f, 0.34f, 0.08f );
        glow( 0.36f * sinf( turn ), 2.56f, 0.36f * cosf( turn ), { 0.14f, 0.12f, 0.14f }, White );
        light( 1.7f * sinf( turn ), 2.3f, 1.7f * cosf( turn ), "white", 5.0f, 5.5f );
        light( 0.0f, 1.6f, 1.8f, "cold", 2.2f, 4.4f );
        for ( int i = 0; i < 4; ++i )
            glow( 0.4f * cosf( i * 1.57f ), 1.98f, 0.4f * sinf( i * 1.57f ), { 0.03f, 0.05f, 0.03f }, Red );
        block( 0.0f, 0.0f, 1.45f );
    }
    else if ( name == "intake" )
    {
        // Where one becomes a number: the wall with the lines, two feet painted on the floor, the camera, the lamp.
        box( enamel, Bone, place( -0.5f, 1.35f, 0.05f ), 1.3f, 1.3f, 0.04f );
        for ( int i = 0; i < 13; ++i )
        {
            const bool full = i % 3 == 0;
            box( enamel, Night, place( -0.5f, 0.3f + i * 0.185f, 0.094f ), full ? 1.3f : 1.18f, full ? 0.016f : 0.007f,
                 0.004f );
            if ( full )
                for ( float s : { -1.0f, 1.0f } )
                    box( enamel, Overall, place( -0.5f + s * 1.12f, 0.38f + i * 0.185f, 0.096f ), 0.1f, 0.045f,
                         0.004f );
        }
        for ( float s : { -0.12f, 0.12f } )
        {
            soft( enamel, Gold, place( -0.5f + s, 0.006f, 0.62f, s * 1.6f ), 0.06f, 0.006f, 0.15f, 0.005f );
            soft( enamel, Gold, place( -0.5f + s, 0.006f, 0.42f, s * 1.6f ), 0.045f, 0.006f, 0.05f, 0.005f );
        }
        const float X = 0.75f, Z = 1.55f;
        for ( int i = 0; i < 3; ++i )
            pipe( metal, Iron,
                  { { X, 1.35f, Z }, { X + 0.36f * cosf( i * 2.1f ), 0.02f, Z + 0.36f * sinf( i * 2.1f ) } }, 0.022f );
        soft( enamel, Night, place( X, 1.5f, Z, 0.65f ), 0.16f, 0.15f, 0.2f, 0.03f );
        drum( metal, Steel, X - 0.16f, 1.5f, Z - 0.21f, 0.075f, 0.1f, 0.65f, 16 );
        glow( X + 0.02f, 1.72f, Z, { 0.13f, 0.045f, 0.06f }, White );
        light( 0.2f, 1.9f, 1.1f, "white", 4.4f, 4.4f );
        // The overalls they are given, folded.
        soft( metal, Iron, place( 1.52f, 0.36f, 0.45f ), 0.4f, 0.36f, 0.35f, 0.03f );
        for ( int i = 0; i < 5; ++i )
            soft( cloth, Overall, place( 1.52f, 0.77f + i * 0.085f, 0.45f, 0.1f * rnd( i ) ), 0.27f, 0.045f, 0.23f,
                  0.03f );
        for ( float x : { -1.4f, -0.5f, 0.5f } ) block( x, 0.0f, 0.25f );
        block( X, Z, 0.32f );
        block( 1.52f, 0.45f, 0.5f );
    }
    else if ( name == "belongings" )
    {
        // What they had on them: a grey box for each, a shelf up to the ceiling; nobody has asked for one yet.
        for ( float x : { -1.95f, -0.65f, 0.65f, 1.95f } )
            box( metal, Iron, place( x, 1.3f, 0.32f ), 0.03f, 1.3f, 0.3f );
        for ( int j = 0; j < 6; ++j )
        {
            const float y = 0.12f + j * 0.45f;
            box( metal, Iron, place( 0.0f, y, 0.32f ), 1.95f, 0.02f, 0.3f );
            for ( int i = 0; i < 9 && j < 5; ++i )
            {
                const float x = -1.72f + i * 0.43f, q = rnd( j * 11 + i );
                if ( q < 0.1f ) continue;
                soft( enamel, q > 0.8f ? Slate : Grey, place( x, y + 0.17f, 0.34f, 0.08f * ( q - 0.5f ) ), 0.17f, 0.14f,
                      0.24f, 0.02f );
                box( enamel, Paper, place( x, y + 0.19f, 0.587f, 0.08f * ( q - 0.5f ) ), 0.08f, 0.045f, 0.004f );
            }
        }
        // One stands open: a watch, a shoe, a child's drawing.
        soft( enamel, Grey, place( -0.9f, 0.13f, 1.0f, 0.3f ), 0.26f, 0.13f, 0.19f, 0.02f );
        soft( cloth, Slate, place( -0.95f, 0.29f, 1.0f, 0.5f ), 0.06f, 0.06f, 0.15f, 0.04f );
        soft( cloth, { 150, 60, 52, 255 }, place( -0.78f, 0.28f, 1.02f, -0.2f ), 0.09f, 0.05f, 0.12f, 0.04f );
        box( enamel, Paper, place( -0.45f, 0.012f, 1.2f, 0.5f ), 0.12f, 0.004f, 0.16f );
        ball( enamel, Gold, -0.45f, 0.02f, 1.16f, { 0.045f, 0.006f, 0.045f }, 0.0f, 8 );
        light( 0.0f, 2.3f, 1.3f, "soft", 2.6f, 4.2f );
        for ( float x : { -1.5f, -0.5f, 0.5f, 1.5f } ) block( x, 0.3f, 0.52f );
    }
    else if ( name == "interrogation" )
    {
        // A table bolted down, one lamp low over it, two chairs that are not alike.
        soft( metal, Steel, place( 0.0f, 0.76f, 0.0f ), 0.72f, 0.035f, 0.46f, 0.03f );
        for ( float s : { -1.0f, 1.0f } ) box( metal, Iron, place( s * 0.45f, 0.37f, 0.0f ), 0.05f, 0.37f, 0.3f );
        arc( metal, Iron, 0.0f, 0.82f, 0.16f, 0.08f, 0.0f, 2.0f * PI, 0.014f );
        for ( int i = 0; i < 6; ++i )
            ball( metal, Iron, 0.09f + 0.055f * i, 0.805f, 0.2f + 0.02f * i, { 0.03f, 0.014f, 0.02f }, 0.0f, 4 );
        box( enamel, Paper, place( -0.28f, 0.8f, -0.2f, 0.15f ), 0.15f, 0.006f, 0.2f );
        soft( enamel, Night, place( 0.42f, 0.83f, -0.18f, -0.2f ), 0.13f, 0.035f, 0.09f, 0.02f );
        glow( 0.42f, 0.87f, -0.18f, { 0.015f, 0.006f, 0.015f }, Red );
        seat( 0.0f, 0.0f, -1.05f, PI, 1.0f );
        soft( metal, Iron, place( 0.0f, 0.44f, 0.95f ), 0.24f, 0.03f, 0.22f, 0.02f );
        soft( metal, Iron, place( 0.0f, 0.78f, 1.16f, 0.0f, 0.08f ), 0.24f, 0.18f, 0.02f, 0.02f );
        for ( float s : { -0.2f, 0.2f } )
            for ( float z : { 0.78f, 1.14f } )
                pipe( metal, Iron, { { s, 0.0f, z }, { s, z > 1.0f ? 0.95f : 0.44f, z } }, 0.018f );
        // The lamp.
        pipe( metal, Black, { { 0.0f, 3.1f, 0.0f }, { 0.0f, 2.12f, 0.0f } }, 0.014f );
        for ( int i = 0; i < 5; ++i )
            cyl( enamel, Night, 0.0f, 1.94f + 0.045f * i, 0.0f, 0.34f - 0.06f * i, 0.05f, 28 );
        glow( 0.0f, 1.935f, 0.0f, { 0.17f, 0.012f, 0.17f }, White );
        light( 0.0f, 1.8f, 0.0f, "white", 5.5f, 3.4f );
        block( 0.0f, 0.0f, 0.75f );
        block( 0.0f, -1.05f, 0.36f );
        block( 0.0f, 1.0f, 0.32f );
    }
    else if ( name == "solitary" )
    {
        // Two doors with a slit each. Behind one there is a light, and someone who counts.
        box( enamel, Ash, place( 0.0f, 1.4f, 0.5f ), 1.95f, 1.4f, 0.5f );
        for ( float s : { -1.0f, 1.0f } )
        {
            const float x = s * 0.95f;
            soft( metal, Iron, place( x, 1.16f, 1.02f ), 0.62f, 1.12f, 0.06f, 0.05f );
            soft( enamel, Night, place( x, 1.16f, 1.07f ), 0.5f, 1.0f, 0.05f, 0.04f );
            for ( float y : { 0.42f, 1.9f } ) box( metal, Steel, place( x, y, 1.13f ), 0.5f, 0.045f, 0.02f );
            box( metal, Black, place( x, 1.55f, 1.125f ), 0.24f, 0.06f, 0.012f );
            const bool lit = s > 0.0f;
            glow( x, 1.55f, 1.14f, { 0.21f, 0.03f, 0.004f }, lit ? Warm : Vector4{ 0.12f, 0.12f, 0.14f, 0.0f } );
            drum( metal, Steel, x - s * 0.34f, 1.05f, 1.12f, 0.12f, 0.06f, 0.0f, 16 );
            glow( x, 2.46f, 1.02f, { 0.1f, 0.05f, 0.02f }, Red );
            box( metal, Iron, place( x, 0.62f, 1.135f ), 0.2f, 0.07f, 0.012f );
            if ( lit ) light( x, 1.5f, 1.7f, "soft", 1.8f, 2.6f );
        }
        light( 0.0f, 2.5f, 1.8f, "red", 1.6f, 4.0f );
        for ( float x : { -1.5f, -0.5f, 0.5f, 1.5f } ) block( x, 0.5f, 0.72f );
    }
    else if ( name == "scratchclock" )
    {
        // Somebody scratched a clock into the wall, and under it nine years of strokes.
        soft( enamel, { 74, 78, 84, 255 }, place( 0.0f, 1.45f, 0.06f ), 0.95f, 0.98f, 0.05f, 0.03f );
        show( "scratch", place( 0.0f, 1.45f, 0.06f ), 0.0f, 0.88f, 0.9f, 0.054f, false );
        soft( metal, Iron, place( 0.0f, 0.36f, 0.3f ), 0.85f, 0.035f, 0.28f, 0.02f );
        soft( cloth, Blanket, place( -0.3f, 0.43f, 0.32f, 0.1f ), 0.4f, 0.05f, 0.25f, 0.04f );
        light( 0.0f, 1.9f, 1.2f, "white", 2.6f, 3.6f );
        for ( float x : { -0.5f, 0.5f } ) block( x, 0.25f, 0.45f );
    }
    else if ( name == "hatch" )
    {
        // Food through a flap: trays, a tub, one ladle; a line on the floor one may not cross.
        box( enamel, Ash, place( 0.0f, 1.3f, 0.1f ), 1.95f, 1.3f, 0.08f );
        box( metal, Black, place( 0.0f, 1.42f, 0.17f ), 1.15f, 0.36f, 0.02f );
        glow( 0.0f, 1.74f, 0.2f, { 1.0f, 0.02f, 0.012f }, Warm );
        for ( int i = 0; i < 5; ++i )
            box( metal, Steel, place( 0.0f, 1.86f + 0.05f * i, 0.21f ), 1.18f, 0.018f, 0.03f );
        soft( metal, Steel, place( 0.0f, 0.98f, 0.45f ), 1.6f, 0.03f, 0.32f, 0.02f );
        for ( float s : { -1.4f, 1.4f } ) box( metal, Iron, place( s, 0.48f, 0.5f ), 0.04f, 0.48f, 0.2f );
        for ( int i = 0; i < 9; ++i )
            soft( enamel, i % 2 ? Grey : Bone, place( -1.15f, 1.03f + 0.035f * i, 0.45f, 0.05f * rnd( i ) ), 0.26f,
                  0.014f, 0.19f, 0.01f );
        cyl( metal, Steel, 0.95f, 1.0f, 0.45f, 0.24f, 0.3f, 22 );
        cyl( enamel, { 146, 132, 92, 255 }, 0.95f, 1.27f, 0.45f, 0.215f, 0.02f, 22 );
        pipe( metal, Steel, { { 0.9f, 1.28f, 0.45f }, { 1.15f, 1.62f, 0.6f } }, 0.014f );
        for ( int i = 0; i < 2; ++i )
        {
            const float x = -0.3f + 0.6f * i;
            soft( enamel, Bone, place( x, 1.025f, 0.47f ), 0.24f, 0.014f, 0.17f, 0.01f );
            cyl( enamel, Grey, x - 0.08f, 1.03f, 0.47f, 0.085f, 0.05f, 14 );
            cyl( enamel, Overall, x + 0.14f, 1.03f, 0.42f, 0.045f, 0.08f, 12 );
        }
        box( m_kit.m_hazard, WHITE, place( 0.0f, 0.008f, 1.35f ), 1.7f, 0.006f, 0.06f );
        light( 0.0f, 1.7f, 1.0f, "soft", 2.8f, 4.0f );
        for ( float x : { -1.3f, -0.4f, 0.4f, 1.3f } ) block( x, 0.4f, 0.48f );
    }
    else if ( name == "orrery" )
    {
        // Where the shadow is: the star, the shield before it, the station in the dark behind; it turns once in ninety
        // seconds, and the ring shows how long one has.
        cyl( enamel, Ash, 0.0f, 0.0f, 0.0f, 0.7f, 0.72f, 28 );
        cyl( enamel, Night, 0.0f, 0.72f, 0.0f, 1.65f, 0.08f, 44 );
        arc( enamel, Gold, 0.0f, 0.81f, 0.0f, 1.62f, 0.0f, 2.0f * PI, 0.03f );
        for ( int i = 0; i < 36; ++i )
        {
            const float a = i * PI / 18.0f;
            box( enamel, i % 3 ? Grey : Gold, place( 1.5f * sinf( a ), 0.805f, 1.5f * cosf( a ), a ), 0.008f, 0.004f,
                 i % 3 ? 0.04f : 0.09f );
        }
        for ( int i = 0; i < 9; ++i )
            glow( 1.36f * sinf( 0.4f + i * 0.11f ), 0.81f, 1.36f * cosf( 0.4f + i * 0.11f ), { 0.05f, 0.006f, 0.05f },
                  i < 6 ? Green : Red );
        // The star at one edge, its heat; the shield; the station on its arm; the shadow on the table.
        pipe( metal, Steel, { { -0.95f, 0.8f, -0.3f }, { -0.95f, 1.35f, -0.3f } }, 0.025f );
        ball( enamel, { 255, 214, 130, 255 }, -0.95f, 1.62f, -0.3f, { 0.33f, 0.33f, 0.33f }, 0.0f, 14 );
        column( -0.95f, 1.62f, -0.3f, 0.3f, 0.12f, Sun );
        column( -0.95f, 1.62f, -0.3f, 0.2f, 0.26f, Sun );
        pipe( metal, Steel, { { 0.0f, 0.8f, 0.0f }, { 0.0f, 1.2f, 0.0f } }, 0.02f );
        drum( enamel, Ash, -0.02f, 1.62f, -0.02f, 0.52f, 0.05f, 1.29f, 32 );
        drum( enamel, Gold, -0.06f, 1.62f, -0.03f, 0.46f, 0.02f, 1.29f, 32 );
        pipe( metal, Steel, { { 0.72f, 0.8f, 0.2f }, { 0.72f, 1.5f, 0.2f } }, 0.018f );
        soft( enamel, Bone, place( 0.72f, 1.6f, 0.2f, 0.3f ), 0.17f, 0.06f, 0.1f, 0.03f );
        cyl( enamel, Overall, 0.72f, 1.66f, 0.2f, 0.05f, 0.1f, 12 );
        for ( int i = 0; i < 7; ++i )
            box( metal, Black, place( 0.35f + 0.15f * i, 0.806f, 0.1f + 0.045f * i, -0.29f ), 0.08f, 0.004f,
                 0.42f - 0.02f * i );
        light( -0.95f, 2.0f, 0.2f, "fire", 4.6f, 4.2f );
        light( 0.8f, 1.8f, 1.4f, "cold", 1.8f, 3.6f );
        block( 0.0f, 0.0f, 1.4f );
    }
    else if ( name == "yardring" )
    {
        // The exercise yard: a white ring on the plates, trodden through; round and round, one behind the other.
        for ( float r : { 2.1f, 1.45f } ) arc( enamel, Bone, 0.0f, 0.0f, 0.0f, r, 0.0f, 2.0f * PI, 0.035f );
        for ( int i = 0; i < 14; ++i )
        {
            const float a = i * PI / 7.0f, r = 1.78f + 0.12f * ( rnd( i ) - 0.5f );
            for ( float s : { -0.09f, 0.09f } )
                soft( enamel, { 134, 136, 134, 255 },
                      place( ( r + s ) * cosf( a + s ), 0.008f, ( r + s ) * sinf( a + s ), -a ), 0.05f, 0.004f, 0.12f,
                      0.003f );
        }
        cyl( metal, Dark, 0.0f, 0.0f, 0.0f, 0.3f, 0.12f, 20 );
        cyl( metal, Iron, 0.0f, 0.1f, 0.0f, 0.07f, 2.7f, 12 );
        for ( int i = 0; i < 4; ++i )
        {
            const float a = i * PI * 0.5f + 0.4f;
            soft( metal, Dark, place( 0.26f * sinf( a ), 2.72f, 0.26f * cosf( a ), a, 0.7f ), 0.16f, 0.1f, 0.12f,
                  0.03f );
            glow( 0.38f * sinf( a ), 2.64f, 0.38f * cosf( a ), { 0.09f, 0.05f, 0.09f }, White );
        }
        light( 0.0f, 2.5f, 0.0f, "white", 5.0f, 6.0f );
        block( 0.0f, 0.0f, 0.4f );
    }
    else if ( name == "sunsail" )
    {
        // A sail of gold foil on posts: what one gets behind when the shadow is late. A rail to hold on to.
        for ( int i = 0; i < 9; ++i )
        {
            const float x = -1.6f + i * 0.4f, lean = -0.32f + 0.05f * sinf( i * 1.4f );
            box( enamel, i % 2 ? Gold : Color{ 236, 194, 104, 255 },
                 place( x, 1.62f, 0.05f * sinf( i * 1.9f ), 0.0f, lean ), 0.2f, 1.02f, 0.012f );
        }
        for ( float s : { -1.85f, 1.85f } )
        {
            pipe( metal, Iron, { { s, 0.0f, 0.42f }, { s, 2.7f, -0.38f } }, 0.045f );
            pipe( metal, Iron, { { s, 0.0f, -0.75f }, { s, 1.7f, -0.08f } }, 0.035f );
        }
        for ( float y : { 0.62f, 2.62f } )
            pipe( metal, Iron, { { -1.85f, y, y < 1.0f ? 0.25f : -0.36f }, { 1.85f, y, y < 1.0f ? 0.25f : -0.36f } },
                  0.03f );
        box( m_kit.m_hazard, WHITE, place( 0.0f, 0.05f, 0.42f ), 1.9f, 0.05f, 0.08f );
        for ( float s : { -1.0f, 1.0f } ) glow( s * 1.85f, 0.18f, 0.5f, { 0.04f, 0.05f, 0.04f }, Amber );
        light( 0.0f, 1.2f, 1.3f, "amber", 2.2f, 4.0f );
        for ( float x : { -1.4f, -0.5f, 0.5f, 1.4f } ) block( x, 0.0f, 0.5f );
    }
    else if ( name == "chainrail" )
    {
        // The ramp they come off: a rail over it, five shackles on it, five marks to stand on.
        for ( float s : { -1.0f, 1.0f } )
        {
            box( metal, Iron, place( s * 2.75f, 1.2f, 0.0f ), 0.07f, 1.2f, 0.07f );
            box( m_kit.m_hazard, WHITE, place( s * 2.75f, 0.08f, 0.0f ), 0.16f, 0.08f, 0.16f );
        }
        box( metal, Steel, place( 0.0f, 2.42f, 0.0f ), 2.85f, 0.06f, 0.08f );
        box( enamel, Gold, place( 0.0f, 0.005f, 0.42f ), 2.6f, 0.004f, 0.04f );
        for ( int i = 0; i < 5; ++i )
        {
            const float x = -2.1f + i * 1.05f, low = 1.25f + 0.15f * rnd( i );
            box( metal, Dark, place( x, 2.34f, 0.0f ), 0.08f, 0.06f, 0.1f );
            for ( int k = 0; k < 7; ++k )
                ball( metal, Iron, x, 2.24f - ( 2.24f - low ) * k / 6.0f, 0.0f,
                      { k % 2 ? 0.035f : 0.015f, 0.06f, k % 2 ? 0.015f : 0.035f }, 0.0f, 5 );
            for ( float s : { -0.1f, 0.1f } )
                arc( metal, Steel, x + s, low - 0.05f, 0.0f, 0.065f, 0.0f, 2.0f * PI, 0.018f );
            for ( float s : { -0.1f, 0.1f } )
                soft( enamel, Gold, place( x + s, 0.006f, 0.12f, s * 1.5f ), 0.05f, 0.005f, 0.13f, 0.004f );
        }
        glow( 0.0f, 2.34f, 0.12f, { 2.3f, 0.012f, 0.01f }, Red );
        light( -1.3f, 2.2f, 0.9f, "white", 2.6f, 4.4f );
        light( 1.3f, 2.2f, 0.9f, "white", 2.6f, 4.4f );
        for ( float s : { -2.75f, 2.75f } ) block( s, 0.0f, 0.25f );
    }
    else if ( name == "glasscell" )
    {
        // Cell nought: a room of glass in the middle of the hall's end, lit from all sides, so that he is never not seen.
        // A cot, a desk, nine years of paper.
        const float W = 3.0f, D = 1.75f, H = 2.65f, Z = 1.95f;
        box( enamel, Night, place( 0.0f, 0.1f, Z ), W + 0.75f, 0.1f, D + 0.18f );
        glow( 0.0f, 0.1f, Z + D + 0.19f, { W + 0.7f, 0.016f, 0.01f }, White );
        box( enamel, Ash, place( 0.0f, 0.23f, Z ), W, 0.04f, D );
        for ( float s : { -1.0f, 1.0f } )
            for ( float t : { -1.0f, 1.0f } )
                box( metal, Steel, place( s * W, H * 0.5f + 0.2f, Z + t * D ), 0.045f, H * 0.5f, 0.045f );
        for ( float t : { -1.0f, 1.0f } )
            for ( float y : { 0.28f, H + 0.2f } ) box( metal, Steel, place( 0.0f, y, Z + t * D ), W, 0.035f, 0.035f );
        for ( float s : { -1.0f, 1.0f } )
            for ( float y : { 0.28f, H + 0.2f } ) box( metal, Steel, place( s * W, y, Z ), 0.035f, 0.035f, D );
        // The panes: only their edges and the streaks of light on them.
        for ( int i = 1; i < 4; ++i )
            box( enamel, { 176, 220, 236, 255 }, place( -W + i * W * 0.5f, H * 0.5f + 0.2f, Z + D ), 0.008f, H * 0.5f,
                 0.012f );
        for ( int i = 0; i < 4; ++i )
            pipe( enamel, { 196, 234, 246, 255 },
                  { { -W + 0.3f + i * 1.5f, 1.0f, Z + D }, { -W + 0.9f + i * 1.5f, 2.4f, Z + D } }, 0.007f );
        for ( float s : { -1.0f, 1.0f } )
        {
            glow( s * W, H + 0.27f, Z, { 0.05f, 0.025f, D * 0.92f }, White );
            soft( metal, Dark, place( s * ( W + 0.5f ), 0.8f, Z + D - 0.1f ), 0.1f, 0.6f, 0.1f, 0.03f );
            glow( s * ( W + 0.5f ), 1.32f, Z + D + 0.02f, { 0.04f, 0.04f, 0.02f }, Red );
        }
        // Within.
        box( metal, Iron, place( -2.0f, 0.62f, Z - 0.9f ), 0.88f, 0.03f, 0.42f );
        soft( cloth, Bone, place( -2.0f, 0.7f, Z - 0.9f ), 0.86f, 0.06f, 0.4f, 0.05f );
        soft( cloth, Blanket, place( -1.7f, 0.78f, Z - 0.88f, 0.05f ), 0.52f, 0.05f, 0.4f, 0.04f );
        soft( enamel, Slate, place( 1.3f, 1.0f, Z - 1.1f ), 0.95f, 0.035f, 0.42f, 0.02f );
        for ( float s : { -0.85f, 0.85f } )
            box( enamel, Slate, place( 1.3f + s, 0.62f, Z - 1.1f ), 0.04f, 0.36f, 0.36f );
        for ( int i = 0; i < 46; ++i )
        {
            const float x = -2.6f + 5.3f * rnd( i ), z = Z - 0.4f + 1.75f * rnd( i + 90 );
            box( enamel, i % 5 ? Paper : Color{ 206, 210, 214, 255 },
                 place( x, 0.276f + 0.003f * ( i % 5 ), z, 6.0f * rnd( i + 160 ) ), 0.11f, 0.002f, 0.15f );
        }
        for ( int k = 0; k < 4; ++k )
            for ( int i = 0; i < 6 + 3 * ( k % 2 ); ++i )
                soft( enamel, i % 3 ? Paper : Slate,
                      place( 0.6f + 0.42f * k, 1.06f + 0.045f * i, Z - 1.15f, 0.3f * ( rnd( k * 9 + i ) - 0.5f ) ),
                      0.14f, 0.02f, 0.18f, 0.01f );
        soft( cloth, Slate, place( 1.2f, 0.62f, Z - 0.35f ), 0.24f, 0.05f, 0.22f, 0.04f );
        cyl( enamel, Slate, 1.2f, 0.27f, Z - 0.35f, 0.05f, 0.34f, 10 );
        cyl( metal, Dark, 2.05f, 1.03f, Z - 1.2f, 0.07f, 0.02f, 14 );
        pipe( metal, Steel, { { 2.05f, 1.04f, Z - 1.2f }, { 2.0f, 1.42f, Z - 1.25f }, { 1.8f, 1.5f, Z - 1.1f } },
              0.015f );
        glow( 1.78f, 1.46f, Z - 1.08f, { 0.07f, 0.025f, 0.07f }, Warm );
        light( 1.3f, 1.8f, Z - 0.4f, "soft", 3.4f, 4.4f );
        light( -1.6f, 2.5f, Z, "white", 3.0f, 5.0f );
        light( 0.0f, 2.2f, Z + D + 1.3f, "white", 3.4f, 6.0f );
        for ( float x : { -2.9f, -1.9f, -0.95f, 0.0f, 0.95f, 1.9f, 2.9f } )
            for ( float z : { Z - 0.8f, Z + 0.8f } ) block( x, z, 0.98f );
    }
    else
        return false;
    return true;
}

}   // namespace spaceopera
