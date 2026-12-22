/**
 * @file LevelMarket.cpp
 * @brief   The larger things of the Bone Market's rooms (sets/market.txt): what one knows a room by from its door. The
 *          grain wagon, the fork lift, the price post, the cookhouse; the basin, the forge, the beds under violet lamps;
 *          the cold drawers, the measuring stand, the guards' shields; the Taxator's scales.
 * @details Built with a piece's frame (LevelPieces.h). The pictures on its boards: tools/make_screens.py.
 * @author  Rene Weller
 */
#include "LevelPieces.h"

namespace spaceopera
{

bool Level::PieceFrame::market( const std::string &name, unsigned v )
{
    const Color   Panel = { 132, 134, 126, 255 }, Slate = { 60, 66, 72, 255 }, Refractory = { 122, 112, 104, 255 };
    const Color   Brass = { 198, 150, 62, 255 }, Linen = { 214, 206, 186, 255 }, Teal = { 52, 116, 112, 255 };
    const Color   White = { 214, 218, 216, 255 }, Crimson = { 132, 28, 24, 255 }, Cast = { 112, 118, 122, 255 };
    const Vector4 Coal = { 5.0f, 1.2f, 0.2f, 0.0f }, Violet = { 4.2f, 0.9f, 4.8f, 0.0f },
                  Bright = { 6.0f, 6.4f, 6.6f, 0.0f };
    MeshBuilder  &metal = m_kit.m_metal, &enamel = m_kit.m_enamel, &cloth = m_kit.m_cloth, &rock = m_kit.m_rock;

    m_painted = true;
    if ( name == "wagon" )
    {
        // A grain wagon on its rails, as they still run in from the drum's rim; behind it the jib that empties it.
        for ( float z : { -0.72f, 0.72f } ) box( metal, Steel, place( 0.0f, 0.05f, z ), 2.9f, 0.05f, 0.04f );
        for ( int i = -5; i <= 5; ++i ) box( enamel, Slate, place( i * 0.55f, 0.015f, 0.0f ), 0.1f, 0.02f, 1.05f );
        box( metal, Dark, place( 0.0f, 0.62f, 0.0f ), 2.3f, 0.08f, 0.72f );
        for ( float x : { -1.5f, 1.5f } )
            for ( float z : { -0.77f, 0.67f } )
            {
                metal.m_color = Iron;
                metal.cylinder( lieZ( x, 0.4f, z ), 0.32f, 0.1f, 22 );
                enamel.m_color = tone( enamel, Orange );
                enamel.cylinder( lieZ( x, 0.4f, z - 0.02f ), 0.11f, 0.14f, 14 );
            }
        for ( float s : { -1.0f, 1.0f } )
        {
            box( enamel, Teal, place( 0.0f, 1.04f, s * 0.82f ), 2.27f, 0.34f, 0.04f );
            box( enamel, Teal, place( s * 2.25f, 1.04f, 0.0f ), 0.04f, 0.34f, 0.82f );
            box( m_kit.m_hazard, WHITE, place( 0.0f, 0.76f, s * 0.87f ), 2.27f, 0.055f, 0.01f );
            for ( int i = -2; i <= 2; ++i )
                box( metal, Iron, place( i * 0.92f, 1.06f, s * 0.88f ), 0.04f, 0.34f, 0.03f );
            metal.m_color = Iron;
            metal.cylinder( lieX( s * 2.45f - 0.12f, 0.66f, 0.4f ), 0.1f, 0.24f, 14 );
            metal.cylinder( lieX( s * 2.45f - 0.12f, 0.66f, -0.4f ), 0.1f, 0.24f, 14 );
            glow( s * 2.31f, 1.28f, 0.66f, { 0.03f, 0.05f, 0.05f }, Red );
        }
        for ( int i = 0; i < 4; ++i )
            soft( m_kit.m_crate, WHITE,
                  place( -1.65f + i * 1.08f, 1.06f + 0.16f * rnd( i ), -0.12f, 0.3f * rnd( i + 4 ) - 0.15f ), 0.42f,
                  0.4f, 0.44f, 0.03f );
        for ( int i = 0; i < 5; ++i )
            ball( cloth, Linen, -1.8f + i * 0.85f, 1.12f + 0.08f * rnd( i + 9 ), 0.5f, { 0.36f, 0.2f, 0.24f }, 0.12f );
        // The jib.
        cyl( rock, Cast, 1.9f, 0.0f, -1.55f, 0.32f, 0.2f, 12 );
        cyl( enamel, Yellow, 1.9f, 0.2f, -1.55f, 0.12f, 2.85f, 14 );
        pipe( enamel, Yellow, { { 1.9f, 2.95f, -1.55f }, { -0.5f, 3.05f, -0.3f } }, 0.075f );
        pipe( enamel, Yellow, { { 1.9f, 2.0f, -1.55f }, { 0.55f, 2.95f, -0.85f } }, 0.05f );
        pipe( metal, Black, { { -0.45f, 3.0f, -0.32f }, { -0.45f, 2.45f, -0.32f } }, 0.02f );
        ball( cloth, Linen, -0.45f, 2.1f, -0.32f, { 0.4f, 0.36f, 0.4f }, 0.15f );
        for ( int i = 0; i < 6; ++i )
        {
            const float a = i * PI / 3.0f;
            pipe( metal, Slate,
                  { { -0.45f, 2.46f, -0.32f },
                    { -0.45f + 0.38f * cosf( a ), 2.2f, -0.32f + 0.38f * sinf( a ) },
                    { -0.45f + 0.3f * cosf( a ), 1.84f, -0.32f + 0.3f * sinf( a ) } },
                  0.016f );
        }
        light( 0.0f, 2.5f, 1.7f, "key", 3.6f, 6.5f );
        for ( float x : { -1.9f, -0.95f, 0.0f, 0.95f, 1.9f } ) block( x, 0.0f, 0.95f );
        block( 1.9f, -1.55f, 0.35f );
    }
    else if ( name == "forklift" )
    {
        // The store's fork lift, a pallet on its forks.
        soft( enamel, Yellow, place( 0.0f, 0.52f, -0.35f ), 0.52f, 0.28f, 0.78f, 0.08f );
        soft( enamel, Dark, place( 0.0f, 0.66f, -1.08f ), 0.54f, 0.38f, 0.24f, 0.1f );
        box( m_kit.m_hazard, WHITE, place( 0.0f, 0.62f, -1.322f ), 0.42f, 0.1f, 0.006f );
        for ( float s : { -1.0f, 1.0f } )
        {
            metal.m_color = Black;
            metal.cylinder( lieX( s * 0.52f - 0.09f, 0.28f, 0.28f ), 0.28f, 0.18f, 20 );
            metal.cylinder( lieX( s * 0.52f - 0.08f, 0.23f, -0.9f ), 0.23f, 0.16f, 18 );
            enamel.m_color = tone( enamel, White );
            enamel.cylinder( lieX( s * 0.6f - 0.03f, 0.28f, 0.28f ), 0.12f, 0.06f, 14 );
            // The cage over the driver.
            pipe( enamel, Dark,
                  { { s * 0.46f, 0.75f, 0.32f },
                    { s * 0.42f, 2.05f, 0.16f },
                    { s * 0.42f, 2.08f, -0.78f },
                    { s * 0.46f, 0.9f, -1.0f } },
                  0.035f );
            box( metal, Iron, place( s * 0.3f, 1.28f, 0.56f ), 0.05f, 1.22f, 0.06f );
            box( metal, Steel, place( s * 0.22f, 0.45f, 1.22f ), 0.06f, 0.025f, 0.58f );
            glow( s * 0.42f, 0.92f, 0.44f, { 0.06f, 0.05f, 0.02f }, Bright );
        }
        for ( int i = 0; i < 5; ++i )
            pipe( enamel, Dark, { { -0.42f, 2.07f, 0.1f - i * 0.2f }, { 0.42f, 2.07f, 0.1f - i * 0.2f } }, 0.018f );
        soft( cloth, Cushion, place( 0.0f, 0.87f, -0.42f ), 0.25f, 0.07f, 0.25f, 0.05f );
        soft( cloth, Cushion, place( 0.0f, 1.18f, -0.7f, 0.0f, -0.15f ), 0.25f, 0.3f, 0.06f, 0.05f );
        pipe( metal, Black, { { 0.0f, 0.8f, 0.2f }, { 0.0f, 1.16f, 0.0f } }, 0.025f );
        arc( metal, Black, 0.0f, 1.18f, -0.02f, 0.16f, 0.0f, 2.0f * PI, 0.02f );
        for ( float y : { 0.4f, 1.45f, 2.46f } ) box( metal, Iron, place( 0.0f, y, 0.56f ), 0.32f, 0.05f, 0.05f );
        cyl( metal, Steel, 0.0f, 0.4f, 0.54f, 0.04f, 1.9f, 10 );
        box( metal, Dark, place( 0.0f, 0.62f, 0.66f ), 0.44f, 0.22f, 0.04f );
        for ( int i = 0; i < 5; ++i )
            box( enamel, Panel, place( -0.44f + i * 0.22f, 0.51f, 1.24f ), 0.09f, 0.025f, 0.52f );
        soft( m_kit.m_crate, WHITE, place( -0.04f, 0.83f, 1.24f, 0.06f ), 0.44f, 0.29f, 0.42f, 0.03f );
        soft( enamel, Teal, place( 0.1f, 1.28f, 1.18f, -0.2f ), 0.28f, 0.16f, 0.26f, 0.03f );
        glow( 0.0f, 2.15f, -0.32f, { 0.06f, 0.055f, 0.06f }, { 6.0f, 2.8f, 0.5f, 0.0f } );
        light( 0.0f, 2.4f, -0.2f, "amber", 1.8f, 4.0f );
        light( 0.0f, 1.0f, 2.2f, "white", 2.0f, 4.0f );
        block( 0.0f, -0.75f, 0.66f );
        block( 0.0f, 0.1f, 0.62f );
        block( 0.0f, 1.2f, 0.62f );
    }
    else if ( name == "pricepost" )
    {
        // The post in the middle of the lane, with what a hand fetches today, an eye, a heart.
        cyl( rock, Cast, 0.0f, 0.0f, 0.0f, 0.88f, 0.16f, 8 );
        cyl( enamel, Slate, 0.0f, 0.16f, 0.0f, 0.5f, 0.36f, 8 );
        cyl( metal, Iron, 0.0f, 0.0f, 0.0f, 0.09f, 2.95f, 12 );
        for ( int i = 0; i < 3; ++i )
        {
            const float  a = ( i - 1 ) * 2.0f * PI / 3.0f;
            const Matrix m = place( sinf( a ) * 0.46f, 1.75f, cosf( a ) * 0.46f, a, -0.36f );
            box( enamel, Slate, m, 0.94f, 0.61f, 0.05f );
            show( "prices", m, 0.0f, 0.86f, 0.54f, 0.057f, false );
        }
        for ( int i = 0; i < 4; ++i )
        {
            const float a = PI * 0.25f + i * PI * 0.5f, c = cosf( a ), s = sinf( a );
            pipe( metal, Iron,
                  { { 0.0f, 2.62f, 0.0f }, { 0.55f * c, 2.86f, 0.55f * s }, { 0.98f * c, 2.72f, 0.98f * s } }, 0.028f );
            glow( 0.98f * c, 2.5f, 0.98f * s, { 0.1f, 0.13f, 0.1f },
                  i % 2 ? Amber : Vector4{ 4.6f, 1.1f, 0.4f, 0.0f } );
            box( enamel, Slate, place( 0.98f * c, 2.66f, 0.98f * s ), 0.13f, 0.02f, 0.13f );
        }
        cyl( enamel, Brass, 0.0f, 2.82f, 0.0f, 0.17f, 0.2f, 18 );
        ball( enamel, Brass, 0.0f, 3.05f, 0.0f, { 0.15f, 0.1f, 0.15f } );
        for ( float s : { -1.0f, 1.0f } ) light( 0.0f, 2.2f, 1.5f * s, "accent", 3.2f, 6.0f );
        block( 0.0f, 0.0f, 0.95f );
    }
    else if ( name == "cookhouse" )
    {
        // The kitchen in the middle of the room: the kettle over its fire, the counter round it, stools, paper lanterns.
        cyl( rock, Refractory, 0.0f, 0.0f, 0.0f, 0.74f, 0.74f, 26 );
        for ( int i = 0; i < 8; ++i )
        {
            const float a = i * PI * 0.25f + 0.2f;
            glow( 0.71f * cosf( a ), 0.28f, 0.71f * sinf( a ), { 0.08f, 0.09f, 0.08f }, Coal );
        }
        cyl( metal, Black, 0.0f, 0.74f, 0.0f, 0.64f, 0.32f, 30 );
        arc( metal, Iron, 0.0f, 1.07f, 0.0f, 0.63f, 0.0f, 2.0f * PI, 0.035f );
        cyl( cloth, { 200, 100, 34, 255 }, 0.0f, 0.98f, 0.0f, 0.58f, 0.07f, 28 );
        for ( int i = 0; i < 16; ++i )
        {
            const float a = 6.28f * rnd( i ), r = 0.5f * sqrtf( rnd( i + 20 ) );
            const Color k = i % 3 == 0   ? Color{ 92, 142, 58, 255 }
                            : i % 3 == 1 ? Color{ 226, 202, 150, 255 }
                                         : Color{ 176, 52, 30, 255 };
            ball( cloth, k, r * cosf( a ), 1.05f, r * sinf( a ), { 0.055f, 0.03f, 0.045f }, 0.2f, 5 );
        }
        pipe( metal, Steel, { { 0.3f, 1.0f, 0.1f }, { 0.62f, 1.42f, 0.3f } }, 0.018f );
        const int n = 15;
        for ( int i = 0; i < n; ++i )
        {
            // (Open behind, where the cook goes in and out.)
            const float a = -0.75f + ( PI + 1.5f ) * i / ( n - 1.0f ), c = cosf( a ), s = sinf( a ), t = PI * 0.5f - a;
            soft( enamel, i % 2 ? Crimson : Color{ 150, 42, 32, 255 }, place( 1.42f * c, 0.45f, 1.42f * s, t ), 0.25f,
                  0.45f, 0.15f, 0.03f );
            box( enamel, Panel, place( 1.44f * c, 0.93f, 1.44f * s, t ), 0.27f, 0.03f, 0.26f );
            if ( i % 2 == 0 )
            {
                cyl( enamel, i % 4 ? White : Color{ 74, 116, 140, 255 }, 1.46f * c, 0.96f, 1.46f * s, 0.11f, 0.07f,
                     16 );
                cyl( cloth, i % 4 ? Color{ 200, 100, 34, 255 } : Color{ 224, 206, 160, 255 }, 1.46f * c, 1.0f,
                     1.46f * s, 0.09f, 0.035f, 14 );
            }
            if ( i % 2 == 1 )
            {
                cyl( metal, Iron, 1.92f * c, 0.0f, 1.92f * s, 0.04f, 0.52f, 8 );
                cyl( metal, Iron, 1.92f * c, 0.0f, 1.92f * s, 0.15f, 0.03f, 14 );
                soft( cloth, Orange, place( 1.92f * c, 0.56f, 1.92f * s, t ), 0.17f, 0.05f, 0.17f, 0.05f );
            }
        }
        for ( int i = 0; i < 4; ++i )
        {
            const float a = PI * 0.25f + i * PI * 0.5f;
            cyl( enamel, Slate, 1.42f * cosf( a ), 0.0f, 1.42f * sinf( a ), 0.045f, 2.55f, 10 );
        }
        arc( enamel, Slate, 0.0f, 2.54f, 0.0f, 1.42f, 0.0f, 2.0f * PI, 0.04f );
        for ( int i = 0; i < 12; ++i )
        {
            const float a = i * PI / 6.0f;
            glow( 1.42f * cosf( a ), 2.34f, 1.42f * sinf( a ), { 0.075f, 0.1f, 0.075f },
                  i % 2 ? Amber : Vector4{ 4.6f, 0.9f, 0.35f, 0.0f } );
        }
        light( 0.0f, 1.6f, 0.8f, "fire", 3.0f, 5.0f, 0.3f );
        light( 0.0f, 2.2f, 2.1f, "accent", 3.0f, 5.5f );
        block( 0.0f, 0.0f, 1.75f );
    }
    else if ( name == "aviary" )
    {
        // The yard's birds in their pen of deck mesh under a warm lamp: the only ones in the drum that somebody feeds.
        cyl( enamel, Slate, 0.0f, 0.0f, 0.0f, 1.0f, 0.16f, 24 );
        cyl( cloth, { 190, 158, 84, 255 }, 0.0f, 0.16f, 0.0f, 0.88f, 0.02f, 24 );
        for ( int i = 0; i < 20; ++i )
        {
            const float c = cosf( i * PI / 10.0f ), s = sinf( i * PI / 10.0f );
            pipe( metal, Steel,
                  { { 0.93f * c, 0.16f, 0.93f * s }, { 0.93f * c, 2.0f, 0.93f * s }, { 0.2f * c, 2.06f, 0.2f * s } },
                  0.012f );
        }
        for ( float y : { 0.4f, 0.64f, 0.88f, 1.12f, 1.36f, 1.6f, 1.84f } )
            arc( metal, Steel, 0.0f, y, 0.0f, 0.93f, 0.0f, 2.0f * PI, 0.011f );
        arc( enamel, Yellow, 0.0f, 2.0f, 0.0f, 0.93f, 0.0f, 2.0f * PI, 0.035f );
        cyl( metal, Dark, 0.0f, 1.98f, 0.0f, 0.22f, 0.16f, 20 );
        glow( 0.0f, 1.97f, 0.0f, { 0.15f, 0.012f, 0.15f }, Amber );
        pipe( metal, Iron, { { 0.0f, 0.16f, 0.0f }, { 0.05f, 0.9f, 0.05f }, { -0.1f, 1.7f, 0.0f } }, 0.05f );
        pipe( metal, Iron, { { 0.04f, 0.8f, 0.04f }, { 0.65f, 1.15f, 0.2f } }, 0.03f );
        pipe( metal, Iron, { { 0.02f, 1.1f, 0.03f }, { -0.62f, 1.4f, 0.25f } }, 0.03f );
        pipe( metal, Iron, { { -0.05f, 1.4f, 0.0f }, { 0.5f, 1.72f, -0.15f } }, 0.025f );
        const Vector3 sits[9] = { { 0.4f, 1.1f, 0.13f },    { 0.62f, 1.24f, 0.2f },  { -0.35f, 1.35f, 0.15f },
                                  { -0.58f, 1.48f, 0.24f }, { 0.4f, 1.76f, -0.12f }, { -0.1f, 1.8f, 0.0f },
                                  { 0.35f, 0.26f, 0.5f },   { -0.3f, 0.26f, 0.45f }, { -0.55f, 0.26f, -0.1f } };
        for ( int i = 0; i < 9; ++i )
        {
            const Vector3 p = sits[i];
            const Color   k = i % 3 == 0   ? Color{ 226, 226, 220, 255 }
                              : i % 3 == 1 ? Color{ 118, 124, 134, 255 }
                                           : Color{ 206, 150, 84, 255 };
            const float   turn = 6.28f * rnd( i ), dx = sinf( turn ), dz = cosf( turn );
            ball( cloth, k, p.x, p.y, p.z, { 0.085f, 0.085f, 0.085f }, 0.0f, 7 );
            ball( cloth, k, p.x + dx * 0.07f, p.y + 0.1f, p.z + dz * 0.07f, { 0.05f, 0.05f, 0.05f }, 0.0f, 6 );
            ball( enamel, Orange, p.x + dx * 0.125f, p.y + 0.095f, p.z + dz * 0.125f, { 0.018f, 0.014f, 0.018f }, 0.0f,
                  4 );
            box( cloth, k, place( p.x - dx * 0.11f, p.y, p.z - dz * 0.11f, turn ), 0.03f, 0.012f, 0.08f );
        }
        light( 0.0f, 2.0f, 1.4f, "soft", 2.8f, 4.6f );
        block( 0.0f, 0.0f, 1.05f );
    }
    else if ( name == "laundry" )
    {
        // Two lines of washing across the yard.
        const Color wash[5] = {
            Linen, { 156, 62, 46, 255 }, { 72, 108, 132, 255 }, { 204, 164, 86, 255 }, { 98, 128, 92, 255 }
        };
        for ( float s : { -1.0f, 1.0f } )
        {
            cyl( enamel, Slate, s * 1.88f, 0.0f, 0.0f, 0.055f, 2.3f, 10 );
            box( enamel, Slate, place( s * 1.88f, 2.22f, 0.0f ), 0.035f, 0.035f, 0.55f );
            pipe( metal, Linen,
                  { { -1.88f, 2.24f, s * 0.48f }, { 0.0f, 2.13f, s * 0.48f }, { 1.88f, 2.24f, s * 0.48f } }, 0.012f );
            for ( int i = 0; i < 4; ++i )
            {
                const unsigned q = (unsigned)i + ( s > 0.0f ? 4u : 0u );
                const float    hh = 0.38f + 0.28f * rnd( q ), hw = 0.28f + 0.12f * rnd( q + 9 );
                box( cloth, wash[( q * 3u + v ) % 5u],
                     place( -1.35f + i * 0.9f, 2.13f - hh, s * 0.48f, 0.0f, 0.12f * rnd( q + 3 ) - 0.06f ), hw, hh,
                     0.014f );
                for ( float e : { -1.0f, 1.0f } )
                    box( enamel, Panel, place( -1.35f + i * 0.9f + e * hw * 0.8f, 2.14f, s * 0.48f ), 0.012f, 0.05f,
                         0.03f );
            }
        }
        cyl( enamel, Panel, 1.35f, 0.0f, 0.1f, 0.3f, 0.3f, 18 );
        ball( cloth, Linen, 1.35f, 0.32f, 0.1f, { 0.26f, 0.14f, 0.26f }, 0.3f );
        for ( float x : { -1.6f, -0.8f, 0.0f, 0.8f, 1.6f } ) block( x, 0.0f, 0.55f );
    }
    else if ( name == "waterworks" )
    {
        // The basin the drum's water comes up into, two pumps on the bridge over it.
        for ( float s : { -1.0f, 1.0f } )
        {
            box( rock, Cast, place( 0.0f, 0.28f, s * 1.38f ), 2.75f, 0.28f, 0.17f );
            box( rock, Cast, place( s * 2.58f, 0.28f, 0.0f ), 0.17f, 0.28f, 1.38f );
            box( m_kit.m_hazard, WHITE, place( 0.0f, 0.566f, s * 1.38f ), 2.75f, 0.008f, 0.09f );
            box( m_kit.m_hazard, WHITE, place( s * 2.58f, 0.566f, 0.0f ), 0.09f, 0.008f, 1.3f );
        }
        glow( 0.0f, 0.34f, 0.0f, { 2.41f, 0.012f, 1.21f }, { 0.03f, 0.40f, 0.36f, 0.0f } );
        for ( int i = 0; i < 26; ++i )
            glow( -2.2f + 4.4f * rnd( i ), 0.356f, -1.1f + 2.2f * rnd( i + 40 ),
                  { 0.08f + 0.2f * rnd( i + 80 ), 0.004f, 0.01f }, { 0.3f, 1.5f, 1.35f, 0.0f } );
        box( m_kit.m_grate, WHITE, place( 0.0f, 0.74f, 0.0f ), 2.7f, 0.03f, 0.5f );
        for ( float z : { -0.5f, 0.5f } ) box( metal, Iron, place( 0.0f, 0.72f, z ), 2.72f, 0.06f, 0.04f );
        for ( float x : { -1.3f, 1.3f } )
        {
            cyl( metal, Dark, x, 0.76f, 0.0f, 0.5f, 0.1f, 26 );
            cyl( enamel, Teal, x, 0.86f, 0.0f, 0.42f, 0.95f, 28 );
            for ( float y : { 1.05f, 1.25f, 1.45f, 1.65f } )
                arc( enamel, Teal, x, y, 0.0f, 0.43f, 0.0f, 2.0f * PI, 0.03f );
            cyl( metal, Dark, x, 1.81f, 0.0f, 0.34f, 0.16f, 24 );
            cyl( enamel, Orange, x, 1.97f, 0.0f, 0.14f, 0.08f, 16 );
            pipe( enamel, Teal, { { x, 1.1f, 0.3f }, { x, 1.1f, 0.78f }, { x, 0.95f, 0.98f }, { x, 0.3f, 1.0f } },
                  0.14f );
            pipe( enamel, Teal, { { x, 1.5f, -0.3f }, { x, 1.52f, -1.3f }, { x, 1.3f, -1.66f }, { x, 0.0f, -1.72f } },
                  0.16f );
            arc( metal, Iron, x, 0.42f, 1.0f, 0.18f, 0.0f, 2.0f * PI, 0.04f );
        }
        // Between them the valve's great wheel and a gauge.
        std::vector<Vector3> wheel;
        for ( int i = 0; i <= 24; ++i )
            wheel.push_back( { 0.52f * cosf( i * PI / 12.0f ), 1.42f + 0.52f * sinf( i * PI / 12.0f ), 0.34f } );
        pipe( enamel, { 176, 38, 28, 255 }, wheel, 0.05f );
        for ( int i = 0; i < 3; ++i )
        {
            const float a = i * PI / 3.0f + 0.2f, x = 0.5f * cosf( a ), y = 0.5f * sinf( a );
            pipe( enamel, { 176, 38, 28, 255 }, { { -x, 1.42f - y, 0.34f }, { x, 1.42f + y, 0.34f } }, 0.032f );
        }
        metal.m_color = Iron;
        metal.cylinder( lieZ( 0.0f, 1.42f, -0.3f ), 0.1f, 0.72f, 16 );
        pipe( enamel, Teal, { { -1.3f, 1.42f, -0.1f }, { 1.3f, 1.42f, -0.1f } }, 0.13f );
        pipe( metal, Iron, { { 0.0f, 1.5f, -0.1f }, { 0.0f, 2.2f, -0.1f } }, 0.04f );
        const Matrix dial = place( 0.0f, 2.34f, -0.06f, 0.0f, -0.5f );
        enamel.m_color = tone( enamel, White );
        enamel.cylinder( MatrixMultiply( MatrixRotateX( PI * 0.5f ), dial ), 0.2f, 0.05f, 24 );
        box( enamel, { 176, 38, 28, 255 },
             MatrixMultiply( MatrixMultiply( MatrixRotateZ( -0.7f ), MatrixTranslate( 0.05f, 0.05f, 0.056f ) ), dial ),
             0.012f, 0.1f, 0.004f );
        for ( float x : { -1.7f, 1.7f } ) light( x, 0.9f, 1.6f, "teal", 2.6f, 5.0f );
        light( 0.0f, 2.4f, 1.2f, "key", 2.6f, 5.0f );
        for ( float x : { -1.85f, -0.62f, 0.62f, 1.85f } )
            for ( float z : { -0.75f, 0.75f } ) block( x, z, 0.92f );
    }
    else if ( name == "forge" )
    {
        // The smith's fire under its hood, the bellows, the anvil with a piece still glowing on it, the tub.
        box( rock, Refractory, place( -0.5f, 0.42f, 0.62f ), 0.98f, 0.42f, 0.58f );
        for ( float s : { -1.0f, 1.0f } )
        {
            box( rock, Refractory, place( -0.5f + s * 0.9f, 0.9f, 0.62f ), 0.09f, 0.07f, 0.58f );
            box( rock, Refractory, place( -0.5f + s * 0.86f, 1.2f, 0.2f ), 0.12f, 0.4f, 0.16f );
        }
        box( rock, Refractory, place( -0.5f, 0.9f, 1.13f ), 0.98f, 0.06f, 0.08f );
        glow( -0.5f, 0.88f, 0.64f, { 0.78f, 0.03f, 0.42f }, Coal );
        for ( int i = 0; i < 24; ++i )
            ball( rock, Black, -1.2f + 1.4f * rnd( i ), 0.92f, 0.28f + 0.74f * rnd( i + 30 ), { 0.075f, 0.055f, 0.07f },
                  0.4f, 5 );
        box( rock, Refractory, place( -0.5f, 1.78f, 0.36f ), 0.98f, 0.18f, 0.36f );
        box( rock, Refractory, place( -0.5f, 2.16f, 0.32f ), 0.72f, 0.22f, 0.3f );
        box( rock, Refractory, place( -0.5f, 2.78f, 0.28f ), 0.36f, 0.42f, 0.24f );
        // The bellows.
        soft( cloth, { 104, 62, 40, 255 }, place( -1.78f, 0.72f, 0.66f, 0.2f ), 0.24f, 0.24f, 0.36f, 0.1f );
        for ( float y : { 0.5f, 0.94f } ) box( enamel, Panel, place( -1.78f, y, 0.66f, 0.2f ), 0.27f, 0.025f, 0.42f );
        pipe( metal, Iron, { { -1.62f, 0.72f, 0.5f }, { -1.36f, 0.76f, 0.55f } }, 0.05f );
        // The anvil.
        cyl( enamel, Slate, 0.95f, 0.0f, 1.3f, 0.26f, 0.5f, 14 );
        soft( metal, Iron, place( 0.95f, 0.56f, 1.3f ), 0.16f, 0.07f, 0.11f, 0.02f );
        soft( metal, Steel, place( 0.95f, 0.69f, 1.3f ), 0.32f, 0.07f, 0.13f, 0.02f );
        for ( int i = 0; i < 4; ++i )
            ball( metal, Steel, 1.3f + i * 0.07f, 0.71f, 1.3f, { 0.07f, 0.055f - i * 0.011f, 0.1f - i * 0.022f }, 0.0f,
                  7 );
        glow( 0.95f, 0.785f, 1.3f, { 0.24f, 0.022f, 0.035f }, { 6.5f, 2.2f, 0.4f, 0.0f } );
        pipe( enamel, Panel, { { 0.7f, 0.82f, 1.55f }, { 1.0f, 0.84f, 1.36f } }, 0.02f );
        box( metal, Iron, place( 1.02f, 0.87f, 1.35f, 0.9f ), 0.09f, 0.05f, 0.05f );
        // Tongs on the wall, the tub under them.
        box( enamel, Slate, place( 1.05f, 1.7f, 0.06f ), 0.72f, 0.05f, 0.05f );
        for ( int i = 0; i < 6; ++i )
        {
            const float x = 0.5f + i * 0.22f;
            pipe( metal, Steel, { { x - 0.03f, 1.7f, 0.12f }, { x + 0.02f, 1.35f, 0.13f }, { x - 0.03f, 1.1f, 0.12f } },
                  0.014f );
            pipe( metal, Steel, { { x + 0.03f, 1.7f, 0.12f }, { x - 0.02f, 1.35f, 0.13f }, { x + 0.03f, 1.1f, 0.12f } },
                  0.014f );
        }
        cyl( enamel, Panel, 1.7f, 0.0f, 0.6f, 0.32f, 0.55f, 20 );
        for ( float y : { 0.12f, 0.44f } ) arc( metal, Iron, 1.7f, y, 0.6f, 0.325f, 0.0f, 2.0f * PI, 0.018f );
        cyl( metal, { 36, 66, 78, 255 }, 1.7f, 0.55f, 0.6f, 0.28f, 0.01f, 20 );
        light( -0.45f, 1.35f, 1.5f, "fire", 4.6f, 7.0f, 0.45f );
        light( 0.95f, 1.3f, 1.7f, "amber", 1.6f, 3.0f );
        block( -0.95f, 0.6f, 0.65f );
        block( -0.05f, 0.6f, 0.65f );
        block( 0.98f, 1.3f, 0.38f );
        block( 1.7f, 0.6f, 0.38f );
        block( -1.78f, 0.65f, 0.4f );
    }
    else if ( name == "growbeds" )
    {
        // Three beds under violet lamps: the last field in the drum.
        for ( int b = -1; b <= 1; ++b )
        {
            const float z = b * 1.32f;
            soft( enamel, Hull, place( 0.0f, 0.34f, z ), 2.72f, 0.34f, 0.38f, 0.04f );
            box( rock, { 66, 48, 36, 255 }, place( 0.0f, 0.685f, z ), 2.62f, 0.02f, 0.3f );
            for ( int i = 0; i < 14; ++i )
            {
                const unsigned n = (unsigned)( ( b + 1 ) * 40 + i );
                const float    q = rnd( n ), x = -2.48f + i * 0.38f;
                ball( cloth, q > 0.55f ? Color{ 150, 236, 96, 255 } : Color{ 84, 190, 84, 255 }, x, 0.88f + 0.08f * q,
                      z + 0.12f * rnd( n + 7 ) - 0.06f, { 0.2f, 0.18f + 0.13f * q, 0.2f }, 0.45f, 6 );
                for ( int k = 0; k < 3; ++k )
                    ball( cloth,
                          b < 0 ? Color{ 214, 44, 30, 255 }
                                : ( b ? Color{ 232, 206, 90, 255 } : Color{ 196, 92, 190, 255 } ),
                          x + 0.3f * rnd( n + 11 + k * 5 ) - 0.15f, 1.0f + 0.14f * rnd( n + 13 + k * 5 ),
                          z + 0.1f + 0.12f * rnd( n + 17 + k * 5 ), { 0.045f, 0.045f, 0.045f }, 0.0f, 5 );
            }
            for ( float x : { -2.78f, 2.78f } ) cyl( metal, Iron, x, 0.0f, z, 0.03f, 2.02f, 8 );
            box( metal, Dark, place( 0.0f, 2.02f, z ), 2.8f, 0.025f, 0.08f );
            glow( 0.0f, 1.98f, z + 0.05f, { 2.7f, 0.018f, 0.045f }, Violet );
            for ( float x : { -1.4f, 1.4f } ) light( x, 1.6f, z + 0.35f, "violet", 2.2f, 3.6f );
            for ( float x : { -2.2f, -1.1f, 0.0f, 1.1f, 2.2f } ) block( x, z, 0.68f );
        }
        pipe( enamel, Teal, { { -2.9f, 0.12f, -1.75f }, { -2.9f, 0.12f, 1.75f } }, 0.06f );
    }
    else if ( name == "drawers" )
    {
        // The cold drawers, floor to head height, a number on each. One stands open; a sheet over what lies in it.
        const Color Pale = { 168, 180, 186, 255 }, Front = { 196, 206, 210, 255 };
        box( enamel, Pale, place( 0.0f, 1.24f, 0.36f ), 1.98f, 1.24f, 0.36f );
        for ( int c = 0; c < 5; ++c )
            for ( int r = 0; r < 3; ++r )
            {
                const float x = -1.56f + c * 0.78f, y = 0.44f + r * 0.79f;
                const bool  out = c == 1 + (int)( v % 3u ) && r == 1;
                const float z = out ? 2.26f : 0.75f;
                if ( out )
                {
                    box( metal, Black, place( x, y, 0.73f ), 0.35f, 0.35f, 0.006f );
                    box( metal, Steel, place( x, y - 0.22f, 1.48f ), 0.33f, 0.02f, 0.76f );
                    soft( cloth, Linen, place( x, y - 0.09f, 1.42f ), 0.26f, 0.11f, 0.52f, 0.1f );
                    ball( cloth, Linen, x, y - 0.05f, 2.02f, { 0.14f, 0.13f, 0.15f }, 0.05f );
                    ball( cloth, Linen, x, y - 0.04f, 0.92f, { 0.16f, 0.14f, 0.09f }, 0.05f );
                    block( x, 1.2f, 0.45f );
                    block( x, 1.95f, 0.45f );
                }
                soft( enamel, Front, place( x, y, z ), 0.36f, 0.36f, 0.03f, 0.05f );
                pipe( metal, Iron,
                      { { x - 0.14f, y - 0.06f, z + 0.03f },
                        { x - 0.14f, y - 0.06f, z + 0.09f },
                        { x + 0.14f, y - 0.06f, z + 0.09f },
                        { x + 0.14f, y - 0.06f, z + 0.03f } },
                      0.018f );
                box( cloth, Linen, place( x - 0.1f, y + 0.2f, z + 0.033f ), 0.12f, 0.05f, 0.003f );
                glow( x + 0.23f, y + 0.2f, z + 0.036f, { 0.03f, 0.03f, 0.008f },
                      out ? Red : ( rnd( c * 3 + r ) > 0.75f ? Amber : Cold ) );
            }
        glow( 0.0f, 2.53f, 0.7f, { 1.9f, 0.02f, 0.03f }, { 1.6f, 3.6f, 5.0f, 0.0f } );
        light( -1.0f, 2.0f, 1.6f, "cold", 3.0f, 5.0f );
        light( 1.0f, 2.0f, 1.6f, "cold", 3.0f, 5.0f );
        for ( float x : { -1.5f, -0.5f, 0.5f, 1.5f } ) block( x, 0.35f, 0.6f );
    }
    else if ( name == "assay" )
    {
        // The stand one is measured on: the dial underfoot, the rule on both sides, the lamp over it, and what it says.
        cyl( enamel, Hull, 0.0f, 0.0f, 0.0f, 1.56f, 0.13f, 44 );
        cyl( enamel, White, 0.0f, 0.13f, 0.0f, 1.34f, 0.06f, 44 );
        show( "dial", place( 0.0f, 0.19f, 0.0f ), 0.0f, 1.24f, 1.24f, 0.004f, true );
        for ( float s : { -1.0f, 1.0f } )
        {
            box( enamel, White, place( s * 0.86f, 1.36f, -0.42f ), 0.055f, 1.18f, 0.08f );
            for ( int i = 0; i < 14; ++i )
                box( metal, Black, place( s * ( 0.86f - ( i % 4 ? 0.0f : 0.02f ) ), 0.42f + i * 0.145f, -0.338f ),
                     i % 4 ? 0.028f : 0.045f, 0.007f, 0.003f );
        }
        box( enamel, White, place( 0.0f, 2.52f, -0.42f ), 0.92f, 0.06f, 0.09f );
        for ( float y : { 1.02f, 1.76f } )
            box( enamel, { 188, 44, 32, 255 }, place( 0.0f, y, -0.36f ), 0.9f, 0.02f, 0.03f );
        pipe( enamel, White, { { 0.0f, 2.52f, -0.4f }, { 0.0f, 2.6f, 0.0f } }, 0.045f );
        arc( enamel, White, 0.0f, 2.52f, 0.1f, 0.6f, 0.0f, 2.0f * PI, 0.055f );
        for ( int i = 0; i < 20; ++i )
            glow( 0.6f * cosf( i * PI / 10.0f ), 2.475f, 0.1f + 0.6f * sinf( i * PI / 10.0f ),
                  { 0.075f, 0.02f, 0.075f }, Bright );
        const Matrix m = place( 1.5f, 1.4f, 0.1f, -0.45f, -0.34f );
        cyl( metal, Iron, 1.5f, 0.0f, 0.05f, 0.04f, 1.2f, 10 );
        cyl( metal, Iron, 1.5f, 0.0f, 0.05f, 0.26f, 0.05f, 18 );
        box( metal, Dark, m, 0.44f, 0.63f, 0.04f );
        show( "assay", m, 0.0f, 0.4f, 0.583f, 0.046f, false );
        // The appraiser's tray.
        box( metal, Steel, place( -1.5f, 0.86f, 0.35f, 0.4f ), 0.3f, 0.02f, 0.42f );
        cyl( metal, Iron, -1.5f, 0.0f, 0.35f, 0.035f, 0.86f, 10 );
        cyl( metal, Iron, -1.5f, 0.0f, 0.35f, 0.22f, 0.04f, 16 );
        for ( int i = 0; i < 5; ++i )
            box( metal, White, place( -1.66f + i * 0.08f, 0.89f, 0.3f, 0.4f ), 0.012f, 0.008f,
                 0.13f + 0.05f * rnd( i ) );
        light( 0.0f, 2.1f, 0.9f, "white", 4.6f, 6.0f );
        block( 0.0f, 0.0f, 1.5f );
        block( 1.55f, 0.05f, 0.4f );
        block( -1.55f, 0.35f, 0.42f );
    }
    else if ( name == "shields" )
    {
        // The market guards' shields on their rack; one is out on its round.
        box( enamel, { 54, 60, 66, 255 }, place( 0.0f, 1.34f, 0.07f ), 1.95f, 1.12f, 0.05f );
        for ( float y : { 0.62f, 1.98f } ) box( metal, Steel, place( 0.0f, y, 0.16f ), 1.95f, 0.035f, 0.05f );
        for ( int i = 0; i < 5; ++i )
        {
            const float x = -1.52f + i * 0.76f;
            if ( i == 1 + (int)( v % 3u ) )
            {
                for ( float s : { -0.14f, 0.14f } )
                    pipe( metal, Iron, { { x + s, 1.98f, 0.18f }, { x + s, 1.92f, 0.34f } }, 0.02f );
                continue;
            }
            const Matrix m = place( x, 1.3f, 0.3f, 0.0f, -0.1f );
            auto on = [&]( float px, float py ) { return MatrixMultiply( MatrixTranslate( px, py, 0.05f ), m ); };
            soft( enamel, { 38, 58, 92, 255 }, m, 0.32f, 0.74f, 0.045f, 0.06f );
            box( enamel, { 176, 206, 214, 255 }, on( 0.0f, 0.42f ), 0.21f, 0.1f, 0.006f );
            box( m_kit.m_hazard, WHITE, on( 0.0f, -0.42f ), 0.3f, 0.07f, 0.006f );
            box( enamel, Brass, MatrixMultiply( MatrixRotateZ( PI * 0.25f ), on( 0.0f, 0.02f ) ), 0.1f, 0.1f, 0.008f );
            box( enamel, { 38, 58, 92, 255 }, MatrixMultiply( MatrixRotateZ( PI * 0.25f ), on( 0.0f, 0.02f ) ), 0.05f,
                 0.05f, 0.012f );
        }
        for ( int i = 0; i < 9; ++i )
            pipe( metal, Black, { { -1.6f + i * 0.4f, 0.16f, 0.24f }, { -1.6f + i * 0.4f, 0.54f, 0.2f } }, 0.026f );
        box( metal, Dark, place( 0.0f, 0.12f, 0.24f ), 1.8f, 0.04f, 0.1f );
        box( metal, Dark, place( 0.0f, 2.6f, 0.16f ), 0.24f, 0.05f, 0.1f );
        glow( 0.0f, 2.7f, 0.18f, { 0.17f, 0.07f, 0.08f }, Red );
        light( 0.0f, 2.5f, 1.2f, "red", 1.6f, 4.5f );
        light( 0.0f, 2.0f, 1.5f, "white", 2.8f, 5.0f );
        for ( float x : { -1.5f, -0.5f, 0.5f, 1.5f } ) block( x, 0.15f, 0.5f );
    }
    else if ( name == "dutytable" )
    {
        // The watch's table: the plan of the lanes on it, cups, two chairs pushed back.
        box( enamel, Slate, place( 0.0f, 0.76f, 0.0f ), 1.2f, 0.035f, 0.7f );
        for ( float x : { -1.05f, 1.05f } )
            for ( float z : { -0.55f, 0.55f } ) box( enamel, Slate, place( x, 0.37f, z ), 0.05f, 0.37f, 0.05f );
        show( "b5", place( 0.0f, 0.796f, 0.0f, 0.04f ), 0.0f, 0.86f, 0.54f, 0.004f, true );
        for ( int i = 0; i < 3; ++i )
        {
            const float x = -1.02f + i * 1.0f;
            cyl( enamel, i % 2 ? White : Orange, x, 0.795f, 0.6f - 0.1f * i, 0.05f, 0.1f, 14 );
            cyl( cloth, Slate, x, 0.885f, 0.6f - 0.1f * i, 0.042f, 0.012f, 12 );
        }
        for ( float s : { -1.0f, 1.0f } ) seat( s * 1.5f, 0.0f, 0.15f, s * -1.35f, 0.9f );
        light( 0.0f, 1.9f, 0.3f, "white", 2.6f, 4.6f );
        block( -0.55f, 0.0f, 0.75f );
        block( 0.55f, 0.0f, 0.75f );
        for ( float s : { -1.0f, 1.0f } ) block( s * 1.5f, 0.15f, 0.36f );
    }
    else if ( name == "greatscale" )
    {
        // The Taxator's place: on two steps his console and his couch, over them the dock's old load balance, in which
        // people are weighed against cores; the lot of the day on the boards. A lit lane in the deck leads up to it.
        const Color Night = { 44, 40, 44, 255 };
        const float Z = 1.25f;
        box( enamel, Night, place( 0.0f, 0.075f, 2.4f ), 5.6f, 0.075f, 2.34f );
        box( enamel, { 58, 52, 54, 255 }, place( 0.0f, 0.225f, 2.05f ), 4.9f, 0.075f, 1.95f );
        box( m_kit.m_hazard, WHITE, place( 0.0f, 0.152f, 4.68f ), 5.6f, 0.008f, 0.07f );
        box( m_kit.m_hazard, WHITE, place( 0.0f, 0.302f, 3.94f ), 4.9f, 0.008f, 0.07f );
        glow( 0.0f, 0.07f, 4.75f, { 5.5f, 0.014f, 0.01f }, Amber );
        glow( 0.0f, 0.22f, 4.01f, { 4.8f, 0.014f, 0.01f }, Amber );
        // The balance: a crane's mast and beam, two load plates of steel on their chains.
        cyl( enamel, Yellow, 0.0f, 0.3f, Z, 0.46f, 0.12f, 30 );
        cyl( enamel, Yellow, 0.0f, 0.42f, Z, 0.3f, 0.14f, 26 );
        cyl( enamel, Yellow, 0.0f, 0.56f, Z, 0.13f, 2.3f, 20 );
        ball( enamel, Yellow, 0.0f, 2.95f, Z, { 0.22f, 0.22f, 0.22f }, 0.0f, 12 );
        pipe( enamel, Yellow,
              { { -2.7f, 2.6f, Z }, { -1.3f, 2.8f, Z }, { 0.0f, 2.86f, Z }, { 1.3f, 2.98f, Z }, { 2.7f, 3.0f, Z } },
              0.085f );
        for ( float s : { -1.0f, 1.0f } )
        {
            const float x = s * 2.7f, top = s < 0.0f ? 2.6f : 3.0f, pan = s < 0.0f ? 1.0f : 1.46f;
            ball( enamel, Yellow, x, top, Z, { 0.12f, 0.12f, 0.12f } );
            for ( int i = 0; i < 4; ++i )
            {
                const float a = PI * 0.25f + i * PI * 0.5f;
                pipe( metal, Iron, { { x, top, Z }, { x + 0.92f * cosf( a ), pan + 0.06f, Z + 0.92f * sinf( a ) } },
                      0.02f );
            }
            cyl( metal, Steel, x, pan - 0.03f, Z, 0.95f, 0.05f, 40 );
            arc( enamel, Yellow, x, pan + 0.03f, Z, 0.95f, 0.0f, 2.0f * PI, 0.03f );
        }
        soft( cloth, Linen, place( -2.7f, 1.15f, Z, 0.25f ), 0.56f, 0.13f, 0.23f, 0.12f );
        ball( cloth, Linen, -2.05f, 1.17f, Z - 0.16f, { 0.16f, 0.14f, 0.14f }, 0.05f );
        for ( float x : { -0.28f, 0.05f, 0.36f } )
            box( cloth, Crimson, MatrixMultiply( MatrixTranslate( x, 0.0f, 0.0f ), place( -2.7f, 1.15f, Z, 0.25f ) ),
                 0.03f, 0.137f, 0.237f );
        for ( int i = 0; i < 7; ++i )
        {
            const float a = i * 1.047f, r = i == 6 ? 0.0f : 0.46f, x = 2.7f + r * cosf( a ), z = Z + r * sinf( a );
            cyl( metal, Dark, x, 1.48f, z, 0.13f, 0.34f, 16 );
            glow( x, 1.66f, z, { 0.135f, 0.05f, 0.05f }, Cold );
            glow( x, 1.66f, z, { 0.05f, 0.05f, 0.135f }, Cold );
        }
        // His console, his couch, the green lamp.
        soft( enamel, Slate, place( 0.0f, 0.72f, 3.05f ), 1.2f, 0.42f, 0.36f, 0.05f );
        for ( float e : { -1.0f, 1.0f } ) box( metal, Steel, place( e * 1.16f, 0.72f, 3.05f ), 0.05f, 0.44f, 0.39f );
        for ( int i = 0; i < 5; ++i )
            box( metal, Dark, place( -0.72f + i * 0.36f, 0.7f, 3.412f ), 0.14f, 0.26f, 0.008f );
        glow( 0.0f, 1.08f, 3.42f, { 1.05f, 0.012f, 0.006f }, Amber );
        soft( metal, Dark, place( 0.0f, 1.2f, 3.05f, 0.0f, -1.15f ), 1.24f, 0.44f, 0.04f, 0.03f );
        for ( float e : { -1.0f, 0.0f, 1.0f } )
            glow( e * 0.76f, 1.225f, 3.0f, { 0.32f, 0.03f, 0.2f },
                  e == 0.0f ? Cold : Vector4{ 1.6f, 0.9f, 0.25f, 0.0f } );
        pipe( metal, Steel, { { 1.1f, 1.2f, 2.85f }, { 1.1f, 1.62f, 2.8f }, { 0.95f, 1.68f, 2.98f } }, 0.014f );
        glow( 0.95f, 1.66f, 2.98f, { 0.16f, 0.012f, 0.05f }, { 0.5f, 3.2f, 1.0f, 0.0f } );
        cyl( metal, Iron, 0.0f, 0.3f, 2.15f, 0.12f, 0.4f, 14 );
        soft( enamel, White, place( 0.0f, 1.25f, 2.0f, 0.0f, -0.08f ), 0.46f, 0.92f, 0.08f, 0.08f );
        soft( cloth, Dark, place( 0.0f, 1.25f, 2.08f, 0.0f, -0.08f ), 0.37f, 0.82f, 0.07f, 0.06f );
        soft( cloth, Dark, place( 0.0f, 0.78f, 2.38f ), 0.4f, 0.1f, 0.32f, 0.08f );
        for ( float e : { -0.17f, 0.17f } )
            box( cloth, Crimson, place( e, 1.27f, 2.152f, 0.0f, -0.08f ), 0.028f, 0.72f, 0.006f );
        // The boards on both sides, the light columns on the wall.
        for ( float s : { -1.0f, 1.0f } )
        {
            const Matrix m = place( s * 4.45f, 1.7f, 0.95f, -s * 0.4f, -0.34f );
            box( enamel, Slate, m, 1.24f, 0.84f, 0.06f );
            show( "lots", m, 0.0f, 1.15f, 0.755f, 0.067f, false );
            box( metal, Iron, place( s * 4.45f, 0.55f, 1.05f, -s * 0.4f ), 0.08f, 0.35f, 0.08f );
            soft( metal, Dark, place( s * 1.5f, 1.7f, 0.08f ), 0.36f, 1.25f, 0.06f, 0.04f );
            for ( float e : { -0.22f, 0.22f } ) glow( s * 1.5f + e, 1.7f, 0.15f, { 0.02f, 1.1f, 0.006f }, Amber );
            light( s * 2.7f, 2.0f, 2.5f, "key", 3.6f, 6.0f );
            light( s * 4.0f, 1.6f, 3.2f, "amber", 2.2f, 5.0f );
        }
        light( 0.0f, 2.5f, 4.2f, "soft", 4.2f, 7.5f );
        box( metal, Iron, place( 0.0f, 0.007f, 9.6f ), 1.15f, 0.007f, 4.8f );
        for ( int i = 0; i < 5; ++i )
            for ( float e : { -1.0f, 1.0f } )
                box( enamel, Yellow, place( e * 0.21f, 0.018f, 5.9f + i * 1.85f, e * 0.75f ), 0.06f, 0.004f, 0.3f );
        for ( float s : { -1.0f, 1.0f } ) glow( s * 1.08f, 0.012f, 9.6f, { 0.025f, 0.008f, 4.8f }, Amber );
        for ( float x : { -4.2f, -2.1f, 0.0f, 2.1f, 4.2f } ) block( x, 2.4f, 2.25f );
    }
    else if ( name == "pews" )
    {
        // Benches for those who bid, their numbers on them.
        for ( float z : { -0.62f, 0.55f } )
        {
            box( enamel, Panel, place( 0.0f, 0.45f, z ), 1.85f, 0.035f, 0.22f );
            box( enamel, Panel, place( 0.0f, 0.82f, z + 0.24f, 0.0f, 0.1f ), 1.85f, 0.14f, 0.025f );
            for ( float x : { -1.7f, 0.0f, 1.7f } )
            {
                box( enamel, Slate, place( x, 0.22f, z ), 0.04f, 0.22f, 0.2f );
                box( enamel, Slate, place( x, 0.68f, z + 0.24f, 0.0f, 0.1f ), 0.04f, 0.28f, 0.03f );
            }
            for ( int i = 0; i < 4; ++i )
            {
                const unsigned n = (unsigned)( i + ( z > 0.0f ? 10 : 0 ) );
                if ( rnd( n ) < 0.35f ) continue;
                const float x = -1.4f + i * 0.92f + 0.2f * rnd( n + 5 );
                cyl( enamel, i % 2 ? White : Brass, x, 0.485f, z, 0.12f, 0.016f, 18 );
                box( enamel, Slate, place( x + 0.17f, 0.493f, z + 0.06f, 0.3f ), 0.1f, 0.008f, 0.016f );
            }
        }
        for ( float x : { -1.5f, -0.5f, 0.5f, 1.5f } )
            for ( float z : { -0.5f, 0.65f } ) block( x, z, 0.52f );
    }
    else
        return false;
    return true;
}

}   // namespace spaceopera
