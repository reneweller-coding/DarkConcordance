/**
 * @file LevelDrowned.cpp
 * @brief   What the drowned quarter of the Second Drum is known by (sets/drowned.txt): the lock with its water marks, the
 *          divers' post, the stranded water taxi and the shutters half under water, the noodle counter with its stools
 *          adrift, the washing, the floating bed, the children's room with the fish in its ball, the stairwell, the heat
 *          exchangers in ice, the floating crates, the three pumps, the wheel wall, the control desk, the sluice gates.
 * @details Built with a piece's frame (LevelPieces.h). The water is kept there on purpose: what floats hangs at odd
 *          angles, what stands has a dark line where the water stood.
 * @author  Rene Weller
 */
#include "LevelPieces.h"

namespace spaceopera
{

bool Level::PieceFrame::drowned( const std::string &name, unsigned v )
{
    const Color   Teal = { 42, 128, 128, 255 }, Deep = { 22, 74, 82, 255 }, Foam = { 150, 206, 200, 255 },
                  Pale = { 196, 206, 198, 255 }, Slate = { 66, 78, 84, 255 }, Rust = { 128, 90, 66, 255 },
                  Ochre = { 204, 154, 74, 255 }, Signal = { 214, 110, 48, 255 }, Blue = { 62, 100, 132, 255 },
                  Linen = { 214, 218, 206, 255 }, Brick = { 168, 60, 50, 255 },
                  Ice = { 188, 220, 232, 255 };
    const Vector4 Glint = { 0.9f, 3.0f, 2.8f, 0.0f }, Warm = { 4.6f, 3.0f, 1.2f, 0.0f },
                  Frost = { 1.4f, 3.4f, 4.6f, 0.0f }, Go = { 0.4f, 3.4f, 1.2f, 0.0f };
    MeshBuilder  &metal = m_kit.m_metal, &enamel = m_kit.m_enamel, &cloth = m_kit.m_cloth;
    m_painted = true;

    // A sheet of water lying on the deck: dark, a paler rim, the net of light on it.
    auto pool = [&]( float x, float z, float hx, float hz )
    {
        soft( enamel, Deep, place( x, 0.02f, z ), hx, 0.018f, hz, 0.012f );
        soft( enamel, Teal, place( x, 0.035f, z ), hx * 0.86f, 0.012f, hz * 0.86f, 0.01f );
        for ( int i = 0; i < 16; ++i )
        {
            const float gx = x + ( rnd( 700 + i ) - 0.5f ) * 1.6f * hx, gz = z + ( rnd( 740 + i ) - 0.5f ) * 1.6f * hz;
            const float len = 0.08f + 0.18f * rnd( 780 + i );
            glow( gx, 0.052f, gz, { i % 2 ? len : 0.012f, 0.004f, i % 2 ? 0.012f : len }, Glint );
        }
    };
    // A ring of ripples.
    auto ripple = [&]( float x, float z, float r )
    {
        arc( enamel, Foam, x, 0.055f, z, r, 0.0f, 2.0f * PI, 0.012f );
        arc( enamel, Teal, x, 0.052f, z, r * 1.35f, 0.0f, 2.0f * PI, 0.01f );
    };
    // A small ball of water hanging in the air: its rings of light.
    auto blob = [&]( float x, float y, float z, float r )
    {
        ball( enamel, Teal, x, y, z, { r * 0.7f, r * 0.62f, r * 0.7f }, 0.12f );
        hoop( enamel, Foam, x, y, z, r, 0.3f, 2.3f, 0.014f );
        arc( enamel, Foam, x, y, z, r * 1.08f, 0.6f, 3.6f, 0.012f );
        glow( x - r * 0.3f, y + r * 0.4f, z + r * 0.6f, { 0.03f, 0.03f, 0.01f }, Glint );
    };
    // Someone who drowned, adrift on their back.
    auto drifter = [&]( float x, float y, float z, float spin, Color coat )
    { extra( Extra::PoseE::DRIFT, coat, place( x, y, z, spin, -0.28f ) ); };
    // Lines on a wall where the water stood: a band of colour and its date ticks.
    auto marks = [&]( float x, float z, float hw, const float *heights, int n )
    {
        const Color k[4] = { Ochre, Foam, Signal, Brick };
        for ( int i = 0; i < n; ++i )
        {
            box( enamel, k[i % 4], place( x, heights[i], z ), hw, 0.022f, 0.012f );
            for ( int t = 0; t < 4; ++t )
                box( metal, Dark, place( x + hw - 0.08f - t * 0.11f, heights[i] + 0.07f, z ), 0.012f,
                     t % 2 ? 0.035f : 0.055f, 0.006f );
        }
    };

    if ( name == "drlock" )
    {
        // The dry lock's round bulkhead in its frame, the lines of the water on both sides, a hand wheel.
        soft( metal, Slate, place( 0.0f, 1.55f, 0.14f ), 1.75f, 1.55f, 0.14f, 0.06f );
        hoop( metal, Iron, 0.0f, 1.42f, 0.3f, 1.3f, 0.0f, 2.0f * PI, 0.14f );
        drum( enamel, Pale, 0.0f, 1.42f, 0.28f, 1.18f, 0.12f, 0.0f, 32 );
        for ( int i = 0; i < 10; ++i )
        {
            const float a = i * PI / 5.0f;
            drum( metal, Dark, cosf( a ) * 1.3f, 1.42f + sinf( a ) * 1.3f, 0.44f, 0.075f, 0.1f, 0.0f, 10 );
        }
        wheel( Signal, 0.0f, 1.42f, 0.52f, 0.42f );
        for ( float s : { -1.0f, 1.0f } )
        {
            soft( metal, Dark, place( s * 2.85f, 1.45f, 0.1f ), 0.98f, 1.45f, 0.1f, 0.04f );
            const float h[4] = { 0.62f, 1.24f, 1.86f, 2.42f };
            marks( s * 2.85f, 0.21f, 0.9f, h, 4 );
            soft( enamel, Ochre, place( s * 2.0f, 2.86f, 0.22f ), 0.1f, 0.1f, 0.08f, 0.03f );
            glow( s * 2.0f, 2.86f, 0.32f, { 0.05f, 0.05f, 0.012f }, Warm );
        }
        show( "pegel4", place( -2.85f, 2.72f, 0.14f ), 0.0f, 0.62f, 0.22f, 0.09f, false );
        pool( 0.0f, 1.05f, 2.6f, 0.62f );
        ripple( -0.9f, 1.1f, 0.24f );
        light( 0.0f, 2.8f, 1.5f, "amber", 3.6f, 6.0f );
        for ( float x : { -3.2f, -2.2f, -1.1f, 0.0f, 1.1f, 2.2f, 3.2f } ) block( x, 0.2f, 0.55f );
    }
    else if ( name == "drdivers" )
    {
        // The divers' post: two hard suits on their stand, the hose reel, the air compressor, bottles.
        for ( float x : { -2.5f, -1.1f } )
        {
            box( metal, Dark, place( x, 0.05f, 0.5f ), 0.55f, 0.05f, 0.4f );
            box( metal, Iron, place( x, 1.2f, 0.18f ), 0.06f, 1.2f, 0.06f );
            for ( float s : { -1.0f, 1.0f } )
            {
                soft( enamel, Ochre, place( x + s * 0.16f, 0.5f, 0.5f ), 0.12f, 0.42f, 0.14f, 0.07f );
                soft( metal, Dark, place( x + s * 0.16f, 0.12f, 0.58f ), 0.14f, 0.07f, 0.2f, 0.04f );
                soft( enamel, Ochre, place( x + s * 0.5f, 1.22f, 0.5f, 0.0f, 0.0f ), 0.1f, 0.38f, 0.11f, 0.07f );
                soft( metal, Dark, place( x + s * 0.5f, 0.78f, 0.52f ), 0.09f, 0.09f, 0.09f, 0.04f );
            }
            soft( enamel, Ochre, place( x, 1.3f, 0.5f ), 0.33f, 0.44f, 0.24f, 0.14f );
            box( enamel, Slate, place( x, 1.12f, 0.75f ), 0.2f, 0.09f, 0.02f );
            ball( enamel, Pale, x, 1.98f, 0.5f, { 0.3f, 0.3f, 0.3f }, 0.0f, 12 );
            hoop( metal, Steel, x, 1.98f, 0.82f, 0.18f, 0.0f, 2.0f * PI, 0.035f );
            drum( enamel, Deep, x, 1.98f, 0.76f, 0.16f, 0.05f, 0.0f, 18 );
            glow( x + 0.06f, 2.04f, 0.82f, { 0.05f, 0.03f, 0.008f }, Glint );
            block( x, 0.45f, 0.6f );
        }
        // The reel of air hose and what runs from it.
        for ( float s : { -1.0f, 1.0f } )
        {
            drum( metal, Iron, 0.55f, 0.95f, 0.55f + s * 0.3f, 0.72f, 0.07f, 0.0f, 28 );
            box( metal, Dark, place( 0.55f, 0.45f, 0.55f + s * 0.38f ), 0.08f, 0.45f, 0.04f );
        }
        for ( int i = 0; i < 4; ++i )
            drum( cloth, i % 2 ? Color{ 44, 48, 54, 255 } : Signal, 0.55f, 0.95f, 0.35f + i * 0.13f, 0.56f - 0.02f * i,
                  0.12f, 0.0f, 28 );
        pipe( cloth, Color{ 40, 44, 48, 255 },
              { { 0.55f, 0.35f, 0.9f }, { -0.1f, 0.08f, 1.35f }, { -1.1f, 0.1f, 1.25f }, { -1.1f, 0.9f, 0.85f } },
              0.055f );
        // The compressor with its tank and its gauges, a rack of bottles.
        metal.m_color = Blue;
        metal.cylinder( lieX( 1.6f, 0.75f, 0.55f ), 0.45f, 1.75f, 22 );
        for ( float x : { 1.9f, 3.0f } ) box( metal, Dark, place( x, 0.15f, 0.55f ), 0.1f, 0.15f, 0.4f );
        soft( enamel, Signal, place( 2.45f, 1.42f, 0.5f ), 0.55f, 0.24f, 0.3f, 0.06f );
        gauge( 2.2f, 1.62f, 0.86f, 0.17f, 0.3f );
        gauge( 2.75f, 1.62f, 0.86f, 0.17f, -0.4f, true );
        for ( int i = 0; i < 4; ++i )
        {
            const float x = 3.55f + ( i % 2 ) * 0.0f, z = 0.28f + i * 0.3f;
            cyl( enamel, i % 2 ? Foam : Ochre, x, 0.0f, z, 0.13f, 1.05f, 14 );
            cyl( metal, Steel, x, 1.05f, z, 0.05f, 0.14f, 8 );
        }
        pool( -0.6f, 1.5f, 2.2f, 0.42f );
        light( -1.6f, 2.6f, 1.6f, "cold", 4.0f, 6.0f );
        light( 2.3f, 2.2f, 1.6f, "amber", 2.4f, 5.0f );
        for ( float x : { 0.55f, 2.0f, 2.9f, 3.55f } ) block( x, 0.55f, 0.55f );
    }
    else if ( name == "drtaxi" )
    {
        // A water taxi stranded across the lane: a flat hull, a glazed cabin, its sign lit, nose down in its puddle.
        pool( 0.0f, 0.0f, 3.9f, 1.9f );
        for ( float r : { 1.0f, 1.5f } ) ripple( 2.9f, 0.3f, r * 0.5f );
        const Matrix m = place( -0.2f, 0.62f, 0.0f, 0.1f, 0.0f );
        soft( enamel, Color{ 222, 170, 54, 255 }, m, 2.55f, 0.36f, 1.02f, 0.26f );
        soft( enamel, Deep, by( m, 0.0f, -0.34f, 0.0f ), 2.35f, 0.16f, 0.86f, 0.08f );
        soft( enamel, Color{ 222, 170, 54, 255 }, by( m, 2.6f, -0.04f, 0.0f, -0.18f ), 0.55f, 0.26f, 0.7f, 0.2f );
        box( metal, Steel, by( m, 0.0f, 0.37f, 0.96f ), 2.4f, 0.03f, 0.04f );
        for ( int i = 0; i < 9; ++i )
            box( enamel, i % 2 ? Black : Pale, by( m, -1.9f + i * 0.45f, 0.06f, 1.03f ), 0.21f, 0.09f, 0.012f );
        soft( enamel, Pale, by( m, -0.5f, 0.78f, 0.0f ), 1.3f, 0.44f, 0.84f, 0.2f );
        for ( int i = 0; i < 3; ++i )
            box( enamel, Color{ 40, 92, 108, 255 }, by( m, -1.3f + i * 0.8f, 0.82f, 0.85f ), 0.32f, 0.26f, 0.012f );
        box( enamel, Color{ 40, 92, 108, 255 }, by( m, 0.82f, 0.82f, 0.0f ), 0.012f, 0.26f, 0.68f );
        soft( enamel, Slate, by( m, -0.5f, 1.27f, 0.0f ), 1.42f, 0.07f, 0.92f, 0.05f );
        soft( enamel, Black, by( m, -0.5f, 1.55f, 0.0f ), 0.62f, 0.19f, 0.12f, 0.06f );
        show( "taxi4", by( m, -0.5f, 1.55f, 0.0f ), 0.0f, 0.56f, 0.15f, 0.125f, false );
        // The propeller in its ring at the stern.
        hoop( metal, Iron, -3.1f, 0.6f, 0.0f, 0.55f, 0.0f, 2.0f * PI, 0.09f );
        for ( int i = 0; i < 4; ++i )
        {
            const float a = i * PI * 0.5f + 0.4f;
            pipe( metal, Steel,
                  { { -3.1f, 0.6f, 0.0f }, { -3.1f + 0.42f * cosf( a ), 0.6f + 0.42f * sinf( a ), 0.04f } }, 0.06f );
        }
        ball( metal, Dark, -3.1f, 0.6f, 0.0f, { 0.14f, 0.14f, 0.14f } );
        // A passenger's case adrift, a ball of water over the cabin.
        soft( enamel, Brick, place( 1.9f, 1.25f, 1.1f, 0.6f, 0.5f ), 0.28f, 0.18f, 0.1f, 0.04f );
        blob( 1.6f, 2.3f, -0.4f, 0.42f );
        blob( -2.2f, 2.0f, 1.2f, 0.22f );
        light( -0.6f, 2.8f, 1.0f, "amber", 4.0f, 6.5f );
        light( 2.6f, 1.4f, 0.8f, "cold", 3.0f, 5.0f );
        for ( float x : { -2.8f, -1.8f, -0.7f, 0.4f, 1.5f, 2.6f } ) block( x, 0.0f, 1.05f );
    }
    else if ( name == "drshutters" )
    {
        // Three shop fronts, their shutters stopped half way down under the water's line, the signs still lit.
        for ( int s = 0; s < 3; ++s )
        {
            const float x = -3.0f + s * 3.0f;
            soft( metal, Dark, place( x, 1.35f, 0.08f ), 1.35f, 1.35f, 0.08f, 0.04f );
            const float low = 0.78f + 0.4f * rnd( s + 5 );
            box( enamel, Black, place( x, 0.62f, 0.14f ), 1.18f, 0.6f, 0.012f );
            for ( int k = 0; k < 9; ++k )
                box( enamel, k % 2 ? Slate : Color{ 92, 104, 108, 255 }, place( x, low + 0.02f + k * 0.14f, 0.19f ),
                     1.18f, 0.062f, 0.035f );
            box( metal, Steel, place( x, low - 0.06f, 0.21f ), 1.2f, 0.03f, 0.04f );
            const float h[2] = { 0.52f, 0.68f };
            marks( x, 0.24f, 1.2f, h, 2 );
            box( enamel, s % 2 ? Ochre : Brick, place( x, 2.62f, 0.2f ), 1.3f, 0.24f, 0.09f );
            show( "laden4_" + std::to_string( s ), place( x, 2.62f, 0.2f ), 0.0f, 1.05f, 0.18f, 0.095f, false );
            // The awning reaches out over the water, striped, and the shop's sign hangs out flat so that one reads the
            // street of shops from above.
            const Color awning = s == 0 ? Signal : s == 1 ? Teal : Ochre;
            for ( int t = 0; t < 7; ++t )
                box( enamel, t % 2 ? Pale : awning, place( x - 1.14f + t * 0.38f, 2.95f, 0.75f, 0.0f, 0.22f ), 0.19f,
                     0.025f, 0.62f );
            box( enamel, Black, place( x, 3.1f, 1.35f ), 0.9f, 0.04f, 0.24f );
            show( "laden4_" + std::to_string( s ), place( x, 3.15f, 1.35f ), 0.0f, 0.82f, 0.18f, 0.01f, true );
        }
        pool( 0.0f, 0.95f, 4.3f, 0.66f );
        for ( int i = 0; i < 7; ++i )
        {
            const float x = -3.8f + i * 1.25f + ( rnd( i + 30 ) - 0.5f ) * 0.5f, z = 0.7f + 0.7f * rnd( i + 40 );
            const float y = 0.11f + 0.04f * rnd( i + 50 );
            if ( i % 3 == 0 )
                soft( enamel, Ochre, place( x, y, z, rnd( i ) * 3.0f, 0.3f ), 0.17f, 0.11f, 0.12f, 0.02f );
            else
            {
                enamel.m_color = tone( enamel, i % 2 ? Signal : Pale );
                enamel.cylinder( MatrixMultiply( MatrixRotateZ( PI * 0.5f ), place( x, y, z, rnd( i ) * 3.0f ) ),
                                 0.075f, 0.22f, 12 );
            }
            ripple( x, z, 0.2f );
        }
        blob( -1.5f, 1.9f, 1.3f, 0.28f );
        light( -2.0f, 2.9f, 1.4f, "amber", 2.8f, 5.0f );
        light( 2.4f, 1.6f, 1.6f, "cold", 3.0f, 5.0f );
        for ( float x : { -3.5f, -2.3f, -1.1f, 0.0f, 1.1f, 2.3f, 3.5f } ) block( x, 0.3f, 0.6f );
    }
    else if ( name == "drnoodle" )
    {
        // A round noodle counter: the steel rim and its stools, adrift at all heights; the pot still steaming light.
        soft( enamel, Slate, place( 0.0f, 0.55f, -0.7f ), 2.3f, 0.52f, 0.4f, 0.18f );
        soft( metal, Steel, place( 0.0f, 1.12f, -0.55f ), 2.45f, 0.045f, 0.6f, 0.03f );
        for ( float s : { -1.0f, 1.0f } )
        {
            soft( enamel, Slate, place( s * 2.3f, 0.55f, -1.2f ), 0.34f, 0.52f, 0.75f, 0.15f );
            soft( metal, Steel, place( s * 2.3f, 1.12f, -1.2f ), 0.45f, 0.045f, 0.85f, 0.03f );
            cyl( metal, Iron, s * 2.45f, 1.1f, -1.85f, 0.05f, 1.45f, 10 );
        }
        rod( metal, Iron, 0.0f, 2.55f, -1.85f, 0.04f, 4.9f );
        for ( int i = 0; i < 5; ++i )
        {
            const float x = -1.9f + i * 0.95f;
            pipe( metal, Dark, { { x, 2.55f, -1.85f }, { x, 2.2f, -1.75f } }, 0.012f );
            ball( enamel, i % 2 ? Brick : Signal, x, 2.0f, -1.75f, { 0.17f, 0.22f, 0.17f } );
            glow( x, 1.86f, -1.75f, { 0.08f, 0.04f, 0.08f }, Warm );
        }
        // The kitchen behind the counter: pots, the ladle, bowls stacked.
        lathe( metal, Steel, -0.8f, 1.17f, -0.7f,
               { { 0.0f, 0.0f }, { 0.36f, 0.02f }, { 0.42f, 0.38f }, { 0.46f, 0.42f }, { 0.4f, 0.43f } } );
        drum( enamel, Foam, -0.8f, 1.6f, -0.7f, 0.02f, 0.02f );
        for ( int i = 0; i < 5; ++i )
            ball( enamel, Color{ 196, 214, 212, 255 }, -0.8f + ( rnd( i ) - 0.5f ) * 0.3f, 1.75f + i * 0.17f,
                  -0.7f + ( rnd( i + 9 ) - 0.5f ) * 0.3f, { 0.09f + i * 0.02f, 0.06f, 0.09f + i * 0.02f }, 0.3f, 6 );
        for ( int i = 0; i < 6; ++i )
        {
            const float x = 0.2f + ( i % 3 ) * 0.42f;
            lathe( enamel, Pale, x, 1.17f + ( i / 3 ) * 0.1f, -0.6f,
                   { { 0.0f, 0.0f }, { 0.09f, 0.01f }, { 0.17f, 0.11f } }, 16 );
        }
        // The stools: one still bolted, the rest turning in the air.
        for ( int i = 0; i < 6; ++i )
        {
            const float  x = -2.1f + i * 0.84f, z = 0.6f + 0.55f * rnd( i + 61 );
            const bool   fixed = i == (int)( v % 6 );
            const float  y = fixed ? 0.0f : 0.25f + 1.0f * rnd( i + 71 );
            const float  tilt = fixed ? 0.0f : ( rnd( i + 81 ) - 0.5f ) * 1.4f;
            const Matrix m = place( x, y, z, rnd( i + 91 ) * 3.0f, tilt );
            metal.m_color = Iron;
            metal.cylinder( m, 0.04f, 0.62f, 8 );
            metal.cylinder( m, 0.17f, 0.04f, 14 );
            enamel.m_color = tone( enamel, i % 2 ? Brick : Teal );
            enamel.cylinder( by( m, 0.0f, 0.62f, 0.0f ), 0.24f, 0.09f, 18 );
        }
        pool( 0.0f, 0.75f, 2.8f, 1.0f );
        ripple( -1.2f, 0.9f, 0.3f );
        blob( 2.6f, 2.1f, 0.6f, 0.3f );
        light( 0.0f, 2.3f, -0.6f, "amber", 4.4f, 6.0f );
        light( 1.6f, 1.6f, 1.6f, "cold", 3.0f, 5.0f );
        for ( float x : { -2.2f, -1.1f, 0.0f, 1.1f, 2.2f } ) block( x, -0.8f, 0.6f );
    }
    else if ( name == "drlaundry" )
    {
        // The wash lines between four posts: sheets and shirts that billow and hang the wrong way.
        for ( float x : { -3.3f, 3.3f } )
            for ( float z : { -1.0f, 1.0f } )
            {
                cyl( metal, Iron, x, 0.0f, z, 0.07f, 2.5f, 10 );
                cyl( metal, Dark, x, 0.0f, z, 0.2f, 0.08f, 14 );
                block( x, z, 0.35f );
            }
        for ( float z : { -1.0f, 1.0f } )
        {
            pipe( cloth, Color{ 60, 52, 48, 255 }, { { -3.3f, 2.4f, z }, { 0.0f, 2.15f, z }, { 3.3f, 2.4f, z } },
                  0.018f );
            for ( int i = 0; i < 6; ++i )
            {
                const float  x = -2.7f + i * 1.08f, sag = 2.4f - 0.25f * ( 1.0f - fabsf( x ) / 3.3f );
                const Color  k = ( i + ( z > 0 ) ) % 3 == 0 ? Linen : ( i + ( z > 0 ) ) % 3 == 1 ? Blue : Ochre;
                const float  lift = ( rnd( i + (int)( z * 7 ) + 30 ) - 0.35f ) * 1.6f;
                const Matrix m = place( x, sag - 0.3f, z, ( rnd( i + 3 ) - 0.5f ) * 0.4f, lift * 0.6f - 0.7f );
                if ( ( i + (int)v ) % 3 == 0 )
                {
                    soft( cloth, k, m, 0.5f, 0.6f, 0.03f, 0.02f );
                    soft( cloth, k, by( m, 0.14f, -0.5f, 0.06f, 0.2f ), 0.26f, 0.16f, 0.02f, 0.02f );
                }
                else
                {
                    soft( cloth, k, m, 0.32f, 0.46f, 0.04f, 0.02f );
                    for ( float s : { -1.0f, 1.0f } )
                        soft( cloth, k, by( m, s * 0.44f, 0.24f, 0.0f, s * 0.8f ), 0.18f, 0.1f, 0.035f, 0.02f );
                }
            }
        }
        // The wash drum, its lid open, a basket adrift.
        soft( enamel, Pale, place( -1.2f, 0.55f, 0.0f ), 0.62f, 0.55f, 0.5f, 0.07f );
        drum( metal, Steel, -1.2f, 0.62f, 0.5f, 0.36f, 0.07f, 0.0f, 24 );
        drum( enamel, Deep, -1.2f, 0.62f, 0.56f, 0.27f, 0.03f, 0.0f, 20 );
        glow( -1.5f, 1.02f, 0.51f, { 0.06f, 0.03f, 0.008f }, Go );
        enamel.m_color = tone( enamel, Ochre );
        enamel.cylinder( place( 1.3f, 0.3f, 0.15f, 0.4f, 0.5f ), 0.34f, 0.4f, 16 );
        for ( int i = 0; i < 4; ++i )
            ball( cloth, i % 2 ? Brick : Linen, 1.1f + i * 0.25f, 0.85f + 0.2f * rnd( i ), 0.3f - i * 0.1f,
                  { 0.18f, 0.08f, 0.16f }, 0.5f, 6 );
        pool( 0.0f, 0.1f, 3.6f, 1.55f );
        ripple( 2.2f, 0.4f, 0.36f );
        blob( 0.6f, 2.8f, 0.2f, 0.3f );
        light( -1.0f, 2.8f, 1.4f, "cold", 4.0f, 6.0f );
        block( -1.2f, 0.0f, 0.75f );
    }
    else if ( name == "drbed" )
    {
        // The berth is built into the wall, as everybody's here: a tray with drawers under it, a leeboard, a reading
        // lamp, lockers over it, a net to hold one when the spin falters. It did not hold: what was loose has risen out
        // of it, the mattress, the blanket, the pillow, and somebody who did not wake.
        const Color case_ = Hull;
        soft( enamel, case_, place( -0.75f, 0.24f, 0.52f ), 1.25f, 0.24f, 0.5f, 0.03f );
        for ( float x : { -1.38f, -0.75f, -0.12f } )
        {
            box( enamel, Slate, place( x, 0.24f, 1.025f ), 0.28f, 0.16f, 0.012f );
            soft( metal, Steel, place( x, 0.32f, 1.045f ), 0.09f, 0.014f, 0.014f, 0.01f );
        }
        box( metal, Dark, place( -0.75f, 0.495f, 0.5f ), 1.14f, 0.015f, 0.44f );
        for ( int i = 0; i < 5; ++i ) box( metal, Iron, place( -1.65f + i * 0.45f, 0.515f, 0.5f ), 0.03f, 0.012f, 0.43f );
        soft( metal, Steel, place( -0.75f, 0.6f, 1.0f ), 1.2f, 0.09f, 0.025f, 0.02f );
        for ( float x : { -2.0f, 0.5f } ) soft( enamel, case_, place( x, 1.1f, 0.4f ), 0.05f, 1.1f, 0.4f, 0.03f );
        box( cloth, Teal, place( -0.75f, 1.12f, 0.03f ), 1.2f, 0.56f, 0.03f );
        soft( enamel, case_, place( -0.75f, 1.98f, 0.2f ), 1.25f, 0.22f, 0.2f, 0.03f );
        for ( float x : { -1.38f, -0.12f } ) box( enamel, Slate, place( x, 1.98f, 0.405f ), 0.29f, 0.17f, 0.01f );
        // (The middle locker has sprung open.)
        box( metal, Dark, place( -0.75f, 1.98f, 0.402f ), 0.29f, 0.17f, 0.004f );
        box( enamel, Slate, place( -0.75f, 2.2f, 0.55f, 0.0f, -1.2f ), 0.29f, 0.17f, 0.01f );
        glow( -1.62f, 1.7f, 0.2f, { 0.12f, 0.02f, 0.05f }, Warm );
        light( -1.5f, 1.45f, 0.7f, "amber", 3.4f, 4.2f, 0.2f );
        // The net on its rail, torn from the lower corner; its cords reach after them.
        pipe( metal, Orange, { { -1.95f, 1.72f, 0.82f }, { 0.45f, 1.72f, 0.82f } }, 0.018f );
        for ( int i = 0; i < 9; ++i )
        {
            const float x = -1.9f + i * 0.28f, out = 0.06f + 0.075f * i;
            pipe( cloth, Ochre,
                  { { x, 1.71f, 0.82f },
                    { x + 0.02f * i, 1.42f + 0.03f * i, 0.84f + out },
                    { x + 0.045f * i, 1.2f + 0.085f * i, 0.86f + 1.5f * out } },
                  0.011f );
        }
        for ( int k = 1; k < 4; ++k )
        {
            std::vector<Vector3> cord;
            for ( int i = 0; i < 9; ++i )
            {
                const float t = k / 3.0f, x = -1.9f + i * 0.28f, out = 0.06f + 0.075f * i;
                cord.push_back( { x + 0.045f * i * t, 1.71f + ( 0.085f * i - 0.51f ) * t, 0.82f + ( 0.04f + 1.5f * out ) * t } );
            }
            pipe( cloth, Ochre, cord, 0.011f );
        }
        // What has risen.
        const Matrix m = place( -0.9f, 0.98f, 0.86f, 0.12f, 0.3f );
        soft( cloth, Linen, m, 1.02f, 0.07f, 0.4f, 0.06f );
        for ( int i = 0; i < 4; ++i ) box( cloth, Pale, by( m, -0.75f + i * 0.5f, 0.072f, 0.0f ), 0.012f, 0.004f, 0.38f );
        soft( cloth, Brick, place( -0.15f, 1.32f, 1.2f, 0.5f, 0.5f ), 0.42f, 0.035f, 0.5f, 0.03f );
        soft( cloth, Brick, place( 0.26f, 1.54f, 1.42f, 0.8f, 0.05f ), 0.36f, 0.035f, 0.42f, 0.03f );
        soft( cloth, Pale, place( -1.6f, 1.5f, 1.25f, 0.6f, -0.5f ), 0.27f, 0.08f, 0.19f, 0.075f );
        drifter( -0.75f, 1.95f, 1.5f, 1.35f - PI, Color{ 150, 112, 134, 255 } );   // the head still over the pillow's end
        // Beside it the wardrobe, built in as well, its door swung out and the clothes on their way; the folding table
        // with its clips, and what they did not hold.
        soft( enamel, case_, place( 1.05f, 1.1f, 0.3f ), 0.48f, 1.1f, 0.3f, 0.03f );
        box( metal, Dark, place( 1.05f, 1.12f, 0.602f ), 0.42f, 0.98f, 0.006f );
        soft( enamel, Slate, place( 1.5f, 1.12f, 0.98f, 1.25f ), 0.42f, 0.98f, 0.02f, 0.015f );
        for ( int i = 0; i < 4; ++i )
            soft( cloth, i == 0 ? Teal : i == 1 ? Ochre : i == 2 ? Slate : Pale,
                  place( 0.82f + 0.17f * i, 1.2f + 0.3f * i, 0.66f + 0.22f * i, 0.5f * i, 0.35f * i - 0.3f ), 0.23f, 0.3f, 0.035f, 0.03f );
        for ( int i = 0; i < 2; ++i )
            soft( cloth, Brick, place( -0.3f + 0.5f * i, 0.25f + 0.2f * i, 1.62f, 0.9f - i, 0.5f ), 0.06f, 0.05f, 0.15f, 0.035f );
        cyl( enamel, Pale, 0.5f, 1.05f, 1.75f, 0.05f, 0.1f, 12 );
        pool( -0.6f, 1.6f, 1.2f, 0.5f );
        blob( 0.95f, 2.25f, 1.6f, 0.16f );
        blob( -1.75f, 2.1f, 1.7f, 0.1f );
        light( 0.8f, 1.6f, 1.6f, "cold", 1.8f, 4.0f );
        for ( float x : { -1.5f, -0.4f, 1.0f } ) block( x, 0.45f, 0.55f );
    }
    else if ( name == "drkids" )
    {
        // The children's room: two bunks of pressed metal, the drawing on the wall, and in the middle the toy globe with
        // the fish that has legs.
        for ( float s : { -1.0f, 1.0f } )
        {
            const float x = s * 2.25f;
            for ( float y : { 0.4f, 1.42f } )
            {
                soft( enamel, s > 0 ? Blue : Teal, place( x, y, -0.9f ), 0.9f, 0.07f, 0.55f, 0.03f );
                soft( cloth, Linen, place( x, y + 0.1f, -0.9f ), 0.82f, 0.06f, 0.48f, 0.04f );
                soft( cloth, y > 1.0f ? Brick : Ochre, place( x + s * 0.18f, y + 0.19f, -0.9f ), 0.55f, 0.055f, 0.52f,
                      0.04f );
                soft( cloth, Pale, place( x - s * 0.62f, y + 0.22f, -0.9f ), 0.18f, 0.08f, 0.32f, 0.07f );
            }
            for ( float dx : { -0.86f, 0.86f } )
                for ( float dz : { -1.42f, -0.4f } )
                    box( metal, Iron, place( x + dx, 0.95f, dz ), 0.04f, 0.95f, 0.04f );
            for ( int i = 0; i < 4; ++i ) rod( metal, Steel, x + s * 0.55f, 0.35f + i * 0.3f, -0.36f, 0.022f, 0.4f, 8 );
            block( x, -0.9f, 0.85f );
        }
        // The drawing: a big foil sheet pinned on a stand behind the globe.
        soft( metal, Dark, place( 0.0f, 1.7f, -1.45f ), 1.15f, 0.9f, 0.06f, 0.03f );
        show( "kinderbild4", place( 0.0f, 1.7f, -1.45f ), 0.0f, 1.04f, 0.8f, 0.07f, false );
        for ( float x : { -0.95f, 0.95f } ) box( metal, Iron, place( x, 0.4f, -1.45f ), 0.05f, 0.42f, 0.05f );
        // The globe on its foot: a ball of water in a cage, the fish with legs inside it.
        cyl( metal, Dark, 0.0f, 0.0f, 0.55f, 0.42f, 0.14f, 22 );
        cyl( metal, Iron, 0.0f, 0.14f, 0.55f, 0.09f, 0.5f, 12 );
        const float gy = 1.3f;
        for ( float r : { 0.0f, PI * 0.33f, PI * 0.66f } )
        {
            std::vector<Vector3> ring;
            for ( int i = 0; i <= 24; ++i )
            {
                const float a = 2.0f * PI * i / 24.0f;
                ring.push_back(
                    { 0.72f * cosf( a ) * cosf( r ), gy + 0.72f * sinf( a ), 0.55f + 0.72f * cosf( a ) * sinf( r ) } );
            }
            pipe( metal, Steel, ring, 0.022f );
        }
        arc( enamel, Foam, 0.0f, gy, 0.55f, 0.72f, 0.0f, 2.0f * PI, 0.026f );
        ball( enamel, Signal, 0.02f, gy + 0.04f, 0.55f, { 0.34f, 0.2f, 0.18f }, 0.0f, 12 );
        soft( enamel, Signal, place( 0.4f, gy + 0.07f, 0.55f, 0.0f ), 0.1f, 0.14f, 0.025f, 0.02f );
        ball( enamel, Pale, -0.24f, gy + 0.11f, 0.68f, { 0.06f, 0.06f, 0.04f } );
        ball( metal, Black, -0.25f, gy + 0.11f, 0.72f, { 0.028f, 0.028f, 0.02f } );
        for ( float x : { -0.12f, 0.14f } )
        {
            pipe( enamel, Ochre,
                  { { x, gy - 0.12f, 0.62f }, { x - 0.03f, gy - 0.34f, 0.68f }, { x + 0.08f, gy - 0.37f, 0.72f } },
                  0.028f );
        }
        for ( int i = 0; i < 7; ++i )
            glow( 0.55f * cosf( i * 0.9f ), gy + 0.55f * sinf( i * 0.9f ), 0.55f + 0.24f * cosf( i * 2.1f ),
                  { 0.022f, 0.022f, 0.022f }, Glint );
        light( 0.0f, 1.7f, 1.3f, "cold", 3.6f, 5.0f );
        block( 0.0f, 0.55f, 0.75f );
        // Toys adrift: blocks, a ball, a doll's arm.
        for ( int i = 0; i < 6; ++i )
        {
            const float x = -1.6f + i * 0.62f + ( rnd( i ) - 0.5f ) * 0.3f, z = 1.2f + 0.3f * rnd( i + 5 );
            const float y = 0.3f + 1.6f * rnd( i + 10 ) * ( fabsf( x ) > 0.8f ? 1.0f : 0.4f );
            const Color k[3] = { Brick, Ochre, Blue };
            if ( i == 3 )
                ball( enamel, Brick, x, y + 0.2f, z, { 0.17f, 0.17f, 0.17f } );
            else
                soft( enamel, k[i % 3], place( x, y, z, rnd( i + 20 ) * 3.0f, rnd( i + 25 ) - 0.5f ), 0.1f, 0.1f, 0.1f,
                      0.02f );
        }
        pool( 0.0f, 0.3f, 2.0f, 1.3f );
        light( 0.0f, 2.8f, 0.0f, "soft", 2.6f, 5.0f );
    }
    else if ( name == "drstairs" )
    {
        // The stairwell: a flight of steel treads along the wall, its handrail, the marks of the rising water behind.
        soft( metal, Slate, place( 0.0f, 1.8f, 0.08f ), 3.6f, 1.8f, 0.08f, 0.04f );
        const float h[5] = { 0.38f, 0.82f, 1.34f, 1.96f, 2.72f };
        marks( -0.2f, 0.19f, 3.2f, h, 5 );
        show( "pegel4", place( -2.6f, 3.2f, 0.14f ), 0.0f, 0.7f, 0.24f, 0.09f, false );
        const int   n = 11;
        const float x0 = -2.9f, dx = 0.46f, dy = 0.22f;
        for ( int i = 0; i < n; ++i )
        {
            const float x = x0 + i * dx, y = 0.12f + i * dy;
            soft( enamel, i < 4 ? Teal : Pale, place( x, y, 0.78f ), dx * 0.52f, 0.035f, 0.56f, 0.02f );
            box( enamel, Ochre, place( x - dx * 0.4f, y + 0.04f, 0.78f ), 0.06f, 0.008f, 0.56f );
            box( metal, Iron, place( x, y - 0.12f, 1.34f ), 0.03f, 0.12f, 0.03f );
        }
        pipe( metal, Dark,
              { { x0 - 0.2f, 0.05f, 1.34f }, { x0 + ( n - 1 ) * dx, 0.12f + ( n - 1 ) * dy - 0.08f, 1.34f } }, 0.08f );
        pipe( metal, Signal,
              { { x0 - 0.2f, 1.05f, 1.34f }, { x0 + ( n - 1 ) * dx, 0.12f + ( n - 1 ) * dy + 0.95f, 1.34f } }, 0.045f );
        for ( int i = 0; i < n; i += 2 ) cyl( metal, Steel, x0 + i * dx, 0.12f + i * dy, 1.34f, 0.025f, 0.94f, 8 );
        // The landing at the top with a door half open to nothing.
        soft( metal, Steel, place( 2.55f, 2.52f, 0.78f ), 0.5f, 0.05f, 0.56f, 0.02f );
        box( enamel, Black, place( 2.6f, 3.0f, 0.18f ), 0.4f, 0.45f, 0.012f );
        box( enamel, Ochre, place( 2.82f, 3.0f, 0.34f, -0.7f ), 0.2f, 0.44f, 0.03f );
        for ( float x : { 2.3f, 3.0f } ) box( metal, Dark, place( x, 1.25f, 0.9f ), 0.07f, 1.25f, 0.07f );
        pool( -1.4f, 1.15f, 2.4f, 0.78f );
        ripple( -2.4f, 1.4f, 0.26f );
        blob( 0.5f, 2.6f, 1.3f, 0.3f );
        light( -2.0f, 2.6f, 1.8f, "cold", 4.0f, 6.0f );
        light( 2.6f, 3.3f, 1.4f, "amber", 3.0f, 5.0f );
        for ( float x : { -3.0f, -1.9f, -0.8f, 0.3f, 1.4f, 2.5f } ) block( x, 0.7f, 0.65f );
    }
    else if ( name == "drexchanger" )
    {
        // Two finned exchanger drums on their saddles, frost grown thick on them, icicles, the frozen lines.
        for ( float x : { -2.3f, 2.3f } )
        {
            metal.m_color = Color{ 120, 140, 150, 255 };
            metal.cylinder( lieZ( x, 1.15f, -1.5f ), 0.82f, 3.0f, 28 );
            for ( int i = 0; i < 9; ++i )
            {
                const float z = -1.25f + i * 0.31f;
                hoop( metal, i % 2 ? Steel : Iron, x, 1.15f, z, 0.9f, 0.0f, 2.0f * PI, 0.05f );
                if ( i % 3 == 0 ) hoop( enamel, Ice, x, 1.15f, z + 0.06f, 0.96f, 0.4f, 2.8f, 0.05f );
            }
            drum( metal, Dark, x, 1.15f, 1.55f, 0.55f, 0.1f, 0.0f, 20 );
            wheel( Signal, x, 1.15f, 1.72f, 0.3f );
            for ( float z : { -1.0f, 1.0f } ) box( metal, Dark, place( x, 0.24f, z ), 0.75f, 0.24f, 0.14f );
            for ( int i = 0; i < 7; ++i )
            {
                const float z = -1.2f + i * 0.4f, len = 0.14f + 0.32f * rnd( i + (int)x + 40 );
                enamel.m_color = tone( enamel, Ice );
                enamel.cylinder( place( x + ( rnd( i + 70 ) - 0.5f ) * 1.4f, 0.45f - len * 0.5f, z ), 0.04f, len, 6 );
            }
            ball( enamel, Ice, x + 0.3f, 1.95f, -0.3f, { 0.5f, 0.18f, 0.7f }, 0.35f, 8 );
            ball( enamel, Ice, x - 0.3f, 0.25f, 1.4f, { 0.55f, 0.22f, 0.45f }, 0.4f, 8 );
            block( x, -0.4f, 1.0f );
            block( x, 0.9f, 0.9f );
        }
        pipe( metal, Iron,
              { { -2.3f, 1.97f, -0.7f }, { -2.3f, 2.6f, -0.7f }, { 2.3f, 2.6f, -0.7f }, { 2.3f, 1.97f, -0.7f } },
              0.16f );
        pipe( enamel, Ice, { { -1.6f, 2.66f, -0.7f }, { 1.6f, 2.66f, -0.7f } }, 0.11f );
        for ( int i = 0; i < 6; ++i )
            enamel.m_color = tone( enamel, Ice ),
            enamel.cylinder( place( -1.3f + i * 0.5f, 2.2f + 0.12f * rnd( i ), -0.7f ), 0.035f,
                             0.35f - 0.12f * rnd( i ), 6 );
        for ( int i = 0; i < 5; ++i )
            ball( enamel, Ice, ( rnd( i + 100 ) - 0.5f ) * 6.4f, 0.05f, 0.5f + 1.1f * rnd( i + 110 ),
                  { 0.3f, 0.06f, 0.24f }, 0.6f, 6 );
        gauge( 0.0f, 1.6f, 1.2f, 0.28f, -0.7f, true );
        cyl( metal, Iron, 0.0f, 0.0f, 1.2f, 0.05f, 1.4f, 8 );
        light( 0.0f, 2.8f, 1.0f, "cold", 5.0f, 7.0f );
        light( -2.3f, 1.8f, 2.0f, "cold", 2.0f, 4.0f );
        block( 0.0f, 1.2f, 0.3f );
    }
    else if ( name == "drcrates" )
    {
        // The cold store's rack, its crates come loose: some on the shelves, more hanging in the air among the ice.
        for ( float x : { -2.8f, -0.95f, 0.95f, 2.8f } )
            for ( float z : { -1.35f, -0.45f } ) box( metal, Iron, place( x, 1.3f, z ), 0.05f, 1.3f, 0.05f );
        for ( float y : { 0.55f, 1.45f, 2.35f } )
            soft( metal, Steel, place( 0.0f, y, -0.9f ), 2.9f, 0.035f, 0.5f, 0.02f );
        for ( int i = 0; i < 6; ++i )
        {
            if ( ( i + (int)v ) % 4 == 0 ) continue;
            const float x = -1.9f + ( i % 3 ) * 1.9f, y = 0.88f + ( i / 3 ) * 0.9f;
            soft( enamel, i % 2 ? Teal : Pale, place( x, y, -0.9f, ( rnd( i ) - 0.5f ) * 0.2f ), 0.52f, 0.28f, 0.38f,
                  0.05f );
            box( enamel, Ochre, place( x, y, -0.5f ), 0.18f, 0.12f, 0.008f );
        }
        for ( int i = 0; i < 6; ++i )
        {
            const float  x = -2.4f + i * 0.96f + ( rnd( i + 40 ) - 0.5f ) * 0.3f, z = 0.35f + 1.0f * rnd( i + 50 );
            const float  y = 0.45f + 1.4f * rnd( i + 60 );
            const Matrix m = place( x, y, z, rnd( i + 70 ) * 3.0f, ( rnd( i + 80 ) - 0.5f ) * 1.1f );
            const Color  k = i % 3 == 0 ? Signal : i % 3 == 1 ? Teal : Pale;
            soft( enamel, k, m, 0.36f, 0.26f, 0.3f, 0.05f );
            for ( float s : { -1.0f, 1.0f } ) box( metal, Dark, by( m, s * 0.34f, 0.0f, 0.0f ), 0.035f, 0.27f, 0.31f );
            box( enamel, Ice, by( m, 0.0f, 0.27f, 0.0f ), 0.3f, 0.025f, 0.24f );
        }
        pool( 0.0f, 0.6f, 3.2f, 1.0f );
        for ( int i = 0; i < 7; ++i )
            ball( enamel, Ice, -2.9f + i * 0.95f, 0.06f, 0.9f + 0.6f * ( rnd( i + 90 ) - 0.5f ), { 0.26f, 0.07f, 0.2f },
                  0.55f, 6 );
        for ( float x : { -1.8f, 1.8f } ) glow( x, 2.55f, -0.9f, { 0.9f, 0.025f, 0.06f }, Frost );
        light( 0.0f, 2.8f, 0.8f, "cold", 4.4f, 6.5f );
        for ( float x : { -2.3f, -1.1f, 0.0f, 1.1f, 2.3f } ) block( x, -0.9f, 0.62f );
    }
    else if ( name == "drpumps" )
    {
        // Three pump columns, a motor on each, the delivery lines up into the dark, lamps: two red, one green.
        for ( int i = 0; i < 3; ++i )
        {
            const float x = -2.9f + i * 2.9f;
            cyl( metal, Dark, x, 0.0f, -0.3f, 0.92f, 0.24f, 28 );
            lathe( enamel, i == 1 ? Color{ 62, 118, 126, 255 } : Color{ 72, 134, 140, 255 }, x, 0.24f, -0.3f,
                   { { 0.66f, 0.0f },
                     { 0.8f, 0.25f },
                     { 0.8f, 0.55f },
                     { 0.55f, 0.8f },
                     { 0.55f, 1.5f },
                     { 0.66f, 1.62f } } );
            cyl( metal, Steel, x, 1.86f, -0.3f, 0.7f, 0.09f, 26 );
            cyl( enamel, Ochre, x, 1.95f, -0.3f, 0.46f, 0.72f, 24 );
            for ( int k = 0; k < 6; ++k ) cyl( metal, Iron, x, 2.0f + k * 0.11f, -0.3f, 0.52f, 0.025f, 20 );
            cyl( metal, Dark, x, 2.67f, -0.3f, 0.3f, 0.14f, 18 );
            for ( int k = 0; k < 8; ++k )
            {
                const float a = k * PI / 4.0f;
                cyl( metal, Steel, x + 0.6f * cosf( a ), 1.95f, -0.3f + 0.6f * sinf( a ), 0.06f, 0.08f, 8 );
            }
            pipe( metal, Iron, { { x, 0.75f, -0.9f }, { x, 0.75f, -1.55f }, { x, 2.9f, -1.55f } }, 0.2f );
            pipe( metal, Rust, { { x + 0.7f, 0.45f, -0.3f }, { x + 1.2f, 0.45f, -0.3f }, { x + 1.2f, 0.45f, -1.5f } },
                  0.13f );
            gauge( x, 1.1f, 0.33f, 0.2f, i == 0 ? 0.7f : 0.2f, i != 1 );
            glow( x, 1.58f, 0.28f, { 0.09f, 0.04f, 0.015f },
                  i == (int)( v % 3 ) ? Go : Vector4{ 5.0f, 0.5f, 0.2f, 0.0f } );
            show( "pumpe4", place( x, 0.55f, 0.51f ), 0.0f, 0.34f, 0.2f, 0.02f, false );
            block( x, -0.3f, 1.0f );
        }
        rod( metal, Iron, 0.0f, 2.95f, -1.55f, 0.22f, 7.4f );
        pool( 0.0f, 0.85f, 4.3f, 0.62f );
        ripple( -1.45f, 0.9f, 0.3f );
        light( -1.4f, 3.1f, 0.8f, "cold", 4.4f, 6.5f );
        light( 1.4f, 3.1f, 0.8f, "amber", 3.0f, 6.0f );
    }
    else if ( name == "drbigpumps" )
    {
        // The three pumps that keep the water where it is: bodies taller than a man and a half, pipes as thick as a man
        // bending down into the deck, a lamp over each.
        for ( int i = 0; i < 3; ++i )
        {
            const float x = -3.9f + i * 3.9f;
            cyl( metal, Dark, x, 0.0f, 0.0f, 1.5f, 0.3f, 32 );
            lathe( enamel, i == 1 ? Color{ 62, 118, 126, 255 } : Color{ 80, 148, 152, 255 }, x, 0.3f, 0.0f,
                   { { 1.1f, 0.0f }, { 1.35f, 0.4f }, { 1.35f, 1.3f }, { 1.0f, 1.75f }, { 0.7f, 1.95f } } );
            for ( float y : { 0.75f, 1.55f } ) cyl( metal, Steel, x, y, 0.0f, 1.39f, 0.1f, 32 );
            cyl( enamel, Ochre, x, 2.25f, 0.0f, 0.72f, 0.6f, 28 );
            for ( int k = 0; k < 4; ++k ) cyl( metal, Iron, x, 2.3f + k * 0.14f, 0.0f, 0.8f, 0.04f, 24 );
            pipe( metal, Rust, { { x, 1.0f, 1.2f }, { x, 1.0f, 2.0f }, { x, 0.55f, 2.35f }, { x, 0.0f, 2.35f } },
                  0.45f );
            cyl( metal, Steel, x, 0.0f, 2.35f, 0.62f, 0.14f, 24 );
            pipe( metal, Iron, { { x, 2.85f, 0.0f }, { x, 3.25f, 0.0f }, { x, 3.25f, -1.4f } }, 0.32f );
            glow( x, 3.0f, 0.55f, { 0.2f, 0.06f, 0.06f }, i == (int)( v % 3 ) ? Go : Warm );
            gauge( x, 1.15f, 1.38f, 0.3f, 0.7f, i != 1 );
            block( x, 0.0f, 1.55f );
            block( x, 2.2f, 0.6f );
        }
        rod( metal, Iron, 0.0f, 3.25f, -1.4f, 0.36f, 10.4f );
        pool( 0.0f, 1.4f, 6.0f, 1.5f );
        light( -3.9f, 3.6f, 1.6f, "cold", 5.0f, 7.0f );
        light( 0.0f, 3.6f, 1.6f, "amber", 4.0f, 7.0f );
        light( 3.9f, 3.6f, 1.6f, "cold", 5.0f, 7.0f );
    }
    else if ( name == "drwheels" )
    {
        // The valve wheel wall: a manifold of pipes and a dozen hand wheels, each with its lamp and its chalk mark.
        soft( metal, Dark, place( 0.0f, 1.5f, 0.1f ), 3.8f, 1.5f, 0.1f, 0.05f );
        for ( float y : { 0.62f, 1.5f, 2.38f } )
        {
            rod( metal, Rust, 0.0f, y, 0.34f, 0.12f, 7.4f );
            for ( int i = 0; i < 5; ++i ) drum( metal, Iron, -3.0f + i * 1.5f, y, 0.3f, 0.17f, 0.16f, 0.0f, 14 );
        }
        for ( int row = 0; row < 3; ++row )
            for ( int i = 0; i < 5; ++i )
            {
                const float x = -3.0f + i * 1.5f, y = 0.62f + row * 0.88f;
                const bool  shut = ( row * 5 + i + (int)v ) % 4 != 0;
                wheel( shut ? Brick : Ochre, x, y, 0.58f, ( row + i ) % 2 ? 0.28f : 0.34f );
                glow( x + 0.45f, y + 0.24f, 0.23f, { 0.035f, 0.035f, 0.012f },
                      shut ? Vector4{ 5.0f, 0.5f, 0.2f, 0.0f } : Go );
            }
        for ( float x : { -2.25f, 0.75f, 2.25f } )
        {
            pipe( metal, Steel, { { x, 0.62f, 0.34f }, { x, 2.38f, 0.34f } }, 0.07f );
            gauge( x, 1.95f, 0.52f, 0.2f, rnd( (unsigned)( x * 4 + 20 ) ) - 0.5f, x > 2.0f );
        }
        const float h[2] = { 1.05f, 2.75f };
        marks( 0.0f, 0.22f, 3.7f, h, 2 );
        pool( 0.0f, 1.2f, 3.6f, 0.6f );
        light( -1.8f, 2.9f, 1.7f, "amber", 3.6f, 6.0f );
        light( 1.8f, 2.9f, 1.7f, "cold", 3.0f, 6.0f );
        for ( float x : { -3.2f, -2.1f, -1.0f, 0.0f, 1.0f, 2.1f, 3.2f } ) block( x, 0.3f, 0.6f );
    }
    else if ( name == "drdesk" )
    {
        // The control desk with its order on the screen: hold the level. The glass tube shows the water standing at it.
        soft( metal, Dark, place( 0.0f, 1.9f, 0.1f ), 2.2f, 0.95f, 0.1f, 0.05f );
        show( "pegelbefehl", place( 0.0f, 1.95f, 0.1f ), 0.0f, 2.05f, 0.82f, 0.11f, false );
        // One long desk curved about the chair: nine facets side by side, a sloped face with its keys and screens.
        for ( int i = -4; i <= 4; ++i )
        {
            const float a = i * 0.17f, r = 3.4f;
            const float x = r * sinf( a ), z = 3.9f - r * cosf( a ) * 0.62f;
            soft( metal, Dark, place( x, 0.42f, z, -a ), 0.34f, 0.42f, 0.3f, 0.04f );
            soft( metal, Steel, place( x, 0.9f, z, -a, 0.3f ), 0.34f, 0.05f, 0.42f, 0.02f );
            glow( x, 0.97f, z - 0.06f, { 0.2f, 0.012f, 0.1f }, i % 3 ? Frost : ( i ? Warm : Go ) );
            for ( float kx : { -0.18f, 0.0f, 0.18f } )
                box( enamel, i % 2 ? Signal : Pale, place( x + kx, 0.93f, z + 0.26f, -a ), 0.05f, 0.025f, 0.04f );
            if ( i % 2 == 0 )
            {
                soft( metal, Black, place( x, 1.25f, z - 0.36f, -a, -0.15f ), 0.32f, 0.2f, 0.03f, 0.02f );
                glow( x, 1.25f, z - 0.31f, { 0.25f, 0.14f, 0.006f }, Frost );
            }
            block( x, z, 0.45f );
        }
        for ( float s : { -1.0f, 1.0f } )
        {
            const float x = s * 2.95f;
            soft( metal, Iron, place( x, 0.18f, 0.55f ), 0.34f, 0.18f, 0.34f, 0.05f );
            cyl( enamel, Color{ 120, 170, 170, 255 }, x, 0.36f, 0.55f, 0.2f, 2.4f, 18 );
            cyl( enamel, Deep, x, 0.36f, 0.55f, 0.215f, 1.55f, 18 );
            glow( x, 1.92f, 0.78f, { 0.17f, 0.018f, 0.012f }, Vector4{ 5.0f, 0.6f, 0.2f, 0.0f } );
            for ( int i = 0; i < 9; ++i )
                box( metal, Steel, place( x, 0.6f + i * 0.25f, 0.76f ), i % 4 ? 0.07f : 0.13f, 0.012f, 0.012f );
            soft( metal, Iron, place( x, 2.82f, 0.55f ), 0.3f, 0.07f, 0.3f, 0.04f );
            block( x, 0.55f, 0.45f );
        }
        soft( enamel, Slate, place( 0.2f, 0.5f, 1.85f, 2.7f ), 0.3f, 0.06f, 0.3f, 0.03f );
        cyl( metal, Iron, 0.2f, 0.0f, 1.85f, 0.05f, 0.48f, 8 );
        light( 0.0f, 2.3f, 1.8f, "cold", 4.4f, 6.5f );
        light( -2.9f, 2.4f, 1.4f, "red", 2.0f, 4.0f );
    }
    else if ( name == "drfill" )
    {
        if ( v == 0 )
        {
            // Luggage that floats: two cases, a shoe, a hat.
            soft( enamel, Brick, place( -0.45f, 0.35f, 0.1f, 0.4f, 0.35f ), 0.34f, 0.24f, 0.13f, 0.05f );
            hoop( metal, Iron, -0.45f, 0.64f, 0.1f, 0.1f, 0.0f, PI, 0.02f );
            soft( enamel, Ochre, place( 0.45f, 0.15f, -0.25f, 1.6f, -0.2f ), 0.28f, 0.12f, 0.2f, 0.04f );
            cyl( cloth, Slate, 0.3f, 0.08f, 0.55f, 0.22f, 0.04f, 16 );
            ball( cloth, Slate, 0.3f, 0.14f, 0.55f, { 0.13f, 0.1f, 0.13f } );
            soft( cloth, Black, place( -0.2f, 0.62f, 0.5f, 0.9f, 0.6f ), 0.07f, 0.05f, 0.15f, 0.03f );
            pool( 0.0f, 0.0f, 0.95f, 0.85f );
            block( 0.0f, 0.0f, 0.55f );
        }
        else if ( v == 1 )
        {
            // Life rings on their board, a coil of line below.
            soft( metal, Dark, place( 0.0f, 1.45f, 0.06f ), 0.95f, 0.55f, 0.05f, 0.02f );
            for ( float x : { -0.48f, 0.48f } )
            {
                hoop( enamel, Signal, x, 1.5f, 0.2f, 0.3f, 0.0f, 2.0f * PI, 0.09f );
                for ( int i = 0; i < 4; ++i )
                    hoop( enamel, Pale, x, 1.5f, 0.21f, 0.3f, i * PI * 0.5f, i * PI * 0.5f + 0.35f, 0.095f );
            }
            for ( int i = 0; i < 4; ++i )
                arc( cloth, Ochre, 0.0f, 0.06f + i * 0.07f, 0.45f, 0.32f - i * 0.03f, 0.0f, 2.0f * PI, 0.035f );
            glow( 0.0f, 2.05f, 0.12f, { 0.3f, 0.025f, 0.015f }, Warm );
            block( 0.0f, 0.3f, 0.5f );
        }
        else if ( v == 2 )
        {
            // Pipe stubs out of the wall, a valve on one, water running from it.
            for ( int i = 0; i < 3; ++i )
            {
                const float x = -0.6f + i * 0.6f, y = 0.55f + i * 0.45f;
                pipe( metal, Rust, { { x, y, 0.0f }, { x, y, 0.45f }, { x, y - 0.18f, 0.55f } }, 0.12f );
                drum( metal, Iron, x, y, 0.08f, 0.18f, 0.08f, 0.0f, 14 );
            }
            wheel( Signal, 0.0f, 1.0f, 0.62f, 0.18f );
            for ( int i = 0; i < 6; ++i ) glow( 0.6f, 1.2f - i * 0.2f, 0.56f, { 0.012f, 0.05f, 0.012f }, Glint );
            pool( 0.35f, 0.65f, 0.6f, 0.35f );
            block( 0.0f, 0.3f, 0.5f );
        }
        else if ( v == 3 )
        {
            // Blocks of ice with what the frost caught in them.
            for ( int i = 0; i < 4; ++i )
            {
                const float x = -0.45f + ( i % 2 ) * 0.8f, z = -0.3f + ( i / 2 ) * 0.65f, h = 0.24f + 0.14f * rnd( i );
                soft( enamel, Ice, place( x, h, z, rnd( i + 5 ) ), 0.32f, h, 0.28f, 0.07f );
                ball( enamel, i % 2 ? Deep : Teal, x, h * 1.1f, z + 0.29f, { 0.12f, 0.05f, 0.02f } );
            }
            glow( 0.0f, 0.04f, 0.0f, { 0.6f, 0.006f, 0.4f }, Vector4{ 0.3f, 0.9f, 1.4f, 0.0f } );
            block( 0.0f, 0.0f, 0.7f );
        }
        else if ( v == 4 )
        {
            // Woven baskets of eels and a crate of greens that went bad.
            for ( int i = 0; i < 3; ++i )
            {
                const float x = -0.62f + i * 0.62f;
                lathe( cloth, Color{ 150, 118, 80, 255 }, x, 0.0f, 0.4f,
                       { { 0.0f, 0.0f }, { 0.2f, 0.02f }, { 0.28f, 0.3f }, { 0.25f, 0.33f } }, 14 );
                for ( int k = 0; k < 3; ++k )
                    arc( enamel, k % 2 ? Pale : Slate, x, 0.32f + k * 0.025f, 0.4f, 0.16f - k * 0.03f, k * 1.7f,
                         k * 1.7f + 3.6f, 0.035f );
            }
            soft( metal, Steel, place( 0.0f, 1.2f, 0.12f ), 0.9f, 0.03f, 0.14f, 0.01f );
            for ( int i = 0; i < 5; ++i )
                ball( enamel, i % 2 ? Teal : Ochre, -0.65f + i * 0.33f, 1.34f, 0.12f, { 0.11f, 0.1f, 0.1f }, 0.35f, 7 );
            block( 0.0f, 0.35f, 0.55f );
        }
        else
        {
            // The skimmers' long poles in their rack, sieves hanging.
            for ( float x : { -0.85f, 0.85f } ) box( metal, Dark, place( x, 0.9f, 0.14f ), 0.05f, 0.9f, 0.05f );
            for ( float y : { 0.5f, 1.55f } ) rod( metal, Iron, 0.0f, y, 0.18f, 0.035f, 1.8f, 8 );
            for ( int i = 0; i < 4; ++i )
            {
                const float x = -0.6f + i * 0.4f;
                pipe( metal, Steel, { { x, 0.05f, 0.42f }, { x + 0.06f, 2.35f, 0.14f } }, 0.028f );
                if ( i % 2 )
                    hoop( metal, Ochre, x + 0.06f, 2.5f, 0.14f, 0.16f, 0.0f, 2.0f * PI, 0.025f );
                else
                    pipe( metal, Signal,
                          { { x + 0.06f, 2.35f, 0.14f }, { x + 0.24f, 2.45f, 0.14f }, { x + 0.24f, 2.2f, 0.14f } },
                          0.03f );
            }
            block( 0.0f, 0.25f, 0.5f );
        }
    }
    else if ( name == "drgates" )
    {
        // The two sluice gates of the pump hall, water forced through their seams, the lifting screws above.
        for ( float s : { -1.0f, 1.0f } )
        {
            const float x = s * 2.45f;
            soft( metal, Dark, place( x, 1.5f, 0.14f ), 2.15f, 1.5f, 0.14f, 0.06f );
            soft( enamel, Color{ 74, 108, 112, 255 }, place( x, 1.35f, 0.34f ), 1.85f, 1.3f, 0.1f, 0.04f );
            for ( int i = 0; i < 4; ++i ) box( metal, Iron, place( x, 0.4f + i * 0.65f, 0.47f ), 1.85f, 0.07f, 0.05f );
            for ( int i = 0; i < 5; ++i )
                box( metal, Iron, place( x - 1.6f + i * 0.8f, 1.35f, 0.46f ), 0.05f, 1.3f, 0.04f );
            for ( float sx : { -1.6f, 1.6f } )
            {
                cyl( metal, Steel, x + sx, 2.7f, 0.4f, 0.07f, 1.1f, 10 );
                soft( metal, Dark, place( x + sx, 3.8f, 0.4f ), 0.2f, 0.12f, 0.2f, 0.04f );
            }
            wheel( Signal, x, 3.45f, 0.62f, 0.44f );
            // Water through the seam along the floor and down the side.
            glow( x, 0.1f, 0.5f, { 1.8f, 0.02f, 0.015f }, Glint );
            for ( int i = 0; i < 14; ++i )
                glow( x - 1.7f + 0.25f * i, 0.13f + 0.55f * rnd( i + (int)( s * 9 ) + 40 ),
                      0.55f + 0.5f * rnd( i + 60 ), { 0.015f, 0.04f, 0.015f }, Glint );
            const float h[2] = { 0.9f, 2.1f };
            marks( x, 0.49f, 1.8f, h, 2 );
        }
        box( m_kit.m_hazard, WHITE, place( 0.0f, 1.5f, 0.4f ), 0.22f, 1.5f, 0.06f );
        pool( 0.0f, 1.5f, 5.0f, 1.0f );
        for ( float x : { -2.8f, 0.4f, 2.6f } ) ripple( x, 1.4f, 0.42f );
        light( -3.0f, 3.4f, 1.8f, "cold", 6.0f, 8.0f );
        light( 3.0f, 3.4f, 1.8f, "cold", 6.0f, 8.0f );
        light( 0.0f, 2.0f, 2.0f, "red", 3.0f, 5.0f );
        for ( float x : { -4.2f, -3.0f, -1.8f, -0.6f, 0.6f, 1.8f, 3.0f, 4.2f } ) block( x, 0.25f, 0.6f );
    }
    else
        return false;
    return true;
}

}   // namespace spaceopera
