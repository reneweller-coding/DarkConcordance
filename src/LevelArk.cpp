/**
 * @file LevelArk.cpp
 * @brief   What the rooms of the ark are known by (sets/ark.txt): a colony ship seven hundred years on its way. The
 *          sleepers in their capsules, the cold that keeps them, the bench where they are to be woken; the things they
 *          took along for a world that is no longer there; the watch's wall; the way the raiders cut themselves.
 * @details Built with a piece's frame (LevelPieces.h); the pictures on the boards come from tools/make_screens.py.
 * @author  Rene Weller
 */
#include "LevelPieces.h"

namespace spaceopera
{

bool Level::PieceFrame::ark( const std::string &name, unsigned v )
{
    const Color   Ivory = { 222, 216, 198, 255 }, Old = { 188, 180, 158, 255 }, Rime = { 214, 230, 238, 255 },
                  Glass = { 58, 104, 142, 255 }, Night = { 30, 40, 54, 255 }, Brass = { 200, 160, 84, 255 },
                  Shell = { 196, 196, 186, 255 }, Slate = { 62, 72, 82, 255 }, Leaf = { 104, 178, 78, 255 },
                  Sand = { 214, 186, 132, 255 }, Rust = { 190, 92, 44, 255 }, Skin = { 196, 156, 126, 255 },
                  Fur = { 142, 104, 68, 255 };
    const Vector4 Blue = { 0.5f, 1.9f, 3.8f, 0.0f }, Warm = { 5.2f, 3.2f, 1.5f, 0.0f },
                  Melt = { 7.0f, 2.6f, 0.5f, 0.0f }, Bright = { 5.6f, 6.0f, 6.4f, 0.0f };
    MeshBuilder  &metal = m_kit.m_metal, &enamel = m_kit.m_enamel, &cloth = m_kit.m_cloth, &rock = m_kit.m_rock;

    m_painted = true;
    if ( name == "sleepers" )
    {
        // Capsules standing in the wall, a sleeper in each; one has been dark for a long time.
        const int dead = (int)( v % 5u );
        box( metal, Dark, place( 0.0f, 1.3f, 0.08f ), 1.98f, 1.3f, 0.08f );
        for ( int i = 0; i < 4; ++i )
        {
            const float  x = -1.47f + i * 0.98f;
            const Matrix m = place( x, 1.2f, 0.42f, 0.0f, -0.1f );
            auto         on = [&]( float px, float py, float pz )
            { return MatrixMultiply( MatrixTranslate( px, py, pz ), m ); };
            soft( enamel, Ivory, m, 0.42f, 1.08f, 0.24f, 0.2f );
            soft( enamel, i == dead ? Night : Glass, on( 0.0f, 0.08f, 0.17f ), 0.3f, 0.84f, 0.12f, 0.12f );
            const Color sleeper = i == dead ? Color{ 40, 48, 58, 255 } : Color{ 134, 172, 196, 255 };
            soft( enamel, sleeper, on( 0.0f, -0.02f, 0.245f ), 0.17f, 0.46f, 0.07f, 0.07f );
            enamel.blob( on( 0.0f, 0.6f, 0.26f ), { 0.1f, 0.13f, 0.08f }, 0.0f, m_seed, 8 );
            box( metal, Iron, on( 0.0f, -0.92f, 0.24f ), 0.2f, 0.08f, 0.02f );
            const Vector3 lamp = Vector3Transform( { 0.0f, 0.0f, 0.0f }, on( 0.0f, -0.92f, 0.27f ) );
            m_kit.m_glows.push_back( { lamp, { 0.09f, 0.03f, 0.09f }, i == dead ? Red : Blue } );
            pipe( metal, Iron, { { x, 2.2f, 0.3f }, { x, 2.62f, 0.26f } }, 0.05f );
            ball( cloth, Rime, x + 0.3f * ( rnd( i ) - 0.5f ), 0.05f, 0.62f, { 0.4f, 0.07f, 0.2f }, 0.4f );
            if ( i != dead ) glow( x, 2.24f, 0.5f, { 0.2f, 0.02f, 0.03f }, Blue );
        }
        pipe( metal, Steel, { { -1.95f, 2.64f, 0.26f }, { 1.95f, 2.64f, 0.26f } }, 0.09f );
        light( 0.0f, 1.7f, 1.3f, "cold", 2.4f, 4.4f );
        for ( float x : { -1.5f, -0.5f, 0.5f, 1.5f } ) block( x, 0.35f, 0.5f );
    }
    else if ( name == "chiller" )
    {
        // What keeps eighty thousand asleep: two lying tanks white with rime, the compressor's wheel between them.
        box( metal, Dark, place( 0.0f, 0.06f, 0.0f ), 2.9f, 0.06f, 1.75f );
        for ( float s : { -1.0f, 1.0f } )
        {
            enamel.m_color = tone( enamel, Rime );
            enamel.cylinder( lieX( -2.5f, 0.98f, s * 0.98f ), 0.62f, 4.0f, 30 );
            ball( enamel, Rime, -2.5f, 0.98f, s * 0.98f, { 0.3f, 0.62f, 0.62f }, 0.0f, 12 );
            ball( enamel, Rime, 1.5f, 0.98f, s * 0.98f, { 0.3f, 0.62f, 0.62f }, 0.0f, 12 );
            for ( float x : { -2.0f, -0.5f, 1.0f } )
            {
                metal.m_color = Iron;
                metal.cylinder( lieX( x - 0.05f, 0.98f, s * 0.98f ), 0.66f, 0.1f, 30 );
                box( metal, Dark, place( x, 0.25f, s * 0.98f ), 0.12f, 0.2f, 0.5f );
                for ( int i = 0; i < 3; ++i )
                    ball( cloth, Rime, x + 0.2f + 0.36f * i, 0.42f - 0.1f * rnd( i + (int)( x * 3 + 9 ) ),
                          s * 0.98f + 0.2f, { 0.05f, 0.2f, 0.05f }, 0.2f, 5 );
            }
            enamel.m_color = tone( enamel, Color{ 72, 134, 176, 255 } );
            enamel.cylinder( lieX( 0.2f, 0.98f, s * 0.98f ), 0.632f, 0.28f, 30 );
            pipe( metal, Steel, { { -1.2f, 1.6f, s * 0.98f }, { -1.2f, 2.0f, s * 0.8f }, { -1.2f, 2.1f, 0.0f } },
                  0.08f );
        }
        pipe( metal, Steel, { { -1.2f, 2.1f, 0.0f }, { 1.4f, 2.1f, 0.0f }, { 2.2f, 1.7f, 0.0f } }, 0.1f );
        for ( int i = 0; i < 5; ++i )
            ball( cloth, Rime, -2.2f + 1.1f * i, 0.13f, 0.1f * ( i % 2 ), { 0.5f, 0.06f, 0.3f }, 0.4f );
        soft( metal, Dark, place( 2.35f, 0.75f, 0.0f ), 0.42f, 0.7f, 0.55f, 0.08f );
        drum( enamel, Orange, 2.35f, 1.0f, 0.62f, 0.44f, 0.1f );
        for ( int i = 0; i < 6; ++i )
            box( enamel, Ivory,
                 MatrixMultiply( MatrixMultiply( MatrixTranslate( 0.0f, 0.22f, 0.0f ), MatrixRotateZ( i * PI / 3.0f ) ),
                                 place( 2.35f, 1.0f, 0.735f ) ),
                 0.05f, 0.16f, 0.012f );
        show( "b2", place( -0.5f, 1.02f, 1.62f, 0.0f, -0.2f ), 0.0f, 0.3f, 0.19f, 0.03f, false );
        glow( 0.0f, 0.16f, 1.6f, { 2.6f, 0.02f, 0.02f }, Blue );
        light( -1.0f, 2.4f, 0.0f, "cold", 3.4f, 6.0f );
        light( 1.8f, 1.8f, 1.5f, "white", 2.0f, 4.0f );
        for ( float x : { -2.3f, -1.2f, 0.0f, 1.2f, 2.3f } )
            for ( float z : { -0.9f, 0.9f } ) block( x, z, 0.72f );
    }
    else if ( name == "thaw" )
    {
        // Where they are to wake: a capsule laid open under a ring of warm lamps, a blanket, somebody's slippers.
        cyl( enamel, Old, 0.0f, 0.0f, 0.0f, 1.75f, 0.1f, 40 );
        cyl( enamel, Ivory, 0.0f, 0.1f, 0.0f, 1.5f, 0.05f, 40 );
        const Matrix m = place( 0.0f, 0.82f, 0.0f, 0.0f, 0.26f );
        auto         on = [&]( float x, float y, float z ) { return MatrixMultiply( MatrixTranslate( x, y, z ), m ); };
        box( metal, Iron, place( 0.0f, 0.42f, -0.2f ), 0.18f, 0.3f, 0.5f );
        soft( enamel, Ivory, m, 0.52f, 0.17f, 1.12f, 0.14f );
        soft( cloth, { 226, 230, 232, 255 }, on( 0.0f, 0.16f, 0.0f ), 0.4f, 0.06f, 0.98f, 0.05f );
        soft( cloth, { 240, 240, 236, 255 }, on( 0.0f, 0.25f, -0.76f ), 0.3f, 0.07f, 0.17f, 0.06f );
        soft( cloth, Orange, on( 0.05f, 0.24f, 0.42f ), 0.43f, 0.06f, 0.5f, 0.06f );
        // Its lid beside it, on its hinges.
        const Matrix lid = MatrixMultiply( MatrixRotateZ( 0.5f ), place( -0.98f, 1.42f, -0.1f, 0.0f, 0.26f ) );
        soft( enamel, Glass, lid, 0.09f, 0.52f, 1.05f, 0.08f );
        box( enamel, Ivory, MatrixMultiply( MatrixTranslate( 0.0f, -0.5f, 0.0f ), lid ), 0.1f, 0.05f, 1.08f );
        // The lamps.
        pipe( metal, Steel, { { 1.35f, 0.1f, -0.9f }, { 1.35f, 2.3f, -0.9f }, { 0.75f, 2.62f, -0.5f } }, 0.05f );
        arc( enamel, Ivory, 0.0f, 2.6f, 0.0f, 0.92f, 0.0f, 2.0f * PI, 0.08f );
        for ( int i = 0; i < 8; ++i )
            glow( 0.92f * cosf( i * PI / 4.0f ), 2.52f, 0.92f * sinf( i * PI / 4.0f ), { 0.1f, 0.03f, 0.1f }, Warm );
        light( 0.0f, 2.3f, 0.1f, "fire", 5.5f, 5.0f );
        light( 0.0f, 1.8f, 1.6f, "soft", 2.4f, 4.5f );
        // A drip, a trolley with towels, the slippers.
        pipe( metal, Steel, { { 0.95f, 0.1f, 0.6f }, { 0.95f, 2.0f, 0.6f }, { 0.78f, 2.0f, 0.6f } }, 0.02f );
        soft( enamel, { 176, 214, 226, 255 }, place( 0.78f, 1.82f, 0.6f ), 0.09f, 0.14f, 0.04f, 0.03f );
        for ( int i = 0; i < 4; ++i )
            soft( cloth, i % 2 ? Color{ 224, 214, 190, 255 } : Color{ 150, 190, 200, 255 },
                  place( -1.2f, 0.2f + i * 0.09f, 1.05f, 0.5f ), 0.26f, 0.045f, 0.19f, 0.03f );
        for ( float s : { -0.08f, 0.08f } )
            soft( cloth, Rust, place( 0.35f + s, 0.19f, 1.32f, 0.15f ), 0.055f, 0.035f, 0.14f, 0.03f );
        show( "med", place( 1.25f, 1.55f, -0.62f, -0.5f, -0.25f ), 0.0f, 0.36f, 0.24f, 0.02f, false );
        block( 0.0f, -0.5f, 0.75f );
        block( 0.0f, 0.45f, 0.75f );
        block( -0.95f, 0.0f, 0.5f );
        block( 1.2f, -0.7f, 0.4f );
    }
    else if ( name == "kinder" )
    {
        // Four hundred and ten were under twelve: their capsules stand round a painted sun, the planets hang over it.
        const Color paint[6] = { { 230, 128, 92, 255 },  { 236, 196, 92, 255 },  { 132, 190, 112, 255 },
                                 { 112, 180, 204, 255 }, { 168, 140, 206, 255 }, { 232, 156, 176, 255 } };
        cyl( enamel, { 74, 116, 132, 255 }, 0.0f, 0.0f, 0.0f, 1.95f, 0.03f, 48 );
        cyl( enamel, { 240, 196, 88, 255 }, 0.0f, 0.03f, 0.0f, 0.62f, 0.012f, 36 );
        for ( int i = 0; i < 12; ++i )
        {
            const float a = i * PI / 6.0f;
            box( enamel, { 240, 196, 88, 255 }, place( 0.8f * sinf( a ), 0.036f, 0.8f * cosf( a ), a ), 0.05f, 0.006f,
                 0.12f );
        }
        for ( int i = 0; i < 6; ++i )
        {
            const float  a = i * PI / 3.0f + 0.52f, x = 1.42f * sinf( a ), z = 1.42f * cosf( a );
            const Matrix m = place( x, 0.52f, z, a, -0.42f );
            auto         on = [&]( float px, float py, float pz )
            { return MatrixMultiply( MatrixTranslate( px, py, pz ), m ); };
            soft( enamel, paint[i], m, 0.29f, 0.56f, 0.19f, 0.16f );
            soft( enamel, Glass, on( 0.0f, 0.06f, 0.13f ), 0.2f, 0.4f, 0.1f, 0.09f );
            soft( enamel, { 170, 204, 220, 255 }, on( 0.0f, -0.03f, 0.2f ), 0.1f, 0.22f, 0.05f, 0.05f );
            enamel.blob( on( 0.0f, 0.28f, 0.21f ), { 0.075f, 0.09f, 0.05f }, 0.0f, m_seed, 7 );
            glow( 1.15f * sinf( a ), 0.08f, 1.15f * cosf( a ), { 0.05f, 0.025f, 0.05f }, i == 4 ? Red : Blue );
            block( x, z, 0.4f );
        }
        pipe( metal, Steel, { { 0.0f, 0.04f, 0.0f }, { 0.0f, 2.25f, 0.0f } }, 0.035f );
        ball( enamel, { 246, 202, 84, 255 }, 0.0f, 2.3f, 0.0f, { 0.24f, 0.24f, 0.24f }, 0.0f, 12 );
        for ( int i = 0; i < 5; ++i )
        {
            const float a = i * 1.256f + 0.3f, r = 0.65f + 0.17f * i, y = 2.14f - 0.05f * i;
            pipe( metal, Steel, { { 0.0f, y, 0.0f }, { r * cosf( a ), y, r * sinf( a ) } }, 0.012f );
            pipe( metal, Steel, { { r * cosf( a ), y, r * sinf( a ) }, { r * cosf( a ), y - 0.3f, r * sinf( a ) } },
                  0.008f );
            const float q = 0.09f + 0.025f * ( i % 3 );
            ball( enamel, paint[( i * 2 + 2 ) % 6], r * cosf( a ), y - 0.36f, r * sinf( a ), { q, q, q }, 0.0f, 10 );
        }
        // Somebody's bear waits as well.
        ball( cloth, Fur, 0.42f, 0.16f, 0.34f, { 0.11f, 0.13f, 0.1f } );
        ball( cloth, Fur, 0.42f, 0.35f, 0.35f, { 0.085f, 0.08f, 0.08f } );
        for ( float s : { -0.07f, 0.07f } ) ball( cloth, Fur, 0.42f + s, 0.43f, 0.34f, { 0.03f, 0.03f, 0.02f } );
        light( 0.0f, 2.0f, 0.4f, "soft", 4.0f, 5.0f );
        block( 0.0f, 0.0f, 0.25f );
    }
    else if ( name == "crawler" )
    {
        // The settlers' crawler, lashed down since the day they left: it has not driven a metre.
        soft( enamel, Orange, place( 0.0f, 1.0f, -0.1f ), 1.02f, 0.3f, 2.4f, 0.12f );
        box( metal, Dark, place( 0.0f, 0.66f, -0.1f ), 0.8f, 0.1f, 2.2f );
        soft( enamel, Ivory, place( 0.0f, 1.72f, 1.25f ), 0.92f, 0.52f, 0.85f, 0.16f );
        soft( enamel, Night, place( 0.0f, 1.82f, 1.86f, 0.0f, -0.28f ), 0.78f, 0.3f, 0.28f, 0.08f );
        for ( float s : { -1.0f, 1.0f } )
        {
            soft( enamel, Night, place( s * 0.9f, 1.84f, 1.2f ), 0.05f, 0.24f, 0.5f, 0.04f );
            for ( float z : { -1.75f, -0.1f, 1.55f } )
            {
                metal.m_color = Black;
                metal.cylinder( lieX( s * 1.18f - 0.19f, 0.52f, z ), 0.52f, 0.38f, 26 );
                enamel.m_color = tone( enamel, Old );
                enamel.cylinder( lieX( s * 1.18f - 0.21f, 0.52f, z ), 0.27f, 0.42f, 18 );
                for ( int i = 0; i < 10; ++i )
                {
                    const float a = i * PI / 5.0f;
                    box( metal, Dark, place( s * 1.18f, 0.52f + 0.52f * cosf( a ), z + 0.52f * sinf( a ), 0.0f, a ),
                         0.185f, 0.03f, 0.05f );
                }
            }
            pipe( metal, Steel, { { s * 1.75f, 0.03f, -2.5f }, { s * 0.95f, 1.24f, -1.9f } }, 0.035f );
            pipe( metal, Steel, { { s * 1.75f, 0.03f, 2.6f }, { s * 0.95f, 1.24f, 2.1f } }, 0.035f );
            for ( float z : { -2.5f, 2.6f } )
                box( m_kit.m_hazard, WHITE, place( s * 1.75f, 0.05f, z ), 0.16f, 0.05f, 0.16f );
            glow( s * 0.66f, 1.12f, 2.32f, { 0.14f, 0.07f, 0.03f }, Warm );
            pipe( metal, Iron, { { s * 0.8f, 2.24f, 0.6f }, { s * 0.8f, 2.42f, 1.0f }, { s * 0.8f, 2.24f, 1.8f } },
                  0.03f );
        }
        // Its bed: a folded house, canisters, a tree in a sack.
        for ( int i = 0; i < 4; ++i )
            box( enamel, i % 2 ? Ivory : Color{ 122, 152, 160, 255 }, place( -0.1f, 1.38f + 0.11f * i, -1.25f ), 0.78f,
                 0.05f, 1.0f );
        for ( float z : { -1.9f, -0.6f } ) box( cloth, Slate, place( -0.1f, 1.8f, z ), 0.8f, 0.015f, 0.05f );
        for ( int i = 0; i < 3; ++i )
            cyl( enamel, i == 1 ? Rust : Leaf, 0.86f, 1.3f, -2.0f + 0.4f * i, 0.15f, 0.5f, 14 );
        light( 0.0f, 1.3f, 3.1f, "soft", 3.0f, 4.6f );
        light( 0.0f, 3.0f, -0.6f, "key", 3.4f, 6.0f );
        for ( float z : { -2.0f, -1.0f, 0.0f, 1.0f, 1.9f } ) block( 0.0f, z, 1.3f );
    }
    else if ( name == "settlergear" )
    {
        // Spades, saws, hoes for a field nobody has dug; the tents rolled up above them.
        box( enamel, Old, place( 0.0f, 1.32f, 0.05f ), 1.95f, 1.05f, 0.04f );
        for ( float y : { 0.72f, 1.72f } ) box( enamel, Slate, place( 0.0f, y, 0.12f ), 1.9f, 0.035f, 0.04f );
        for ( int i = 0; i < 9; ++i )
        {
            const float x = -1.68f + i * 0.42f;
            pipe( enamel, i % 2 ? Orange : Slate, { { x, 0.62f, 0.2f }, { x, 1.9f, 0.18f } }, 0.022f );
            switch ( ( i + v ) % 3u )
            {
            case 0: soft( metal, Steel, place( x, 0.45f, 0.21f ), 0.12f, 0.2f, 0.02f, 0.02f ); break;
            case 1: box( metal, Iron, place( x, 0.42f, 0.25f, 0.0f, 0.4f ), 0.16f, 0.03f, 0.12f ); break;
            default:
                for ( int k = -1; k <= 1; ++k )
                    pipe( metal, Steel, { { x + k * 0.07f, 0.62f, 0.21f }, { x + k * 0.07f, 0.3f, 0.24f } }, 0.012f );
                break;
            }
        }
        box( metal, Iron, place( 0.0f, 2.4f, 0.32f ), 1.95f, 0.025f, 0.3f );
        for ( int i = 0; i < 6; ++i )
        {
            cloth.m_color = i % 3 == 0 ? Rust : ( i % 3 == 1 ? Color{ 98, 128, 92, 255 } : Sand );
            cloth.cylinder( lieX( -1.85f + i * 0.62f, 2.58f, 0.32f ), 0.16f, 0.54f, 14 );
        }
        light( 0.0f, 2.2f, 1.2f, "soft", 2.2f, 4.0f );
        for ( float x : { -1.4f, -0.5f, 0.5f, 1.4f } ) block( x, 0.1f, 0.4f );
    }
    else if ( name == "seedbank" )
    {
        // The seeds: a round chest of drawers with a green light in its heart, one shoot under glass on top of it.
        cyl( enamel, Old, 0.0f, 0.0f, 0.0f, 1.7f, 0.1f, 40 );
        for ( int i = 0; i < 12; ++i )
        {
            const float  a = i * PI / 6.0f;
            const Matrix m = place( 1.12f * sinf( a ), 0.72f, 1.12f * cosf( a ), a );
            box( enamel, Ivory, m, 0.28f, 0.62f, 0.12f );
            for ( int k = 0; k < 5; ++k )
            {
                auto on = [&]( float x, float y, float z ) { return MatrixMultiply( MatrixTranslate( x, y, z ), m ); };
                box( enamel, Color{ 140, 168, 128, 255 }, on( 0.0f, -0.48f + k * 0.24f, 0.125f ), 0.25f, 0.1f, 0.012f );
                box( metal, Brass, on( 0.0f, -0.48f + k * 0.24f, 0.15f ), 0.07f, 0.012f, 0.012f );
            }
        }
        cyl( enamel, Ivory, 0.0f, 1.34f, 0.0f, 1.3f, 0.06f, 40 );
        column( 0.0f, 1.48f, 0.0f, 0.62f, 0.08f, { 0.7f, 3.6f, 0.8f, 0.0f } );
        cyl( enamel, Old, 0.0f, 1.56f, 0.0f, 0.68f, 0.06f, 32 );
        ball( rock, { 74, 58, 44, 255 }, 0.0f, 1.64f, 0.0f, { 0.42f, 0.1f, 0.42f }, 0.2f );
        pipe( enamel, Leaf, { { 0.0f, 1.66f, 0.0f }, { 0.04f, 1.95f, 0.02f }, { 0.0f, 2.25f, 0.0f } }, 0.02f );
        for ( int i = 0; i < 6; ++i )
        {
            const float a = i * 2.1f, y = 1.9f + 0.07f * i;
            ball( enamel, Leaf, 0.13f * cosf( a ), y, 0.13f * sinf( a ), { 0.12f, 0.025f, 0.09f } );
        }
        for ( int i = 0; i < 8; ++i )
        {
            const float c = cosf( i * PI / 4.0f ), s = sinf( i * PI / 4.0f );
            pipe( metal, Steel,
                  { { 0.6f * c, 1.62f, 0.6f * s },
                    { 0.56f * c, 2.2f, 0.56f * s },
                    { 0.3f * c, 2.52f, 0.3f * s },
                    { 0.0f, 2.6f, 0.0f } },
                  0.012f );
        }
        light( 0.0f, 2.3f, 0.6f, "green", 3.0f, 5.0f );
        light( 0.0f, 1.4f, 2.0f, "soft", 2.2f, 4.0f );
        block( 0.0f, 0.0f, 1.35f );
    }
    else if ( name == "desks" )
    {
        // Six small desks: the school that was to begin on the first morning.
        for ( int i = 0; i < 6; ++i )
        {
            const float x = -1.9f + ( i % 3 ) * 1.9f, z = i < 3 ? -0.8f : 0.8f, turn = 0.08f * ( rnd( i ) - 0.5f );
            box( enamel, Shell, place( x, 0.6f, z, turn, 0.12f ), 0.48f, 0.025f, 0.3f );
            for ( float s : { -0.42f, 0.42f } ) box( metal, Iron, place( x + s, 0.3f, z, turn ), 0.02f, 0.3f, 0.24f );
            box( enamel, i % 2 ? Rust : Color{ 88, 138, 150, 255 }, place( x, 0.36f, z + 0.58f, turn ), 0.2f, 0.025f,
                 0.19f );
            box( enamel, i % 2 ? Rust : Color{ 88, 138, 150, 255 }, place( x, 0.62f, z + 0.76f, turn, 0.12f ), 0.2f,
                 0.14f, 0.02f );
            for ( float s : { -0.15f, 0.15f } )
                pipe( metal, Iron, { { x + s, 0.0f, z + 0.6f }, { x + s, 0.36f, z + 0.6f } }, 0.015f );
            if ( i % 3 != 2 )
            {
                soft( metal, Dark, place( x - 0.08f, 0.655f, z, turn + 0.1f, 0.12f ), 0.16f, 0.014f, 0.12f, 0.012f );
                box( enamel, Glass, place( x - 0.08f, 0.671f, z, turn + 0.1f, 0.12f ), 0.135f, 0.002f, 0.095f );
                box( enamel, Orange, place( x + 0.24f, 0.65f, z, turn + 0.5f, 0.12f ), 0.008f, 0.008f, 0.08f );
            }
            block( x, z + 0.2f, 0.55f );
        }
        light( 0.0f, 2.4f, 0.2f, "soft", 3.0f, 5.5f );
    }
    else if ( name == "teachboard" )
    {
        // The board in front of them: the world they were promised.
        const Matrix m = place( 0.0f, 1.62f, 0.16f, 0.0f, -0.2f );
        box( enamel, Shell, m, 1.62f, 0.86f, 0.04f );
        show( "world", m, 0.0f, 1.52f, 0.76f, 0.045f, false );
        box( enamel, Shell, place( 0.0f, 0.72f, 0.32f ), 1.5f, 0.025f, 0.12f );
        for ( int i = 0; i < 5; ++i )
            box( enamel, i % 2 ? Orange : Ivory, place( -0.8f + i * 0.3f, 0.755f, 0.34f, 0.3f * i ), 0.05f, 0.01f,
                 0.01f );
        // A globe of it on a stand.
        pipe( enamel, Shell, { { 1.72f, 0.0f, 0.55f }, { 1.72f, 0.75f, 0.55f } }, 0.03f );
        ball( enamel, { 92, 156, 120, 255 }, 1.72f, 1.02f, 0.55f, { 0.24f, 0.24f, 0.24f }, 0.0f, 12 );
        arc( metal, Brass, 1.72f, 1.02f, 0.55f, 0.29f, 0.0f, 2.0f * PI, 0.012f );
        light( 0.0f, 1.9f, 1.3f, "soft", 2.6f, 4.6f );
        for ( float x : { -1.2f, 0.0f, 1.2f } ) block( x, 0.1f, 0.4f );
        block( 1.72f, 0.55f, 0.28f );
    }
    else if ( name == "memorial" )
    {
        // Two thousand two hundred and eleven did not make it so far: a plate for each, a light where one still burns.
        box( enamel, Night, place( 0.0f, 1.42f, 0.08f ), 2.9f, 1.3f, 0.07f );
        box( enamel, Brass, place( 0.0f, 2.74f, 0.1f ), 2.95f, 0.03f, 0.1f );
        box( enamel, Brass, place( 0.0f, 0.1f, 0.16f ), 2.95f, 0.1f, 0.16f );
        for ( int j = 0; j < 7; ++j )
            for ( int i = 0; i < 19; ++i )
            {
                const float x = -2.7f + i * 0.3f, y = 0.48f + j * 0.32f, q = rnd( (unsigned)( i * 9 + j * 131 ) );
                box( enamel, q > 0.12f ? Brass : Slate, place( x, y, 0.16f ), 0.115f, 0.07f, 0.008f );
                if ( q > 0.72f ) glow( x, y + 0.12f, 0.19f, { 0.02f, 0.025f, 0.02f }, Warm );
            }
        for ( int i = 0; i < 9; ++i )
        {
            const float x = -2.2f + i * 0.52f + 0.2f * rnd( i ), z = 0.62f + 0.3f * rnd( i + 30 ),
                        h = 0.08f + 0.16f * rnd( i + 60 );
            cyl( metal, Steel, x, 0.0f, z, 0.075f, 0.05f + 0.3f * h, 12 );
            glow( x, 0.07f + 0.3f * h, z, { 0.04f, 0.02f, 0.04f }, Warm );
        }
        light( -1.4f, 0.8f, 0.9f, "fire", 2.2f, 3.4f );
        light( 1.4f, 0.8f, 0.9f, "fire", 2.2f, 3.4f );
        light( 0.0f, 2.0f, 1.4f, "soft", 1.8f, 4.4f );
        for ( float x : { -2.4f, -1.4f, -0.5f, 0.5f, 1.4f, 2.4f } ) block( x, 0.2f, 0.6f );
    }
    else if ( name == "vigil" )
    {
        // The watch's wall: a stroke for every year, seven hundred of them, over the desk where nobody has sat for long.
        const Matrix m = place( 0.0f, 1.82f, 0.2f, 0.0f, -0.24f );
        box( metal, Dark, m, 1.86f, 0.9f, 0.05f );
        show( "tally", m, 0.0f, 1.78f, 0.82f, 0.056f, false );
        soft( enamel, Old, place( 0.0f, 0.4f, 0.8f ), 1.7f, 0.4f, 0.36f, 0.05f );
        box( enamel, Slate, place( 0.0f, 0.82f, 0.84f ), 1.78f, 0.03f, 0.44f );
        show( "b4", place( -0.95f, 0.98f, 0.76f, 0.1f, -0.7f ), 0.0f, 0.36f, 0.23f, 0.02f, false );
        cyl( enamel, Rust, 0.3f, 0.85f, 0.95f, 0.055f, 0.1f, 14 );
        cyl( enamel, Ivory, 0.52f, 0.85f, 0.86f, 0.055f, 0.1f, 14 );
        box( enamel, { 228, 220, 198, 255 }, place( 1.0f, 0.865f, 0.9f, -0.2f ), 0.2f, 0.015f, 0.15f );
        cyl( metal, Dark, 1.5f, 0.85f, 0.8f, 0.07f, 0.03f, 14 );
        pipe( metal, Steel, { { 1.5f, 0.86f, 0.8f }, { 1.45f, 1.18f, 0.72f }, { 1.28f, 1.26f, 0.84f } }, 0.018f );
        glow( 1.25f, 1.22f, 0.86f, { 0.07f, 0.025f, 0.07f }, Warm );
        seat( 0.1f, 0.0f, 1.66f, 0.22f, 0.95f );
        soft( cloth, { 150, 92, 60, 255 }, place( 0.18f, 1.2f, 2.0f, 0.22f, 0.24f ), 0.32f, 0.26f, 0.03f, 0.03f );
        light( 1.1f, 1.5f, 1.2f, "soft", 2.8f, 4.4f );
        light( 0.0f, 2.2f, 1.2f, "cold", 1.4f, 3.6f );
        for ( float x : { -1.2f, 0.0f, 1.2f } ) block( x, 0.75f, 0.62f );
        block( 0.1f, 1.7f, 0.36f );
    }
    else if ( name == "breach" )
    {
        // The way the raiders came: a hole burnt through the hull, its rim still glowing, their boarding tunnel behind.
        drum( enamel, { 10, 12, 16, 255 }, 0.0f, 1.32f, 0.02f, 1.22f, 0.05f, 0.0f, 32 );
        for ( float r : { 0.98f, 0.74f, 0.52f } )
            for ( int i = 0; i < 20; ++i )
            {
                const float a = i * PI / 10.0f;
                box( metal, r > 0.9f ? Iron : Dark,
                     MatrixMultiply( MatrixMultiply( MatrixTranslate( 0.0f, r, 0.0f ), MatrixRotateZ( a ) ),
                                     place( 0.0f, 1.32f, 0.075f ) ),
                     r * 0.15f, 0.025f, 0.01f );
            }
        glow( 0.1f, 1.4f, 0.085f, { 0.2f, 0.2f, 0.006f }, Cold );
        for ( int i = 0; i < 26; ++i )
        {
            const float a = i * PI / 13.0f, r = 1.22f + 0.07f * ( rnd( i ) - 0.5f ), x = r * sinf( a ),
                        y = 1.32f + r * cosf( a );
            glow( x, y, 0.1f, { 0.09f, 0.09f, 0.03f }, Melt );
            const Matrix out =
                MatrixMultiply( MatrixMultiply( MatrixTranslate( 0.0f, r + 0.2f, 0.0f ), MatrixRotateZ( -a ) ),
                                place( 0.0f, 1.32f, 0.16f ) );
            if ( i % 2 == 0 )
                box( metal, Dark, MatrixMultiply( MatrixRotateX( 0.5f + 0.5f * rnd( i + 40 ) ), out ), 0.14f, 0.2f,
                     0.018f );
        }
        for ( int i = 0; i < 9; ++i )
            soft( metal, Dark,
                  place( -1.4f + 0.36f * i, 0.05f, 0.7f + 0.5f * rnd( i + 70 ), 6.0f * rnd( i + 80 ), 0.2f ), 0.17f,
                  0.03f, 0.12f, 0.02f );
        // Their cutter on its stand, the bottles that feed it.
        const float X = 1.55f, Z = 1.2f;
        for ( int i = 0; i < 3; ++i )
            pipe( metal, Iron,
                  { { X, 0.95f, Z }, { X + 0.42f * cosf( i * 2.1f ), 0.02f, Z + 0.42f * sinf( i * 2.1f ) } }, 0.03f );
        soft( enamel, Orange, place( X, 1.1f, Z, -0.7f ), 0.15f, 0.15f, 0.36f, 0.05f );
        pipe( metal, Steel, { { X, 1.1f, Z }, { X - 0.55f, 1.2f, Z - 0.62f } }, 0.045f );
        glow( X - 0.6f, 1.21f, Z - 0.68f, { 0.05f, 0.05f, 0.05f }, Melt );
        for ( int i = 0; i < 2; ++i )
        {
            cyl( enamel, i ? Orange : Yellow, -1.55f - 0.0f * i, 0.0f, 0.62f + 0.42f * i, 0.17f, 1.15f, 18 );
            ball( enamel, i ? Orange : Yellow, -1.55f, 1.15f, 0.62f + 0.42f * i, { 0.17f, 0.12f, 0.17f } );
            pipe( metal, Black,
                  { { -1.55f, 1.28f, 0.62f + 0.42f * i },
                    { -1.0f, 0.1f, 1.5f },
                    { 0.6f, 0.05f, 1.6f + 0.1f * i },
                    { X, 1.0f, Z + 0.2f } },
                  0.028f );
        }
        light( 0.0f, 1.5f, 1.1f, "fire", 4.6f, 5.0f, 0.3f );
        light( 0.0f, 1.4f, 0.4f, "cold", 1.6f, 3.0f );
        for ( float x : { -1.0f, 0.0f, 1.0f } ) block( x, 0.15f, 0.6f );
        block( X, Z, 0.35f );
        block( -1.55f, 0.85f, 0.4f );
    }
    else if ( name == "bridgegate" )
    {
        // The gate of the bridge, shut for seven hundred years; the raiders have burnt a third of it open. Over it the
        // eye of the one that kept the watch, on both sides the sleepers, a dot for each.
        const float Y = 1.5f;
        box( enamel, Old, place( 0.0f, 1.5f, 0.12f ), 2.5f, 1.5f, 0.12f );
        drum( metal, Iron, 0.0f, Y, 0.2f, 1.42f, 0.2f, 0.0f, 40 );
        drum( enamel, Ivory, 0.0f, Y, 0.32f, 1.24f, 0.14f, 0.0f, 40 );
        box( metal, Dark, place( 0.0f, Y, 0.47f ), 0.035f, 1.2f, 0.012f );
        for ( float s : { -1.0f, 1.0f } )
        {
            box( m_kit.m_hazard, WHITE, place( s * 0.14f, Y, 0.468f ), 0.07f, 1.1f, 0.008f );
            soft( metal, Steel, place( s * 0.72f, Y, 0.5f ), 0.07f, 0.5f, 0.06f, 0.04f );
        }
        for ( int i = 0; i < 16; ++i )
        {
            const float a = i * PI / 8.0f;
            drum( metal, Steel, 1.34f * sinf( a ), Y + 1.34f * cosf( a ), 0.36f, 0.07f, 0.08f, 0.0f, 10 );
        }
        for ( int i = 0; i < 13; ++i )
        {
            const float a = 0.55f + i * 0.165f;
            glow( 1.02f * sinf( a ), Y + 1.02f * cosf( a ), 0.47f, { 0.075f, 0.075f, 0.02f }, Melt );
        }
        // The eye.
        soft( enamel, Ivory, place( 0.0f, 2.98f, 0.42f, 0.0f, 0.0f ), 0.62f, 0.2f, 0.3f, 0.12f );
        glow( 0.0f, 2.98f, 0.73f, { 0.34f, 0.045f, 0.02f }, Bright );
        glow( 0.0f, 2.98f, 0.735f, { 0.09f, 0.11f, 0.02f }, Bright );
        // The sleepers' boards; under each a desk.
        for ( float s : { -1.0f, 1.0f } )
        {
            const Matrix m = place( s * 4.15f, 1.85f, 0.42f, -s * 0.18f, -0.26f );
            box( metal, Dark, m, 1.42f, 0.96f, 0.06f );
            show( "sleep", m, 0.0f, 1.34f, 0.88f, 0.066f, false );
            desk( s * 4.15f, 1.35f, 0.0f, 1.2f, s < 0.0f ? 0u : 2u, 2 );
            light( s * 4.1f, 1.9f, 2.0f, "cold", 2.8f, 5.0f );
            for ( float x : { -0.8f, 0.0f, 0.8f } ) block( s * 4.15f + x, 1.2f, 0.6f );
            pipe( metal, Steel, { { s * 2.45f, 0.0f, 0.3f }, { s * 2.45f, 2.9f, 0.3f }, { s * 0.7f, 2.98f, 0.34f } },
                  0.09f );
        }
        box( enamel, Old, place( 0.0f, 0.06f, 1.3f ), 1.9f, 0.06f, 1.0f );
        // Their cutter before it.
        pipe( metal, Iron, { { 2.0f, 0.02f, 2.5f }, { 1.75f, 1.0f, 2.1f } }, 0.035f );
        pipe( metal, Iron, { { 1.45f, 0.02f, 2.4f }, { 1.75f, 1.0f, 2.1f } }, 0.035f );
        pipe( metal, Iron, { { 1.9f, 0.02f, 1.6f }, { 1.75f, 1.0f, 2.1f } }, 0.035f );
        soft( enamel, Orange, place( 1.75f, 1.12f, 2.05f, 0.45f ), 0.17f, 0.17f, 0.42f, 0.05f );
        pipe( metal, Steel, { { 1.62f, 1.14f, 1.75f }, { 1.05f, 1.0f, 0.72f } }, 0.05f );
        glow( 1.02f, 0.98f, 0.62f, { 0.07f, 0.07f, 0.07f }, Melt );
        light( 1.0f, 1.1f, 1.2f, "fire", 4.4f, 4.6f, 0.35f );
        light( 0.0f, 2.7f, 1.7f, "white", 3.6f, 6.5f );
        for ( float x : { -2.0f, -1.0f, 0.0f, 1.0f, 2.0f } ) block( x, 0.2f, 0.75f );
        block( 1.75f, 2.05f, 0.45f );
    }
    else if ( name == "sleeprow" )
    {
        // Two capsules lying head to head, as the crew had theirs: the lids fogged from within.
        for ( float s : { -1.0f, 1.0f } )
        {
            const Matrix m = place( s * 0.0f, 0.55f, s * 0.62f );
            soft( enamel, Ivory, m, 1.1f, 0.3f, 0.44f, 0.22f );
            soft( enamel, Glass, place( 0.0f, 0.78f, s * 0.62f ), 0.9f, 0.14f, 0.32f, 0.12f );
            soft( enamel, { 142, 180, 202, 255 }, place( 0.1f, 0.87f, s * 0.62f ), 0.5f, 0.06f, 0.17f, 0.05f );
            ball( enamel, Skin, -0.62f, 0.88f, s * 0.62f, { 0.13f, 0.07f, 0.1f } );
            box( metal, Dark, place( 0.0f, 0.14f, s * 0.62f ), 1.0f, 0.14f, 0.36f );
            glow( 0.0f, 0.27f, s * 0.62f + 0.44f, { 0.8f, 0.018f, 0.015f }, Blue );
        }
        light( 0.0f, 1.7f, 0.4f, "cold", 2.2f, 4.0f );
        for ( float x : { -0.6f, 0.6f } ) block( x, 0.0f, 0.95f );
    }
    else
        return false;
    return true;
}

}   // namespace spaceopera
