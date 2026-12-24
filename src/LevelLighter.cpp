/**
 * @file LevelLighter.cpp
 * @brief   What the rooms of the lighter Good Hope are known by (sets/lighter.txt): a ship for a crew of five with three
 *          thousand people aboard. The hammocks in its mess, the water that is handed out by the can, the filters of
 *          which one is dead, the telescope over the window in the floor, the containers people live in.
 * @details Built with a piece's frame (LevelPieces.h). Everything is lashed down: the pilot may dodge at any moment.
 * @author  Rene Weller
 */
#include "LevelPieces.h"

namespace spaceopera
{

bool Level::PieceFrame::lighter( const std::string &name, unsigned v )
{
    const Color   Wool[6] = { { 150, 74, 58, 255 },  { 76, 104, 122, 255 },  { 172, 138, 78, 255 },
                              { 92, 112, 84, 255 },  { 132, 104, 124, 255 }, { 176, 166, 146, 255 } };
    const Color   Skin[4] = { { 176, 132, 104, 255 }, { 116, 78, 58, 255 }, { 206, 166, 138, 255 }, { 84, 58, 46, 255 } };
    const Color   Hair[3] = { { 38, 30, 26, 255 }, { 86, 62, 44, 255 }, { 142, 136, 130, 255 } };
    const Color   Can[4] = { { 60, 104, 150, 255 }, { 196, 160, 70, 255 }, { 190, 196, 190, 255 }, { 150, 66, 52, 255 } };
    const Vector4 Lamp = { 4.4f, 3.0f, 1.5f, 0.0f }, Water = { 0.3f, 1.9f, 2.2f, 0.0f };
    MeshBuilder  &metal = m_kit.m_metal, &enamel = m_kit.m_enamel, &cloth = m_kit.m_cloth;
    m_painted = true;

    // Someone asleep under a blanket, the head towards -x (turned by `spin`); a child is smaller.
    auto sleeper = [&]( float x, float y, float z, float spin, unsigned i, float size = 1.0f )
    {
        const Matrix m = place( x, y, z, spin );
        soft( cloth, Wool[( i + m_seed ) % 6], by( m, 0.12f * size, 0.13f * size, 0.0f ), 0.62f * size, 0.13f * size,
              0.23f * size, 0.1f );
        soft( cloth, Wool[( i + m_seed ) % 6], by( m, 0.55f * size, 0.17f * size, 0.0f ), 0.16f * size, 0.15f * size,
              0.17f * size, 0.1f );
        const Vector3 head = Vector3Transform( { -0.66f * size, 0.14f * size, 0.0f }, m );
        enamel.m_color = tone( enamel, Skin[( i * 3 + m_seed ) % 4] );
        enamel.blob( MatrixTranslate( head.x, head.y, head.z ), { 0.12f * size, 0.12f * size, 0.12f * size }, 0.0f,
                     m_seed + i, 7 );
        cloth.m_color = Hair[( i + m_seed ) % 3];
        cloth.blob( MatrixTranslate( head.x - 0.02f, head.y + 0.05f * size, head.z ),
                    { 0.135f * size, 0.1f * size, 0.135f * size }, 0.12f, m_seed + i, 7 );
    };
    // A can for water: its body, its grip, its cap, the band of its family.
    auto can = [&]( float x, float z, float spin, unsigned i )
    {
        const Matrix m = place( x, 0.0f, z, spin );
        soft( enamel, Can[( i * 5 + m_seed ) % 4], by( m, 0.0f, 0.22f, 0.0f ), 0.17f, 0.22f, 0.11f, 0.04f );
        box( metal, Dark, by( m, -0.03f, 0.49f, 0.0f ), 0.09f, 0.018f, 0.02f );
        for ( float s : { -1.0f, 1.0f } ) box( metal, Dark, by( m, -0.03f + s * 0.08f, 0.46f, 0.0f ), 0.015f, 0.03f, 0.02f );
        box( metal, Black, by( m, 0.13f, 0.46f, 0.0f ), 0.03f, 0.03f, 0.03f );
        box( cloth, Wool[( i + 2 ) % 6], by( m, 0.0f, 0.3f, 0.0f ), 0.176f, 0.03f, 0.116f );
    };
    // Bags, a rolled blanket, a case: all somebody could carry.
    auto bundle = [&]( float x, float z, unsigned i )
    {
        const float spin = 3.0f * rnd( i + 300 );
        soft( cloth, Wool[( i + m_seed ) % 6], place( x, 0.2f, z, spin ), 0.3f, 0.2f, 0.2f, 0.12f );
        if ( i % 2 )
            soft( enamel, Color{ 92, 70, 54, 255 }, place( x + 0.42f, 0.24f, z - 0.08f, spin + 0.4f ), 0.3f, 0.24f, 0.1f,
                  0.04f );
        else
        {
            cloth.m_color = Wool[( i + 3 ) % 6];
            cloth.cylinder( lieX( x - 0.3f, 0.52f, z ), 0.12f, 0.6f, 12 );
            for ( float s : { -0.18f, 0.18f } ) cloth.cylinder( lieX( x + s - 0.02f, 0.52f, z ), 0.13f, 0.04f, 12 );
        }
    };

    if ( name == "lt_hammocks" )
    {
        // The mess has seats for six; thirty sleep in it. Three posts, between them hammocks in three storeys.
        for ( float x : { -1.95f, 0.0f, 1.95f } )
        {
            cyl( metal, Steel, x, 0.0f, 0.62f, 0.05f, 2.75f, 10 );
            cyl( metal, Dark, x, 0.0f, 0.62f, 0.13f, 0.05f, 12 );
            pipe( metal, Steel, { { x, 2.7f, 0.62f }, { x, 2.7f, 0.05f } }, 0.035f );
        }
        for ( int bay = 0; bay < 2; ++bay )
            for ( int tier = 0; tier < 3; ++tier )
            {
                const unsigned i = (unsigned)( bay * 3 + tier );
                const float    mid = bay ? 0.98f : -0.98f, y = 0.72f + tier * 0.72f, sag = 0.2f + 0.05f * rnd( i );
                const bool     empty = ( i + v ) % 5 == 4;
                for ( int k = 0; k < 7; ++k )
                {
                    const float t = ( k - 3 ) / 3.0f, x = mid + t * 0.78f;
                    const float dy = -sag * ( 1.0f - t * t );
                    soft( cloth, Wool[( i * 2 + 1 ) % 6], place( x, y + dy, 0.62f + ( empty ? 0.0f : 0.02f ) ), 0.135f,
                          0.025f, empty ? 0.13f : 0.29f, 0.02f );
                    if ( !empty )
                        for ( float s : { -1.0f, 1.0f } )
                            soft( cloth, Wool[( i * 2 + 1 ) % 6], place( x, y + dy + 0.09f, 0.62f + s * 0.29f, 0.0f, s * 0.3f ),
                                  0.135f, 0.1f, 0.02f, 0.02f );
                }
                for ( float s : { -1.0f, 1.0f } )
                    pipe( metal, Dark, { { mid + s * 0.86f, y + 0.02f, 0.62f }, { mid + s * 0.96f, y + 0.09f, 0.62f } }, 0.014f );
                if ( !empty ) sleeper( mid + 0.02f, y - sag * 0.8f, 0.62f, i % 2 ? PI : 0.0f, i, i % 3 == 2 ? 0.74f : 0.92f );
            }
        bundle( -1.4f, 0.55f, 1 );
        bundle( 0.9f, 0.6f, 4 );
        glow( 0.0f, 2.84f, 0.62f, { 0.16f, 0.035f, 0.06f }, Lamp );
        light( 0.0f, 2.6f, 1.3f, "soft", 2.2f, 4.2f );
        for ( float x : { -1.5f, -0.5f, 0.5f, 1.5f } ) block( x, 0.55f, 0.55f );
    }
    else if ( name == "lt_ration" )
    {
        // Two litres a head. The tank, its glass nearly empty, three taps over a grating; people queue by their cans.
        for ( float x : { -1.1f, 1.1f } )
            for ( float z : { -0.95f, -0.15f } ) box( metal, Iron, place( x, 0.42f, z ), 0.07f, 0.42f, 0.07f );
        rod( enamel, { 176, 188, 186, 255 }, 0.0f, 1.42f, -0.55f, 0.68f, 3.0f, 28 );
        for ( float x : { -1.54f, 1.54f } ) rod( metal, Steel, x, 1.42f, -0.55f, 0.6f, 0.12f, 24 );
        for ( float x : { -0.95f, 0.95f } ) rod( metal, Dark, x, 1.42f, -0.55f, 0.705f, 0.1f, 28 );
        rod( enamel, { 58, 110, 146, 255 }, 0.0f, 1.42f, -0.55f, 0.69f, 0.34f, 28 );
        // The glass: a fifth of it is water.
        box( metal, Dark, place( 1.72f, 1.42f, -0.2f ), 0.07f, 0.62f, 0.07f );
        glow( 1.72f, 0.98f, -0.12f, { 0.035f, 0.13f, 0.02f }, Water );
        box( metal, Black, place( 1.72f, 1.55f, -0.12f ), 0.035f, 0.42f, 0.015f );
        for ( int i = 0; i < 3; ++i )
        {
            const float x = -0.7f + i * 0.7f;
            pipe( metal, Steel, { { x, 0.95f, 0.0f }, { x, 0.9f, 0.22f }, { x, 0.72f, 0.26f } }, 0.045f );
            box( enamel, i == 1 ? Color{ 150, 66, 52, 255 } : Color{ 58, 110, 146, 255 }, place( x, 1.0f, 0.18f ), 0.1f, 0.018f,
                 0.03f );
        }
        box( metal, Dark, place( 0.0f, 0.1f, 0.3f ), 1.2f, 0.1f, 0.22f );
        for ( int i = 0; i < 11; ++i ) box( metal, Steel, place( -1.1f + i * 0.22f, 0.205f, 0.3f ), 0.03f, 0.008f, 0.2f );
        glow( -0.7f, 0.215f, 0.32f, { 0.12f, 0.004f, 0.05f }, Water );
        // The board: who had theirs today.
        for ( float x : { -2.5f, -1.7f } ) cyl( metal, Iron, x, 0.0f, 0.35f, 0.035f, 1.75f, 8 );
        box( metal, Dark, place( -2.1f, 1.35f, 0.35f, 0.0f, -0.15f ), 0.52f, 0.42f, 0.03f );
        show( "rationen", place( -2.1f, 1.35f, 0.35f, 0.0f, -0.15f ), 0.0f, 0.48f, 0.38f, 0.036f, false );
        // The queue: cans in a line that bends round.
        for ( int i = 0; i < 13; ++i )
        {
            const float t = (float)i, x = i < 6 ? 0.9f - t * 0.42f : -1.62f + ( t - 6 ) * 0.42f, z = i < 6 ? 0.95f : 1.5f;
            can( x + 0.06f * ( rnd( i ) - 0.5f ), z + 0.08f * ( rnd( i + 20 ) - 0.5f ), 0.5f * ( rnd( i + 40 ) - 0.5f ),
                 (unsigned)i );
        }
        can( -0.7f, 0.42f, 0.0f, 3 );
        light( 0.0f, 2.7f, 1.0f, "white", 3.4f, 5.5f );
        light( -0.7f, 0.9f, 0.7f, "cold", 0.9f, 2.4f );
        for ( float x : { -1.0f, 0.0f, 1.0f } ) block( x, -0.45f, 0.72f );
        block( -2.1f, 0.35f, 0.42f );
        for ( float x : { -1.2f, -0.3f, 0.6f } ) block( x, 1.2f, 0.42f );
    }
    else if ( name == "lt_filter" )
    {
        // The water treatment: four glass columns, water rising in three of them; the fourth is dark and has its lid off.
        box( metal, Dark, place( 0.0f, 0.16f, 0.62f ), 1.85f, 0.16f, 0.46f );
        for ( int i = 0; i < 4; ++i )
        {
            const float x = -1.35f + i * 0.9f;
            const bool  dead = i == (int)( v % 4 );
            cyl( metal, Steel, x, 0.32f, 0.62f, 0.33f, 0.12f, 22 );
            cyl( metal, Iron, x, dead ? 0.44f : 2.16f, 0.62f, 0.33f, dead ? 0.03f : 0.16f, 22 );
            if ( dead )
            {
                cyl( metal, Iron, x + 0.16f, 0.36f, 1.12f, 0.33f, 0.09f, 22 );
                for ( int k = 0; k < 6; ++k )
                    cyl( metal, Dark, x + 0.27f * cosf( k * PI / 3 ), 0.44f, 0.62f + 0.27f * sinf( k * PI / 3 ), 0.02f, 1.72f, 6 );
                box( cloth, Color{ 206, 104, 44, 255 }, place( x, 1.35f, 0.93f, 0.0f, 0.0f ), 0.3f, 0.045f, 0.008f );
                continue;
            }
            column( x, 1.3f, 0.62f, 0.21f, 0.84f, { 0.16f, 0.9f, 1.0f, 0.0f } );
            for ( int k = 0; k < 9; ++k )
                glow( x + 0.3f * ( rnd( k + i * 10 ) - 0.5f ), 0.6f + 1.45f * rnd( k + i * 10 + 50 ), 0.84f,
                      { 0.02f, 0.02f, 0.02f }, { 1.2f, 3.4f, 3.6f, 0.0f } );
            for ( float y : { 0.86f, 1.32f, 1.78f } ) cyl( metal, Steel, x, y, 0.62f, 0.3f, 0.03f, 22 );
        }
        pipe( metal, Iron, { { -1.35f, 2.3f, 0.62f }, { -1.35f, 2.55f, 0.62f }, { 1.35f, 2.55f, 0.62f }, { 1.35f, 2.3f, 0.62f } }, 0.07f );
        pipe( enamel, { 58, 110, 146, 255 }, { { 1.8f, 0.3f, 0.3f }, { 1.8f, 2.8f, 0.3f }, { 1.8f, 2.8f, 0.0f } }, 0.09f );
        gauge( 0.45f, 2.55f, 0.75f, 0.17f, -0.55f, true );
        light( 0.0f, 1.6f, 1.5f, "teal", 2.4f, 4.5f );
        for ( float x : { -1.35f, -0.45f, 0.45f, 1.35f } ) block( x, 0.62f, 0.5f );
    }
    else if ( name == "lt_scope" )
    {
        // The dome's telescope, bolted to the rim of its window and pointed down at the star; a mat for those who wait.
        cyl( metal, Dark, 0.0f, 0.0f, 0.0f, 0.34f, 0.08f, 22 );
        cyl( metal, Iron, 0.0f, 0.08f, 0.0f, 0.09f, 1.05f, 14 );
        hoop( metal, Steel, 0.0f, 1.24f, 0.0f, 0.22f, PI, 2.0f * PI, 0.035f );
        const Color Brass = { 188, 146, 74, 255 };
        pipe( enamel, Brass, { { -0.55f, 1.74f, 0.0f }, { 0.1f, 1.2f, 0.0f } }, 0.075f );
        pipe( enamel, Hull, { { 0.02f, 1.27f, 0.0f }, { 0.75f, 0.66f, 0.0f } }, 0.12f );
        pipe( metal, Dark, { { 0.68f, 0.72f, 0.0f }, { 0.84f, 0.585f, 0.0f } }, 0.145f );
        pipe( metal, Black, { { -0.52f, 1.72f, 0.0f }, { -0.66f, 1.83f, 0.0f } }, 0.055f );
        glow( 0.88f, 0.55f, 0.0f, { 0.03f, 0.05f, 0.05f }, { 3.4f, 0.9f, 0.3f, 0.0f } );
        soft( cloth, Wool[1], place( -0.75f, 0.03f, 0.75f, 0.3f ), 0.62f, 0.03f, 0.36f, 0.02f );
        soft( cloth, Wool[2], place( -1.1f, 0.1f, 0.6f, 0.3f ), 0.2f, 0.08f, 0.24f, 0.06f );
        light( 0.6f, 0.7f, 0.3f, "red", 1.0f, 2.6f );
        block( 0.0f, 0.0f, 0.38f );
    }
    else if ( name == "lt_chain" )
    {
        // Beside the window: which of the lights down there is which ship. Someone has written the names beside them.
        box( metal, Dark, place( 0.0f, 1.55f, 0.07f ), 1.72f, 0.66f, 0.06f );
        show( "kette", place( 0.0f, 1.55f, 0.07f ), 0.0f, 1.64f, 0.58f, 0.066f, false );
        rod( metal, Steel, 0.0f, 0.95f, 0.36f, 0.035f, 3.4f, 10 );
        for ( float x : { -1.5f, 0.0f, 1.5f } ) pipe( metal, Steel, { { x, 0.95f, 0.36f }, { x, 0.95f, 0.02f } }, 0.03f );
        light( 0.0f, 1.7f, 1.0f, "cold", 1.4f, 3.4f );
    }
    else if ( name == "lt_home" )
    {
        // A freight container, its doors swung open, its roof off for the air: bunks in three storeys along both ends, a
        // table, a lamp, washing on a line. Fifty people to one of these.
        const float W = 2.8f, D = 2.3f, H = 2.45f;
        const Color Paint[4] = { { 150, 78, 54, 255 }, { 62, 98, 118, 255 }, { 170, 136, 66, 255 }, { 84, 108, 88, 255 } };
        const Color k = Paint[( v + m_seed ) % 4];
        box( metal, Iron, place( 0.0f, 0.05f, D * 0.5f ), W, 0.05f, D * 0.5f );
        box( enamel, k, place( 0.0f, H * 0.5f, 0.05f ), W, H * 0.5f, 0.05f );
        for ( int i = 0; i < 14; ++i ) box( enamel, k, place( -W + 0.2f + i * 0.4f, H * 0.5f, 0.11f ), 0.09f, H * 0.5f, 0.03f );
        for ( float s : { -1.0f, 1.0f } )
        {
            box( enamel, k, place( s * W, H * 0.5f, D * 0.5f ), 0.05f, H * 0.5f, D * 0.5f );
            for ( int i = 0; i < 5; ++i ) box( enamel, k, place( s * ( W + 0.06f ), H * 0.5f, 0.25f + i * 0.45f ), 0.03f, H * 0.5f, 0.1f );
            box( metal, Steel, place( s * W, H * 0.5f, D ), 0.08f, H * 0.5f, 0.08f );
            box( metal, Steel, place( s * W, H, D * 0.5f ), 0.08f, 0.06f, D * 0.5f );
            // The door leaf, swung right round against the container's end.
            const Matrix leaf = place( s * ( W + 0.3f ), H * 0.5f, D + 0.5f, s * 1.15f );
            box( enamel, k, leaf, 0.6f, H * 0.48f, 0.04f );
            for ( float y : { -0.7f, 0.0f, 0.7f } ) box( metal, Dark, by( leaf, 0.0f, y, 0.06f ), 0.56f, 0.03f, 0.02f );
            box( metal, Steel, by( leaf, -0.2f, 0.0f, 0.08f ), 0.025f, H * 0.44f, 0.025f );
        }
        box( metal, Steel, place( 0.0f, H, 0.05f ), W, 0.06f, 0.08f );
        box( metal, Steel, place( 0.0f, H, D ), W, 0.06f, 0.08f );
        // The number of the container and of the people in it.
        box( enamel, { 214, 208, 190, 255 }, place( 0.0f, H + 0.02f, D + 0.09f ), 0.8f, 0.15f, 0.012f );
        box( metal, Black, place( -0.42f, H + 0.02f, D + 0.105f ), 0.2f, 0.07f, 0.004f );
        for ( int i = 0; i < 5; ++i ) box( metal, Black, place( 0.12f + i * 0.13f, H + 0.02f, D + 0.105f ), 0.03f, 0.09f, 0.004f );
        // The bunks.
        for ( float s : { -1.0f, 1.0f } )
            for ( int tier = 0; tier < 3; ++tier )
            {
                const float    y = 0.42f + tier * 0.72f, x = s * ( W - 0.9f );
                const unsigned i = (unsigned)( tier * 2 + ( s > 0 ) );
                soft( metal, Iron, place( x, y, 0.62f ), 0.82f, 0.03f, 0.36f, 0.015f );
                soft( cloth, Wool[( i + v + 4 ) % 6], place( x, y + 0.06f, 0.62f ), 0.8f, 0.045f, 0.34f, 0.03f );
                if ( ( i + v ) % 3 != 0 )
                    sleeper( x + 0.02f, y + 0.09f, 0.62f, s > 0 ? PI : 0.0f, i + v, ( i + v ) % 4 == 1 ? 0.7f : 0.95f );
                else
                    soft( cloth, Wool[( i + 1 ) % 6], place( x + s * 0.45f, y + 0.16f, 0.62f ), 0.24f, 0.08f, 0.26f, 0.06f );
            }
        for ( float x : { -W + 0.12f, -W + 1.72f, W - 1.72f, W - 0.12f } )
            box( metal, Steel, place( x, 1.05f, 0.97f ), 0.03f, 1.05f, 0.03f );
        // The middle: a crate for a table, cups, a drawing on the wall, the lamp.
        soft( m_kit.m_box, { 168, 150, 120, 255 }, place( 0.0f, 0.36f, 0.75f ), 0.42f, 0.26f, 0.32f, 0.03f );
        for ( int i = 0; i < 4; ++i )
            cyl( enamel, Can[( i + v ) % 4], -0.24f + i * 0.16f, 0.62f, 0.66f + 0.18f * rnd( i ), 0.045f, 0.09f, 10 );
        show( "kinderbild4", place( 0.35f, 1.55f, 0.15f ), 0.0f, 0.3f, 0.22f, 0.012f, false );
        glow( 0.0f, 2.16f, 0.9f, { 0.09f, 0.07f, 0.09f }, Lamp );
        pipe( metal, Dark, { { 0.0f, 2.23f, 0.9f }, { 0.0f, H, 0.9f } }, 0.012f );
        // Washing across the open front.
        pipe( metal, Dark, { { -W, 2.2f, D - 0.1f }, { 0.0f, 2.08f, D - 0.1f }, { W, 2.2f, D - 0.1f } }, 0.012f );
        for ( int i = 0; i < 4; ++i )
        {
            const float x = ( v % 2 ? 0.5f : -2.2f ) + i * 0.5f, len = 0.18f + 0.14f * rnd( i + 9 );
            soft( cloth, Wool[( i * 2 + v ) % 6], place( x, 2.08f - len, D - 0.1f, 0.0f, 0.08f ), 0.17f, len, 0.012f, 0.01f );
        }
        bundle( -0.9f, 1.75f, 2 + v );
        bundle( 1.1f, 1.8f, 5 + v );
        light( 0.0f, 2.0f, 1.5f, "soft", 3.2f, 5.0f );
        for ( float x : { -2.2f, -1.1f, 0.0f, 1.1f, 2.2f } ) block( x, 0.8f, 0.75f );
        for ( float s : { -1.0f, 1.0f } ) block( s * W, 1.9f, 0.45f );
    }
    else if ( name == "lt_bundles" )
    {
        // What people carried aboard, along a wall.
        for ( int i = 0; i < 3; ++i ) bundle( -0.75f + i * 0.72f, 0.42f, (unsigned)i + v );
        can( 0.86f, 0.75f, 0.4f, v );
        block( -0.4f, 0.4f, 0.4f );
        block( 0.5f, 0.4f, 0.4f );
    }
    else if ( name == "lt_drawings" )
    {
        // Forty-two days: children have drawn on the bulkhead, someone has counted.
        for ( int i = 0; i < 3; ++i )
        {
            const Matrix m = place( -0.62f + i * 0.62f, 1.15f + 0.14f * rnd( i ), 0.03f );
            box( cloth, { 224, 218, 200, 255 }, by( m, 0.0f, 0.0f, 0.0f, 0.2f * ( rnd( i + 5 ) - 0.5f ) ), 0.26f, 0.2f, 0.006f );
            show( "kinderbild4", m, 0.0f, 0.23f, 0.17f, 0.012f, false );
        }
        show( "tage42", place( 0.0f, 1.75f, 0.03f ), 0.0f, 0.8f, 0.16f, 0.012f, false );
    }
    else
        return false;
    return true;
}

}   // namespace spaceopera
