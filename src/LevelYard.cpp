/**
 * @file LevelYard.cpp
 * @brief   What the yard at the gate is known by (sets/yard.txt): the portal crane over the ore containers, the tug in
 *          its clamps, stacks of girders, a rib under the welding arms, the cutting table; the shift board, the pay
 *          counter, the drones in their cradles; the coils, the gate's own segment beside the platform with half its
 *          plates, the control stand's picture of the ring, the head piece at the end.
 * @details Built with a piece's frame (LevelPieces.h). What hangs beside a platform lies at negative z (LevelOpen.cpp).
 * @author  Rene Weller
 */
#include "LevelPieces.h"

namespace spaceopera
{

bool Level::PieceFrame::yard( const std::string &name, unsigned v )
{
    const Color   Pale = { 210, 210, 202, 255 }, Slate = { 64, 70, 78, 255 }, Signal = { 224, 96, 36, 255 },
                  Copper = { 196, 112, 62, 255 }, Blue = { 66, 104, 146, 255 }, Oxide = { 156, 72, 42, 255 },
                  Grey = { 128, 132, 136, 255 }, Moss = { 92, 118, 84, 255 };
    const Vector4 Arc = { 7.0f, 8.6f, 12.0f, 0.0f }, Spark = { 8.0f, 5.0f, 1.8f, 0.0f },
                  Lit = { 4.6f, 4.2f, 3.4f, 0.0f }, Coil = { 1.2f, 3.4f, 6.6f, 0.0f };
    MeshBuilder  &metal = m_kit.m_metal, &enamel = m_kit.m_enamel, &cloth = m_kit.m_cloth;
    m_painted = true;

    // An ore container: ribbed sides, corner castings, doors, its origin on a lit plate at the front.
    auto container = [&]( float x, float y, float z, float spin, Color k, const char *from )
    {
        const Matrix m = place( x, y + 0.72f, z, spin );
        box( enamel, k, m, 1.5f, 0.66f, 0.66f );
        for ( int i = 0; i < 11; ++i )
            for ( float s : { -1.0f, 1.0f } )
                box( enamel, k, by( m, -1.3f + i * 0.26f, 0.0f, s * 0.675f ), 0.06f, 0.6f, 0.03f );
        for ( float sx : { -1.46f, 1.46f } )
            for ( float sy : { -0.66f, 0.66f } )
                for ( float sz : { -0.64f, 0.64f } ) box( metal, Dark, by( m, sx, sy, sz ), 0.09f, 0.07f, 0.09f );
        for ( float s : { -1.0f, 1.0f } ) box( metal, Steel, by( m, 1.52f, 0.0f, s * 0.2f ), 0.02f, 0.6f, 0.025f );
        if ( from ) show( from, m, -0.1f, 0.78f, 0.26f, 0.715f, false );
    };
    // A robot's arm: foot, shoulder, elbow, its tip at (x, y, z).
    auto robot = [&]( float x, float z, Vector3 tip, Color k )
    {
        cyl( metal, Dark, x, 0.0f, z, 0.4f, 0.14f, 22 );
        cyl( enamel, k, x, 0.14f, z, 0.29f, 0.42f, 20 );
        const Vector3 shoulder = { x, 0.72f, z }, elbow = { Lerp( x, tip.x, 0.3f ), 1.95f, Lerp( z, tip.z, 0.3f ) };
        ball( enamel, k, shoulder.x, shoulder.y, shoulder.z, { 0.27f, 0.27f, 0.27f } );
        pipe( enamel, k, { shoulder, elbow }, 0.15f );
        ball( metal, Dark, elbow.x, elbow.y, elbow.z, { 0.2f, 0.2f, 0.2f } );
        pipe( enamel, k, { elbow, tip }, 0.1f );
        pipe( metal, Dark,
              { { shoulder.x + 0.2f, 0.6f, shoulder.z }, { elbow.x + 0.24f, elbow.y - 0.1f, elbow.z }, tip }, 0.03f );
        ball( metal, Steel, tip.x, tip.y, tip.z, { 0.1f, 0.1f, 0.1f }, 0.0f, 6 );
    };
    auto sparks = [&]( float x, float y, float z, int n, float wide )
    {
        glow( x, y, z, { 0.07f, 0.07f, 0.07f }, Arc );
        for ( int i = 0; i < n; ++i )
        {
            const float a = rnd( i + 300 ) * 6.28f, r = wide * ( 0.15f + 0.85f * rnd( i + 340 ) );
            glow( x + r * cosf( a ), fmaxf( 0.02f, y - 1.3f * r * rnd( i + 380 ) ), z + r * sinf( a ),
                  { 0.018f, 0.018f, 0.018f }, Spark );
        }
        light( x, y + 0.3f, z + 0.3f, "cold", 6.0f, 6.5f, 0.5f );
    };
    // A welding drone: a flat body on four pods, its torch below.
    auto drone = [&]( float x, float y, float z, bool on )
    {
        soft( enamel, Pale, place( x, y, z ), 0.27f, 0.09f, 0.21f, 0.05f );
        box( enamel, Signal, place( x, y + 0.092f, z ), 0.08f, 0.006f, 0.21f );
        for ( float sx : { -1.0f, 1.0f } )
            for ( float sz : { -1.0f, 1.0f } )
            {
                pipe( metal, Dark,
                      { { x + sx * 0.2f, y, z + sz * 0.14f }, { x + sx * 0.44f, y + 0.03f, z + sz * 0.34f } }, 0.024f );
                cyl( metal, Dark, x + sx * 0.44f, y - 0.03f, z + sz * 0.34f, 0.12f, 0.09f, 14 );
            }
        cyl( metal, Steel, x, y - 0.24f, z + 0.08f, 0.028f, 0.16f, 8 );
        glow( x, y + 0.02f, z + 0.215f, { 0.09f, 0.02f, 0.01f }, on ? Green : Red );
    };

    if ( name == "yportal" )
    {
        // The portal crane, a container in its grab; two rails, warning lamps on the legs.
        for ( float z : { -2.45f, 2.45f } )
        {
            box( metal, Steel, place( 0.0f, 0.05f, z ), 4.9f, 0.05f, 0.05f );
            box( metal, Iron, place( 0.0f, 0.015f, z ), 4.9f, 0.015f, 0.14f );
        }
        for ( float x : { -4.1f, 4.1f } )
        {
            for ( float z : { -2.45f, 2.45f } )
            {
                soft( metal, Dark, place( x, 0.24f, z ), 0.62f, 0.15f, 0.17f, 0.04f );
                for ( float w : { -0.36f, 0.36f } ) drum( metal, Iron, x + w, 0.18f, z - 0.05f, 0.16f, 0.1f, 0.0f, 18 );
                truss( enamel, Yellow, { x, 0.4f, z }, { x, 4.0f, z * 0.82f }, 0.16f, 0.035f );
                glow( x, 1.4f, z + 0.24f, { 0.04f, 0.1f, 0.02f }, Amber );
                block( x, z, 0.62f );
            }
            truss( enamel, Yellow, { x, 4.1f, -2.4f }, { x, 4.1f, 2.4f }, 0.17f, 0.035f );
        }
        for ( float z : { -0.85f, 0.85f } ) box( enamel, Yellow, place( 0.0f, 4.36f, z ), 4.5f, 0.16f, 0.09f );
        soft( enamel, Slate, place( 0.5f, 4.62f, 0.0f ), 0.72f, 0.2f, 0.98f, 0.05f );
        soft( enamel, Pale, place( 3.1f, 3.8f, 1.42f ), 0.42f, 0.42f, 0.4f, 0.06f );
        glow( 3.1f, 3.84f, 1.83f, { 0.33f, 0.2f, 0.01f }, Lit );
        for ( float x : { -0.7f, 1.7f } )
            for ( float z : { -0.5f, 0.5f } )
                pipe( metal, Dark, { { x < 0.5f ? 0.0f : 1.0f, 4.5f, z }, { x, 3.02f, z } }, 0.018f );
        box( metal, Iron, place( 0.5f, 2.98f, 0.0f ), 1.4f, 0.07f, 0.5f );
        const char *from[3] = { "origin_seren", "origin_halden", "origin_kael" };
        container( 0.5f, 1.45f, 0.0f, 0.0f, Oxide, from[v % 3] );
        light( 0.4f, 3.6f, 2.0f, "amber", 5.0f, 7.0f );
        light( -3.0f, 3.4f, 1.0f, "cold", 3.0f, 6.0f );
    }
    else if ( name == "ycontainers" )
    {
        const char *from[3] = { "origin_seren", "origin_halden", "origin_kael" };
        const Color k[4] = { Oxide, Blue, Moss, { 178, 148, 74, 255 } };
        container( -1.62f, 0.0f, 0.75f, 0.0f, k[v % 4], from[v % 3] );
        container( 1.62f, 0.0f, 0.75f, 0.0f, k[( v + 1 ) % 4], from[( v + 1 ) % 3] );
        container( -1.5f, 0.0f, -0.85f, 0.0f, k[( v + 2 ) % 4], nullptr );
        container( 1.6f, 0.0f, -0.85f, 0.0f, k[( v + 3 ) % 4], nullptr );
        container( v % 2 ? 1.4f : -1.3f, 1.42f, -0.8f, 0.05f, k[( v + 1 ) % 4], from[( v + 2 ) % 3] );
        for ( float x : { -2.6f, -1.3f, 0.0f, 1.3f, 2.6f } )
            for ( float z : { -0.9f, 0.75f } ) block( x, z, 0.85f );
    }
    else if ( name == "ytug" )
    {
        // A yard tug in the clamps beside its berth: blunt bow with the pushing frame, the cab lit, four bells aft.
        const float y = 0.55f, z = -4.0f;
        soft( enamel, Signal, place( 0.0f, y, z ), 3.4f, 1.1f, 1.45f, 0.5f );
        soft( enamel, Slate, place( -0.3f, y - 0.95f, z ), 2.9f, 0.42f, 1.15f, 0.2f );
        soft( enamel, Pale, place( 1.7f, y + 1.35f, z ), 1.05f, 0.55f, 0.92f, 0.22f );
        for ( int i = 0; i < 4; ++i ) glow( 1.05f + i * 0.44f, y + 1.44f, z + 0.93f, { 0.17f, 0.19f, 0.012f }, Lit );
        for ( float s : { -0.45f, 0.1f, 0.65f } ) glow( 2.76f, y + 1.44f, z + s - 0.1f, { 0.012f, 0.19f, 0.2f }, Lit );
        for ( int i = 0; i < 6; ++i ) box( enamel, Slate, place( -2.5f + i * 0.62f, y + 1.1f, z ), 0.05f, 0.03f, 1.3f );
        for ( int i = 0; i < 5; ++i )
            box( enamel, i % 2 ? Black : Yellow, place( 3.52f, y, z - 1.12f + i * 0.56f ), 0.2f, 0.82f, 0.24f );
        truss( metal, Steel, { 3.1f, y + 0.6f, z + 1.3f }, { 4.3f, y + 0.6f, z + 1.3f }, 0.12f, 0.03f );
        for ( float sz : { -0.72f, 0.72f } )
            for ( float sy : { -0.42f, 0.42f } )
            {
                metal.m_color = Dark;
                metal.lathe( MatrixMultiply( MatrixRotateZ( PI * 0.5f ), place( -3.3f, y + sy, z + sz ) ),
                             { { 0.2f, 0.0f },
                               { 0.24f, 0.2f },
                               { 0.44f, 0.85f },
                               { 0.4f, 0.85f },
                               { 0.16f, 0.2f },
                               { 0.0f, 0.18f } },
                             22 );
            }
        for ( float x : { -1.6f, 0.2f } )
        {
            ball( enamel, Pale, x, y + 0.1f, z + 1.5f, { 0.62f, 0.42f, 0.4f } );
            box( metal, Steel, place( x, y + 0.1f, z + 1.6f ), 0.64f, 0.04f, 0.33f );
        }
        // The clamps and the tunnel one boards through.
        for ( float x : { -2.7f, 2.7f } )
        {
            soft( enamel, Yellow, place( x, 0.42f, 0.55f ), 0.36f, 0.42f, 0.42f, 0.06f );
            truss( enamel, Yellow, { x, 0.7f, 0.3f }, { x, 0.9f, -2.5f }, 0.2f, 0.04f );
            soft( metal, Dark, place( x, 0.95f, -2.6f ), 0.42f, 0.5f, 0.16f, 0.05f );
            glow( x, 0.92f, 0.55f, { 0.06f, 0.06f, 0.06f }, Red );
            block( x, 0.55f, 0.6f );
        }
        for ( int i = 0; i < 9; ++i )
            hoop( cloth, i % 2 ? Grey : Slate, 0.0f, 1.0f, 0.1f - i * 0.3f, 0.92f, 0.0f, 2.0f * PI, 0.13f );
        hoop( metal, Steel, 0.0f, 1.0f, 0.24f, 1.0f, 0.0f, 2.0f * PI, 0.09f );
        glow( 0.0f, 2.16f, 0.26f, { 0.2f, 0.04f, 0.02f }, Green );
        show( "ytug", place( -0.7f, y - 0.1f, z ), -1.3f, 0.62f, 0.31f, 1.47f, false );
        glow( -3.2f, y + 1.24f, z, { 0.06f, 0.06f, 0.06f }, Red );
        light( 0.0f, 2.6f, -1.4f, "cold", 5.0f, 6.0f );
        light( 2.2f, 3.0f, -2.2f, "amber", 3.0f, 5.0f );
    }
    else if ( name == "ygirders" )
    {
        // H-girders stacked on trestles, crossed, lashed; the marks of their lots on the ends.
        for ( float x : { -2.6f, 0.0f, 2.6f } )
        {
            box( metal, Dark, place( x, 0.26f, 0.0f ), 0.09f, 0.06f, 1.5f );
            for ( float z : { -1.3f, 1.3f } ) box( metal, Dark, place( x, 0.1f, z ), 0.16f, 0.12f, 0.1f );
        }
        // (Gaps between them, or their flanges close up to a stack of planks; bare steel, one in primer, one marked.)
        const Color primed = v % 2 ? Oxide : Color{ 126, 62, 44, 255 };
        for ( int row = 0; row < 3; ++row )
            for ( int i = 0; i < 3 - row; ++i )
            {
                const float z = -1.0f + row * 0.5f + i * 1.0f, y = 0.66f + row * 0.72f,
                            half = 3.55f - 0.5f * rnd( row * 5 + i );
                girder( enamel,
                        row == 1 && i == 1   ? Yellow
                        : row == 0 && i == 1 ? primed
                        : ( row + i ) % 2    ? Color{ 118, 126, 134, 255 }
                                             : primed,
                        0.0f, y, z, half, 0.32f, 0.3f );
                for ( float x : { -2.4f, -1.2f, 0.0f, 1.2f, 2.4f } )
                    box( metal, Dark, place( x, y, z ), 0.025f, 0.28f, 0.24f );
                box( enamel, i % 2 ? Pale : Signal, place( half + 0.01f, y, z ), 0.006f, 0.12f, 0.03f );
            }
        for ( float x : { -1.8f, 1.8f } )
        {
            for ( float s : { -1.0f, 1.0f } )
                box( cloth, Signal, place( x, 1.42f, s * 0.84f, 0.0f, -s * 0.6f ), 0.05f, 1.24f, 0.014f );
            box( cloth, Signal, place( x, 2.46f, 0.0f ), 0.05f, 0.014f, 0.32f );
        }
        for ( float x : { -2.9f, -1.7f, -0.6f, 0.6f, 1.7f, 2.9f } ) block( x, 0.0f, 1.15f );
        light( 0.0f, 3.2f, 1.8f, "amber", 3.0f, 5.5f );
    }
    else if ( name == "yweld" )
    {
        // A rib of the gate in its cradle, two arms welding at it.
        const int n = 9;
        for ( int i = 0; i < n; ++i )
        {
            const float  a = 0.24f + ( PI - 0.48f ) * ( i + 0.5f ) / n, r = 3.05f;
            const Matrix m =
                by( place( r * cosf( a ), 0.35f + 0.86f * r * sinf( a ), -0.3f ), 0.0f, 0.0f, 0.0f, a - PI * 0.5f );
            const bool plated = i < 6;
            box( enamel, plated ? Grey : Oxide, by( m, 0.0f, 0.34f, 0.0f ), 0.5f, 0.05f, 0.5f );
            box( enamel, plated ? Grey : Oxide, by( m, 0.0f, -0.34f, 0.0f ), 0.5f, 0.05f, 0.5f );
            box( metal, Dark, by( m, 0.44f, 0.0f, 0.0f ), 0.04f, 0.34f, 0.46f );
            if ( plated )
                box( enamel, i % 2 ? Pale : Grey, by( m, 0.0f, 0.0f, 0.46f ), 0.49f, 0.3f, 0.03f );
            else
                box( metal, Iron, by( m, 0.0f, 0.0f, 0.4f, 0.6f ), 0.56f, 0.04f, 0.03f );
        }
        for ( float x : { -3.0f, 3.0f } )
        {
            soft( metal, Dark, place( x, 0.4f, -0.3f ), 0.62f, 0.4f, 0.8f, 0.05f );
            box( m_kit.m_hazard, WHITE, place( x, 0.42f, 0.51f ), 0.56f, 0.14f, 0.01f );
            block( x, -0.3f, 0.85f );
        }
        const Vector3 left = { -1.55f, 2.35f, 0.42f }, right = { 1.35f, 2.6f, 0.4f };
        robot( -1.25f, 1.5f, left, Signal );
        robot( 1.5f, 1.55f, right, Signal );
        sparks( left.x, left.y, left.z - 0.06f, 26, 1.1f );
        sparks( right.x, right.y, right.z - 0.06f, 20, 0.9f );
        for ( int i = 0; i < 9; ++i )
            glow( -1.9f + i * 0.42f,
                  0.35f + 0.86f * 3.05f * sinf( acosf( Clamp( ( -1.9f + i * 0.42f ) / 3.05f, -1.0f, 1.0f ) ) ) - 0.3f,
                  0.2f, { 0.09f, 0.014f, 0.014f }, { 3.2f, 0.7f, 0.1f, 0.0f } );
        block( -1.25f, 1.5f, 0.45f );
        block( 1.5f, 1.55f, 0.45f );
    }
    else if ( name == "ycutter" )
    {
        // The plasma table: a plate under the travelling bridge, the cut still white behind the torch.
        soft( metal, Dark, place( 0.0f, 0.36f, 0.0f ), 2.7f, 0.36f, 1.25f, 0.05f );
        for ( int i = 0; i < 17; ++i )
            box( metal, Steel, place( -2.5f + i * 0.3125f, 0.74f, 0.0f ), 0.02f, 0.05f, 1.16f );
        box( metal, { 168, 172, 178, 255 }, place( 0.0f, 0.82f, 0.0f ), 2.45f, 0.035f, 1.08f );
        for ( float s : { -1.0f, 1.0f } )
        {
            box( enamel, Yellow, place( 0.0f, 0.78f, s * 1.3f ), 2.75f, 0.07f, 0.09f );
            soft( enamel, Slate, place( 0.75f, 1.12f, s * 1.3f ), 0.24f, 0.32f, 0.12f, 0.03f );
        }
        box( enamel, Yellow, place( 0.75f, 1.5f, 0.0f ), 0.17f, 0.12f, 1.42f );
        soft( enamel, Signal, place( 0.75f, 1.42f, 0.35f ), 0.26f, 0.26f, 0.2f, 0.04f );
        cyl( metal, Steel, 0.75f, 0.9f, 0.35f, 0.05f, 0.34f, 10 );
        const Vector4 melt = { 7.0f, 3.4f, 0.8f, 0.0f }, dull = { 2.2f, 0.4f, 0.08f, 0.0f };
        for ( int i = 0; i < 14; ++i )
        {
            const float a = PI * i / 13.0f, x = 0.75f - 0.95f * ( 1.0f - cosf( a ) ), z = 0.35f - 0.95f * sinf( a );
            glow( x, 0.86f, z, { 0.1f, 0.008f, 0.08f }, i < 5 ? melt : dull );
        }
        sparks( 0.75f, 0.9f, 0.35f, 22, 0.8f );
        for ( int i = 0; i < 4; ++i )
            box( metal, i % 2 ? Iron : Steel, place( -3.0f + 0.07f * i, 0.62f, -0.2f + 0.05f * i, 0.0f, 0.0f ), 0.025f,
                 0.6f, 0.8f );
        soft( enamel, Slate, place( 2.35f, 1.2f, 1.42f, -0.3f, -0.35f ), 0.32f, 0.24f, 0.06f, 0.02f );
        show( board( v ), place( 2.35f, 1.2f, 1.42f, -0.3f, -0.35f ), 0.0f, 0.28f, 0.2f, 0.066f, false );
        for ( float x : { -2.2f, -1.1f, 0.0f, 1.1f, 2.2f } ) block( x, 0.0f, 1.25f );
    }
    else if ( name == "yshiftboard" )
    {
        // The shift board of three shifts, helmets on their hooks under it, a rail for the boots.
        soft( metal, Dark, place( 0.0f, 1.86f, 0.1f ), 2.35f, 0.92f, 0.08f, 0.04f );
        show( "schicht16", place( 0.0f, 1.86f, 0.1f ), 0.0f, 2.2f, 0.82f, 0.09f, false );
        const Color shift[3] = { Signal, Yellow, Blue };
        for ( float s : { -1.0f, 1.0f } )
        {
            box( metal, Iron, place( s * 3.1f, 1.72f, 0.06f ), 0.62f, 0.05f, 0.05f );
            for ( int i = 0; i < 3; ++i )
            {
                const float x = s * 3.1f - 0.42f + i * 0.42f;
                pipe( metal, Steel, { { x, 1.72f, 0.08f }, { x, 1.62f, 0.24f } }, 0.018f );
                ball( enamel, shift[( i + ( s > 0 ? 1 : 0 ) ) % 3], x, 1.46f, 0.26f, { 0.17f, 0.18f, 0.2f } );
                box( metal, Black, place( x, 1.45f, 0.42f ), 0.11f, 0.07f, 0.05f );
                soft( cloth, shift[( i + ( s > 0 ? 1 : 0 ) ) % 3], place( x, 0.82f, 0.17f ), 0.17f, 0.42f, 0.1f,
                      0.05f );
                soft( metal, Dark, place( x, 0.1f, 0.3f ), 0.14f, 0.1f, 0.17f, 0.03f );
            }
        }
        soft( enamel, Slate, place( 0.0f, 0.42f, 0.45f ), 2.1f, 0.06f, 0.26f, 0.03f );
        for ( float x : { -1.8f, 0.0f, 1.8f } ) box( metal, Dark, place( x, 0.18f, 0.45f ), 0.05f, 0.18f, 0.18f );
        // (Someone has stuck a song sheet beside it.)
        box( cloth, { 236, 230, 206, 255 }, by( place( 2.42f, 1.24f, 0.05f ), 0.0f, 0.0f, 0.0f, 0.12f ), 0.13f, 0.18f,
             0.004f );
        light( 0.0f, 2.3f, 1.4f, "amber", 3.4f, 6.0f );
        for ( float x : { -1.6f, -0.5f, 0.5f, 1.6f } ) block( x, 0.42f, 0.42f );
        block( -3.1f, 0.2f, 0.5f );
        block( 3.1f, 0.2f, 0.5f );
    }
    else if ( name == "ypaybooth" )
    {
        // The pay office: three armoured windows, a sum over each, trays, a rail to queue along.
        soft( enamel, Slate, place( 0.0f, 0.55f, 0.52f ), 3.6f, 0.55f, 0.46f, 0.04f );
        box( metal, Steel, place( 0.0f, 1.12f, 0.62f ), 3.7f, 0.035f, 0.52f );
        soft( enamel, Grey, place( 0.0f, 2.42f, 0.42f ), 3.7f, 0.34f, 0.42f, 0.05f );
        for ( int i = 0; i < 4; ++i )
            soft( enamel, Grey, place( -3.45f + i * 2.3f, 1.62f, 0.42f ), 0.22f, 0.52f, 0.42f, 0.04f );
        for ( int i = 0; i < 3; ++i )
        {
            const float x = -2.3f + i * 2.3f;
            glow( x, 1.62f, 0.1f, { 0.9f, 0.46f, 0.01f }, { 1.5f, 1.15f, 0.66f, 0.0f } );
            for ( int k = 0; k < 6; ++k )
                box( metal, Dark, place( x - 0.75f + k * 0.3f, 1.62f, 0.7f ), 0.018f, 0.48f, 0.018f );
            for ( float y : { 1.42f, 1.84f } ) box( metal, Dark, place( x, y, 0.7f ), 0.92f, 0.018f, 0.014f );
            show( i == 1 ? "lohn16" : board( v + i ), place( x, 2.42f, 0.42f ), 0.0f, 0.78f, 0.27f, 0.43f, false );
            soft( metal, Steel, place( x, 1.16f, 1.02f ), 0.3f, 0.03f, 0.14f, 0.02f );
            if ( i != 1 )
                someone( cloth, i ? Color{ 92, 96, 104, 255 } : Color{ 120, 104, 82, 255 }, { 196, 156, 128, 255 }, x,
                         0.45f, 0.26f, 0.0f, true );
        }
        for ( float x : { -3.3f, -1.15f, 1.15f, 3.3f } )
        {
            cyl( metal, Steel, x, 0.0f, 1.62f, 0.04f, 0.95f, 10 );
            block( x, 1.62f, 0.12f );
        }
        for ( float s : { -1.0f, 1.0f } ) rod( cloth, Signal, s * 2.2f, 0.88f, 1.62f, 0.022f, 2.1f, 8 );
        light( 0.0f, 2.2f, 1.7f, "amber", 3.6f, 6.0f );
        for ( float x : { -3.2f, -2.1f, -1.0f, 0.0f, 1.0f, 2.1f, 3.2f } ) block( x, 0.6f, 0.62f );
    }
    else if ( name == "ydrones" )
    {
        // The drones' roost: two decks of cradles, most of them full, one of them warming up on the rail in front.
        for ( float x : { -3.3f, -1.1f, 1.1f, 3.3f } )
            for ( float z : { -1.1f, 0.35f } ) box( enamel, Yellow, place( x, 1.3f, z ), 0.05f, 1.3f, 0.05f );
        for ( float y : { 0.42f, 1.5f, 2.55f } )
            for ( float z : { -1.1f, 0.35f } ) box( enamel, Yellow, place( 0.0f, y, z ), 3.35f, 0.045f, 0.05f );
        for ( int d = 0; d < 2; ++d )
            for ( int i = 0; i < 6; ++i )
            {
                const float x = -2.75f + i * 1.1f, y = 0.46f + d * 1.08f;
                box( metal, Dark, place( x, y + 0.03f, -0.38f ), 0.42f, 0.03f, 0.66f );
                glow( x, y + 0.05f, 0.39f, { 0.15f, 0.018f, 0.012f }, rnd( i + d * 7 ) > 0.3f ? Green : Amber );
                if ( ( i + d * 5 + (int)v ) % 7 != 0 ) drone( x, y + 0.38f, -0.34f, rnd( i + d * 9 + 20 ) > 0.3f );
            }
        box( metal, Dark, place( 0.0f, 2.62f, -0.38f ), 3.4f, 0.03f, 0.78f );
        soft( enamel, Slate, place( 1.7f, 0.3f, 1.25f ), 0.6f, 0.3f, 0.42f, 0.05f );
        drone( 1.7f, 1.2f, 1.25f, true );
        sparks( 1.7f, 0.92f, 1.33f, 14, 0.6f );
        light( -1.5f, 2.2f, 1.3f, "green", 1.6f, 5.0f );
        for ( float x : { -2.9f, -1.7f, -0.6f, 0.6f, 1.7f, 2.9f } ) block( x, -0.38f, 0.85f );
        block( 1.7f, 1.25f, 0.62f );
    }
    else if ( name == "ycoils" )
    {
        // Two of the gate's coils upright in their cradles: a copper winding as high as two people, frost on its lines.
        for ( float x : { -2.05f, 2.05f } )
        {
            const float r = 1.24f, y = 1.62f;
            for ( float z : { -0.32f, 0.0f, 0.32f } )
                hoop( metal, z == 0.0f ? Copper : Color{ 176, 96, 52, 255 }, x, y, z, r, 0.0f, 2.0f * PI, 0.21f );
            for ( int i = 0; i < 10; ++i )
            {
                const float a = i * PI / 5.0f + 0.2f;
                soft( enamel, i % 5 ? Grey : Signal,
                      by( place( x + r * cosf( a ), y + r * sinf( a ), 0.0f ), 0.0f, 0.0f, 0.0f, a ), 0.27f, 0.09f,
                      0.6f, 0.03f );
            }
            soft( metal, Dark, place( x, 0.2f, 0.0f ), 1.35f, 0.2f, 0.72f, 0.05f );
            for ( float s : { -1.0f, 1.0f } )
                box( enamel, Yellow, by( place( x + s * 0.95f, 0.62f, 0.0f ), 0.0f, 0.0f, 0.0f, s * 0.7f ), 0.1f, 0.42f,
                     0.66f );
            hoop( enamel, Pale, x, y, 0.68f, 0.72f, 0.4f, 5.6f, 0.05f );
            glow( x, y - 0.02f, 0.4f, { 0.1f, 0.1f, 0.02f }, Coil );
            for ( float s : { -0.7f, 0.7f } ) block( x + s, 0.0f, 0.85f );
        }
        pipe( cloth, Slate,
              { { -0.9f, 0.9f, 0.6f }, { -0.3f, 0.12f, 0.9f }, { 0.4f, 0.12f, 0.9f }, { 1.0f, 0.9f, 0.6f } }, 0.08f );
        soft( enamel, Blue, place( 0.0f, 0.62f, -0.5f ), 0.42f, 0.62f, 0.4f, 0.08f );
        gauge( 0.0f, 0.9f, -0.1f, 0.18f, 0.5f, true );
        block( 0.0f, -0.4f, 0.6f );
        light( 0.0f, 2.2f, 1.6f, "cold", 4.4f, 6.5f );
    }
    else if ( name == "yring" )
    {
        // The gate itself: twenty metres of a ring of two hundred kilometres, too long to see it bend. To the left its
        // plates are on and its coils under power, to the right one still sees into it.
        const float y = 0.9f, z = -6.2f, half = 9.6f;
        for ( float sy : { -1.0f, 1.0f } )
            for ( float sz : { -1.0f, 1.0f } )
                box( enamel, Oxide, place( 0.0f, y + sy * 1.7f, z + sz * 1.7f ), half, 0.17f, 0.17f );
        for ( int i = 0; i < 11; ++i )
        {
            const float x = -half + 0.5f + i * 1.86f;
            const bool  plated = x < 0.6f;
            for ( float s : { -1.0f, 1.0f } )
            {
                box( enamel, plated ? Grey : Oxide, place( x, y, z + s * 1.7f ), 0.13f, 1.8f, 0.2f );
                box( enamel, plated ? Grey : Oxide, place( x, y + s * 1.7f, z ), 0.13f, 0.2f, 1.8f );
            }
            if ( !plated )
                box( metal, Iron, by( place( x + 0.9f, y, z + 1.7f ), 0.0f, 0.0f, 0.0f, i % 2 ? 0.96f : -0.96f ), 1.9f,
                     0.06f, 0.05f );
            if ( plated && x + 1.86f < 2.0f )
            {
                box( enamel, i % 3 == 1 ? Pale : Grey, place( x + 0.93f, y, z + 1.86f ), 0.86f, 1.52f, 0.05f );
                box( enamel, i % 3 == 2 ? Pale : Grey, place( x + 0.93f, y + 1.86f, z ), 0.86f, 0.05f, 1.52f );
                box( metal, Dark, place( x + 0.93f, y + 0.2f, z + 1.92f ), 0.5f, 0.36f, 0.02f );
                glow( x + 0.93f, y + 0.2f, z + 1.95f, { 0.44f, 0.05f, 0.012f }, Coil );
                glow( x + 0.93f, y + 1.93f, z + 0.6f, { 0.44f, 0.012f, 0.05f }, Coil );
            }
        }
        // The winding inside, seen where there are no plates.
        for ( int i = 0; i < 8; ++i )
        {
            metal.m_color = i % 2 ? Copper : Color{ 150, 84, 48, 255 };
            metal.cylinder( lieX( 1.6f + i * 0.98f, y, z ), 1.05f - 0.02f * i, 0.8f, 26 );
        }
        rod( metal, Dark, 5.6f, y, z, 0.8f, 8.0f, 22 );
        // Scaffold, drones at work, the bridge from the platform.
        truss( enamel, Yellow, { 1.8f, y + 2.5f, z + 2.3f }, { 9.4f, y + 2.5f, z + 2.3f }, 0.2f, 0.035f );
        for ( float x : { 2.4f, 5.4f, 8.8f } )
            truss( enamel, Yellow, { x, -1.6f, z + 2.3f }, { x, y + 2.4f, z + 2.3f }, 0.16f, 0.03f );
        drone( 3.9f, y + 1.1f, z + 2.4f, true );
        drone( 7.0f, y + 0.4f, z + 2.5f, true );
        sparks( 3.9f, y + 0.86f, z + 1.95f, 22, 1.2f );
        sparks( 7.0f, y + 0.2f, z + 1.95f, 22, 1.2f );
        for ( float x : { -4.6f, 4.6f } )
        {
            soft( enamel, Yellow, place( x, 0.4f, 0.5f ), 0.5f, 0.4f, 0.4f, 0.06f );
            truss( enamel, Yellow, { x, 0.6f, 0.2f }, { x, 0.8f, z + 2.0f }, 0.24f, 0.045f );
            block( x, 0.5f, 0.62f );
        }
        light( -5.5f, y + 2.6f, z + 3.4f, "cold", 7.0f, 8.0f );
        light( 0.0f, y + 2.6f, z + 3.6f, "cold", 5.0f, 8.0f );
        light( 6.0f, y + 3.0f, z + 3.4f, "amber", 5.0f, 8.0f );
    }
    else if ( name == "ycontrol" )
    {
        // The control stand: the ring on the wall, half of it closed, three desks before it.
        soft( metal, Dark, place( 0.0f, 1.85f, 0.12f ), 2.5f, 1.0f, 0.1f, 0.05f );
        show( "tor16", place( 0.0f, 1.85f, 0.12f ), 0.0f, 2.36f, 0.88f, 0.115f, false );
        for ( float s : { -1.0f, 1.0f } )
        {
            soft( metal, Dark, place( s * 3.2f, 1.7f, 0.12f ), 0.66f, 0.86f, 0.08f, 0.04f );
            show( board( v + ( s > 0 ? 1 : 3 ) ), place( s * 3.2f, 1.7f, 0.12f ), 0.0f, 0.58f, 0.44f, 0.09f, false );
            for ( int i = 0; i < 6; ++i )
                glow( s * 3.2f - 0.4f + i * 0.16f, 1.06f, 0.215f, { 0.04f, 0.04f, 0.01f },
                      rnd( i + (int)s * 9 + 30 ) > 0.4f ? Green : Amber );
        }
        for ( int i = -1; i <= 1; ++i )
        {
            desk( i * 2.1f, 1.15f, 0.0f, 0.85f, v + i + 1, 2 );
            block( i * 2.1f - 0.4f, 1.15f, 0.5f );
            block( i * 2.1f + 0.4f, 1.15f, 0.5f );
        }
        light( 0.0f, 2.2f, 1.6f, "cold", 4.4f, 6.5f );
        for ( float x : { -3.2f, 3.2f } ) block( x, 0.1f, 0.6f );
    }
    else if ( name == "yheadpiece" )
    {
        // Where the ring is to close: two jaws of the frame reach for one another, the lock between them; four of its
        // coils burn, the rest are dark. (Beyond the edge; on the platform only the feet of its braces.)
        const float y = 0.4f, z = -5.4f;
        for ( float s : { -1.0f, 1.0f } )
        {
            box( enamel, Grey, place( s * 7.0f, y, z ), 3.4f, 1.9f, 1.9f );
            for ( int i = 0; i < 4; ++i )
            {
                box( enamel, i % 2 ? Pale : Slate, place( s * ( 4.4f + i * 1.7f ), y, z ), 0.16f, 2.05f, 2.05f );
                glow( s * ( 5.2f + i * 1.7f ), y + 0.6f, z + 1.92f, { 0.5f, 0.09f, 0.02f },
                      i < 2 ? Coil : Vector4{ 0.12f, 0.2f, 0.3f, 0.0f } );
                glow( s * ( 5.2f + i * 1.7f ), y + 1.92f, z + 0.7f, { 0.5f, 0.02f, 0.09f },
                      i < 2 ? Coil : Vector4{ 0.12f, 0.2f, 0.3f, 0.0f } );
            }
            // A jaw: three fingers.
            for ( int k = -1; k <= 1; ++k )
            {
                const Matrix m = by( place( s * 2.9f, y + k * 1.15f, z ), 0.0f, 0.0f, 0.0f, -s * k * 0.26f );
                soft( enamel, k ? Oxide : Signal, m, 0.95f, 0.32f, 1.2f, 0.1f );
                soft( metal, Steel, by( m, -s * 1.05f, 0.0f, 0.0f ), 0.2f, 0.2f, 0.8f, 0.06f );
            }
            truss( enamel, Yellow, { s * 5.6f, 0.5f, 0.4f }, { s * 5.6f, 0.9f, z + 1.9f }, 0.26f, 0.05f );
            soft( enamel, Yellow, place( s * 5.6f, 0.42f, 0.7f ), 0.62f, 0.42f, 0.5f, 0.06f );
            block( s * 5.6f, 0.7f, 0.75f );
            truss( metal, Steel, { s * 8.6f, -2.4f, z + 2.4f }, { s * 8.6f, 4.6f, z + 2.4f }, 0.24f, 0.04f );
            glow( s * 8.6f, 4.8f, z + 2.4f, { 0.08f, 0.1f, 0.08f }, Red );
            light( s * 5.4f, 3.2f, z + 3.6f, "cold", 8.0f, 9.0f );
        }
        // The key that has not been set.
        for ( int i = 0; i < 3; ++i )
            hoop( metal, i == 1 ? Copper : Steel, 0.0f, y, z - 0.5f + i * 0.5f, 1.25f, 0.0f, 2.0f * PI, 0.16f );
        ball( enamel, Slate, 0.0f, y, z, { 0.62f, 0.62f, 0.62f } );
        glow( 0.0f, y, z + 0.62f, { 0.2f, 0.2f, 0.03f }, { 6.0f, 1.0f, 0.4f, 0.0f } );
        light( 0.0f, 1.8f, z + 2.4f, "red", 5.0f, 7.0f );
        soft( enamel, Slate, place( 0.0f, 0.55f, 0.6f ), 1.4f, 0.55f, 0.36f, 0.05f );
        show( "tor16", MatrixMultiply( MatrixRotateX( 0.0f ), place( 0.0f, 0.62f, 0.6f ) ), 0.0f, 1.2f, 0.4f, 0.37f,
              false );
        for ( float x : { -1.0f, 0.0f, 1.0f } ) block( x, 0.6f, 0.5f );
    }
    else
        return false;
    return true;
}

}   // namespace spaceopera
