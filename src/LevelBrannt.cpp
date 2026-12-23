/**
 * @file LevelBrannt.cpp
 * @brief   What Brannt, the mining moon being peeled, is known by (sets/brannt.txt): the ore train at its platform, the
 *          lamp room, the dome house with its table still set, the school yard's climbing frame, the town clock, the
 *          glowing cut and its edge, the cutting head on its gantry, the survey pegs, the block that hangs over its hole,
 *          the winding engine, the steel props, the refusers' camp with its cradles, the chapel niche, the mass driver's
 *          coil mouth and loading cradle.
 * @details Built with a piece's frame (LevelPieces.h). Grey dust, a red glow from below wherever the crust is open;
 *          what people left is faded paint and pressed metal.
 * @author  Rene Weller
 */
#include "LevelPieces.h"

namespace spaceopera
{

bool Level::PieceFrame::brannt( const std::string &name, unsigned v )
{
    const Color   Grit = { 140, 138, 136, 255 }, Coal = { 62, 58, 60, 255 }, Red2 = { 168, 56, 40, 255 },
                  Ochre = { 196, 154, 74, 255 }, Blue = { 74, 100, 130, 255 }, Green2 = { 92, 130, 104, 255 },
                  Cream = { 208, 202, 190, 255 }, Ash = { 100, 96, 94, 255 }, Skin = { 206, 164, 134, 255 };
    const Vector4 Melt = { 5.0f, 1.2f, 0.12f, 0.0f }, Hot = { 6.0f, 2.6f, 0.5f, 0.0f },
                  Warm = { 6.0f, 4.0f, 2.0f, 0.0f }, White = { 6.2f, 6.4f, 6.8f, 0.0f },
                  Beam = { 6.0f, 1.0f, 0.5f, 0.0f };
    MeshBuilder  &metal = m_kit.m_metal, &enamel = m_kit.m_enamel, &cloth = m_kit.m_cloth, &rust = m_kit.m_rust;
    m_painted = true;

    // Rubble and dust at a place.
    auto rubble = [&]( float x, float z, int n, float r, unsigned salt )
    {
        for ( int i = 0; i < n; ++i )
        {
            const float px = x + ( rnd( salt + i ) - 0.5f ) * 2.0f * r,
                        pz = z + ( rnd( salt + 40 + i ) - 0.5f ) * 1.6f * r, s = 0.1f + 0.2f * rnd( salt + 80 + i );
            ball( enamel, i % 3 ? Grit : Ash, px, s * 0.5f, pz, { s, s * 0.7f, s }, 0.7f, 6 );
        }
    };
    // A lamp post of pressed steel.
    auto lamp = [&]( float x, float z, float high )
    {
        box( metal, Dark, place( x, 0.05f, z ), 0.22f, 0.05f, 0.22f );
        cyl( metal, Iron, x, 0.0f, z, 0.07f, high, 8 );
        soft( metal, Dark, place( x, high, z + 0.1f, 0.0f, 0.35f ), 0.24f, 0.09f, 0.2f, 0.04f );
        glow( x, high - 0.08f, z + 0.2f, { 0.13f, 0.04f, 0.09f }, White );
    };

    // Two wheel tracks pressed into the dust, winding from one point to another.
    auto tracks = [&]( float x0, float z0, float x1, float z1 )
    {
        const float len = sqrtf( ( x1 - x0 ) * ( x1 - x0 ) + ( z1 - z0 ) * ( z1 - z0 ) );
        const float dx = ( x1 - x0 ) / len, dz = ( z1 - z0 ) / len;
        for ( int i = 0; i * 0.3f < len; ++i )
        {
            const float t = i * 0.3f, bend = 0.35f * sinf( t * 0.55f );
            for ( float side : { -0.55f, 0.55f } )
                box( enamel, { 74, 70, 68, 255 },
                     place( x0 + dx * t - dz * ( side + bend ), 0.012f, z0 + dz * t + dx * ( side + bend ),
                            atan2f( dx, dz ) - 0.19f * cosf( t * 0.55f ) ),
                     0.14f, 0.006f, 0.1f );
        }
    };
    // Ground burnt black round a cut, crumbs still glowing in it.
    auto scorch = [&]( float x, float z, float rx, float rz )
    {
        for ( int i = 0; i < 70; ++i )
        {
            const float a = i * 2.39996f, d = 0.75f + 0.45f * rnd( i + 300 ), r = 0.22f + 0.3f * rnd( i + 370 );
            ball( enamel, i % 3 ? Color{ 46, 40, 38, 255 } : Color{ 66, 52, 44, 255 }, x + rx * d * cosf( a ), 0.0f,
                  z + rz * d * sinf( a ), { r, 0.014f, r * 0.8f }, 0.8f, 6 );
            if ( i % 9 == 0 )
                glow( x + rx * d * cosf( a ), 0.02f, z + rz * d * sinf( a ), { 0.05f, 0.008f, 0.05f }, Melt );
        }
    };

    if ( name == "bnore" )
    {
        tracks( -7.0f, 2.6f, 7.0f, 3.4f );
        tracks( -1.5f, 2.4f, -3.5f, 7.0f );
        for ( float z : { -0.7f, 0.1f } ) box( metal, Iron, place( 0.0f, 0.03f, z ), 9.0f, 0.02f, 0.05f );
        for ( int i = 0; i < 24; ++i )
            if ( i < 6 || i > 17 ) box( metal, Dark, place( -9.0f + i * 0.78f, 0.015f, -0.3f ), 0.16f, 0.012f, 0.75f );
        // The ore train: three hoppers full of glittering rock on rails, at a platform of treadplate with a signal.
        for ( float z : { -0.7f, 0.1f } ) box( metal, Steel, place( 0.0f, 0.06f, z ), 4.6f, 0.05f, 0.05f );
        for ( int i = 0; i < 12; ++i )
            box( metal, Dark, place( -4.4f + i * 0.8f, 0.025f, -0.3f ), 0.16f, 0.025f, 0.75f );
        for ( int i = 0; i < 3; ++i )
        {
            const float x = -2.9f + i * 2.9f;
            for ( float dx : { -0.75f, 0.75f } )
                for ( float z : { -0.72f, 0.12f } ) drum( metal, Dark, x + dx, 0.34f, z, 0.26f, 0.12f, 0.0f, 18 );
            soft( metal, Iron, place( x, 0.62f, -0.3f ), 1.2f, 0.1f, 0.55f, 0.03f );
            const Color k = i == 1 ? Ochre : Red2;
            for ( float s : { -1.0f, 1.0f } )
            {
                box( enamel, k, place( x, 1.18f, -0.3f + s * 0.66f, 0.0f, s * 0.22f ), 1.2f, 0.5f, 0.04f );
                box( enamel, k, place( x + s * 1.22f, 1.18f, -0.3f ), 0.04f, 0.5f, 0.66f );
            }
            for ( float dx : { -0.6f, 0.0f, 0.6f } )
                box( metal, Dark, place( x + dx, 1.18f, 0.47f, 0.0f, 0.22f ), 0.035f, 0.5f, 0.02f );
            for ( int m = 0; m < 14; ++m )
                ball( rust, { 150, 140, 138, 255 }, x - 0.95f + 1.9f * rnd( i * 20 + m ),
                      1.6f + 0.18f * rnd( i + m * 3 ), -0.7f + 0.75f * rnd( m + 9 + i ), { 0.25f, 0.2f, 0.23f }, 0.6f,
                      5 );
            if ( i == 0 ) glow( x - 1.28f, 1.0f, -0.3f, { 0.012f, 0.08f, 0.4f }, Beam );
        }
        soft( metal, Dark, place( 0.0f, 0.18f, 1.25f ), 4.6f, 0.18f, 0.55f, 0.03f );
        box( m_kit.m_hazard, WHITE, place( 0.0f, 0.37f, 0.78f ), 4.6f, 0.008f, 0.08f );
        cyl( metal, Iron, 4.2f, 0.36f, 1.35f, 0.08f, 2.3f, 10 );
        soft( metal, Dark, place( 4.2f, 2.85f, 1.35f ), 0.18f, 0.34f, 0.16f, 0.04f );
        glow( 4.2f, 3.02f, 1.52f, { 0.09f, 0.09f, 0.012f }, Beam );
        glow( 4.2f, 2.7f, 1.52f, { 0.09f, 0.09f, 0.012f }, { 0.4f, 0.25f, 0.1f, 0.0f } );
        lamp( -4.2f, 1.4f, 2.8f );
        light( -3.0f, 2.6f, 1.2f, "cold", 4.4f, 5.4f );
        light( 1.0f, 2.8f, 1.2f, "cold", 4.4f, 5.4f );
        light( -3.9f, 1.0f, -0.3f, "red", 2.4f, 3.6f );
        for ( int i = 0; i < 9; ++i ) block( -4.2f + i * 1.05f, -0.3f, 0.75f );
        for ( int i = 0; i < 9; ++i ) block( -4.2f + i * 1.05f, 1.2f, 0.45f );
    }
    else if ( name == "bnlamp" )
    {
        // The lamp room's wall: six metres of board, the miners' lamps charging in four rows, many hooks empty.
        soft( metal, Iron, place( 0.0f, 1.45f, 0.0f ), 3.1f, 1.45f, 0.12f, 0.04f );
        soft( enamel, Ochre, place( 0.0f, 2.98f, 0.1f ), 3.2f, 0.09f, 0.2f, 0.03f );
        for ( int r = 0; r < 4; ++r )
        {
            box( metal, Steel, place( 0.0f, 0.5f + r * 0.62f, 0.2f ), 2.95f, 0.025f, 0.1f );
            for ( int i = 0; i < 11; ++i )
            {
                const float x = -2.7f + i * 0.54f, y = 0.72f + r * 0.62f;
                cyl( metal, Steel, x, y + 0.13f, 0.2f, 0.014f, 0.1f, 6 );
                if ( rnd( r * 11 + i ) > 0.74f ) continue;
                cyl( enamel, Ochre, x, y - 0.14f, 0.25f, 0.13f, 0.22f, 14 );
                drum( metal, Dark, x, y, 0.38f, 0.11f, 0.05f, 0.0f, 14 );
                glow( x, y, 0.42f, { 0.075f, 0.075f, 0.012f }, Warm );
                pipe( cloth, Black, { { x, y - 0.14f, 0.3f }, { x + 0.1f, y - 0.3f, 0.24f } }, 0.018f );
            }
        }
        light( -1.8f, 2.4f, 1.4f, "amber", 5.0f, 4.6f );
        light( 1.8f, 2.4f, 1.4f, "amber", 5.0f, 4.6f );
        light( 0.0f, 3.2f, 2.2f, "soft", 4.0f, 6.0f );
        for ( int i = 0; i < 6; ++i ) block( -2.5f + i * 1.0f, 0.1f, 0.5f );
    }
    else if ( name == "bndome" )
    {
        tracks( 0.4f, 2.4f, 4.5f, 6.0f );
        const Mark from = mark();
        // A dome house, its front half gone so one sees the table still set: cups, a pot, chairs pushed back.
        cyl( enamel, Ash, 0.0f, 0.0f, 0.0f, 2.6f, 0.12f, 40 );
        cyl( enamel, Cream, 0.0f, 0.12f, 0.0f, 2.45f, 0.03f, 40 );
        const float high = 2.5f, r = 2.55f;
        for ( int i = 0; i < 9; ++i )
        {
            const float a = PI + ( i + 0.5f ) * PI / 9.0f;
            for ( int k = 0; k < 4; ++k )
            {
                const float t = ( k + 0.5f ) / 4.0f * PI * 0.45f, rr = r * cosf( t ), y = 0.12f + high * sinf( t );
                soft( enamel, ( i + k ) % 5 == 0 ? Grit : Cream,
                      place( rr * cosf( a ), y, rr * sinf( a ), -a + PI * 0.5f, -t ), rr * PI / 18.0f, 0.34f, 0.07f,
                      0.025f );
            }
        }
        for ( int i = 0; i < 5; ++i )
        {
            const float          a = PI + ( i * 2 + 0.5f ) * PI / 9.0f;
            std::vector<Vector3> rib;
            for ( int k = 0; k <= 6; ++k )
            {
                const float t = k / 6.0f * PI * 0.5f;
                rib.push_back( { r * cosf( t ) * cosf( a ), 0.12f + high * sinf( t ), r * cosf( t ) * sinf( a ) } );
            }
            pipe( metal, Iron, rib, 0.06f );
        }
        // The round window at the back, warm light still burning.
        drum( metal, Dark, 0.0f, 1.3f, -2.3f, 0.5f, 0.12f, 0.0f, 24 );
        drum( m_kit.m_enamel, { 255, 214, 150, 255 }, 0.0f, 1.3f, -2.24f, 0.4f, 0.04f, 0.0f, 24 );
        glow( 0.0f, 1.3f, -2.18f, { 0.26f, 0.26f, 0.01f }, Warm );
        // The table, set for four.
        cyl( metal, Steel, 0.0f, 0.15f, 0.1f, 0.12f, 0.65f, 10 );
        cyl( enamel, Blue, 0.0f, 0.8f, 0.1f, 1.0f, 0.06f, 30 );
        cyl( enamel, Cream, 0.0f, 0.865f, 0.1f, 0.55f, 0.008f, 30 );
        for ( int i = 0; i < 4; ++i )
        {
            const float a = i * PI * 0.5f + 0.4f;
            cyl( enamel, Cream, 0.68f * cosf( a ), 0.87f, 0.1f + 0.68f * sinf( a ), 0.18f, 0.02f, 18 );
            cyl( enamel, i % 2 ? Red2 : Ochre, 0.6f * cosf( a + 0.35f ), 0.87f, 0.1f + 0.6f * sinf( a + 0.35f ), 0.07f,
                 0.11f, 10 );
            const float x = 1.45f * cosf( a ), z = 0.1f + 1.45f * sinf( a );
            soft( enamel, i == 2 ? Red2 : Green2, place( x, 0.52f, z, -a ), 0.26f, 0.04f, 0.26f, 0.02f );
            soft( enamel, i == 2 ? Red2 : Green2, place( x + 0.24f * cosf( a ), 0.86f, z + 0.24f * sinf( a ), -a ),
                  0.04f, 0.34f, 0.26f, 0.02f );
            cyl( metal, Steel, x, 0.15f, z, 0.04f, 0.36f, 6 );
        }
        lathe( enamel, Red2, 0.1f, 0.87f, 0.0f,
               { { 0.14f, 0.0f }, { 0.19f, 0.12f }, { 0.08f, 0.24f }, { 0.0f, 0.26f } }, 16 );
        pipe( metal, Steel, { { 0.0f, 2.5f, -0.9f }, { 0.0f, 2.0f, 0.1f } }, 0.02f );
        lathe( enamel, Ochre, 0.0f, 1.82f, 0.1f, { { 0.3f, 0.0f }, { 0.1f, 0.2f }, { 0.0f, 0.2f } }, 18 );
        glow( 0.0f, 1.84f, 0.1f, { 0.18f, 0.012f, 0.18f }, Warm );
        rubble( -2.6f, 1.6f, 8, 0.5f, 7 );
        rubble( 2.7f, 1.2f, 7, 0.5f, 19 );
        light( 0.0f, 1.7f, 0.2f, "amber", 5.0f, 4.6f );
        light( 1.5f, 3.0f, 2.2f, "cold", 3.4f, 5.4f );
        light( -2.5f, 1.0f, 1.6f, "red", 2.0f, 3.6f );
        for ( int i = 0; i < 7; ++i )
        {
            const float a = PI + i * PI / 6.0f;
            block( r * cosf( a ), r * sinf( a ), 0.5f );
        }
        block( 0.0f, 0.1f, 1.0f );
        grow( from, 1.4f );   // (it has to fill its field)
    }
    else if ( name == "bnclimb" )
    {
        const Mark from = mark();
        // The school yard: a climbing dome of coloured tubes, a slide, a ball left, the hopscotch painted on the floor.
        const Color k[4] = { Red2, Ochre, Blue, Green2 };
        for ( int i = 0; i < 6; ++i )
        {
            const float          a = i * PI / 3.0f;
            std::vector<Vector3> bow;
            for ( int m = 0; m <= 8; ++m )
            {
                const float t = m / 8.0f * PI * 0.5f;
                bow.push_back(
                    { -1.3f + 1.6f * cosf( t ) * cosf( a ), 2.0f * sinf( t ), 1.6f * cosf( t ) * sinf( a ) } );
            }
            pipe( enamel, k[i % 4], bow, 0.065f );
        }
        for ( float y : { 0.75f, 1.45f } )
        {
            const float rr = 1.6f * sqrtf( 1.0f - ( y / 2.0f ) * ( y / 2.0f ) );
            arc( enamel, y > 1.0f ? Ochre : Blue, -1.3f, y, 0.0f, rr, 0.0f, 2.0f * PI, 0.05f );
        }
        for ( float s : { -0.3f, 0.3f } )
            pipe( enamel, Cream, { { 1.6f + s, 0.0f, -1.4f }, { 1.6f + s, 1.75f, -0.8f } }, 0.045f );
        for ( int i = 0; i < 6; ++i )
            rod( metal, Steel, 1.6f, 0.25f + i * 0.28f, -1.31f + i * 0.096f, 0.025f, 0.6f, 6 );
        soft( metal, Steel, place( 1.6f, 1.0f, 0.3f, 0.0f, 0.72f ), 0.36f, 0.03f, 1.25f, 0.015f );
        for ( float s : { -0.37f, 0.37f } )
            pipe( enamel, Red2, { { 1.6f + s, 1.88f, -0.65f }, { 1.6f + s, 0.34f, 1.1f }, { 1.6f + s, 0.3f, 1.55f } },
                  0.045f );
        ball( enamel, Red2, 2.8f, 0.26f, 1.3f, { 0.26f, 0.26f, 0.26f } );
        for ( int i = 0; i < 6; ++i )
        {
            const float x = -0.4f + i * 0.52f, z = 2.2f;
            box( enamel, Cream, place( x, 0.015f, z ), 0.24f, 0.006f, 0.02f );
            box( enamel, Cream, place( x, 0.015f, z + 0.46f ), 0.24f, 0.006f, 0.02f );
            box( enamel, Cream, place( x + 0.25f, 0.015f, z + 0.23f ), 0.02f, 0.006f, 0.23f );
        }
        for ( int i = 0; i < 3; ++i )
            soft( enamel, k[( i + v ) % 4], place( -3.2f, 0.2f, -0.8f + i * 0.7f, 0.3f * i ), 0.2f, 0.2f, 0.16f,
                  0.08f );
        rubble( -3.0f, 1.6f, 6, 0.4f, 33 );
        lamp( 3.1f, -1.2f, 3.0f );
        light( 3.0f, 2.8f, -0.4f, "cold", 5.0f, 6.0f );
        light( -1.3f, 2.8f, 1.2f, "cold", 4.0f, 5.4f );
        block( -1.3f, 0.0f, 1.6f );
        block( 1.6f, -1.0f, 0.55f );
        block( 1.6f, 0.4f, 0.55f );
        grow( from, 1.25f );   // (it has to fill its field)
    }
    else if ( name == "bnclock" )
    {
        // The town clock: its face on a square column above everything, hands stopped, a bench round its foot.
        for ( int i = 0; i < 2; ++i )
            soft( enamel, i ? Cream : Ash, place( 0.0f, 0.14f + i * 0.22f, 0.0f ), 1.25f - i * 0.32f, 0.14f,
                  1.25f - i * 0.32f, 0.05f );
        soft( enamel, Cream, place( 0.0f, 1.8f, 0.0f ), 0.4f, 1.35f, 0.4f, 0.05f );
        for ( float s : { -0.42f, 0.42f } ) box( metal, Dark, place( s, 1.8f, 0.42f ), 0.03f, 1.35f, 0.03f );
        soft( enamel, Green2, place( 0.0f, 3.85f, 0.0f ), 0.95f, 0.78f, 0.5f, 0.08f );
        drum( metal, Dark, 0.0f, 3.85f, 0.5f, 0.76f, 0.1f, 0.0f, 36 );
        drum( enamel, Cream, 0.0f, 3.85f, 0.56f, 0.66f, 0.05f, 0.0f, 36 );
        for ( int i = 0; i < 12; ++i )
            box( metal, Black,
                 by( by( place( 0.0f, 3.85f, 0.62f ), 0.0f, 0.0f, 0.0f, i * PI / 6.0f ), 0.0f, 0.55f, 0.0f ), 0.025f,
                 0.07f, 0.004f );
        box( metal, Black, by( by( place( 0.0f, 3.85f, 0.63f ), 0.0f, 0.0f, 0.0f, -1.9f ), 0.0f, 0.22f, 0.0f ), 0.035f,
             0.27f, 0.006f );
        box( metal, Black, by( by( place( 0.0f, 3.85f, 0.64f ), 0.0f, 0.0f, 0.0f, 0.25f ), 0.0f, 0.28f, 0.0f ), 0.022f,
             0.34f, 0.006f );
        soft( enamel, Red2, place( 0.0f, 4.72f, 0.0f ), 1.05f, 0.1f, 0.62f, 0.04f );
        cyl( metal, Steel, 0.0f, 4.8f, 0.0f, 0.03f, 0.6f, 6 );
        glow( 0.0f, 5.45f, 0.0f, { 0.08f, 0.08f, 0.08f }, Beam );
        for ( int i = 0; i < 8; ++i )
        {
            const float a = i * PI / 4.0f + PI / 8.0f;
            soft( enamel, Blue, place( 1.55f * cosf( a ), 0.45f, 1.55f * sinf( a ), -a + PI * 0.5f ), 0.55f, 0.05f,
                  0.2f, 0.02f );
            box( metal, Iron, place( 1.55f * cosf( a ), 0.2f, 1.55f * sinf( a ), -a + PI * 0.5f ), 0.4f, 0.2f, 0.05f );
        }
        for ( float x : { -0.7f, 0.7f } ) glow( x, 2.95f, 0.5f, { 0.14f, 0.05f, 0.05f }, White );
        light( 0.0f, 3.4f, 2.0f, "cold", 5.0f, 5.6f );
        light( 1.8f, 1.2f, 1.6f, "amber", 2.4f, 4.0f );
        rubble( -2.3f, 0.4f, 6, 0.4f, 55 );
        block( 0.0f, 0.0f, 1.75f );
    }
    else if ( name == "bncut" )
    {
        scorch( 0.0f, 0.0f, 4.4f, 1.9f );
        // The cut: a slot through the crust, its walls glowing down into the fire, the fresh edge with its hot lip, a
        // warning fence along the near side.
        for ( int i = 0; i < 16; ++i )
        {
            const float x = -4.2f + i * 0.56f, w = 0.55f + 0.3f * rnd( i ) + 0.15f * sinf( i * 0.9f ),
                        zc = 0.3f * sinf( i * 0.55f );
            glow( x, 0.012f, zc, { 0.3f, 0.012f, w }, Melt );
            glow( x, 0.035f, zc, { 0.28f, 0.01f, w * 0.34f }, Hot );
            for ( float s : { -1.0f, 1.0f } )
            {
                const float h = 0.14f + 0.14f * rnd( i + (int)( s * 30 ) + 60 );
                soft( enamel, Coal,
                      place( x, h * 0.6f, zc + s * ( w + 0.24f ), 0.2f * ( rnd( i + 5 ) - 0.5f ), -s * 0.2f ), 0.33f, h,
                      0.3f, 0.06f );
                glow( x, 0.1f, zc + s * ( w + 0.02f ), { 0.24f, 0.03f, 0.014f }, Hot );
                if ( i % 3 == 0 ) rubble( x, zc + s * ( w + 0.8f ), 2, 0.3f, i * 7 + (int)( s * 3 ) + 99 );
            }
        }
        for ( int i = 0; i < 9; ++i )
        {
            const float x = -4.0f + i * 1.0f;
            cyl( metal, Iron, x, 0.0f, 2.15f, 0.04f, 0.95f, 8 );
            block( x, 2.15f, 0.14f );
            if ( i < 8 )
                pipe( enamel, i % 2 ? Ochre : Red2,
                      { { x, 0.85f, 2.15f }, { x + 0.5f, 0.68f, 2.15f }, { x + 1.0f, 0.85f, 2.15f } }, 0.03f );
        }
        for ( float x : { -2.8f, 0.0f, 2.8f } )
        {
            light( x, 0.9f, 0.3f * sinf( x ), "fire", 6.0f, 5.4f, 0.15f );
            block( x - 0.8f, 0.0f, 1.05f );
            block( x + 0.8f, 0.0f, 1.05f );
        }
        light( 0.0f, 3.2f, 2.4f, "cold", 3.4f, 6.0f );
    }
    else if ( name == "bngantry" )
    {
        tracks( -6.0f, 2.2f, 6.0f, 3.0f );
        scorch( 0.0f, 0.4f, 1.5f, 1.1f );
        const Mark from = mark();
        // The cutting head on its gantry: two legs on tracks, a bridge with the laser head, its red beam into a glowing
        // bite, cables in loops.
        for ( float s : { -1.0f, 1.0f } )
        {
            soft( metal, Dark, place( s * 3.2f, 0.35f, 0.0f ), 0.55f, 0.35f, 1.2f, 0.28f );
            for ( float z : { -0.75f, 0.75f } )
                pipe( enamel, Ochre, { { s * 3.2f, 0.6f, z }, { s * 2.75f, 3.7f, z * 0.3f } }, 0.13f );
            pipe( metal, Iron, { { s * 3.2f, 0.9f, -0.7f }, { s * 3.0f, 2.2f, 0.4f } }, 0.05f );
            block( s * 3.2f, -0.6f, 0.7f );
            block( s * 3.2f, 0.6f, 0.7f );
        }
        truss( metal, Steel, { -2.9f, 3.8f, 0.0f }, { 2.9f, 3.8f, 0.0f }, 0.3f, 0.05f );
        soft( enamel, Ochre, place( 0.3f, 3.35f, 0.25f ), 0.75f, 0.4f, 0.6f, 0.08f );
        for ( int i = 0; i < 5; ++i )
            box( m_kit.m_hazard, WHITE, place( -0.2f + i * 0.25f, 3.35f, 0.87f ), 0.06f, 0.3f, 0.01f );
        cyl( metal, Dark, 0.3f, 2.35f, 0.25f, 0.36f, 0.65f, 18 );
        for ( int k = 0; k < 4; ++k ) cyl( metal, Steel, 0.3f, 2.4f + k * 0.15f, 0.25f, 0.44f, 0.04f, 18 );
        cyl( metal, Steel, 0.3f, 2.1f, 0.25f, 0.16f, 0.26f, 12 );
        column( 0.3f, 1.1f, 0.25f, 0.06f, 1.0f, Beam );
        column( 0.3f, 0.12f, 0.25f, 0.45f, 0.1f, Hot );
        arc( enamel, Coal, 0.3f, 0.07f, 0.25f, 0.78f, 0.0f, 2.0f * PI, 0.14f );
        for ( int i = 0; i < 12; ++i )
            glow( 0.3f + 1.2f * cosf( i * 2.4f ) * rnd( i ), 0.25f + 0.7f * rnd( i + 30 ),
                  0.25f + 1.0f * sinf( i * 2.4f ) * rnd( i ), { 0.03f, 0.03f, 0.03f }, Hot );
        pipe( cloth, Black,
              { { 0.9f, 3.5f, 0.0f }, { 1.6f, 2.6f, -0.2f }, { 2.3f, 3.0f, -0.2f }, { 2.9f, 1.0f, -0.4f } }, 0.07f );
        soft( enamel, Blue, place( -2.2f, 0.7f, 1.5f ), 0.5f, 0.7f, 0.34f, 0.05f );
        show( "bncut", place( -2.2f, 1.05f, 1.5f ), 0.0f, 0.42f, 0.28f, 0.35f, false );
        light( 0.3f, 1.0f, 1.2f, "fire", 7.0f, 6.0f, 0.2f );
        light( -2.4f, 3.2f, 1.6f, "cold", 4.4f, 5.4f );
        light( 2.4f, 3.2f, 1.6f, "cold", 3.4f, 5.4f );
        block( 0.3f, 0.25f, 0.95f );
        block( -2.2f, 1.5f, 0.55f );
        grow( from, 1.15f );   // (it has to fill its field)
    }
    else if ( name == "bnpegs" )
    {
        tracks( -6.0f, 3.0f, 6.0f, 1.6f );
        const Mark from = mark();
        // The survey: a field of red and white poles with strings between them, a theodolite on its tripod, the plan on
        // a folding table: the line that runs through the mine.
        const float pts[9][2] = { { -3.2f, -1.6f }, { -1.6f, -1.3f }, { 0.0f, -1.0f }, { 1.6f, -0.7f }, { 3.2f, -0.4f },
                                  { -3.0f, 0.6f },  { -0.9f, 1.4f },  { 1.0f, 1.3f },  { 3.0f, 1.6f } };
        for ( int i = 0; i < 9; ++i )
        {
            const float x = pts[i][0], z = pts[i][1];
            for ( int k = 0; k < 6; ++k ) cyl( enamel, k % 2 ? Cream : Red2, x, k * 0.24f, z, 0.055f, 0.24f, 8 );
            box( enamel, Ochre, place( x + 0.16f, 1.32f, z ), 0.16f, 0.11f, 0.008f );
            block( x, z, 0.2f );
            if ( i < 4 ) pipe( enamel, Red2, { { x, 1.15f, z }, { pts[i + 1][0], 1.15f, pts[i + 1][1] } }, 0.018f );
        }
        for ( int i = 0; i < 16; ++i )
            box( enamel, Ochre, place( -3.6f + i * 0.48f, 0.02f, -0.99f + i * 0.09f ), 0.15f, 0.01f, 0.07f );
        for ( int i = 0; i < 3; ++i )
        {
            const float a = i * 2.094f;
            pipe( metal, Iron,
                  { { 0.3f + 0.55f * cosf( a ), 0.0f, 0.45f + 0.55f * sinf( a ) }, { 0.3f, 1.35f, 0.45f } }, 0.035f );
        }
        soft( enamel, Ochre, place( 0.3f, 1.55f, 0.45f ), 0.2f, 0.2f, 0.18f, 0.05f );
        drum( metal, Dark, 0.3f, 1.62f, 0.66f, 0.1f, 0.28f, 0.0f, 14 );
        glow( 0.3f, 1.62f, 0.81f, { 0.05f, 0.05f, 0.012f }, Beam );
        soft( metal, Steel, place( -1.5f, 0.75f, 0.45f ), 0.85f, 0.035f, 0.55f, 0.02f );
        for ( float x : { -2.2f, -0.8f } ) box( metal, Iron, place( x, 0.37f, 0.45f ), 0.04f, 0.37f, 0.4f );
        show( "bnplan", place( -1.5f, 0.79f, 0.45f ), 0.0f, 0.75f, 0.47f, 0.01f, true );
        lamp( 2.3f, 0.3f, 2.6f );
        light( 2.3f, 2.4f, 0.9f, "cold", 4.4f, 5.6f );
        light( -1.5f, 1.9f, 1.3f, "amber", 4.0f, 4.4f );
        light( 0.0f, 0.6f, -1.0f, "red", 3.0f, 4.6f );
        block( 0.3f, 0.45f, 0.45f );
        block( -1.5f, 0.45f, 0.85f );
        grow( from, 1.25f );   // (it has to fill its field)
    }
    else if ( name == "bnblock" )
    {
        scorch( 0.0f, 0.0f, 3.1f, 2.4f );
        const Mark from = mark();
        // The lifted block: a piece of the moon as large as a house, hanging over the hole it left, the hole glowing.
        for ( int i = 0; i < 26; ++i )
        {
            const float a = i * PI / 13.0f, rr = 1.9f + 0.25f * rnd( i );
            soft( enamel, i % 3 ? Grit : Coal, place( rr * cosf( a ) * 1.15f, 0.1f, rr * sinf( a ) * 0.85f, -a ), 0.3f,
                  0.15f, 0.27f, 0.05f );
        }
        for ( int k = 0; k < 7; ++k )
        {
            const float z = -1.35f + k * 0.45f, w = 2.0f * sqrtf( std::max( 0.0f, 1.0f - z * z / 2.6f ) );
            glow( 0.0f, 0.018f, z, { w, 0.012f, 0.23f }, Melt );
            glow( 0.0f, 0.038f, z, { w * 0.5f, 0.01f, 0.2f }, Hot );
        }
        // The block itself, flat on top, ragged below, with a crane hook's bolts.
        soft( enamel, Grit, place( 0.0f, 3.15f, -0.3f, 0.15f ), 1.55f, 0.72f, 1.05f, 0.14f );
        soft( enamel, Ash, place( 0.1f, 2.55f, -0.3f, 0.15f ), 1.3f, 0.3f, 0.85f, 0.14f );
        for ( int i = 0; i < 18; ++i )
        {
            const float x = -1.35f + 2.7f * rnd( i ), z = -1.2f + 1.7f * rnd( i + 40 ),
                        s = 0.24f + 0.25f * rnd( i + 70 );
            ball( enamel, i % 2 ? Ash : Coal, x, 2.35f - 0.5f * rnd( i + 90 ), z, { s, s * 1.3f, s }, 0.7f, 6 );
        }
        glow( 0.0f, 2.2f, -0.3f, { 0.9f, 0.03f, 0.6f }, Hot );
        for ( int i = 0; i < 14; ++i )
        {
            const float x = -1.6f + 3.2f * rnd( i + 200 ), z = -1.2f + 2.2f * rnd( i + 230 ),
                        y = 0.5f + 1.5f * rnd( i + 260 );
            ball( enamel, Coal, x, y, z, { 0.09f, 0.1f, 0.09f }, 0.6f, 4 );
        }
        for ( float x : { -0.8f, 0.8f } )
        {
            soft( metal, Steel, place( x, 3.92f, -0.3f ), 0.16f, 0.05f, 0.16f, 0.02f );
            hoop( metal, Steel, x, 4.05f, -0.3f, 0.13f, 0.0f, 2.0f * PI, 0.03f );
        }
        light( 0.0f, 0.8f, 0.3f, "fire", 8.0f, 6.5f, 0.1f );
        light( 0.0f, 4.6f, 1.6f, "cold", 4.4f, 6.0f );
        for ( int i = 0; i < 6; ++i )
        {
            const float a = i * PI / 3.0f;
            block( 1.3f * cosf( a ), 0.8f * sinf( a ), 1.0f );
        }
        grow( from, 1.3f );   // (it has to fill its field)
    }
    else if ( name == "bnwinder" )
    {
        const Mark from = mark();
        // The winding engine of the old shaft: a great drum of cable between its cheeks, the brake wheel, the shaft
        // collar with its cage.
        soft( metal, Dark, place( -0.9f, 0.12f, 0.0f ), 1.9f, 0.12f, 1.25f, 0.04f );
        for ( float x : { -2.3f, 0.5f } )
        {
            soft( enamel, Green2, place( x, 0.9f, 0.0f ), 0.16f, 0.75f, 0.7f, 0.05f );
            drum( metal, Iron, x, 1.55f, -0.05f, 1.18f, 0.1f, PI * 0.5f, 34 );
            for ( int i = 0; i < 6; ++i )
                box( metal, Red2,
                     by( place( x + ( x < 0 ? -0.1f : 0.1f ), 1.55f, 0.0f, PI * 0.5f ), 0.0f, 0.0f, 0.0f,
                         i * PI / 6.0f ),
                     1.1f, 0.05f, 0.02f );
        }
        rod( metal, Steel, -0.9f, 1.55f, 0.0f, 0.72f, 2.7f, 28 );
        for ( int i = 0; i < 22; ++i )
            rod( metal, i % 2 ? Dark : Iron, -2.12f + i * 0.117f, 1.55f, 0.0f, 0.8f, 0.09f, 26 );
        wheel( Ochre, -2.75f, 1.0f, 0.65f, 0.4f );
        // The collar of the shaft and the cage in it.
        cyl( metal, Iron, 2.3f, 0.0f, 0.0f, 1.0f, 0.4f, 28 );
        glow( 2.3f, 0.42f, 0.0f, { 0.55f, 0.012f, 0.55f }, { 1.4f, 0.3f, 0.05f, 0.0f } );
        for ( float x : { 1.7f, 2.9f } )
            for ( float z : { -0.6f, 0.6f } ) pipe( metal, Steel, { { x, 0.4f, z }, { x, 2.5f, z } }, 0.045f );
        for ( float y : { 0.95f, 2.5f } )
            for ( float s : { -0.6f, 0.6f } )
            {
                rod( metal, Steel, 2.3f, y, s, 0.035f, 1.2f, 6 );
                pipe( metal, Steel, { { 2.3f + s, y, -0.6f }, { 2.3f + s, y, 0.6f } }, 0.035f );
            }
        for ( int i = 1; i < 6; ++i ) cyl( metal, Iron, 1.7f + i * 0.2f, 0.95f, 0.6f, 0.012f, 1.55f, 5 );
        truss( metal, Steel, { 2.3f, 0.4f, -1.1f }, { 2.3f, 3.6f, -0.4f }, 0.16f, 0.03f );
        drum( metal, Dark, 2.3f, 3.75f, -0.25f, 0.45f, 0.12f, PI * 0.5f, 22 );
        pipe( cloth, Black, { { -0.9f, 2.3f, -0.1f }, { 2.3f, 4.2f, -0.25f }, { 2.3f, 2.5f, 0.0f } }, 0.035f );
        light( -1.0f, 2.8f, 1.6f, "amber", 5.0f, 5.6f );
        light( 2.3f, 1.0f, 1.2f, "red", 3.0f, 3.8f );
        light( 1.0f, 3.2f, 1.6f, "cold", 3.0f, 5.4f );
        for ( float x : { -2.1f, -0.9f, 0.3f } ) block( x, 0.0f, 1.1f );
        block( 2.3f, 0.0f, 1.1f );
        grow( from, 1.5f );   // (it has to fill its field)
        light( -2.5f, 3.2f, 2.0f, "soft", 5.0f, 6.0f );
        light( 2.5f, 3.2f, 2.0f, "soft", 5.0f, 6.0f );
    }
    else if ( name == "bnprops" )
    {
        const Mark from = mark();
        // Steel props holding the roof of a drift: three frames of yellowed girders, lamps, a mine cart between.
        for ( int i = 0; i < 3; ++i )
        {
            const float z = -1.4f + i * 1.4f;
            for ( float x : { -2.2f, 2.2f } )
            {
                box( enamel, Ochre, place( x, 1.5f, z ), 0.1f, 1.5f, 0.14f );
                box( metal, Dark, place( x, 0.04f, z ), 0.24f, 0.04f, 0.3f );
                cyl( metal, Steel, x, 2.45f, z, 0.17f, 0.28f, 10 );
                block( x, z, 0.3f );
            }
            girder( enamel, Ochre, 0.0f, 3.05f, z, 2.45f, 0.14f, 0.12f );
            for ( float x : { -1.6f, 1.6f } )
                pipe( metal, Iron, { { x > 0 ? 2.2f : -2.2f, 2.3f, z }, { x, 2.95f, z } }, 0.05f );
            if ( i != 1 )
            {
                box( metal, Dark, place( 0.0f, 2.82f, z ), 0.12f, 0.08f, 0.12f );
                glow( 0.0f, 2.72f, z, { 0.09f, 0.04f, 0.09f }, Warm );
            }
        }
        for ( float x : { -0.45f, 0.45f } ) box( metal, Steel, place( x, 0.05f, 0.0f ), 0.035f, 0.045f, 2.3f );
        for ( int i = 0; i < 10; ++i )
            box( metal, Dark, place( 0.0f, 0.025f, -2.1f + i * 0.47f ), 0.72f, 0.02f, 0.09f );
        for ( float x : { -0.48f, 0.48f } )
            for ( float z : { 0.0f, 0.8f } ) drum( metal, Dark, x, 0.2f, z, 0.15f, 0.08f, PI * 0.5f, 14 );
        soft( enamel, Red2, place( 0.0f, 0.62f, 0.4f ), 0.62f, 0.32f, 0.72f, 0.06f );
        for ( int m = 0; m < 9; ++m )
            ball( enamel, m % 3 ? Grit : Ash, -0.35f + 0.7f * rnd( m ), 0.98f, -0.05f + 0.9f * rnd( m + 9 ),
                  { 0.2f, 0.17f, 0.2f }, 0.6f, 5 );
        rubble( -3.0f, -0.8f, 8, 0.5f, 77 );
        rubble( 3.0f, 0.9f, 8, 0.5f, 88 );
        light( 0.0f, 2.4f, -1.4f, "amber", 4.4f, 4.6f );
        light( 0.0f, 2.4f, 1.6f, "amber", 4.4f, 4.6f );
        light( 3.0f, 3.2f, 2.2f, "cold", 2.6f, 5.0f );
        block( 0.0f, 0.4f, 0.8f );
        grow( from, 1.35f );   // (it has to fill its field)
        light( -2.5f, 3.2f, 2.0f, "soft", 5.0f, 6.0f );
        light( 2.5f, 3.2f, 2.0f, "soft", 5.0f, 6.0f );
    }
    else if ( name == "bncamp" )
    {
        const Mark from = mark();
        // The refusers' camp: three cradles made of ore baskets on chains, a stove of an oil drum, washing on a cable,
        // people sitting close to the warmth.
        for ( int i = 0; i < 3; ++i )
        {
            const float x = -2.6f + i * 1.45f, z = -0.9f + 0.15f * ( i % 2 );
            for ( float s : { -0.55f, 0.55f } )
            {
                pipe( metal, Iron,
                      { { x + s, 0.0f, z - 0.35f }, { x + s * 0.9f, 1.35f, z }, { x + s, 0.0f, z + 0.35f } }, 0.035f );
                pipe( metal, Steel, { { x + s * 0.9f, 1.35f, z }, { x + s * 0.6f, 0.65f, z } }, 0.012f );
            }
            soft( enamel, i == 1 ? Ochre : Red2, place( x, 0.58f, z ), 0.42f, 0.14f, 0.28f, 0.1f );
            soft( cloth, i == 2 ? Blue : Cream, place( x + 0.05f, 0.75f, z ), 0.32f, 0.05f, 0.22f, 0.04f );
            ball( cloth, Skin, x - 0.25f, 0.84f, z, { 0.09f, 0.09f, 0.09f } );
            rod( metal, Iron, x, 1.35f, z, 0.03f, 1.05f, 6 );
        }
        cyl( rust, { 150, 120, 100, 255 }, 1.9f, 0.0f, 0.5f, 0.42f, 0.9f, 18 );
        for ( int i = 0; i < 4; ++i ) glow( 1.9f - 0.24f + i * 0.16f, 0.34f, 0.93f, { 0.045f, 0.12f, 0.012f }, Hot );
        pipe( metal, Iron, { { 1.9f, 0.9f, 0.5f }, { 1.9f, 1.8f, 0.35f }, { 2.2f, 2.9f, 0.35f } }, 0.09f );
        cyl( metal, Dark, 1.9f, 0.9f, 0.72f, 0.18f, 0.16f, 14 );
        someone( cloth, Coal, Skin, 1.05f, 0.1f, 1.25f, 2.2f, true );
        someone( cloth, Green2, Skin, 2.9f, 0.1f, 1.2f, -2.2f, true );
        someone( cloth, Ash, Skin, 3.05f, 0.0f, -0.3f, -1.4f );
        for ( float x : { -3.6f, 0.9f } ) cyl( metal, Iron, x, 0.0f, -1.55f, 0.04f, 2.3f, 6 );
        pipe( metal, Black, { { -3.6f, 2.25f, -1.55f }, { -1.4f, 2.0f, -1.55f }, { 0.9f, 2.25f, -1.55f } }, 0.012f );
        for ( int i = 0; i < 6; ++i )
            box( cloth,
                 i % 3 == 0   ? Cream
                 : i % 3 == 1 ? Blue
                              : Red2,
                 place( -3.15f + i * 0.72f, 1.72f - 0.05f * ( i % 2 ), -1.55f ), 0.2f, 0.32f, 0.008f );
        for ( int i = 0; i < 4; ++i )
            soft( cloth, i % 2 ? Green2 : Ash, place( -2.4f + i * 1.15f, 0.1f, 1.45f, 0.2f * i ), 0.46f, 0.08f, 0.28f,
                  0.06f );
        light( 1.9f, 0.9f, 1.4f, "fire", 10.0f, 6.0f, 0.2f );
        light( -2.0f, 1.7f, 0.6f, "amber", 6.0f, 4.6f );
        light( 0.0f, 1.7f, 1.6f, "amber", 5.0f, 4.6f );
        light( -1.4f, 2.6f, 0.6f, "amber", 4.0f, 5.0f );
        light( 0.0f, 3.0f, 2.2f, "cold", 2.4f, 5.4f );
        for ( int i = 0; i < 3; ++i ) block( -2.6f + i * 1.45f, -0.85f, 0.65f );
        block( 1.9f, 0.5f, 0.5f );
        block( 2.9f, 1.2f, 0.35f );
        block( 1.05f, 1.25f, 0.35f );
        grow( from, 1.3f );   // (it has to fill its field)
        light( -2.5f, 3.2f, 2.0f, "soft", 5.0f, 6.0f );
        light( 2.5f, 3.2f, 2.0f, "soft", 5.0f, 6.0f );
    }
    else if ( name == "bnchapel" )
    {
        // The chapel niche cut into the rock: an arch of set blocks, a plate of names, a row of battery lamps, a
        // miner's helmet on a stone.
        for ( float s : { -1.0f, 1.0f } )
            for ( int k = 0; k < 4; ++k )
                soft( enamel, k % 2 ? Grit : Ash, place( s * 1.45f, 0.28f + k * 0.55f, 0.35f ), 0.34f, 0.27f, 0.35f,
                      0.08f );
        for ( int i = 0; i < 9; ++i )
        {
            const float a = ( i + 0.5f ) * PI / 9.0f;
            soft( enamel, i % 2 ? Grit : Ash,
                  by( place( 0.0f, 2.25f, 0.35f ), 1.45f * cosf( a ), 1.1f * sinf( a ), 0.0f, a - PI * 0.5f ), 0.24f,
                  0.26f, 0.35f, 0.07f );
        }
        box( enamel, Coal, place( 0.0f, 1.6f, 0.04f ), 1.15f, 1.6f, 0.04f );
        soft( metal, Ochre, place( 0.0f, 1.85f, 0.14f ), 0.66f, 0.82f, 0.04f, 0.015f );
        for ( int k = 0; k < 10; ++k )
            box( enamel, Coal, place( 0.02f * ( k % 3 ), 2.48f - k * 0.13f, 0.19f ), 0.46f - 0.08f * rnd( k ), 0.022f,
                 0.004f );
        soft( enamel, Grit, place( 0.0f, 0.45f, 0.75f ), 0.95f, 0.45f, 0.35f, 0.1f );
        ball( enamel, Ochre, -0.3f, 1.08f, 0.75f, { 0.26f, 0.19f, 0.28f } );
        drum( metal, Steel, -0.3f, 1.09f, 1.04f, 0.07f, 0.05f, 0.0f, 10 );
        glow( -0.3f, 1.09f, 1.08f, { 0.045f, 0.045f, 0.01f }, White );
        for ( int i = 0; i < 9; ++i )
        {
            const float x = -1.5f + i * 0.375f, z = 1.35f + 0.12f * sinf( i * 2.0f );
            cyl( enamel, i % 3 ? Red2 : Green2, x, 0.0f, z, 0.08f, 0.2f + 0.08f * ( i % 2 ), 10 );
            glow( x, 0.29f + 0.08f * ( i % 2 ), z, { 0.05f, 0.06f, 0.05f }, Warm );
        }
        light( 0.0f, 0.9f, 1.8f, "amber", 4.4f, 4.6f, 0.08f );
        light( 0.0f, 2.8f, 1.3f, "amber", 3.6f, 4.4f );
        for ( float x : { -1.4f, 0.0f, 1.4f } ) block( x, 0.45f, 0.7f );
        light( -2.5f, 3.2f, 2.0f, "soft", 5.0f, 6.0f );
        light( 2.5f, 3.2f, 2.0f, "soft", 5.0f, 6.0f );
    }
    else if ( name == "bncoils" )
    {
        tracks( 0.5f, 1.8f, -2.0f, 7.0f );
        // The mass driver's mouth: coils in a row, one behind the other, over a rail, a slug waiting in the first.
        soft( metal, Dark, place( 0.0f, 0.18f, 0.0f ), 4.1f, 0.18f, 1.0f, 0.04f );
        for ( float z : { -0.34f, 0.34f } ) box( metal, Steel, place( 0.0f, 0.42f, z ), 4.1f, 0.07f, 0.07f );
        for ( int i = 0; i < 6; ++i )
        {
            const float x = -3.5f + i * 1.4f;
            for ( int k = 0; k < 20; ++k )
            {
                const float a = k * PI / 10.0f;
                if ( sinf( a ) < -0.6f ) continue;
                box( enamel, k % 2 ? Blue : Cream,
                     by( place( x, 1.6f, 0.0f, PI * 0.5f ), 1.35f * cosf( a ), 1.35f * sinf( a ), 0.0f, a ), 0.2f,
                     0.23f, 0.18f );
            }
            for ( float d : { -0.2f, 0.2f } )
            {
                std::vector<Vector3> ring;
                for ( int k = 0; k <= 24; ++k )
                {
                    const float a = k * PI / 12.0f;
                    ring.push_back( { x + d, 1.6f + 1.58f * sinf( a ), 1.58f * cosf( a ) } );
                }
                pipe( metal, Steel, ring, 0.045f );
            }
            glow( x, 2.98f, 0.0f, { 0.05f, 0.04f, 0.3f }, i < 2 ? Hot : Vector4{ 0.5f, 2.6f, 4.0f, 0.0f } );
            for ( float s : { -1.0f, 1.0f } ) box( metal, Iron, place( x, 0.55f, s * 1.25f ), 0.22f, 0.4f, 0.14f );
            block( x, 0.0f, 1.3f );
        }
        lathe( metal, Ochre, -3.5f, 0.5f, 0.0f,
               { { 0.0f, 0.0f }, { 0.55f, 0.05f }, { 0.55f, 0.6f }, { 0.3f, 1.05f }, { 0.0f, 1.2f } }, 20 );
        pipe( cloth, Black,
              { { -3.8f, 0.4f, 1.0f }, { -2.0f, 0.1f, 1.7f }, { 0.5f, 0.1f, 1.5f }, { 3.6f, 0.4f, 1.0f } }, 0.09f );
        light( -3.0f, 3.2f, 1.6f, "cold", 4.4f, 5.4f );
        light( 1.2f, 3.2f, 1.6f, "cold", 4.4f, 5.4f );
        light( -3.6f, 1.4f, 1.4f, "amber", 3.0f, 3.8f );
    }
    else if ( name == "bncradle" )
    {
        tracks( -5.5f, 2.6f, 5.5f, 2.2f );
        const Mark from = mark();
        // The loading cradle: a block of crust in the arms of a tipping trough, its pistons, the warning lamps.
        soft( metal, Dark, place( 0.0f, 0.2f, 0.0f ), 2.5f, 0.2f, 1.4f, 0.05f );
        for ( float x : { -1.6f, 0.0f, 1.6f } )
        {
            std::vector<Vector3> rib;
            for ( int k = 0; k <= 10; ++k )
            {
                const float a = PI + k * PI / 10.0f;
                rib.push_back( { x, 1.9f + 1.35f * sinf( a ), 1.35f * cosf( a ) } );
            }
            pipe( enamel, Ochre, rib, 0.12f );
            for ( float s : { -1.0f, 1.0f } )
            {
                box( enamel, Ochre, place( x, 2.2f, s * 1.36f ), 0.1f, 0.34f, 0.09f );
                pipe( metal, Steel, { { x, 0.4f, s * 0.6f }, { x, 1.0f, s * 1.0f } }, 0.11f );
                pipe( metal, Dark, { { x, 0.35f, s * 0.55f }, { x, 0.7f, s * 0.78f } }, 0.17f );
            }
        }
        for ( float s : { -1.35f, 1.35f } ) rod( metal, Steel, 0.0f, 2.5f, s, 0.06f, 3.6f, 10 );
        soft( enamel, Grit, place( 0.1f, 1.55f, 0.0f, 0.04f ), 1.55f, 0.8f, 0.82f, 0.12f );
        for ( int i = 0; i < 10; ++i )
        {
            const float s = 0.18f + 0.16f * rnd( i );
            ball( enamel, i % 2 ? Ash : Coal, -1.3f + 2.8f * rnd( i + 20 ), 2.34f, -0.6f + 1.2f * rnd( i + 40 ),
                  { s, s * 0.7f, s }, 0.7f, 5 );
        }
        glow( 0.1f, 1.45f, 0.84f, { 1.1f, 0.03f, 0.012f }, Hot );
        for ( float x : { -2.5f, 2.5f } )
        {
            cyl( metal, Iron, x, 0.4f, 1.15f, 0.07f, 1.5f, 8 );
            ball( enamel, Red2, x, 2.02f, 1.15f, { 0.16f, 0.16f, 0.16f } );
            glow( x, 2.02f, 1.15f, { 0.12f, 0.12f, 0.12f }, Beam );
            block( x, 1.15f, 0.25f );
        }
        light( -2.2f, 3.0f, 1.6f, "cold", 4.4f, 5.4f );
        light( 2.2f, 3.0f, 1.6f, "cold", 4.4f, 5.4f );
        light( 0.0f, 1.4f, 1.8f, "red", 3.0f, 4.0f );
        for ( float x : { -1.6f, 0.0f, 1.6f } ) block( x, 0.0f, 1.45f );
        grow( from, 1.4f );   // (it has to fill its field)
    }
    else if ( name == "bnsleepers" )
    {
        // Spare sleepers and a length of rail, stacked beside the line.
        for ( int r = 0; r < 3; ++r )
            for ( int i = 0; i < 4 - r; ++i )
                soft( enamel, ( i + r ) % 2 ? Ash : Grit, place( -0.6f + i * 0.4f + r * 0.2f, 0.12f + r * 0.22f, 0.0f ),
                      0.16f, 0.1f, 0.9f, 0.03f );
        for ( float z : { -0.45f, 0.45f } ) box( metal, Steel, place( 0.0f, 0.8f, z ), 1.35f, 0.05f, 0.05f );
        block( 0.0f, 0.0f, 0.95f );
    }
    else if ( name == "bnbins" )
    {
        // Ore tubs on small wheels, one of them heaped.
        for ( int i = 0; i < 2; ++i )
        {
            const float x = -0.62f + i * 1.24f;
            soft( enamel, i ? Ochre : Blue, place( x, 0.55f, 0.0f ), 0.5f, 0.32f, 0.42f, 0.1f );
            box( metal, Dark, place( x, 0.9f, 0.0f ), 0.54f, 0.04f, 0.46f );
            for ( float dx : { -0.3f, 0.3f } ) drum( metal, Black, x + dx, 0.18f, 0.44f, 0.18f, 0.08f, 0.0f, 12 );
            if ( ( i + v ) % 2 )
                for ( int m = 0; m < 7; ++m )
                    ball( rust, { 150, 140, 138, 255 }, x - 0.3f + 0.6f * rnd( m + i ), 0.98f,
                          -0.25f + 0.5f * rnd( m + 9 ), { 0.18f, 0.14f, 0.17f }, 0.6f, 5 );
        }
        block( 0.0f, 0.0f, 1.0f );
    }
    else if ( name == "bnstreet" )
    {
        // A dead street lamp bent over, a bench under it, a child's ball.
        pipe( metal, Iron,
              { { -0.9f, 0.0f, 0.0f }, { -0.9f, 2.2f, 0.0f }, { -0.6f, 2.7f, 0.05f }, { -0.1f, 2.55f, 0.1f } }, 0.07f );
        soft( metal, Dark, place( 0.0f, 2.5f, 0.1f, 0.0f, 0.0f ), 0.24f, 0.11f, 0.2f, 0.05f );
        soft( enamel, Green2, place( 0.35f, 0.45f, 0.1f ), 0.8f, 0.05f, 0.28f, 0.02f );
        soft( enamel, Green2, place( 0.35f, 0.85f, -0.15f, 0.0f, -0.15f ), 0.8f, 0.18f, 0.035f, 0.02f );
        for ( float x : { -0.3f, 1.0f } ) box( metal, Iron, place( x, 0.22f, 0.1f ), 0.05f, 0.22f, 0.24f );
        ball( enamel, Red2, 0.9f, 0.18f, 0.7f, { 0.18f, 0.18f, 0.18f }, 0.0f, 10 );
        block( 0.0f, 0.0f, 0.85f );
    }
    else if ( name == "bnhome" )
    {
        // What was carried out and left: a table on its side, two chairs, a trunk.
        soft( enamel, Cream, place( -0.45f, 0.5f, -0.2f, 0.3f, 1.3f ), 0.65f, 0.04f, 0.45f, 0.02f );
        for ( float dx : { -0.95f, 0.05f } )
            pipe( metal, Iron, { { dx, 0.45f, -0.1f }, { dx + 0.1f, 0.45f, 0.55f } }, 0.035f );
        for ( int i = 0; i < 2; ++i )
        {
            const float x = 0.55f + 0.45f * i, z = 0.35f - 0.7f * i;
            soft( enamel, i ? Blue : Ochre, place( x, 0.42f, z, 0.6f * i ), 0.24f, 0.04f, 0.24f, 0.02f );
            soft( enamel, i ? Blue : Ochre, place( x, 0.72f, z - 0.2f, 0.6f * i ), 0.24f, 0.26f, 0.03f, 0.02f );
            cyl( metal, Steel, x, 0.0f, z, 0.04f, 0.42f, 6 );
        }
        soft( enamel, Red2, place( -0.5f, 0.2f, 0.75f, -0.2f ), 0.4f, 0.2f, 0.24f, 0.05f );
        block( 0.0f, 0.0f, 0.95f );
    }
    else if ( name == "bnyard" )
    {
        // A garden fence of bent rods, a dead shrub in its tub, a rocking horse.
        for ( int i = 0; i < 9; ++i )
            cyl( metal, Ash, -1.3f + i * 0.32f, 0.0f, -0.5f, 0.025f, 0.55f + 0.12f * rnd( i + v ), 6 );
        box( metal, Ash, place( 0.0f, 0.42f, -0.5f ), 1.35f, 0.02f, 0.02f );
        cyl( enamel, Ochre, -0.75f, 0.0f, 0.2f, 0.28f, 0.4f, 12 );
        for ( int k = 0; k < 5; ++k )
            pipe( metal, Dark,
                  { { -0.75f, 0.35f, 0.2f },
                    { -0.75f + 0.45f * cosf( k * 1.3f ), 1.0f + 0.1f * k, 0.2f + 0.35f * sinf( k * 1.3f ) } },
                  0.022f );
        soft( enamel, Blue, place( 0.7f, 0.55f, 0.15f ), 0.42f, 0.15f, 0.14f, 0.09f );
        soft( enamel, Blue, place( 1.05f, 0.85f, 0.15f, 0.0f, 0.0f ), 0.12f, 0.2f, 0.1f, 0.06f );
        for ( float z : { -0.02f, 0.32f } )
            pipe( metal, Red2, { { 0.15f, 0.22f, z }, { 0.7f, 0.04f, z }, { 1.25f, 0.22f, z } }, 0.035f );
        for ( float x : { 0.45f, 0.95f } ) cyl( metal, Steel, x, 0.05f, 0.15f, 0.03f, 0.45f, 6 );
        block( 0.0f, 0.1f, 1.0f );
    }
    else if ( name == "bncable" )
    {
        // A drum of power cable for the cutting heads, its end plug glowing.
        for ( float s : { -0.55f, 0.55f } ) drum( enamel, Ochre, s, 0.7f, 0.0f, 0.7f, 0.1f, PI * 0.5f, 22 );
        drum( cloth, Black, 0.0f, 0.7f, 0.0f, 0.45f, 1.0f, PI * 0.5f, 18 );
        pipe( cloth, Black,
              { { 0.1f, 0.3f, 0.3f }, { 0.4f, 0.07f, 0.95f }, { 1.0f, 0.07f, 1.05f }, { 1.4f, 0.07f, 0.7f } }, 0.08f );
        glow( 1.45f, 0.1f, 0.65f, { 0.09f, 0.07f, 0.09f }, Hot );
        block( 0.0f, 0.0f, 0.75f );
    }
    else if ( name == "bnslag" )
    {
        // Lumps of rock still hot from the cut.
        for ( int i = 0; i < 6; ++i )
        {
            const float a = i * 1.1f + v, r = i ? 0.7f : 0.0f, s = i ? 0.22f + 0.2f * rnd( i + (int)v ) : 0.55f;
            ball( enamel, i % 2 ? Grit : Dark, r * cosf( a ), s * 0.7f, 0.7f * r * sinf( a ), { s, s * 0.8f, s }, 0.75f,
                  6 );
            if ( i % 2 == 0 )
                glow( r * cosf( a ), 0.05f, 0.7f * r * sinf( a ) + s * 0.6f, { s * 0.6f, 0.02f, 0.06f }, Melt );
        }
        light( 0.0f, 0.9f, 0.4f, "fire", 2.2f, 3.0f, 0.2f );
        block( 0.0f, 0.0f, 0.9f );
    }
    else if ( name == "bnbarrier" )
    {
        // Warning barriers along the edge, a lamp that turns.
        for ( float x : { -0.95f, 0.95f } )
        {
            for ( float y : { 0.55f, 0.9f } ) box( m_kit.m_hazard, WHITE, place( x, y, 0.0f ), 0.75f, 0.1f, 0.03f );
            for ( float dx : { -0.65f, 0.65f } )
            {
                box( metal, Iron, place( x + dx, 0.5f, 0.0f ), 0.035f, 0.5f, 0.035f );
                box( metal, Dark, place( x + dx, 0.03f, 0.0f ), 0.08f, 0.03f, 0.3f );
            }
            block( x, 0.0f, 0.7f );
        }
        cyl( metal, Steel, 0.0f, 0.0f, 0.0f, 0.05f, 1.35f, 8 );
        ball( enamel, Red2, 0.0f, 1.42f, 0.0f, { 0.13f, 0.13f, 0.13f }, 0.0f, 10 );
        glow( 0.0f, 1.42f, 0.12f, { 0.08f, 0.07f, 0.012f }, Beam );
    }
    else if ( name == "bntubs" )
    {
        // A mine tub on its short rails, a shovel leaning on it.
        for ( float z : { -0.3f, 0.3f } ) box( metal, Steel, place( 0.0f, 0.04f, z ), 1.4f, 0.03f, 0.035f );
        for ( int i = 0; i < 6; ++i ) box( metal, Dark, place( -1.2f + i * 0.48f, 0.02f, 0.0f ), 0.08f, 0.015f, 0.48f );
        soft( rust, { 150, 110, 92, 255 }, place( -0.25f, 0.58f, 0.0f ), 0.62f, 0.34f, 0.4f, 0.1f );
        box( metal, Dark, place( -0.25f, 0.95f, 0.0f ), 0.66f, 0.04f, 0.44f );
        for ( float dx : { -0.6f, 0.1f } )
            for ( float z : { -0.36f, 0.36f } ) drum( metal, Black, -0.0f + dx, 0.22f, z, 0.17f, 0.07f, 0.0f, 12 );
        pipe( metal, Iron, { { 0.75f, 0.1f, 0.35f }, { 0.4f, 1.15f, 0.25f } }, 0.035f );
        box( metal, Steel, place( 0.8f, 0.14f, 0.38f ), 0.14f, 0.13f, 0.025f );
        block( -0.2f, 0.0f, 0.85f );
    }
    else if ( name == "bnsacks" )
    {
        // The refusers' stores: sacks, a water can, a candle-sized heater coil.
        for ( int i = 0; i < 5; ++i )
            soft( cloth, i % 2 ? Cream : Ochre,
                  place( -0.65f + i * 0.33f, 0.24f + ( i == 2 ? 0.32f : 0.0f ), -0.1f * ( i % 2 ), 0.3f * i ), 0.28f,
                  0.24f, 0.22f, 0.15f );
        cyl( enamel, Blue, 0.9f, 0.0f, 0.4f, 0.22f, 0.55f, 14 );
        cyl( metal, Steel, 0.9f, 0.55f, 0.4f, 0.07f, 0.08f, 8 );
        drum( metal, Dark, -0.4f, 0.14f, 0.55f, 0.18f, 0.12f, 0.0f, 12 );
        glow( -0.4f, 0.14f, 0.64f, { 0.11f, 0.07f, 0.012f }, Warm );
        block( 0.0f, 0.1f, 0.9f );
    }
    else if ( name == "bncaps" )
    {
        // Capacitor cans of the driver on their rack, bus bars over them.
        box( metal, Dark, place( 0.0f, 0.1f, 0.0f ), 1.35f, 0.1f, 0.45f );
        for ( int i = 0; i < 4; ++i )
        {
            const float x = -0.96f + i * 0.64f;
            cyl( enamel, i % 2 ? Blue : Cream, x, 0.2f, 0.0f, 0.26f, 0.85f, 16 );
            cyl( metal, Steel, x, 1.05f, 0.0f, 0.09f, 0.12f, 8 );
            glow( x, 0.7f, 0.265f, { 0.05f, 0.09f, 0.008f }, Hot );
        }
        rod( metal, Ochre, 0.0f, 1.2f, 0.0f, 0.04f, 2.2f, 8 );
        block( -0.65f, 0.0f, 0.7f );
        block( 0.65f, 0.0f, 0.7f );
    }
    else if ( name == "bncans" )
    {
        // Sealed freight canisters waiting for the coil, strapped on a sled.
        box( metal, Iron, place( 0.0f, 0.1f, 0.0f ), 1.2f, 0.06f, 0.6f );
        for ( int i = 0; i < 3; ++i )
        {
            const float x = -0.75f + i * 0.75f;
            drum( enamel, i == 1 ? Red2 : Cream, x, 0.5f, 0.0f, 0.34f, 1.05f, 0.0f, 18 );
            for ( float z : { -0.35f, 0.35f } ) hoop( metal, Steel, x, 0.5f, z, 0.35f, 0.0f, 2.0f * PI, 0.025f );
        }
        block( 0.0f, 0.0f, 1.0f );
    }
    else if ( name == "bndrill" )
    {
        // A boring rig left in the dust: tripod, rod, a heap of cuttings.
        for ( int i = 0; i < 3; ++i )
        {
            const float a = i * 2.094f + 0.5f;
            pipe( enamel, Ochre, { { 0.7f * cosf( a ), 0.0f, 0.7f * sinf( a ) }, { 0.0f, 2.2f, 0.0f } }, 0.06f );
        }
        cyl( metal, Steel, 0.0f, 0.0f, 0.0f, 0.07f, 2.2f, 8 );
        soft( enamel, Red2, place( 0.0f, 1.35f, 0.0f ), 0.24f, 0.22f, 0.24f, 0.06f );
        rubble( 0.0f, 0.0f, 9, 0.6f, v * 7 + 3 );
        glow( 0.0f, 2.32f, 0.0f, { 0.07f, 0.06f, 0.07f }, Warm );
        light( 0.0f, 2.3f, 0.6f, "amber", 3.6f, 4.4f );
        block( 0.0f, 0.0f, 0.8f );
    }
    else if ( name == "bnrubble" )
    {
        rubble( 0.0f, 0.0f, 16, 0.85f, v * 11 + 1 );
        soft( enamel, Grit, place( 0.1f, 0.34f, -0.1f, 0.5f ), 0.55f, 0.34f, 0.42f, 0.1f );
        block( 0.0f, 0.0f, 0.95f );
    }
    else if ( name == "bnpost" )
    {
        lamp( 0.0f, 0.0f, 3.0f );
        soft( enamel, v % 2 ? Red2 : Blue, place( 0.55f, 0.3f, 0.1f, 0.3f ), 0.28f, 0.3f, 0.22f, 0.05f );
        light( 0.0f, 2.7f, 0.5f, "cold", 4.4f, 5.4f );
        block( 0.0f, 0.0f, 0.65f );
    }
    else
        return false;
    return true;
}

}   // namespace spaceopera
