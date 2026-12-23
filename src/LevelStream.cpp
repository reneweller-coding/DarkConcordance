/**
 * @file LevelStream.cpp
 * @brief   What the containers of the ore stream are known by (sets/stream.txt): the jump rig, the raw blocks, the crushed
 *          ore under its net, the slag, the tipped load, a whole living room, a workshop, a playground with a child's
 *          bicycle, a school's lockers, the guidance laser's mirror, the mass meter, a stowaway's camp, the catcher's
 *          arms over the edge, the sorting gate, and the low corrugated sides with their corner castings.
 * @details Built with a piece's frame (LevelPieces.h). What hangs beside a platform lies at negative z (LevelOpen.cpp).
 *          The household things are of pressed metal and moulded shells: they come from stations, not from houses.
 * @author  Rene Weller
 */
#include "LevelPieces.h"

namespace spaceopera
{

bool Level::PieceFrame::oreStream( const std::string &name, unsigned v )
{
    const Color   Rust = { 140, 76, 52, 255 }, Blue = { 78, 90, 102, 255 }, Signal = { 245, 208, 74, 255 },
                  Ore = { 92, 78, 70, 255 }, Pale = { 204, 204, 196, 255 }, Teal = { 70, 130, 126, 255 },
                  Scarlet = { 190, 62, 50, 255 }, Cloth = { 80, 108, 124, 255 };
    const Vector4 Warm = { 4.6f, 2.6f, 0.9f, 0.0f }, Beam = { 8.0f, 1.0f, 0.4f, 0.0f };
    MeshBuilder  &metal = m_kit.m_metal, &rust = m_kit.m_rust, &enamel = m_kit.m_enamel, &cloth = m_kit.m_cloth,
                &rock = m_kit.m_rock;
    m_painted = true;

    // The painted floor under a room's purpose, its seams, two paths worn pale; `marks`: a yellow and black guide line round
    // it.
    auto yard = [&]( float hw, float z0, float z1, Color plate, Color path, bool marks, float lift = 0.0f )
    {
        const float zm = ( z0 + z1 ) * 0.5f, hd = ( z1 - z0 ) * 0.5f;
        box( enamel, plate, place( 0.0f, 0.006f + lift, zm ), hw, 0.006f, hd );
        for ( float x = -hw + 1.5f; x < hw - 0.5f; x += 1.5f )
            box( metal, Dark, place( x, 0.013f + lift, zm ), 0.012f, 0.002f, hd );
        if ( !marks )
            for ( int i = 0; i < 14; ++i )
                box( enamel, path,
                     place( -hw * 0.7f + i * hw * 0.1f, 0.014f + lift, zm + hd * 0.5f * sinf( i * 0.7f ) ), hw * 0.06f,
                     0.002f, 0.16f );
        else
            for ( float x = -hw; x <= hw; x += 0.55f )
                for ( float z : { z0, z1 } )
                    box( enamel, path, place( x, 0.018f + lift, z, 0.6f ), 0.2f, 0.004f, 0.11f );
    };
    // The end of a container's side: a corrugated wall, its top rail, the corner castings.
    auto side = [&]( float x, float z, float half, float high, Color k )
    {
        const int n = (int)( half * 2.0f / 0.24f );
        for ( int i = 0; i < n; ++i )
            box( enamel, k, place( x - half + ( i + 0.5f ) * ( 2.0f * half / n ), high * 0.5f, z + ( i % 2 ) * 0.05f ),
                 half / n * 0.96f, high * 0.5f, 0.04f );
        box( metal, Iron, place( x, high + 0.05f, z + 0.025f ), half, 0.055f, 0.09f );
        for ( float s : { -1.0f, 1.0f } )
        {
            box( metal, Iron, place( x + s * half, high * 0.5f, z + 0.025f ), 0.07f, high * 0.55f, 0.09f );
            soft( metal, Dark, place( x + s * half, high + 0.12f, z + 0.025f ), 0.14f, 0.11f, 0.14f, 0.02f );
            box( enamel, Black, place( x + s * half, high + 0.12f, z + 0.17f ), 0.07f, 0.04f, 0.006f );
        }
    };
    // A lump of ore or slag.
    auto lump = [&]( float x, float y, float z, float r, Color k, float rough = 0.35f )
    { ball( rock, k, x, y, z, { r, r * 0.75f, r * 0.9f }, rough, 6 ); };
    // A chair of moulded shell on a tube frame, maybe lying.
    auto chair = [&]( float x, float z, float spin, Color k )
    {
        const Matrix m = place( x, 0.0f, z, spin );
        soft( enamel, k, by( m, 0.0f, 0.45f, 0.0f ), 0.22f, 0.035f, 0.22f, 0.03f );
        soft( enamel, k, by( m, 0.0f, 0.74f, -0.22f ), 0.21f, 0.22f, 0.03f, 0.03f );
        for ( float sx : { -0.17f, 0.17f } )
            for ( float sz : { -0.17f, 0.17f } ) box( metal, Steel, by( m, sx, 0.22f, sz ), 0.02f, 0.22f, 0.02f );
    };
    // A child's bicycle standing on its stand: two wheels, frame, saddle, handlebar.
    auto bicycle = [&]( float x, float z )
    {
        for ( float s : { -0.34f, 0.34f } )
        {
            hoop( metal, Black, x + s, 0.26f, z, 0.24f, 0.0f, 2.0f * PI, 0.032f );
            drum( metal, Steel, x + s, 0.26f, z, 0.045f, 0.05f, 0.0f, 10 );
            for ( int i = 0; i < 3; ++i )
                box( metal, Steel, by( place( x + s, 0.26f, z ), 0.0f, 0.0f, 0.0f, i * PI / 3.0f ), 0.22f, 0.006f,
                     0.006f );
        }
        const Vector3 rear = { x - 0.34f, 0.26f, z }, front = { x + 0.34f, 0.26f, z }, seat = { x - 0.12f, 0.58f, z },
                      crank = { x, 0.24f, z }, head = { x + 0.24f, 0.62f, z };
        for ( auto [a, b] : { std::pair{ rear, seat },
                              { seat, crank },
                              { crank, rear },
                              { crank, head },
                              { seat, head },
                              { head, front } } )
            pipe( enamel, Scarlet, { a, b }, 0.028f );
        pipe( metal, Steel, { head, { x + 0.21f, 0.76f, z } }, 0.018f );
        rod( metal, Black, x + 0.21f, 0.77f, z, 0.022f, 0.04f, 8 );
        box( metal, Black, place( x + 0.21f, 0.77f, z ), 0.025f, 0.022f, 0.2f );
        soft( cloth, Black, place( x - 0.13f, 0.64f, z ), 0.12f, 0.03f, 0.06f, 0.02f );
        glow( x + 0.27f, 0.62f, z, { 0.025f, 0.025f, 0.025f }, Warm );
    };

    // What has run out of a heap and over the platform's edge behind it, falling away into the stream.
    auto spill = [&]( float x, float w, unsigned seed, Color color )
    {
        for ( int i = 0; i < 70; ++i )
        {
            const float t = rnd( seed + i ), z = -1.4f - t * 2.8f, drop = fmaxf( 0.0f, -z - 2.6f );
            lump( x + ( rnd( seed + i + 90 ) - 0.5f ) * w * ( 1.0f + t ), 0.3f * ( 1.0f - t ) + 0.08f - drop * drop, z,
                  0.14f + rnd( seed + i + 180 ) * 0.26f * ( 1.0f - 0.5f * t ), color );
        }
    };
    if ( name == "ez_side" )
    {
        // Half a container's wall left standing at the edge.
        side( 0.0f, 0.12f, 1.9f, 0.95f, v % 3 == 0 ? Rust : v % 3 == 1 ? Blue : Teal );
        show( "cont22", place( -0.5f, 0.55f, 0.12f ), 0.0f, 0.55f, 0.26f, 0.09f, false );
        for ( float x : { -1.3f, 0.0f, 1.3f } ) block( x, 0.12f, 0.35f );
    }
    else if ( name == "ez_rig" )
    {
        // The jump deck: the frame with three packs in their harness, a rack of spare bottles at either side, the helmet
        // pegs, and the launch line painted before it, nine metres in all.
        yard( 4.6f, -1.2f, 3.0f, { 62, 70, 80, 255 }, Signal, true );
        for ( float x : { -2.3f, 2.3f } )
        {
            truss( enamel, Signal, { x, 0.0f, -0.6f }, { x * 0.9f, 3.0f, 0.0f }, 0.16f, 0.035f );
            truss( enamel, Signal, { x, 0.0f, 0.6f }, { x * 0.9f, 3.0f, 0.0f }, 0.16f, 0.035f );
            block( x, 0.0f, 0.6f );
        }
        rod( enamel, Signal, 0.0f, 3.05f, 0.0f, 0.14f, 4.6f, 14 );
        for ( int i = 0; i < 3; ++i )
        {
            const float x = -1.35f + i * 1.35f;
            for ( float s : { -0.22f, 0.22f } )
                pipe( cloth, Dark, { { x + s, 3.0f, 0.0f }, { x + s, 2.1f, 0.0f } }, 0.03f );
            soft( enamel, i == 1 ? Scarlet : Pale, place( x, 1.55f, 0.0f ), 0.45f, 0.6f, 0.3f, 0.15f );
            for ( float s : { -0.3f, 0.3f } )
            {
                lathe( metal, Steel, x + s, 0.65f, 0.0f, { { 0.23f, 0.0f }, { 0.12f, 0.3f }, { 0.0f, 0.32f } }, 14 );
                glow( x + s, 0.72f, 0.16f, { 0.045f, 0.015f, 0.015f }, i == 1 ? Warm : Cold );
                lathe( enamel, Blue, x + s, 1.45f, -0.4f, { { 0.15f, 0.0f }, { 0.16f, 0.75f }, { 0.0f, 0.9f } }, 12 );
            }
            for ( float s : { -0.26f, 0.26f } )
                box( cloth, Black, place( x + s, 1.55f, 0.31f ), 0.045f, 0.58f, 0.012f );
        }
        for ( float s : { -1.0f, 1.0f } )
        {
            for ( int i = 0; i < 4; ++i )
            {
                lathe( enamel, i % 2 ? Pale : Teal, s * ( 3.2f + i * 0.36f ), 0.1f, -0.4f,
                       { { 0.16f, 0.0f }, { 0.17f, 1.2f }, { 0.0f, 1.4f } }, 12 );
                cyl( metal, Steel, s * ( 3.2f + i * 0.36f ), 1.5f, -0.4f, 0.05f, 0.12f, 8 );
            }
            box( metal, Iron, place( s * 3.75f, 0.9f, -0.22f ), 0.8f, 0.035f, 0.03f );
            for ( int i = 0; i < 2; ++i )
                ball( enamel, i ? Scarlet : Signal, s * ( 3.4f + i * 0.65f ), 0.27f, 0.6f, { 0.27f, 0.26f, 0.27f } );
            block( s * 3.75f, -0.4f, 0.85f );
            block( s * 3.6f, 0.6f, 0.5f );
        }
        drum( metal, Iron, 0.0f, 0.55f, 1.15f, 0.52f, 0.8f, PI * 0.5f, 22 );
        drum( cloth, Signal, 0.0f, 0.55f, 1.15f, 0.42f, 0.9f, PI * 0.5f, 22 );
        light( 0.0f, 3.4f, 1.6f, "cold", 6.0f, 8.0f );
        for ( float x : { -1.3f, 0.0f, 1.3f } )
        {
            block( x, 0.0f, 0.8f );
            block( x, 1.15f, 0.6f );
        }
        for ( float x : { -2.4f, 2.4f } )
        {
            soft( enamel, Blue, place( x, 0.46f, 2.0f ), 1.0f, 0.07f, 0.3f, 0.03f );
            for ( float s : { -0.8f, 0.8f } ) box( metal, Steel, place( x + s, 0.2f, 2.0f ), 0.04f, 0.2f, 0.25f );
            for ( float s : { -0.6f, 0.0f, 0.6f } )
                ball( enamel, s == 0.0f ? Signal : Pale, x + s, 0.68f, 2.0f, { 0.17f, 0.17f, 0.17f } );
            block( x - 0.5f, 2.0f, 0.55f );
            block( x + 0.5f, 2.0f, 0.55f );
        }
        for ( float x : { -3.9f, 3.9f } )
            for ( int i = 0; i < 2; ++i )
            {
                soft( enamel, i ? Teal : Rust, place( x, 0.36f + i * 0.7f, 1.95f, i * 0.2f ), 0.5f, 0.34f, 0.42f,
                      0.05f );
                box( metal, Iron, place( x, 0.36f + i * 0.7f, 2.39f, i * 0.2f ), 0.42f, 0.03f, 0.012f );
                block( x, 1.95f, 0.6f );
            }
    }
    else if ( name == "ez_raw" )
    {
        // Raw blocks as they were cut from the moon: a face of them nine metres wide and three high before the broken
        // wall of the container, their seams of metal catching the light, the rubble running out over the floor.
        yard( 4.8f, -1.9f, 3.8f, { 104, 70, 50, 255 }, Color{ 150, 118, 90, 255 }, false );
        side( -2.6f, -2.3f, 2.0f, 1.5f, Rust );
        side( 2.9f, -2.3f, 1.6f, 2.2f, Rust );
        for ( int i = 0; i < 12; ++i )
        {
            const int   row = i < 6 ? 0 : i < 10 ? 1 : 2;
            const float x = row == 0   ? -3.9f + i * 1.56f
                            : row == 1 ? -2.7f + ( i - 6 ) * 1.75f
                                       : -1.0f + ( i - 10 ) * 2.0f;
            const float y = 0.75f + row * 1.0f, z = -0.5f + ( i % 2 ) * 0.4f - row * 0.2f;
            const float r = 1.12f - row * 0.14f;
            lump( x, y, z, r, i % 3 ? Ore : Color{ 122, 94, 78, 255 }, 0.2f );
            for ( int k = 0; k < 5; ++k )
                lump( x + ( rnd( i * 5 + k ) - 0.5f ) * 1.3f, y + 0.3f + rnd( k + i ) * 0.35f, z + r * 0.62f, 0.11f,
                      Color{ 204, 160, 92, 255 }, 0.5f );
        }
        for ( int i = 0; i < 46; ++i )
        {
            const float t = rnd( i + 60 );
            lump( ( rnd( i + 40 ) - 0.5f ) * 9.0f, 0.1f + ( 1.0f - t ) * 0.3f, 0.6f + t * 2.2f,
                  0.14f + rnd( i ) * 0.25f * ( 1.0f - t ), Ore );
        }
        light( -2.5f, 3.6f, 2.0f, "key", 4.0f, 7.0f );
        light( 2.8f, 3.2f, 1.6f, "amber", 3.6f, 6.0f );
        for ( float x : { -3.9f, -2.34f, -0.78f, 0.78f, 2.34f, 3.9f } )
        {
            block( x, -0.4f, 1.0f );
            block( x * 0.9f, 1.1f, 0.55f );
        }
        spill( 0.2f, 1.7f, 11, Ore );
    }
    else if ( name == "ez_net" )
    {
        // A heap of crushed ore, eight metres wide and higher than a man, held down under a cargo net hooked to the
        // floor, part of it run out from under.
        yard( 4.8f, -2.6f, 3.8f, { 104, 70, 50, 255 }, Color{ 150, 118, 90, 255 }, false );
        for ( int i = 0; i < 340; ++i )
        {
            const float a = rnd( i + 1 ) * 6.28f, r = sqrtf( rnd( i + 700 ) );
            const float x = r * cosf( a ) * 3.9f, z = r * sinf( a ) * 2.1f;
            const float y = ( 1.0f - r * r ) * 2.2f + 0.12f;
            lump( x, y, z, 0.24f + rnd( i + 400 ) * 0.2f, i % 4 ? Ore : Color{ 130, 100, 82, 255 } );
        }
        auto high = [&]( float x, float z )
        { return fmaxf( 0.02f, ( 1.0f - x * x / 15.2f - z * z / 4.4f ) * 2.3f + 0.45f ); };
        for ( int i = -5; i <= 5; ++i )
        {
            std::vector<Vector3> path;
            for ( int k = -8; k <= 8; ++k ) path.push_back( { i * 0.72f, high( i * 0.72f, k * 0.28f ), k * 0.28f } );
            pipe( cloth, Signal, path, 0.038f );
        }
        for ( int k = -3; k <= 3; ++k )
        {
            std::vector<Vector3> path;
            for ( int i = -12; i <= 12; ++i ) path.push_back( { i * 0.34f, high( i * 0.34f, k * 0.62f ), k * 0.62f } );
            pipe( cloth, Signal, path, 0.038f );
        }
        for ( float x : { -4.2f, -1.4f, 1.4f, 4.2f } )
            for ( float z : { -2.4f, 2.4f } ) hoop( metal, Steel, x, 0.03f, z, 0.18f, 0.0f, PI, 0.045f );
        for ( int i = 0; i < 20; ++i )
            lump( 2.6f + rnd( i + 9 ) * 2.0f, 0.1f, 1.4f + rnd( i + 19 ) * 1.2f, 0.12f + rnd( i ) * 0.12f, Ore );
        light( 0.0f, 3.8f, 2.4f, "key", 5.0f, 8.0f );
        for ( float x : { -2.8f, -1.4f, 0.0f, 1.4f, 2.8f } )
            for ( float z : { -0.9f, 0.9f } ) block( x, z, 0.9f );
        spill( -2.0f, 2.2f, 23, Ore );
    }
    else if ( name == "ez_slag" )
    {
        // Slag in its trough, seven metres of black clinker heaped above the rim and still glowing in the cracks, the
        // spill of it cooling on the floor.
        yard( 4.4f, -2.0f, 3.0f, { 92, 60, 46, 255 }, Color{ 130, 100, 80, 255 }, false );
        for ( float z : { -1.4f, 1.4f } )
            box( rust, Color{ 120, 70, 50, 255 }, place( 0.0f, 0.8f, z, 0.0f, z > 0 ? 0.25f : -0.25f ), 3.5f, 0.8f,
                 0.09f );
        for ( float x : { -3.6f, 3.6f } )
            box( rust, Color{ 108, 62, 46, 255 }, place( x, 0.8f, 0.0f ), 0.1f, 0.8f, 1.35f );
        for ( float x = -3.6f; x <= 3.7f; x += 1.8f )
            for ( float z : { -1.62f, 1.62f } ) box( metal, Dark, place( x, 0.85f, z ), 0.09f, 0.85f, 0.07f );
        for ( int i = 0; i < 150; ++i )
        {
            const float x = ( rnd( i + 3 ) - 0.5f ) * 6.6f, z = ( rnd( i + 503 ) - 0.5f ) * 2.4f;
            lump( x, 1.35f + rnd( i + 203 ) * 1.0f * ( 1.0f - fabsf( x ) / 3.8f ), z, 0.26f + rnd( i ) * 0.2f,
                  Color{ 46, 42, 44, 255 }, 0.55f );
        }
        for ( int i = 0; i < 34; ++i )
            glow( ( rnd( i + 9 ) - 0.5f ) * 6.0f, 1.75f + rnd( i + 19 ) * 0.35f, ( rnd( i + 29 ) - 0.5f ) * 2.0f,
                  { 0.07f, 0.025f, 0.07f }, Vector4{ 5.0f, 1.3f, 0.15f, 0.0f } );
        for ( int i = 0; i < 26; ++i )
            lump( ( rnd( i + 39 ) - 0.5f ) * 5.0f, 0.1f, 1.9f + rnd( i + 49 ) * 1.0f, 0.12f + rnd( i ) * 0.18f,
                  Color{ 50, 44, 44, 255 }, 0.55f );
        light( -1.8f, 2.8f, 1.2f, "fire", 5.0f, 6.0f, 0.3f );
        light( 1.8f, 2.8f, 1.2f, "fire", 5.0f, 6.0f, 0.25f );
        for ( float x : { -3.0f, -1.5f, 0.0f, 1.5f, 3.0f } )
            for ( float z : { -0.7f, 0.8f } ) block( x, z, 0.85f );
        spill( 2.2f, 1.4f, 37, Color{ 50, 44, 44, 255 } );
    }
    else if ( name == "ez_tipped" )
    {
        // A skip thrown on its side, as big as a hut, and its load poured out fan-wise across eight metres of floor.
        yard( 4.8f, -2.4f, 3.8f, { 104, 70, 50, 255 }, Color{ 150, 118, 90, 255 }, false );
        const Matrix m = MatrixMultiply( MatrixRotateZ( 1.3f ), place( -3.0f, 1.55f, -0.4f, 0.15f ) );
        soft( enamel, Blue, m, 1.55f, 2.0f, 1.5f, 0.09f );
        for ( int i = 0; i < 8; ++i )
            for ( float s : { -1.53f, 1.53f } )
                box( enamel, Color{ 62, 72, 84, 255 }, by( m, -1.35f + i * 0.39f, 0.0f, s ), 0.08f, 1.85f, 0.04f );
        for ( float sy : { -2.0f, 2.0f } )
            for ( float sx : { -1.55f, 1.55f } ) soft( metal, Dark, by( m, sx, sy, 1.5f ), 0.2f, 0.2f, 0.17f, 0.03f );
        box( enamel, Black, by( m, -1.57f, 0.0f, 0.0f ), 0.012f, 1.8f, 1.3f );
        for ( int i = 0; i < 260; ++i )
        {
            const float t = rnd( i + 5 ), w = ( rnd( i + 505 ) - 0.5f ) * ( 1.2f + 3.6f * t );
            lump( -1.2f + t * 5.6f, ( 1.0f - t ) * 1.3f * ( 1.0f - fabsf( w ) / 3.2f ) + 0.12f, w,
                  0.18f + rnd( i + 205 ) * 0.3f * ( 1.1f - t ), i % 5 ? Ore : Color{ 190, 148, 90, 255 } );
        }
        light( 0.5f, 3.6f, 2.4f, "key", 5.0f, 8.0f );
        for ( float z : { -0.9f, 0.6f } ) block( -3.1f, z, 1.3f );
        for ( float x : { -1.2f, 0.3f, 1.8f, 3.2f } )
            for ( float z : { -0.7f, 0.7f } ) block( x, z, 0.75f );
        spill( 2.0f, 2.4f, 41, Ore );
    }
    else if ( name == "ez_living" )
    {
        // A family's one-room home lifted out whole, nine metres against the container's wall: the bunks behind their
        // curtain, the table laid for supper with its chairs, the kitchen line with range and cold cupboard, the shelf of
        // books, the lamp still lit. Painted plate in their colours, worn pale where they walked.
        yard( 4.8f, -2.0f, 3.8f, { 62, 112, 104, 255 }, Color{ 168, 176, 160, 255 }, false );
        yard( 2.0f, -0.2f, 1.9f, { 178, 108, 72, 255 }, Color{ 196, 160, 120, 255 }, false, 0.02f );
        side( 0.0f, -2.35f, 4.6f, 2.5f, Color{ 204, 150, 90, 255 } );
        // The bunks, two over two, and the curtain before them half drawn.
        for ( float x : { -4.35f, -2.45f } )
            for ( float z : { -2.1f, -1.0f } ) box( metal, Steel, place( x, 1.05f, z ), 0.05f, 1.05f, 0.05f );
        for ( float y : { 0.4f, 1.55f } )
        {
            box( metal, Iron, place( -3.4f, y, -1.55f ), 1.0f, 0.06f, 0.6f );
            soft( cloth, y > 1.0f ? Signal : Scarlet, place( -3.2f, y + 0.16f, -1.55f ), 0.75f, 0.11f, 0.56f, 0.09f );
            soft( cloth, Pale, place( -4.1f, y + 0.2f, -1.55f ), 0.2f, 0.1f, 0.4f, 0.09f );
        }
        for ( int i = 0; i < 5; ++i ) rod( metal, Steel, -2.45f, 0.35f + i * 0.3f, -0.95f, 0.02f, 0.4f, 8 );
        rod( metal, Dark, -3.4f, 2.2f, -0.85f, 0.025f, 2.0f, 8 );
        for ( int i = 0; i < 6; ++i )
            soft( cloth, i % 2 ? Color{ 150, 82, 92, 255 } : Color{ 172, 98, 100, 255 },
                  place( -4.3f + i * 0.15f, 1.15f, -0.85f + ( i % 2 ) * 0.08f ), 0.085f, 1.05f, 0.05f, 0.04f );
        // The table and its supper.
        cyl( metal, Steel, 0.0f, 0.0f, 0.4f, 0.1f, 0.72f, 10 );
        soft( enamel, Pale, place( 0.0f, 0.76f, 0.4f ), 1.15f, 0.05f, 0.72f, 0.04f );
        for ( int i = 0; i < 4; ++i )
        {
            const float x = i % 2 ? 0.62f : -0.62f, z = i < 2 ? 0.1f : 0.72f;
            cyl( enamel, Blue, x, 0.82f, z, 0.22f, 0.025f, 16 );
            cyl( enamel, Scarlet, x + 0.28f, 0.82f, z + 0.05f, 0.07f, 0.15f, 10 );
        }
        lathe( metal, Steel, 0.0f, 0.82f, 0.4f, { { 0.2f, 0.0f }, { 0.25f, 0.24f }, { 0.0f, 0.28f } }, 16 );
        chair( -0.65f, -0.55f, 0.0f, Signal );
        chair( 0.65f, -0.55f, 0.2f, Signal );
        chair( -0.65f, 1.4f, PI, Signal );
        chair( 0.9f, 1.55f, PI - 0.5f, Signal );
        // The kitchen line.
        soft( enamel, Pale, place( 2.7f, 0.48f, -1.7f ), 1.25f, 0.48f, 0.45f, 0.04f );
        box( metal, Steel, place( 2.7f, 0.98f, -1.7f ), 1.3f, 0.025f, 0.48f );
        for ( float x : { 1.85f, 2.55f } )
        {
            cyl( metal, Black, x, 1.0f, -1.7f, 0.28f, 0.035f, 18 );
            lathe( metal, x > 2.0f ? Scarlet : Steel, x, 1.04f, -1.7f,
                   { { 0.2f, 0.0f }, { 0.23f, 0.26f }, { 0.0f, 0.3f } }, 16 );
        }
        box( metal, Dark, place( 3.45f, 1.02f, -1.7f ), 0.35f, 0.02f, 0.3f );
        pipe( metal, Steel, { { 3.45f, 1.0f, -2.1f }, { 3.45f, 1.4f, -2.05f }, { 3.45f, 1.35f, -1.75f } }, 0.03f );
        for ( int i = 0; i < 4; ++i )
            box( metal, Steel, place( 1.75f + i * 0.62f, 0.7f, -1.24f ), 0.18f, 0.015f, 0.02f );
        box( enamel, Iron, place( 2.7f, 1.85f, -2.15f ), 1.2f, 0.025f, 0.18f );
        for ( int i = 0; i < 9; ++i )
            cyl( enamel,
                 i % 3 == 0   ? Scarlet
                 : i % 3 == 1 ? Signal
                              : Teal,
                 1.65f + i * 0.26f, 1.87f, -2.15f, 0.09f, 0.22f, 10 );
        soft( enamel, Teal, place( 4.25f, 0.95f, -1.7f ), 0.4f, 0.95f, 0.45f, 0.1f );
        box( metal, Steel, place( 3.98f, 1.1f, -1.23f ), 0.025f, 0.35f, 0.035f );
        // The books, the lamp.
        soft( metal, Dark, place( -1.1f, 0.95f, -2.05f ), 0.75f, 0.95f, 0.2f, 0.03f );
        for ( int s = 0; s < 4; ++s )
        {
            box( enamel, Pale, place( -1.1f, 0.14f + s * 0.45f, -1.84f ), 0.7f, 0.018f, 0.04f );
            for ( float x = -1.75f; x < -0.5f; )
            {
                const float w = 0.035f + rnd( (unsigned)( x * 40 + 90 ) + s * 13 ) * 0.04f;
                const Color books[4] = { Scarlet, Blue, Signal, Teal };
                box( enamel, books[( (int)( x * 31 + 90 ) + s ) % 4], place( x + w, 0.34f + s * 0.45f, -1.85f ),
                     w * 0.9f, 0.15f + rnd( (unsigned)( x * 17 + 40 ) ) * 0.05f, 0.1f );
                x += 2.0f * w + 0.01f;
            }
        }
        cyl( metal, Dark, 1.9f, 0.0f, 0.3f, 0.2f, 0.05f, 16 );
        cyl( metal, Steel, 1.9f, 0.05f, 0.3f, 0.025f, 1.6f, 8 );
        lathe( cloth, Color{ 228, 196, 130, 255 }, 1.9f, 1.55f, 0.3f,
               { { 0.4f, 0.0f }, { 0.2f, 0.34f }, { 0.0f, 0.36f } }, 20 );
        glow( 1.9f, 1.57f, 0.3f, { 0.14f, 0.03f, 0.14f }, Warm );
        light( 1.9f, 1.8f, 0.6f, "amber", 5.0f, 6.0f );
        light( -3.0f, 2.8f, 0.6f, "soft", 3.0f, 5.0f );
        light( 2.6f, 2.8f, 0.2f, "key", 3.4f, 5.0f );
        for ( float x : { -3.9f, -2.8f } ) block( x, -1.55f, 0.75f );
        block( -1.1f, -2.0f, 0.75f );
        for ( float x : { -0.6f, 0.6f } ) block( x, 0.4f, 0.85f );
        for ( float x : { 2.0f, 3.1f, 4.2f } ) block( x, -1.7f, 0.65f );
        block( 1.9f, 0.3f, 0.35f );
    }
    else if ( name == "ez_workshop" )
    {
        // A household's workshop: the board with tools on their outlines, the bench with a vice, a half-mended pump,
        // drawers, a welding set on its trolley.
        side( 0.0f, -1.3f, 2.6f, 1.9f, Blue );
        box( enamel, Pale, place( -0.5f, 1.45f, -1.2f ), 1.7f, 0.55f, 0.02f );
        for ( int i = 0; i < 9; ++i )
        {
            const float x = -1.95f + i * 0.36f, len = 0.18f + 0.2f * rnd( i + 2 );
            box( metal, i % 3 ? Steel : Iron, place( x, 1.45f, -1.15f ), 0.03f, len, 0.02f );
            box( enamel, i % 2 ? Scarlet : Signal, place( x, 1.45f - len - 0.08f, -1.14f ), 0.05f, 0.09f, 0.03f );
            if ( i % 3 == 0 ) hoop( metal, Steel, x, 1.45f + len + 0.05f, -1.15f, 0.08f, -0.5f, PI + 0.5f, 0.025f );
        }
        soft( metal, Steel, place( -0.5f, 0.86f, -0.65f ), 1.75f, 0.06f, 0.42f, 0.02f );
        for ( float x : { -2.1f, 1.1f } )
        {
            soft( enamel, Scarlet, place( x, 0.4f, -0.65f ), 0.3f, 0.4f, 0.36f, 0.04f );
            for ( int i = 0; i < 4; ++i )
                box( metal, Steel, place( x, 0.15f + i * 0.18f, -0.28f ), 0.2f, 0.012f, 0.012f );
        }
        soft( metal, Dark, place( -1.6f, 1.02f, -0.45f ), 0.13f, 0.11f, 0.11f, 0.03f );
        rod( metal, Steel, -1.6f, 1.08f, -0.3f, 0.02f, 0.42f, 8 );
        lathe( enamel, Teal, -0.2f, 0.92f, -0.62f,
               { { 0.24f, 0.0f }, { 0.28f, 0.1f }, { 0.28f, 0.3f }, { 0.12f, 0.42f }, { 0.0f, 0.44f } }, 18 );
        for ( int i = 0; i < 6; ++i )
            drum( metal, Steel, 0.3f + i * 0.14f, 0.95f, -0.5f - ( i % 2 ) * 0.14f, 0.05f, 0.04f, 0.0f, 10 );
        soft( enamel, Signal, place( 1.95f, 0.55f, 0.2f ), 0.35f, 0.4f, 0.3f, 0.08f );
        for ( float s : { -0.3f, 0.3f } ) drum( metal, Black, 1.95f + s, 0.13f, 0.2f, 0.13f, 0.66f, 0.0f, 16 );
        pipe( cloth, Black,
              { { 1.95f, 0.95f, 0.2f }, { 1.4f, 0.1f, 0.7f }, { 0.4f, 0.07f, 0.5f }, { 0.1f, 0.95f, -0.3f } }, 0.035f );
        chair( -0.9f, 0.3f, 2.7f, Teal );
        light( -0.5f, 2.6f, 0.4f, "cold", 4.6f, 5.0f );
        for ( float x : { -1.9f, -0.7f, 0.5f } ) block( x, -0.7f, 0.75f );
        block( 1.95f, 0.2f, 0.55f );
    }
    else if ( name == "ez_play" )
    {
        // A playground from a station deck, nine metres of it: the swings, the high slide, the climbing net on its
        // frame, and round them all the painted bicycle track with the child's bicycle still on it.
        yard( 4.8f, -2.6f, 3.8f, { 72, 112, 92, 255 }, Color{ 120, 150, 124, 255 }, false );
        for ( int i = 0; i < 48; ++i )
        {
            const float a = i * 2.0f * PI / 48.0f;
            box( enamel, i % 2 ? Pale : Color{ 190, 110, 70, 255 },
                 place( 4.0f * cosf( a ), 0.026f, 2.15f * sinf( a ), -atan2f( 2.15f * cosf( a ), -4.0f * sinf( a ) ) ),
                 0.24f, 0.012f, 0.2f );
        }
        for ( float x : { -3.3f, -1.1f } )
            for ( float s : { -0.7f, 0.7f } )
                pipe( enamel, Scarlet, { { x, 0.0f, -0.7f + s }, { x, 2.7f, -0.7f } }, 0.08f );
        rod( enamel, Signal, -2.2f, 2.72f, -0.7f, 0.095f, 2.4f, 12 );
        for ( float c : { -2.7f, -1.7f } )
        {
            for ( float x : { c - 0.22f, c + 0.22f } )
                pipe( metal, Steel, { { x, 2.7f, -0.7f }, { x, 0.62f, -0.7f + ( c > -2.0f ? 0.4f : 0.0f ) } }, 0.018f );
            soft( enamel, Teal, place( c, 0.58f, -0.7f + ( c > -2.0f ? 0.4f : 0.0f ) ), 0.3f, 0.045f, 0.16f, 0.02f );
        }
        soft( enamel, Signal, MatrixMultiply( MatrixRotateX( 0.6f ), place( 0.3f, 0.92f, -0.55f ) ), 0.45f, 0.05f, 1.5f,
              0.02f );
        for ( float s : { -0.48f, 0.48f } )
        {
            pipe( enamel, Scarlet, { { 0.3f + s, 1.9f, -1.8f }, { 0.3f + s, 0.2f, 0.75f } }, 0.06f );
            pipe( enamel, Scarlet, { { 0.3f + s, 0.0f, -2.1f }, { 0.3f + s, 1.95f, -1.85f } }, 0.06f );
        }
        for ( int i = 0; i < 6; ++i ) rod( metal, Steel, 0.3f, 0.3f + i * 0.3f, -2.1f + i * 0.045f, 0.03f, 0.9f, 8 );
        for ( float x : { 1.4f, 3.8f } )
            for ( float s : { -0.9f, 0.9f } )
                pipe( enamel, Teal, { { x, 0.0f, -0.6f + s }, { x, 2.3f, -0.6f } }, 0.075f );
        rod( enamel, Teal, 2.6f, 2.3f, -0.6f, 0.08f, 2.4f, 10 );
        for ( float s : { -1.0f, 1.0f } )
        {
            for ( int i = 0; i <= 6; ++i )
                pipe( cloth, Signal,
                      { { 1.4f + i * 0.4f, 2.28f, -0.6f }, { 1.4f + i * 0.4f, 0.04f, -0.6f + s * 0.95f } }, 0.028f );
            for ( int k = 1; k < 5; ++k )
                pipe( cloth, Signal,
                      { { 1.4f, 2.28f - k * 0.45f, -0.6f + s * k * 0.19f },
                        { 3.8f, 2.28f - k * 0.45f, -0.6f + s * k * 0.19f } },
                      0.028f );
        }
        bicycle( -0.6f, 2.15f );
        ball( enamel, Scarlet, -1.6f, 0.24f, 0.8f, { 0.24f, 0.24f, 0.24f } );
        light( -2.0f, 3.4f, 1.0f, "amber", 4.6f, 6.0f );
        light( 2.4f, 3.4f, 1.0f, "soft", 4.0f, 6.0f );
        for ( float x : { -3.3f, -2.2f, -1.1f } ) block( x, -0.7f, 0.65f );
        for ( float z : { -1.6f, -0.4f, 0.6f } ) block( 0.3f, z, 0.65f );
        for ( float x : { 1.9f, 3.3f } )
            for ( float z : { -1.1f, -0.1f } ) block( x, z, 0.7f );
        block( -0.6f, 2.15f, 0.5f );
    }
    else if ( name == "ez_school" )
    {
        // A classroom moved as it stood: the board with its sums, three rows of small desks before it, the lockers at
        // the side with their drawings.
        yard( 4.8f, -2.0f, 3.8f, { 96, 120, 140, 255 }, Color{ 176, 180, 176, 255 }, false );
        side( 0.0f, -2.35f, 4.6f, 1.6f, Blue );
        soft( metal, Dark, place( -1.3f, 1.6f, -2.1f ), 2.3f, 1.0f, 0.08f, 0.03f );
        box( enamel, Color{ 44, 76, 64, 255 }, place( -1.3f, 1.6f, -2.0f ), 2.15f, 0.86f, 0.01f );
        for ( int i = 0; i < 24; ++i )
            box( enamel, Pale, place( -3.1f + ( i % 8 ) * 0.34f + rnd( i ) * 0.1f, 2.15f - ( i / 8 ) * 0.34f, -1.985f ),
                 0.05f + rnd( i + 30 ) * 0.1f, 0.022f, 0.006f );
        show( "class22", place( -0.15f, 1.25f, -2.0f ), 0.0f, 0.62f, 0.3f, 0.03f, false );
        for ( int r = 0; r < 3; ++r )
            for ( int c = 0; c < 4; ++c )
            {
                const float x = -3.4f + c * 1.4f, z = -0.8f + r * 1.25f, spin = ( rnd( r * 4 + c ) - 0.5f ) * 0.3f;
                soft( enamel, Signal, place( x, 0.66f, z, spin ), 0.46f, 0.035f, 0.3f, 0.02f );
                for ( float sx : { -0.36f, 0.36f } )
                    box( metal, Steel, place( x + sx, 0.33f, z, spin ), 0.025f, 0.32f, 0.2f );
                box( enamel, ( r + c ) % 2 ? Pale : Teal, place( x - 0.1f, 0.71f, z, spin + 0.3f ), 0.13f, 0.012f,
                     0.17f );
                chair( x, z + 0.55f, PI + spin * 2.0f, ( r + c ) % 3 ? Teal : Scarlet );
                block( x, z + 0.2f, 0.52f );
            }
        for ( int i = 0; i < 4; ++i )
        {
            const float x = 2.55f + i * 0.55f;
            soft( enamel, i % 2 ? Teal : Blue, place( x, 1.05f, -1.75f ), 0.26f, 1.05f, 0.3f, 0.025f );
            for ( int k = 0; k < 4; ++k )
                box( metal, Dark, place( x, 1.7f + k * 0.06f, -1.44f ), 0.14f, 0.012f, 0.004f );
            box( enamel, Pale, place( x, 1.4f, -1.442f ), 0.1f, 0.06f, 0.004f );
            if ( i == 1 )
            {
                box( enamel, Black, place( x, 1.0f, -1.44f ), 0.22f, 0.9f, 0.004f );
                box( enamel, Teal, place( x - 0.36f, 1.05f, -1.22f, -1.1f ), 0.24f, 1.0f, 0.018f );
                box( enamel, Pale, place( x - 0.31f, 1.3f, -1.19f, -1.1f ), 0.14f, 0.18f, 0.02f );
                box( cloth, Scarlet, place( x, 0.6f, -1.44f ), 0.15f, 0.26f, 0.02f );
            }
            block( x, -1.75f, 0.45f );
        }
        for ( float x : { -3.0f, -1.3f, 0.4f } ) block( x, -2.1f, 0.6f );
        light( -1.3f, 3.0f, -0.8f, "soft", 4.4f, 6.0f );
        light( 2.8f, 2.8f, 0.8f, "cold", 3.4f, 5.0f );
    }
    else if ( name == "ez_mirror" )
    {
        // The guidance mirror: a dish of segments six metres across in its gimbal that takes the Mill's pulse and throws
        // it on, the two pylons that turn it, their drives and the desk.
        yard( 4.6f, -2.4f, 2.8f, { 58, 64, 74, 255 }, Signal, true );
        cyl( metal, Dark, 0.0f, 0.0f, 0.0f, 1.7f, 0.35f, 26 );
        cyl( enamel, Signal, 0.0f, 0.35f, 0.0f, 0.65f, 0.75f, 18 );
        for ( float s : { -1.0f, 1.0f } )
        {
            truss( enamel, Signal, { s * 3.6f, 0.0f, 0.0f }, { s * 3.15f, 3.2f, 0.0f }, 0.28f, 0.055f );
            drum( metal, Iron, s * 3.1f, 3.2f, 0.0f, 0.42f, 0.4f, PI * 0.5f, 14 );
            soft( metal, Dark, place( s * 3.6f, 0.35f, 0.0f ), 0.6f, 0.35f, 0.9f, 0.07f );
            soft( enamel, Blue, place( s * 3.6f, 0.55f, 1.4f ), 0.45f, 0.55f, 0.38f, 0.06f );
            pipe( cloth, Black, { { s * 3.6f, 0.9f, 1.4f }, { s * 2.4f, 0.1f, 1.8f }, { s * 1.2f, 0.3f, 0.8f } },
                  0.06f );
            block( s * 3.6f, 0.0f, 0.9f );
            block( s * 3.6f, 1.4f, 0.55f );
        }
        const Matrix m = MatrixMultiply( MatrixRotateX( 1.0f ), place( 0.0f, 3.2f, 0.0f ) );
        metal.m_color = Dark;
        metal.cylinder( MatrixMultiply( MatrixTranslate( 0.0f, -0.2f, 0.0f ), m ), 2.95f, 0.2f, 28 );
        for ( int i = 0; i < 19; ++i )
        {
            const bool  outer = i >= 7;
            const float a = outer ? ( i - 7 ) * PI / 6.0f : i * PI / 3.0f, r = outer ? 2.25f : i == 6 ? 0.0f : 1.15f;
            enamel.m_color = tone( enamel, i % 2 ? Color{ 208, 228, 244, 255 } : Color{ 180, 204, 228, 255 } );
            enamel.cylinder( MatrixMultiply( MatrixTranslate( r * cosf( a ), 0.03f, r * sinf( a ) ), m ), 0.56f, 0.04f,
                             6 );
        }
        const Vector3 focus = Vector3Transform( { 0.0f, 1.8f, 0.0f }, m );
        for ( int i = 0; i < 3; ++i )
        {
            const float a = i * 2.094f + 0.4f;
            metal.m_color = Iron;
            metal.tube( { Vector3Transform( { 2.8f * cosf( a ), 0.0f, 2.8f * sinf( a ) }, m ), focus },
                        { 0.045f, 0.045f }, 6 );
        }
        m_kit.m_glows.push_back( { focus, { 0.16f, 0.16f, 0.16f }, Beam } );
        light( 0.0f, 4.2f, 1.8f, "red", 5.0f, 8.0f, 0.3f );
        light( 3.0f, 3.0f, 2.2f, "cold", 3.4f, 6.0f );
        desk( 1.9f, 2.2f, -0.3f, 0.7f, v, 1 );
        block( 1.9f, 2.2f, 0.7f );
        for ( float x : { -1.6f, 0.0f, 1.6f } )
            for ( float z : { -0.6f, 0.7f } ) block( x, z, 0.85f );
    }
    else if ( name == "ez_mass" )
    {
        // The mass meter: a cradle on its springs with a block in it as high as a man, the gantry over it, the great
        // dial that reads it.
        yard( 4.5f, -2.0f, 2.6f, { 58, 64, 74, 255 }, Signal, true );
        box( metal, Dark, place( -1.0f, 0.1f, 0.0f ), 2.7f, 0.1f, 1.55f );
        for ( float x : { -3.1f, -1.0f, 1.1f } )
            for ( float z : { -1.1f, 1.1f } )
                for ( int i = 0; i < 7; ++i )
                    arc( metal, i % 2 ? Signal : Color{ 222, 184, 60, 255 }, x, 0.24f + i * 0.12f, z, 0.28f, 0.0f,
                         2.0f * PI, 0.055f );
        soft( metal, Steel, place( -1.0f, 1.18f, 0.0f ), 2.5f, 0.13f, 1.5f, 0.06f );
        for ( float x : { -3.35f, 1.35f } ) soft( enamel, Rust, place( x, 1.75f, 0.0f ), 0.13f, 0.48f, 1.42f, 0.04f );
        lump( -1.6f, 2.15f, 0.0f, 1.35f, Ore, 0.25f );
        lump( 0.3f, 1.95f, 0.2f, 1.0f, Color{ 112, 92, 80, 255 }, 0.25f );
        for ( float x : { -3.6f, 1.6f } ) truss( enamel, Signal, { x, 0.0f, -1.6f }, { x, 3.6f, -1.6f }, 0.18f, 0.04f );
        truss( enamel, Signal, { -3.6f, 3.6f, -1.6f }, { 1.6f, 3.6f, -1.6f }, 0.18f, 0.04f );
        cyl( metal, Iron, 3.3f, 0.0f, -0.3f, 0.18f, 1.9f, 14 );
        drum( enamel, Signal, 3.3f, 2.8f, -0.3f, 1.15f, 0.22f, 0.0f, 32 );
        gauge( 3.3f, 2.8f, -0.14f, 0.96f, v % 2 ? 0.55f : -0.1f, true );
        show( "mass22", place( 3.3f, 1.35f, 0.0f ), 0.0f, 0.75f, 0.33f, 0.006f, false );
        light( -1.0f, 4.0f, 1.8f, "key", 4.6f, 8.0f );
        light( 3.2f, 3.2f, 1.2f, "amber", 2.8f, 4.0f );
        for ( float x : { -2.9f, -1.6f, -0.3f, 1.0f } )
            for ( float z : { -0.8f, 0.8f } ) block( x, z, 0.85f );
        block( 3.3f, -0.3f, 0.65f );
        // A block waiting its turn.
        lump( 3.2f, 0.55f, 1.7f, 0.7f, Ore, 0.25f );
        block( 3.2f, 1.7f, 0.75f );
        for ( float x : { -2.9f, -1.3f } )
        {
            lump( x, 0.45f, 2.0f, 0.55f, Color{ 112, 92, 80, 255 }, 0.25f );
            block( x, 2.0f, 0.65f );
        }
    }
    else if ( name == "ez_camp" )
    {
        // Someone rode along: a tent of foil between two bales, a sleeping bag, a little stove, air bottles, washing.
        for ( float x : { -2.1f, -0.1f } )
            soft( cloth, Color{ 150, 140, 104, 255 }, place( x, 0.45f, -0.8f ), 0.42f, 0.45f, 0.55f, 0.16f );
        rod( metal, Steel, -1.1f, 1.55f, -0.8f, 0.03f, 2.4f, 8 );
        for ( float x : { -2.25f, 0.05f } ) box( metal, Iron, place( x, 0.8f, -0.8f ), 0.03f, 0.8f, 0.03f );
        for ( float s : { -1.0f, 1.0f } )
            box( cloth, Color{ 196, 198, 204, 255 },
                 MatrixMultiply( MatrixRotateX( s * 0.72f ), place( -1.1f, 1.07f, -0.8f + s * 0.38f ) ), 1.05f, 0.62f,
                 0.012f );
        soft( cloth, Scarlet, place( -1.1f, 0.12f, -0.35f ), 0.75f, 0.1f, 0.42f, 0.09f );
        soft( cloth, Pale, place( -1.7f, 0.22f, -0.35f ), 0.18f, 0.08f, 0.2f, 0.07f );
        cyl( metal, Dark, 0.9f, 0.0f, 0.1f, 0.24f, 0.2f, 16 );
        glow( 0.9f, 0.23f, 0.1f, { 0.13f, 0.025f, 0.13f }, Warm );
        lathe( metal, Steel, 0.9f, 0.27f, 0.1f,
               { { 0.17f, 0.0f }, { 0.19f, 0.18f }, { 0.08f, 0.24f }, { 0.0f, 0.25f } }, 16 );
        for ( int i = 0; i < 4; ++i )
            lathe( enamel, Blue, 1.6f + ( i % 2 ) * 0.34f, 0.0f, -0.8f + ( i / 2 ) * 0.34f,
                   { { 0.14f, 0.0f }, { 0.15f, 0.7f }, { 0.0f, 0.84f } }, 14 );
        pipe( cloth, Black, { { 0.1f, 1.55f, -0.8f }, { 0.9f, 1.3f, -0.6f }, { 1.75f, 0.85f, -0.6f } }, 0.012f );
        box( cloth, Teal, place( 0.55f, 1.2f, -0.68f, 0.1f ), 0.18f, 0.22f, 0.012f );
        box( cloth, Signal, place( 1.0f, 1.08f, -0.62f, 0.1f ), 0.15f, 0.17f, 0.012f );
        for ( int i = 0; i < 6; ++i )
            cyl( enamel, i % 2 ? Scarlet : Pale, 0.2f + ( i % 3 ) * 0.2f, 0.0f, 0.75f + ( i / 3 ) * 0.2f, 0.07f, 0.13f,
                 10 );
        light( 0.9f, 0.9f, 0.4f, "amber", 4.0f, 4.0f, 0.4f );
        light( -1.0f, 2.4f, 1.2f, "key", 2.6f, 5.0f );
        block( -1.1f, -0.65f, 1.1f );
        block( 1.75f, -0.65f, 0.45f );
        block( 0.9f, 0.1f, 0.3f );
        // The bales stacked round as a wall against the draught and against being seen.
        for ( int i = 0; i < 7; ++i )
        {
            const float x = -2.7f + i * 0.9f;
            soft( cloth, i % 2 ? Color{ 126, 112, 84, 255 } : Color{ 92, 100, 96, 255 }, place( x, 0.42f, -1.75f ),
                  0.42f, 0.42f, 0.34f, 0.14f );
            if ( i % 3 != 1 )
                soft( cloth, Color{ 150, 134, 98, 255 }, place( x, 1.18f, -1.75f, rnd( i ) * 0.3f ), 0.4f, 0.34f, 0.32f,
                      0.13f );
            box( cloth, Black, place( x, 0.45f, -1.4f ), 0.035f, 0.42f, 0.012f );
            block( x, -1.75f, 0.48f );
        }
        for ( float z : { -0.9f, 0.1f } )
        {
            soft( cloth, Color{ 92, 100, 96, 255 }, place( -2.7f, 0.42f, z ), 0.34f, 0.42f, 0.46f, 0.14f );
            block( -2.7f, z, 0.5f );
        }
    }
    else if ( name == "ez_arms" )
    {
        // Two catcher arms reaching out over the edge, their claws open round a container of the stream; on deck the
        // winches that haul them in, the guide lines between.
        yard( 4.8f, -2.4f, 3.0f, { 40, 44, 52, 255 }, Signal, true );
        for ( float x : { -1.8f, 1.8f } )
        {
            soft( metal, Dark, place( x, 0.25f, 0.4f ), 1.1f, 0.25f, 0.8f, 0.06f );
            drum( enamel, Signal, x, 1.15f, 0.4f, 0.85f, 0.18f, PI * 0.5f, 22 );
            drum( metal, Iron, x, 1.15f, 0.4f, 0.55f, 1.2f, PI * 0.5f, 18 );
            for ( float s : { -0.6f, 0.6f } ) drum( enamel, Signal, x + s, 1.15f, 0.4f, 0.85f, 0.1f, PI * 0.5f, 22 );
            pipe( metal, Steel, { { x, 1.9f, 0.4f }, { x * 1.6f, 4.0f, -1.9f }, { x * 1.55f, 1.6f, -4.6f } }, 0.05f );
            block( x, 0.4f, 1.0f );
        }
        light( 0.0f, 3.6f, 1.8f, "amber", 5.0f, 8.0f );
        const float  z = -5.0f, y = 0.6f;
        const Matrix m = place( 0.4f, y, z - 0.6f, 0.25f );
        soft( enamel, v % 2 ? Teal : Rust, m, 1.7f, 0.75f, 0.75f, 0.08f );
        for ( int i = 0; i < 9; ++i )
            for ( float s : { -0.76f, 0.76f } )
                box( enamel, Color{ 92, 60, 48, 255 }, by( m, -1.4f + i * 0.35f, 0.0f, s ), 0.07f, 0.68f, 0.025f );
        for ( float sx : { -1.65f, 1.65f } )
            for ( float sy : { -0.7f, 0.7f } ) soft( metal, Dark, by( m, sx, sy, 0.7f ), 0.13f, 0.12f, 0.12f, 0.02f );
        for ( float s : { -1.0f, 1.0f } )
        {
            const Vector3 foot = { s * 3.0f, 0.9f, 0.3f }, elbow = { s * 4.5f, 3.4f, -1.9f },
                          wrist = { s * 2.9f, 1.4f, z + 0.3f };
            soft( metal, Dark, place( s * 3.0f, 0.45f, 0.45f ), 0.65f, 0.45f, 0.55f, 0.08f );
            truss( enamel, Signal, foot, elbow, 0.24f, 0.05f );
            truss( enamel, Signal, elbow, wrist, 0.18f, 0.04f );
            for ( const Vector3 &q : { foot, elbow, wrist } )
                ball( metal, Iron, q.x, q.y, q.z, { 0.34f, 0.34f, 0.34f }, 0.0f, 10 );
            pipe( metal, Steel, { { s * 2.5f, 0.9f, 0.3f }, { s * 3.6f, 2.3f, -1.3f } }, 0.1f );
            for ( int k = -1; k <= 1; ++k )
                pipe( metal, Steel,
                      { wrist,
                        { s * 2.55f, wrist.y + k * 0.95f, z - 0.3f },
                        { s * 1.85f, wrist.y - 0.6f + k * 0.95f, z - 0.55f } },
                      0.1f );
            glow( elbow.x, elbow.y + 0.42f, elbow.z, { 0.08f, 0.08f, 0.08f }, Vector4{ 5.0f, 0.4f, 0.2f, 0.0f } );
            block( s * 3.0f, 0.45f, 0.75f );
        }
        desk( 0.0f, 0.7f, 0.0f, 0.7f, v + 1, 1 );
        block( 0.0f, 0.7f, 0.65f );
        light( -3.0f, 2.8f, z + 2.4f, "cold", 7.0f, 8.0f );
        light( 3.0f, 2.8f, z + 2.4f, "amber", 7.0f, 8.0f );
    }
    else if ( name == "ez_gate" )
    {
        // The sorting gate: a portal eight metres wide with its eye, the roller bed under it, three chutes leading off
        // to the sides the catcher chooses, yellow and black all round.
        yard( 4.7f, -2.2f, 2.8f, { 40, 44, 52, 255 }, Signal, true );
        for ( float s : { -1.0f, 1.0f } )
        {
            soft( metal, Dark, place( s * 3.8f, 0.3f, 0.0f ), 0.55f, 0.3f, 0.8f, 0.07f );
            truss( enamel, Signal, { s * 3.8f, 0.3f, 0.0f }, { s * 3.8f, 3.6f, 0.0f }, 0.3f, 0.06f );
            block( s * 3.8f, 0.0f, 0.75f );
        }
        truss( enamel, Signal, { -3.8f, 3.6f, 0.0f }, { 3.8f, 3.6f, 0.0f }, 0.3f, 0.06f );
        soft( enamel, Dark, place( 0.0f, 3.25f, 0.25f ), 1.0f, 0.42f, 0.2f, 0.06f );
        show( "sort22", place( 0.0f, 3.25f, 0.25f ), 0.0f, 0.9f, 0.36f, 0.21f, false );
        for ( float x = -2.9f; x <= 3.0f; x += 1.45f ) glow( x, 3.2f, 0.0f, { 0.09f, 0.04f, 0.09f }, Beam );
        for ( int i = -9; i <= 9; ++i ) drum( metal, Steel, i * 0.34f, 0.5f, 0.0f, 0.14f, 1.9f, PI * 0.5f, 10 );
        for ( float z : { -1.02f, 1.02f } ) box( metal, Iron, place( 0.0f, 0.45f, z ), 3.3f, 0.12f, 0.07f );
        for ( float x : { -2.3f, 0.0f, 2.3f } )
        {
            box( enamel, Blue, MatrixMultiply( MatrixRotateX( 0.3f ), place( x, 0.42f, 1.85f ) ), 0.62f, 0.05f, 0.8f );
            for ( float s : { -0.66f, 0.66f } )
                box( enamel, Signal, MatrixMultiply( MatrixRotateX( 0.3f ), place( x + s, 0.55f, 1.85f ) ), 0.05f,
                     0.16f, 0.8f );
            lump( x + 0.1f, 0.6f, 1.6f, 0.35f, Ore );
        }
        lump( -1.2f, 1.05f, 0.0f, 0.75f, Ore, 0.25f );
        lump( 1.6f, 0.95f, 0.1f, 0.55f, Color{ 122, 100, 86, 255 }, 0.25f );
        light( -2.5f, 3.2f, 1.8f, "key", 4.4f, 7.0f );
        light( 2.5f, 3.2f, 1.8f, "amber", 4.0f, 7.0f );
        for ( float x : { -2.6f, -1.3f, 0.0f, 1.3f, 2.6f } )
        {
            block( x, 0.0f, 0.95f );
            block( x, 1.7f, 0.5f );
        }
    }
    else if ( name == "ez_f_chunks" )
    {
        // Loose lumps that have shaken out, and dust in a drift.
        for ( int i = 0; i < 26; ++i )
        {
            const float a = rnd( i + 1 ) * 6.28f, r = rnd( i + 31 );
            lump( r * cosf( a ) * 1.6f, 0.08f + ( 1.0f - r ) * 0.3f, r * sinf( a ) * 0.8f,
                  0.11f + 0.2f * ( 1.0f - r ) * rnd( i + 61 ), i % 6 ? Ore : Color{ 176, 140, 88, 255 } );
        }
        block( 0.0f, 0.0f, 0.75f );
    }
    else if ( name == "ez_f_picks" )
    {
        // The loaders' tools left behind: a rack of bars and shovels, a sample crate.
        box( metal, Iron, place( -0.5f, 0.06f, 0.0f ), 1.0f, 0.06f, 0.35f );
        for ( float x : { -1.4f, 0.4f } ) box( metal, Signal, place( x, 0.55f, 0.0f ), 0.05f, 0.55f, 0.05f );
        rod( metal, Signal, -0.5f, 1.05f, 0.0f, 0.04f, 1.85f, 8 );
        for ( int i = 0; i < 5; ++i )
        {
            const float x = -1.2f + i * 0.35f;
            pipe( metal, Steel, { { x, 0.12f, 0.3f }, { x, 1.25f, -0.02f } }, 0.025f );
            box( metal, Dark, place( x, 0.16f, 0.32f ), i % 2 ? 0.11f : 0.035f, 0.1f, 0.03f );
        }
        soft( enamel, Teal, place( 1.15f, 0.28f, 0.1f, 0.3f ), 0.42f, 0.28f, 0.34f, 0.04f );
        for ( int i = 0; i < 4; ++i ) lump( 1.0f + i * 0.11f, 0.6f, 0.1f, 0.09f, Ore );
        block( -0.5f, 0.0f, 0.7f );
        block( 1.15f, 0.1f, 0.45f );
    }
    else if ( name == "ez_f_boxes" )
    {
        // Packed boxes of pressed fibre with their tape and scrawled labels, one burst.
        const Color k[3] = { { 168, 148, 108, 255 }, { 142, 124, 92, 255 }, { 186, 168, 128, 255 } };
        for ( int i = 0; i < 6; ++i )
        {
            const bool  up = i > 3;
            const float x = up ? -0.6f + ( i - 4 ) * 0.9f : -1.15f + i * 0.75f, z = ( i % 2 ) * 0.2f - 0.1f;
            soft( cloth, k[( i + v ) % 3], place( x, up ? 0.85f : 0.3f, z, 0.25f * ( i % 3 - 1 ) ), 0.33f, 0.28f, 0.33f,
                  0.02f );
            box( enamel, Signal, place( x, up ? 1.135f : 0.585f, z, 0.25f * ( i % 3 - 1 ) ), 0.06f, 0.004f, 0.33f );
            box( enamel, Pale, place( x, up ? 0.85f : 0.3f, z + 0.34f, 0.25f * ( i % 3 - 1 ) ), 0.14f, 0.08f, 0.004f );
        }
        for ( int i = 0; i < 5; ++i )
            box( enamel, i % 2 ? Teal : Scarlet, place( 0.7f + i * 0.16f, 0.04f + i * 0.02f, 0.65f, i * 0.8f ), 0.11f,
                 0.02f, 0.15f );
        block( -0.75f, 0.0f, 0.65f );
        block( 0.6f, 0.0f, 0.65f );
    }
    else if ( name == "ez_f_bedding" )
    {
        // Mattresses strapped, a rolled quilt, a pillow with a pattern.
        for ( int i = 0; i < 3; ++i )
            soft( cloth, i % 2 ? Pale : Cloth, place( -0.3f, 0.14f + i * 0.2f, 0.0f, 0.04f * i ), 1.1f, 0.09f, 0.55f,
                  0.08f );
        for ( float x : { -0.9f, 0.3f } ) box( cloth, Signal, place( x, 0.34f, 0.0f ), 0.04f, 0.32f, 0.57f );
        rod( cloth, Scarlet, -0.3f, 0.82f, 0.0f, 0.2f, 1.4f, 14 );
        soft( cloth, Signal, place( 1.35f, 0.24f, 0.1f, 0.5f ), 0.34f, 0.2f, 0.28f, 0.18f );
        block( -0.75f, 0.0f, 0.65f );
        block( 0.45f, 0.0f, 0.65f );
    }
    else if ( name == "ez_f_kitchen" )
    {
        // A galley taken out whole: the range with its two plates and pots, the cold cupboard beside it.
        soft( enamel, Pale, place( -0.6f, 0.45f, 0.0f ), 0.75f, 0.45f, 0.38f, 0.04f );
        for ( float x : { -0.95f, -0.25f } )
        {
            cyl( metal, Black, x, 0.9f, 0.0f, 0.24f, 0.03f, 18 );
            lathe( metal, Steel, x, 0.93f, 0.0f, { { 0.18f, 0.0f }, { 0.2f, 0.22f }, { 0.0f, 0.24f } }, 16 );
        }
        for ( int i = 0; i < 3; ++i ) drum( metal, Dark, -1.0f + i * 0.4f, 0.7f, 0.39f, 0.05f, 0.04f, 0.0f, 10 );
        soft( enamel, Teal, place( 0.65f, 0.75f, -0.05f ), 0.38f, 0.75f, 0.36f, 0.08f );
        box( metal, Steel, place( 0.4f, 0.9f, 0.33f ), 0.022f, 0.3f, 0.03f );
        box( enamel, Signal, place( 0.75f, 1.2f, 0.315f, 0.0f ), 0.1f, 0.13f, 0.004f );
        for ( int i = 0; i < 4; ++i )
            cyl( enamel, i % 2 ? Scarlet : Signal, -1.1f + i * 0.2f, 0.0f, 0.65f, 0.08f, 0.1f, 12 );
        block( -0.6f, 0.0f, 0.75f );
        block( 0.65f, 0.0f, 0.45f );
    }
    else if ( name == "ez_f_toys" )
    {
        // A toy box tipped open: blocks, a ball, a soft animal, a little ship.
        soft( enamel, Signal, place( -0.8f, 0.3f, 0.0f, 0.3f ), 0.5f, 0.3f, 0.34f, 0.05f );
        const Color k[4] = { Scarlet, Teal, Signal, Cloth };
        for ( int i = 0; i < 9; ++i )
            soft( enamel, k[i % 4],
                  place( 0.1f + rnd( i + 3 ) * 1.3f, 0.09f, ( rnd( i + 13 ) - 0.5f ) * 1.2f, i * 0.7f ), 0.09f, 0.09f,
                  0.09f, 0.015f );
        ball( enamel, Teal, 0.2f, 0.22f, 0.55f, { 0.22f, 0.22f, 0.22f } );
        ball( cloth, Color{ 180, 140, 100, 255 }, -0.2f, 0.25f, -0.4f, { 0.2f, 0.24f, 0.18f } );
        ball( cloth, Color{ 180, 140, 100, 255 }, -0.2f, 0.58f, -0.4f, { 0.16f, 0.15f, 0.15f } );
        for ( float s : { -0.12f, 0.12f } )
            ball( cloth, Color{ 180, 140, 100, 255 }, -0.2f + s, 0.73f, -0.4f, { 0.06f, 0.06f, 0.05f } );
        soft( enamel, Pale, place( 1.1f, 0.3f, -0.5f, 0.6f ), 0.3f, 0.09f, 0.1f, 0.08f );
        block( -0.8f, 0.0f, 0.55f );
        block( 0.7f, 0.0f, 0.6f );
    }
    else if ( name == "ez_f_cases" )
    {
        // Suitcases stood by the door and never carried off.
        const Color k[4] = { Cloth, Scarlet, Teal, { 120, 96, 70, 255 } };
        for ( int i = 0; i < 4; ++i )
        {
            const float x = -1.1f + i * 0.72f, h = 0.3f + 0.12f * ( i % 3 );
            soft( enamel, k[( i + v ) % 4], place( x, h, ( i % 2 ) * 0.2f, 0.2f * ( i % 3 - 1 ) ), 0.3f, h, 0.13f,
                  0.06f );
            hoop( metal, Black, x, 2.0f * h, ( i % 2 ) * 0.2f, 0.11f, 0.0f, PI, 0.022f );
            box( enamel, Pale, place( x + 0.08f, h, ( i % 2 ) * 0.2f + 0.14f, 0.2f * ( i % 3 - 1 ) ), 0.08f, 0.06f,
                 0.004f );
        }
        block( -0.55f, 0.1f, 0.6f );
        block( 0.75f, 0.1f, 0.6f );
    }
    else if ( name == "ez_f_segments" )
    {
        // Spare segments for the mirror in a padded frame.
        box( metal, Dark, place( 0.0f, 0.08f, 0.0f ), 1.35f, 0.08f, 0.5f );
        for ( int i = 0; i < 3; ++i )
        {
            const Matrix m = MatrixMultiply( MatrixRotateX( 1.4f ), place( -0.85f + i * 0.85f, 0.65f, 0.0f ) );
            metal.m_color = Iron;
            metal.cylinder( m, 0.5f, 0.07f, 6 );
            enamel.m_color = tone( enamel, { 196, 220, 244, 255 } );
            enamel.cylinder( MatrixMultiply( MatrixTranslate( 0.0f, 0.075f, 0.0f ), m ), 0.43f, 0.015f, 6 );
        }
        for ( float x : { -1.35f, 1.35f } ) box( enamel, Signal, place( x, 0.5f, -0.3f ), 0.05f, 0.45f, 0.05f );
        block( -0.7f, 0.0f, 0.65f );
        block( 0.7f, 0.0f, 0.65f );
    }
    else if ( name == "ez_f_cells" )
    {
        // Power cells on their sled, the leads to the instrument.
        box( metal, Iron, place( 0.0f, 0.07f, 0.0f ), 1.15f, 0.07f, 0.55f );
        for ( int i = 0; i < 4; ++i )
        {
            const float x = -0.78f + i * 0.52f;
            soft( enamel, Signal, place( x, 0.55f, 0.0f ), 0.21f, 0.42f, 0.42f, 0.04f );
            box( metal, Black, place( x, 0.98f, 0.0f ), 0.17f, 0.02f, 0.34f );
            glow( x, 0.7f, 0.43f, { 0.09f, 0.025f, 0.006f }, i % 3 ? Vector4{ 0.4f, 3.6f, 0.6f, 0.0f } : Warm );
            pipe( cloth, Black, { { x, 1.0f, -0.2f }, { x + 0.3f, 1.2f, -0.45f }, { x + 0.5f, 0.1f, -0.75f } }, 0.03f );
        }
        block( -0.55f, 0.0f, 0.65f );
        block( 0.55f, 0.0f, 0.65f );
    }
    else if ( name == "ez_f_plates" )
    {
        // Torn plates of a container that did not make it.
        for ( int i = 0; i < 5; ++i )
        {
            const Matrix m =
                MatrixMultiply( MatrixRotateX( 0.12f * ( i - 2 ) ),
                                place( -0.9f + i * 0.45f, 0.1f + i * 0.09f, ( i % 2 ) * 0.3f - 0.15f, i * 0.9f ) );
            box( enamel, i % 2 ? Rust : Blue, m, 0.75f, 0.025f, 0.42f );
            for ( int k = 0; k < 4; ++k )
                box( enamel, i % 2 ? Rust : Blue, by( m, -0.55f + k * 0.36f, 0.04f, 0.0f ), 0.05f, 0.025f, 0.4f );
        }
        block( -0.5f, 0.0f, 0.75f );
        block( 0.6f, 0.0f, 0.65f );
    }
    else if ( name == "ez_f_chains" )
    {
        // Chain in heaps and two great hooks.
        for ( int c = 0; c < 2; ++c )
            for ( int k = 0; k < 5; ++k )
                arc( metal, k % 2 ? Steel : Iron, -0.8f + c * 1.6f + 0.05f * k, 0.05f + k * 0.07f, 0.04f * k,
                     0.5f - k * 0.07f, 0.0f, 2.0f * PI, 0.055f );
        for ( float x : { -0.1f, 0.25f } )
        {
            arc( enamel, Signal, x, 0.09f, 0.65f, 0.22f, 0.4f, 5.0f, 0.075f );
            soft( enamel, Signal, place( x + 0.25f, 0.1f, 0.5f, 0.6f ), 0.07f, 0.08f, 0.2f, 0.03f );
        }
        block( -0.8f, 0.0f, 0.55f );
        block( 0.8f, 0.0f, 0.55f );
    }
    else if ( name == "ez_f_gear" )
    {
        // What the crew brought: air bottles strapped to a board, kit bags, the plan drawn on a slate.
        box( metal, Iron, place( -0.5f, 0.05f, 0.0f ), 0.9f, 0.05f, 0.55f );
        for ( int i = 0; i < 6; ++i )
        {
            const float z = -0.4f + i * 0.16f;
            rod( enamel, i % 3 ? Teal : Pale, -0.5f, 0.2f, z, 0.075f, 1.45f, 10 );
        }
        for ( float x : { -0.95f, -0.05f } ) box( cloth, Signal, place( x, 0.29f, 0.0f ), 0.04f, 0.012f, 0.52f );
        soft( cloth, Cloth, place( 0.95f, 0.23f, -0.2f, 0.6f ), 0.3f, 0.22f, 0.45f, 0.17f );
        soft( cloth, Scarlet, place( 1.45f, 0.19f, 0.3f, -0.4f ), 0.26f, 0.18f, 0.4f, 0.14f );
        box( enamel, Black, place( 0.6f, 0.03f, 0.55f, 0.3f ), 0.3f, 0.02f, 0.2f );
        glow( 0.6f, 0.06f, 0.55f, { 0.22f, 0.006f, 0.14f }, Vector4{ 0.3f, 1.6f, 2.4f, 0.0f } );
        block( -0.5f, 0.0f, 0.75f );
        block( 1.15f, 0.0f, 0.55f );
    }
    else
        return false;
    return true;
}

}   // namespace spaceopera
