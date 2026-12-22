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

    if ( name == "ez_side" )
    {
        // Half a container's wall left standing at the edge.
        side( 0.0f, 0.12f, 1.9f, 0.95f, v % 3 == 0 ? Rust : v % 3 == 1 ? Blue : Teal );
        show( "cont22", place( -0.5f, 0.55f, 0.12f ), 0.0f, 0.55f, 0.26f, 0.09f, false );
        for ( float x : { -1.3f, 0.0f, 1.3f } ) block( x, 0.12f, 0.35f );
    }
    else if ( name == "ez_rig" )
    {
        // The jump rig on its frame: two packs with their nozzles in the harness, the fuel bottles, the tether drum.
        for ( float x : { -2.0f, 2.0f } )
        {
            truss( enamel, Signal, { x, 0.0f, -0.4f }, { x * 0.9f, 2.6f, 0.0f }, 0.13f, 0.03f );
            truss( enamel, Signal, { x, 0.0f, 0.5f }, { x * 0.9f, 2.6f, 0.0f }, 0.13f, 0.03f );
            block( x, 0.0f, 0.5f );
        }
        rod( enamel, Signal, 0.0f, 2.65f, 0.0f, 0.12f, 4.0f, 14 );
        for ( int i = 0; i < 3; ++i )
        {
            const float x = -1.15f + i * 1.15f;
            for ( float s : { -0.18f, 0.18f } )
                pipe( cloth, Dark, { { x + s, 2.6f, 0.0f }, { x + s, 1.75f, 0.0f } }, 0.025f );
            soft( enamel, i == 1 ? Scarlet : Pale, place( x, 1.3f, 0.0f ), 0.34f, 0.45f, 0.22f, 0.12f );
            for ( float s : { -0.22f, 0.22f } )
            {
                lathe( metal, Steel, x + s, 0.6f, 0.0f, { { 0.17f, 0.0f }, { 0.09f, 0.22f }, { 0.0f, 0.24f } }, 14 );
                glow( x + s, 0.66f, 0.12f, { 0.035f, 0.012f, 0.012f }, i == 1 ? Warm : Cold );
                lathe( enamel, Blue, x + s, 1.25f, -0.28f, { { 0.11f, 0.0f }, { 0.12f, 0.55f }, { 0.0f, 0.66f } }, 12 );
            }
            for ( float s : { -0.2f, 0.2f } ) box( cloth, Black, place( x + s, 1.3f, 0.23f ), 0.035f, 0.44f, 0.01f );
        }
        drum( metal, Iron, 0.0f, 0.4f, 0.85f, 0.38f, 0.5f, PI * 0.5f, 22 );
        drum( cloth, Signal, 0.0f, 0.4f, 0.85f, 0.3f, 0.56f, PI * 0.5f, 22 );
        light( 0.0f, 3.0f, 1.2f, "cold", 5.0f, 6.0f );
        block( 0.0f, 0.85f, 0.5f );
        block( 0.0f, 0.0f, 0.8f );
    }
    else if ( name == "ez_raw" )
    {
        // Raw blocks as they were cut from the moon, stacked two high, their seam of metal catching the light.
        for ( int i = 0; i < 7; ++i )
        {
            const bool  up = i > 3;
            const float x = up ? -1.7f + ( i - 4 ) * 1.6f : -2.4f + i * 1.6f, z = ( i % 2 ) * 0.35f - 0.15f;
            lump( x, up ? 1.5f : 0.62f, z, up ? 0.7f : 0.92f, i % 3 ? Ore : Color{ 112, 92, 80, 255 }, 0.22f );
            for ( int k = 0; k < 4; ++k )
                lump( x + ( rnd( i * 5 + k ) - 0.5f ) * 1.0f, ( up ? 1.75f : 1.05f ) + rnd( k + i ) * 0.2f, z + 0.5f,
                      0.09f, Color{ 190, 150, 90, 255 }, 0.5f );
        }
        for ( int i = 0; i < 12; ++i )
            lump( ( rnd( i + 40 ) - 0.5f ) * 6.0f, 0.12f, 1.0f + rnd( i + 60 ) * 0.5f, 0.12f + rnd( i ) * 0.1f, Ore );
        for ( float x : { -3.1f, 3.1f } ) side( x, 0.0f, 0.2f, 1.2f, Rust );
        light( 0.0f, 2.8f, 1.8f, "key", 4.0f, 6.0f );
        for ( float x : { -2.4f, -0.8f, 0.8f, 2.4f } ) block( x, 0.1f, 0.95f );
    }
    else if ( name == "ez_net" )
    {
        // A heap of crushed ore held down under a cargo net, its hooks in the floor.
        for ( int i = 0; i < 120; ++i )
        {
            const float a = rnd( i + 1 ) * 6.28f, r = sqrtf( rnd( i + 200 ) );
            const float x = r * cosf( a ) * 2.6f, z = r * sinf( a ) * 1.35f;
            const float y = ( 1.0f - r * r ) * 1.15f + 0.08f;
            lump( x, y, z, 0.17f + rnd( i + 400 ) * 0.14f, i % 4 ? Ore : Color{ 122, 100, 86, 255 } );
        }
        auto high = [&]( float x, float z )
        { return fmaxf( 0.02f, ( 1.0f - x * x / 6.76f - z * z / 1.82f ) * 1.22f + 0.32f ); };
        for ( int i = -5; i <= 5; ++i )
        {
            std::vector<Vector3> path;
            for ( int k = -6; k <= 6; ++k ) path.push_back( { i * 0.48f, high( i * 0.48f, k * 0.25f ), k * 0.25f } );
            pipe( cloth, Signal, path, 0.025f );
        }
        for ( int k = -3; k <= 3; ++k )
        {
            std::vector<Vector3> path;
            for ( int i = -10; i <= 10; ++i ) path.push_back( { i * 0.27f, high( i * 0.27f, k * 0.4f ), k * 0.4f } );
            pipe( cloth, Signal, path, 0.025f );
        }
        for ( float x : { -2.8f, 0.0f, 2.8f } )
            for ( float z : { -1.55f, 1.55f } ) hoop( metal, Steel, x, 0.03f, z, 0.11f, 0.0f, PI, 0.028f );
        light( 0.0f, 2.8f, 1.8f, "key", 4.0f, 6.0f );
        for ( float x : { -1.7f, 0.0f, 1.7f } ) block( x, 0.0f, 1.25f );
    }
    else if ( name == "ez_slag" )
    {
        // Slag in its skip: black clinker, still glowing in the cracks.
        for ( float z : { -1.0f, 1.0f } )
            box( rust, Color{ 120, 70, 50, 255 }, place( 0.0f, 0.55f, z, 0.0f, z > 0 ? 0.25f : -0.25f ), 1.8f, 0.55f,
                 0.06f );
        for ( float x : { -1.85f, 1.85f } )
            box( rust, Color{ 108, 62, 46, 255 }, place( x, 0.55f, 0.0f ), 0.07f, 0.55f, 0.95f );
        for ( float x : { -1.85f, 1.85f } )
            for ( float z : { -1.1f, 1.1f } ) soft( metal, Dark, place( x, 1.14f, z ), 0.16f, 0.11f, 0.16f, 0.03f );
        for ( int i = 0; i < 60; ++i )
        {
            const float x = ( rnd( i + 3 ) - 0.5f ) * 3.2f, z = ( rnd( i + 103 ) - 0.5f ) * 1.6f;
            lump( x, 0.85f + rnd( i + 203 ) * 0.4f * ( 1.0f - fabsf( x ) / 2.0f ), z, 0.2f + rnd( i ) * 0.12f,
                  Color{ 46, 42, 44, 255 }, 0.55f );
        }
        for ( int i = 0; i < 16; ++i )
            glow( ( rnd( i + 9 ) - 0.5f ) * 2.8f, 1.1f + rnd( i + 19 ) * 0.2f, ( rnd( i + 29 ) - 0.5f ) * 1.3f,
                  { 0.05f, 0.02f, 0.05f }, Vector4{ 6.0f, 1.6f, 0.2f, 0.0f } );
        light( 0.0f, 1.9f, 0.6f, "fire", 4.0f, 5.0f, 0.3f );
        for ( float x : { -1.3f, 0.0f, 1.3f } ) block( x, 0.0f, 1.1f );
    }
    else if ( name == "ez_tipped" )
    {
        // A small skip thrown on its side, its load poured out fan-wise.
        const Matrix m = MatrixMultiply( MatrixRotateZ( 1.3f ), place( -2.0f, 0.95f, -0.2f, 0.15f ) );
        soft( enamel, Blue, m, 0.95f, 1.3f, 0.9f, 0.06f );
        for ( int i = 0; i < 6; ++i )
            for ( float s : { -0.93f, 0.93f } )
                box( enamel, Color{ 62, 72, 84, 255 }, by( m, -0.8f + i * 0.32f, 0.0f, s ), 0.06f, 1.2f, 0.03f );
        for ( float sy : { -1.3f, 1.3f } )
            for ( float sx : { -0.95f, 0.95f } ) soft( metal, Dark, by( m, sx, sy, 0.9f ), 0.13f, 0.13f, 0.11f, 0.02f );
        box( enamel, Black, by( m, -0.96f, 0.0f, 0.0f ), 0.01f, 1.15f, 0.75f );
        for ( int i = 0; i < 80; ++i )
        {
            const float t = rnd( i + 5 ), w = ( rnd( i + 105 ) - 0.5f ) * ( 0.6f + 1.8f * t );
            lump( -0.8f + t * 3.8f, ( 1.0f - t ) * 0.5f + 0.08f, w, 0.12f + rnd( i + 205 ) * 0.2f * ( 1.1f - t ),
                  i % 5 ? Ore : Color{ 176, 140, 88, 255 } );
        }
        light( 0.5f, 2.6f, 1.8f, "key", 4.0f, 6.0f );
        block( -2.1f, -0.2f, 1.2f );
        block( 0.0f, 0.0f, 0.8f );
        block( 1.3f, 0.0f, 0.6f );
    }
    else if ( name == "ez_living" )
    {
        // A living room lifted out whole: the rug-pattern mat, the sofa, the table laid for supper, chairs, the shelf of
        // books, a standing lamp still lit.
        box( cloth, Color{ 148, 90, 74, 255 }, place( 0.0f, 0.012f, 0.1f ), 2.8f, 0.012f, 1.55f );
        for ( float x : { -2.5f, 2.5f } ) box( cloth, Signal, place( x, 0.03f, 0.1f ), 0.09f, 0.006f, 1.5f );
        soft( cloth, Teal, place( -1.5f, 0.35f, -0.85f ), 0.95f, 0.2f, 0.42f, 0.14f );
        soft( cloth, Teal, place( -1.5f, 0.72f, -1.2f ), 0.95f, 0.35f, 0.14f, 0.1f );
        for ( float s : { -1.0f, 1.0f } )
            soft( cloth, Teal, place( -1.5f + s * 0.95f, 0.6f, -0.85f ), 0.14f, 0.2f, 0.42f, 0.1f );
        soft( cloth, Signal, place( -1.95f, 0.64f, -0.9f, 0.3f ), 0.2f, 0.18f, 0.1f, 0.09f );
        cyl( metal, Steel, 0.55f, 0.0f, 0.25f, 0.07f, 0.72f, 10 );
        cyl( enamel, Pale, 0.55f, 0.72f, 0.25f, 0.72f, 0.06f, 28 );
        for ( int i = 0; i < 3; ++i )
        {
            const float a = i * 2.1f + 0.3f;
            cyl( enamel, Blue, 0.55f + 0.42f * cosf( a ), 0.78f, 0.25f + 0.42f * sinf( a ), 0.14f, 0.02f, 16 );
            cyl( enamel, Scarlet, 0.55f + 0.24f * cosf( a + 0.5f ), 0.78f, 0.25f + 0.24f * sinf( a + 0.5f ), 0.05f,
                 0.12f, 10 );
        }
        chair( -0.35f, 0.35f, PI * 0.5f, Signal );
        chair( 1.45f, 0.2f, -PI * 0.5f, Signal );
        chair( 0.6f, 1.2f, PI, Signal );
        soft( metal, Dark, place( 1.9f, 0.95f, -1.15f ), 0.85f, 0.95f, 0.2f, 0.03f );
        for ( int s = 0; s < 4; ++s )
        {
            box( enamel, Pale, place( 1.9f, 0.14f + s * 0.45f, -0.94f ), 0.8f, 0.018f, 0.04f );
            for ( float x = 1.18f; x < 2.6f; )
            {
                const float w = 0.035f + rnd( (unsigned)( x * 40 ) + s * 13 ) * 0.04f;
                const Color books[4] = { Scarlet, Blue, Signal, Teal };
                box( enamel, books[( (int)( x * 31 ) + s ) % 4], place( x + w, 0.34f + s * 0.45f, -0.95f ), w * 0.9f,
                     0.15f + rnd( (unsigned)( x * 17 ) ) * 0.05f, 0.1f );
                x += 2.0f * w + 0.01f;
            }
        }
        cyl( metal, Dark, -2.75f, 0.0f, 0.2f, 0.18f, 0.05f, 16 );
        cyl( metal, Steel, -2.75f, 0.05f, 0.2f, 0.022f, 1.5f, 8 );
        lathe( cloth, Color{ 228, 196, 130, 255 }, -2.75f, 1.45f, 0.2f,
               { { 0.34f, 0.0f }, { 0.18f, 0.3f }, { 0.0f, 0.32f } }, 20 );
        glow( -2.75f, 1.47f, 0.2f, { 0.12f, 0.03f, 0.12f }, Warm );
        light( -2.6f, 1.5f, 0.4f, "amber", 5.0f, 5.0f );
        light( 0.6f, 2.8f, 1.6f, "key", 3.4f, 5.0f );
        block( -1.5f, -0.9f, 0.9f );
        block( 0.55f, 0.25f, 0.95f );
        block( 1.9f, -1.1f, 0.8f );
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
        // A playground from a station deck: a swing frame with one swing hanging, a slide, a climbing dome, and the
        // child's bicycle in front.
        box( cloth, Color{ 72, 112, 92, 255 }, place( 0.0f, 0.015f, -0.1f ), 3.1f, 0.015f, 1.6f );
        for ( float x : { -2.8f, -1.0f } )
            for ( float s : { -0.55f, 0.55f } )
                pipe( enamel, Scarlet, { { x, 0.0f, -0.8f + s }, { x, 2.1f, -0.8f } }, 0.06f );
        rod( enamel, Signal, -1.9f, 2.12f, -0.8f, 0.07f, 1.95f, 12 );
        for ( float x : { -2.35f, -2.05f } ) pipe( metal, Steel, { { x, 2.1f, -0.8f }, { x, 0.55f, -0.8f } }, 0.012f );
        soft( enamel, Teal, place( -2.2f, 0.52f, -0.8f ), 0.22f, 0.035f, 0.13f, 0.02f );
        for ( float x : { -1.55f, -1.3f } )
            pipe( metal, Steel, { { x, 2.1f, -0.8f }, { x + 0.25f, 0.9f, -0.8f } }, 0.012f );
        soft( enamel, Signal, MatrixMultiply( MatrixRotateX( 0.55f ), place( 1.0f, 0.66f, -0.45f ) ), 0.34f, 0.04f,
              1.05f, 0.02f );
        for ( float s : { -0.34f, 0.34f } )
            pipe( enamel, Scarlet, { { 1.0f + s, 1.25f, -1.35f }, { 1.0f + s, 0.14f, 0.45f } }, 0.045f );
        for ( int i = 0; i < 5; ++i ) rod( metal, Steel, 1.0f, 0.2f + i * 0.23f, -1.55f, 0.022f, 0.62f, 8 );
        for ( float s : { -0.34f, 0.34f } )
            pipe( enamel, Scarlet, { { 1.0f + s, 0.0f, -1.55f }, { 1.0f + s, 1.3f, -1.4f } }, 0.045f );
        for ( int i = 0; i < 4; ++i )
        {
            const float          a = i * PI / 4.0f;
            std::vector<Vector3> path;
            for ( int k = 0; k <= 10; ++k )
            {
                const float t = PI * k / 10.0f;
                path.push_back( { 2.45f + 0.75f * cosf( t ) * cosf( a ), 0.85f * sinf( t ),
                                  -0.55f + 0.75f * cosf( t ) * sinf( a ) } );
            }
            pipe( enamel, i % 2 ? Teal : Signal, path, 0.035f );
        }
        bicycle( 0.0f, 0.95f );
        ball( enamel, Scarlet, -0.95f, 0.17f, 0.75f, { 0.17f, 0.17f, 0.17f } );
        light( 0.0f, 2.8f, 1.6f, "amber", 4.6f, 6.0f );
        block( -2.8f, -0.8f, 0.45f );
        block( -1.0f, -0.8f, 0.45f );
        block( 1.0f, -0.6f, 0.65f );
        block( 2.45f, -0.55f, 0.85f );
        block( 0.0f, 0.95f, 0.45f );
    }
    else if ( name == "ez_school" )
    {
        // A school's lockers in a row, some doors open with their drawings, and the desks piled beside them.
        for ( int i = 0; i < 8; ++i )
        {
            const float x = -2.6f + i * 0.5f;
            soft( enamel, i % 2 ? Teal : Blue, place( x, 0.95f, -0.8f ), 0.235f, 0.95f, 0.27f, 0.025f );
            for ( int k = 0; k < 4; ++k )
                box( metal, Dark, place( x, 1.55f + k * 0.05f, -0.52f ), 0.13f, 0.01f, 0.004f );
            box( enamel, Pale, place( x, 1.28f, -0.522f ), 0.09f, 0.055f, 0.004f );
            if ( i == 2 || i == 5 )
            {
                box( enamel, Black, place( x, 0.9f, -0.52f ), 0.2f, 0.82f, 0.004f );
                box( enamel, i == 2 ? Teal : Blue, place( x - 0.33f, 0.95f, -0.32f, -1.1f ), 0.22f, 0.92f, 0.015f );
                box( enamel, Pale, place( x - 0.29f, 1.2f, -0.29f, -1.1f ), 0.13f, 0.16f, 0.018f );
                box( cloth, Scarlet, place( x, 0.55f, -0.52f ), 0.14f, 0.24f, 0.02f );
            }
        }
        for ( int i = 0; i < 3; ++i )
        {
            const float y = 0.55f + i * 0.5f, x = 2.05f + i * 0.08f, spin = -0.2f + i * 0.35f;
            soft( enamel, Signal, place( x, y, -0.4f, spin ), 0.55f, 0.04f, 0.36f, 0.02f );
            for ( float sx : { -0.45f, 0.45f } )
                box( metal, Steel, place( x + sx, y - 0.22f, -0.4f, spin ), 0.022f, 0.2f, 0.022f );
        }
        chair( 0.0f, 0.55f, 0.5f, Scarlet );
        chair( 0.8f, 0.8f, -0.8f, Signal );
        chair( -1.6f, 0.7f, 2.4f, Teal );
        show( "class22", place( -0.3f, 2.25f, -0.82f ), 0.0f, 0.75f, 0.3f, 0.3f, false );
        light( 0.0f, 2.8f, 1.4f, "cold", 4.4f, 6.0f );
        for ( float x : { -2.3f, -1.3f, -0.3f, 0.7f } ) block( x, -0.8f, 0.6f );
        block( 2.1f, -0.4f, 0.7f );
    }
    else if ( name == "ez_mirror" )
    {
        // The guidance mirror: a dish of segments in its gimbal that takes the Mill's pulse and throws it on.
        cyl( metal, Dark, 0.0f, 0.0f, 0.0f, 1.0f, 0.25f, 26 );
        cyl( enamel, Signal, 0.0f, 0.25f, 0.0f, 0.4f, 0.55f, 18 );
        for ( float s : { -1.0f, 1.0f } )
        {
            truss( enamel, Signal, { s * 0.3f, 0.8f, 0.0f }, { s * 1.65f, 2.0f, 0.0f }, 0.12f, 0.03f );
            drum( metal, Iron, s * 1.62f, 2.0f, 0.0f, 0.2f, 0.18f, PI * 0.5f, 14 );
            block( s * 1.3f, 0.0f, 0.5f );
        }
        const Matrix m = MatrixMultiply( MatrixRotateX( 1.0f ), place( 0.0f, 2.0f, 0.0f ) );
        metal.m_color = Dark;
        metal.cylinder( MatrixMultiply( MatrixTranslate( 0.0f, -0.12f, 0.0f ), m ), 1.55f, 0.12f, 24 );
        for ( int i = 0; i < 7; ++i )
        {
            const float a = i * PI / 3.0f, r = i == 6 ? 0.0f : 1.0f;
            enamel.m_color = tone( enamel, i % 2 ? Color{ 208, 228, 244, 255 } : Color{ 180, 204, 228, 255 } );
            enamel.cylinder( MatrixMultiply( MatrixTranslate( r * cosf( a ), 0.02f, r * sinf( a ) ), m ), 0.5f, 0.03f,
                             6 );
        }
        const Vector3 focus = Vector3Transform( { 0.0f, 1.0f, 0.0f }, m );
        for ( int i = 0; i < 3; ++i )
        {
            const float a = i * 2.094f + 0.4f;
            metal.m_color = Iron;
            metal.tube( { Vector3Transform( { 1.45f * cosf( a ), 0.0f, 1.45f * sinf( a ) }, m ), focus },
                        { 0.025f, 0.025f }, 6 );
        }
        m_kit.m_glows.push_back( { focus, { 0.1f, 0.1f, 0.1f }, Beam } );
        for ( int i = 1; i < 30; ++i )
            glow( 0.0f, 2.45f + i * 0.14f, 0.7f + i * 0.02f, { 0.025f, 0.07f, 0.025f }, Beam );
        light( 0.0f, 3.0f, 1.2f, "red", 5.0f, 6.0f, 0.3f );
        light( 1.8f, 2.4f, 1.8f, "cold", 3.4f, 6.0f );
        desk( 2.6f, 0.4f, -0.4f, 0.55f, v, 1 );
        block( 2.6f, 0.4f, 0.55f );
        block( 0.0f, 0.0f, 1.0f );
    }
    else if ( name == "ez_mass" )
    {
        // The mass meter: a cradle on its four springs with a block in it, and the great dial that reads it.
        box( metal, Dark, place( -0.6f, 0.07f, 0.0f ), 1.7f, 0.07f, 1.0f );
        for ( float x : { -1.9f, 0.7f } )
            for ( float z : { -0.7f, 0.7f } )
                for ( int i = 0; i < 7; ++i )
                    arc( metal, i % 2 ? Signal : Color{ 222, 184, 60, 255 }, x, 0.18f + i * 0.09f, z, 0.17f, 0.0f,
                         2.0f * PI, 0.035f );
        soft( metal, Steel, place( -0.6f, 0.86f, 0.0f ), 1.55f, 0.09f, 0.95f, 0.04f );
        for ( float x : { -2.05f, 0.85f } ) soft( enamel, Rust, place( x, 1.25f, 0.0f ), 0.09f, 0.32f, 0.9f, 0.03f );
        lump( -0.6f, 1.5f, 0.0f, 0.95f, Ore, 0.25f );
        cyl( metal, Iron, 2.05f, 0.0f, -0.2f, 0.12f, 1.5f, 14 );
        drum( enamel, Signal, 2.05f, 2.1f, -0.2f, 0.82f, 0.16f, 0.0f, 32 );
        gauge( 2.05f, 2.1f, -0.08f, 0.68f, v % 2 ? 0.55f : -0.1f, true );
        show( "mass22", place( 2.05f, 1.0f, 0.0f ), 0.0f, 0.5f, 0.22f, 0.006f, false );
        light( -0.5f, 2.8f, 1.6f, "key", 4.0f, 6.0f );
        light( 2.0f, 2.6f, 1.0f, "amber", 2.6f, 3.0f );
        for ( float x : { -1.5f, 0.2f } ) block( x, 0.0f, 1.05f );
        block( 2.05f, -0.2f, 0.45f );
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
    }
    else if ( name == "ez_arms" )
    {
        // Two catcher arms reaching out over the edge, their claws open round a container of the stream.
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
            const Vector3 foot = { s * 3.0f, 0.9f, 0.3f }, elbow = { s * 4.2f, 3.0f, -1.9f },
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
        // The sorting gate: an arch over a roller bed, its flap set, lamps for ore and for the rest, what waits on it.
        for ( float x : { -1.55f, 1.55f } )
        {
            soft( enamel, Signal, place( x, 1.4f, 0.0f ), 0.26f, 1.4f, 0.4f, 0.08f );
            for ( int i = 0; i < 4; ++i )
                box( enamel, Black, place( x, 0.4f + i * 0.55f, 0.41f ), 0.27f, 0.11f, 0.006f );
            block( x, 0.0f, 0.5f );
        }
        soft( enamel, Signal, place( 0.0f, 3.0f, 0.0f ), 1.95f, 0.25f, 0.46f, 0.08f );
        show( "sort22", place( 0.0f, 3.0f, 0.0f ), 0.0f, 1.0f, 0.2f, 0.47f, false );
        glow( -1.5f, 3.34f, 0.0f, { 0.09f, 0.08f, 0.09f }, Vector4{ 0.4f, 4.0f, 0.6f, 0.0f } );
        glow( 1.5f, 3.34f, 0.0f, { 0.09f, 0.08f, 0.09f }, Vector4{ 5.0f, 0.4f, 0.2f, 0.0f } );
        for ( float z : { -0.9f, 0.9f } )
            box( metal, Iron, place( 0.0f, 0.3f, z * 0.0f + z * 0.75f ), 3.2f, 0.09f, 0.05f );
        for ( int i = 0; i < 17; ++i )
            metal.m_color = i % 2 ? Steel : Iron,
            metal.cylinder( lieZ( -3.0f + i * 0.375f, 0.34f, -0.65f ), 0.11f, 1.3f, 10 );
        soft( enamel, Rust, MatrixMultiply( MatrixRotateY( 0.55f ), place( 0.7f, 0.68f, 0.0f ) ), 0.95f, 0.22f, 0.05f,
              0.02f );
        lump( -1.0f, 0.72f, 0.0f, 0.42f, Ore );
        lump( -2.3f, 0.66f, 0.1f, 0.34f, Ore );
        chair( 2.5f, 0.0f, 0.8f, Teal );
        light( 0.0f, 2.6f, 1.6f, "key", 4.4f, 6.0f );
        for ( float x : { -2.7f, -0.7f, 0.7f, 2.7f } ) block( x, 0.0f, 0.75f );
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
