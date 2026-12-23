/**
 * @file LevelGardens.cpp
 * @brief   What the Dying Gardens are known by (sets/gardens.txt): the ticket gate with its price list of deaths, the
 *          cloakroom for bodies, the sculpted tree, the bandstand, the pond with its bridge, the jump tower, the ring of
 *          blades, the beast's pen, the shooting stand, the statues of the funniest deaths, the body printer, the photo
 *          wall, the carts of used bodies, the cleaning station, the staff's lockers.
 * @details Built with a piece's frame (LevelPieces.h). Everything is merry, clean and wrong: white paint, ribbons,
 *          striped canvas, and under the cloths what nobody wants to see.
 * @author  Rene Weller
 */
#include "LevelPieces.h"

namespace spaceopera
{

bool Level::PieceFrame::gardens( const std::string &name, unsigned v )
{
    const Color   Snow = { 236, 232, 224, 255 }, Rose = { 226, 88, 140, 255 }, Leaf = { 82, 136, 66, 255 },
                  Moss = { 58, 100, 54, 255 }, Gravel = { 167, 138, 98, 255 }, Sun = { 240, 196, 72, 255 },
                  Sky = { 108, 180, 206, 255 }, Plum = { 110, 74, 120, 255 }, Bark = { 104, 76, 58, 255 },
                  Blood = { 150, 32, 40, 255 }, Skin = { 214, 168, 138, 255 }, Night = { 40, 44, 58, 255 };
    const Vector4 Warm = { 5.6f, 4.0f, 2.0f, 0.0f }, White = { 5.8f, 5.8f, 6.0f, 0.0f },
                  Pink = { 4.6f, 1.2f, 2.4f, 0.0f }, Water = { 0.14f, 0.7f, 0.9f, 0.0f },
                  Print = { 0.6f, 3.2f, 4.0f, 0.0f };
    MeshBuilder  &metal = m_kit.m_metal, &enamel = m_kit.m_enamel, &cloth = m_kit.m_cloth;
    m_painted = true;

    // A string of lamps between two points, sagging.
    auto festoon = [&]( Vector3 a, Vector3 b, int n )
    {
        std::vector<Vector3> path;
        for ( int i = 0; i <= n; ++i )
        {
            const float t = (float)i / n;
            path.push_back( { a.x + ( b.x - a.x ) * t, a.y + ( b.y - a.y ) * t - 0.35f * sinf( PI * t ),
                              a.z + ( b.z - a.z ) * t } );
        }
        pipe( metal, Night, path, 0.012f );
        for ( int i = 1; i < n; ++i )
            glow( path[i].x, path[i].y - 0.09f, path[i].z, { 0.06f, 0.07f, 0.06f }, i % 3 == 0 ? Pink : Warm );
    };
    // A garden lamp: a slim post with a paper globe.
    auto lantern = [&]( float x, float z, float high )
    {
        cyl( enamel, Snow, x, 0.0f, z, 0.07f, high, 10 );
        ball( enamel, Sun, x, high + 0.2f, z, { 0.24f, 0.26f, 0.24f } );
        glow( x, high + 0.2f, z, { 0.15f, 0.15f, 0.15f }, Warm );
    };
    // A bed of flowers.
    auto bed = [&]( float x, float z, float rx, float rz, int n, unsigned salt )
    {
        soft( enamel, Gravel, place( x, 0.07f, z ), rx + 0.12f, 0.07f, rz + 0.12f, 0.05f );
        box( enamel, Moss, place( x, 0.15f, z ), rx, 0.03f, rz );
        for ( int i = 0; i < n; ++i )
        {
            const float px = x + ( rnd( salt + i ) - 0.5f ) * 1.8f * rx,
                        pz = z + ( rnd( salt + i + 57 ) - 0.5f ) * 1.8f * rz;
            ball( cloth, i % 3 == 0 ? Sun : i % 3 == 1 ? Rose : Snow, px, 0.32f, pz, { 0.1f, 0.08f, 0.1f }, 0.3f, 6 );
            ball( cloth, Leaf, px + 0.06f, 0.22f, pz - 0.04f, { 0.14f, 0.09f, 0.14f }, 0.5f, 6 );
        }
    };

    if ( name == "sggate" )
    {
        // The entrance: two striped towers with pennants, an arch six metres wide between them with the park's lit name
        // across it, three turnstiles under it, a paved forecourt with queue rails, a ticket booth to the left and one
        // to the right with the price list of deaths.
        // The forecourt: pale slabs in running bond with thin joints, a pink line inlaid leading through the gate.
        box( enamel, { 150, 144, 136, 255 }, place( 0.0f, 0.008f, 0.95f ), 4.1f, 0.006f, 1.82f );
        for ( int k = 0; k < 4; ++k )
        {
            const float z = -0.42f + k * 0.91f, shift = ( k % 2 ) ? 0.68f : 0.0f;
            for ( float x = -4.08f - shift; x < 4.08f; x += 1.36f )
            {
                const float lo = std::max( x, -4.08f ), hi = std::min( x + 1.34f, 4.08f );
                if ( hi - lo > 0.1f )
                    box( enamel, { 200, 194, 182, 255 }, place( ( lo + hi ) * 0.5f, 0.018f, z ), ( hi - lo ) * 0.5f,
                         0.008f, 0.445f );
            }
        }
        box( enamel, Rose, place( 0.0f, 0.03f, 0.95f ), 0.09f, 0.006f, 1.82f );
        for ( float s : { -1.0f, 1.0f } )
        {
            const float x = s * 3.5f;
            soft( enamel, Snow, place( x, 0.3f, -0.5f ), 0.72f, 0.3f, 0.72f, 0.08f );
            for ( int i = 0; i < 10; ++i )
                cyl( enamel, i % 2 ? Rose : Snow, x, 0.6f + i * 0.42f, -0.5f, 0.55f - i * 0.012f, 0.42f, 22 );
            cyl( enamel, Sun, x, 4.8f, -0.5f, 0.62f, 0.12f, 22 );
            lathe( enamel, Rose, x, 4.92f, -0.5f,
                   { { 0.6f, 0.0f }, { 0.28f, 0.55f }, { 0.05f, 1.15f }, { 0.0f, 1.2f } }, 22 );
            cyl( metal, Steel, x, 6.0f, -0.5f, 0.025f, 0.6f, 6 );
            box( cloth, Sun, place( x + s * 0.28f, 6.45f, -0.5f ), 0.27f, 0.13f, 0.01f );
            for ( float y : { 1.6f, 3.0f, 4.2f } ) glow( x, y, 0.07f, { 0.09f, 0.14f, 0.04f }, Warm );
            block( x, -0.5f, 0.72f );
        }
        for ( int i = 0; i < 25; ++i )
        {
            const float a = PI * ( i + 0.5f ) / 25.0f;
            soft( enamel, i % 2 ? Rose : Snow,
                  by( place( 0.0f, 4.0f, -0.5f ), 3.1f * cosf( a ), 1.3f * sinf( a ), 0.0f,
                      -atan2f( -3.1f * cosf( a ), 1.3f * sinf( a ) ) ),
                  0.24f, 0.2f, 0.24f, 0.05f );
        }
        // The name board across, lit from a row of lamps, leaning a little towards those who come.
        soft( metal, Night, place( 0.0f, 3.9f, -0.3f, 0.0f, -0.3f ), 2.75f, 0.68f, 0.08f, 0.04f );
        show( "sgtitle", place( 0.0f, 3.9f, -0.3f, 0.0f, -0.3f ), 0.0f, 2.55f, 0.6f, 0.095f, false );
        festoon( { -3.0f, 4.9f, -0.5f }, { 3.0f, 4.9f, -0.5f }, 20 );
        // Three turnstiles.
        for ( float x : { -1.6f, 0.0f, 1.6f } )
        {
            soft( enamel, Sky, place( x, 0.5f, 0.2f ), 0.18f, 0.5f, 0.38f, 0.08f );
            glow( x, 1.04f, 0.4f, { 0.08f, 0.025f, 0.08f }, Pink );
            for ( int k = 0; k < 3; ++k )
                pipe( metal, Steel,
                      { { x, 0.82f, 0.2f },
                        { x + 0.6f * cosf( k * 2.094f ), 0.82f + 0.2f * sinf( k * 2.094f ),
                          0.2f + 0.3f * sinf( k * 2.094f ) } },
                      0.04f );
            block( x, 0.2f, 0.3f );
        }
        // Queue rails leading to them.
        for ( float x : { -2.4f, -0.8f, 0.8f, 2.4f } )
        {
            for ( float z : { 0.9f, 1.7f, 2.5f } )
            {
                cyl( metal, Steel, x, 0.0f, z, 0.045f, 0.95f, 8 );
                ball( enamel, Sun, x, 0.98f, z, { 0.08f, 0.08f, 0.08f } );
                block( x, z, 0.14f );
            }
            for ( float y : { 0.55f, 0.9f } ) box( metal, Steel, place( x, y, 1.7f ), 0.025f, 0.025f, 0.8f );
        }
        // The ticket booths, each with its clerk and striped roof.
        for ( float s : { -1.0f, 1.0f } )
        {
            const float x = s * 5.1f;
            soft( enamel, Snow, place( x, 0.6f, 0.3f ), 0.8f, 0.6f, 0.55f, 0.08f );
            soft( enamel, Sky, place( x, 1.22f, 0.6f ), 0.88f, 0.05f, 0.34f, 0.02f );
            someone( cloth, Rose, Skin, x, 0.0f, -0.05f );
            for ( float dx : { -0.74f, 0.74f } ) cyl( metal, Steel, x + dx, 1.2f, -0.2f, 0.045f, 1.45f, 8 );
            for ( int i = 0; i < 8; ++i )
                box( enamel, i % 2 ? Rose : Snow, place( x - 0.81f + i * 0.232f, 2.7f, 0.25f, 0.0f, 0.3f ), 0.116f,
                     0.03f, 0.7f );
            lathe( enamel, Sun, x, 2.9f, -0.1f, { { 0.2f, 0.0f }, { 0.12f, 0.2f }, { 0.0f, 0.34f } }, 14 );
            glow( x, 1.05f, 0.87f, { 0.6f, 0.03f, 0.012f }, Warm );
            block( x, 0.25f, 0.9f );
        }
        // The price list beside the right-hand booth.
        soft( metal, Night, place( 3.7f, 1.3f, 1.3f, -0.45f ), 0.72f, 0.6f, 0.06f, 0.03f );
        show( "sgprices", place( 3.7f, 1.3f, 1.3f, -0.45f ), 0.0f, 0.66f, 0.53f, 0.075f, false );
        cyl( metal, Steel, 3.7f, 0.0f, 1.3f, 0.07f, 0.75f, 8 );
        block( 3.7f, 1.3f, 0.55f );
        light( -5.0f, 2.4f, 1.8f, "soft", 4.4f, 5.0f );
        light( 5.0f, 2.4f, 1.8f, "soft", 4.4f, 5.0f );
        light( 0.0f, 3.0f, 1.4f, "amber", 6.0f, 6.5f );
        light( 0.0f, 5.0f, 0.8f, "soft", 4.0f, 5.0f );
    }
    else if ( name == "sgcloak" )
    {
        // The cloakroom for bodies: a rail of hangers with white body bags, numbered tags, a counter.
        for ( float x : { -2.3f, 2.3f } ) cyl( metal, Steel, x, 0.0f, 0.45f, 0.06f, 2.6f, 10 );
        rod( metal, Steel, 0.0f, 2.55f, 0.45f, 0.05f, 4.7f, 10 );
        soft( metal, Iron, place( 0.0f, 0.06f, 0.45f ), 2.4f, 0.06f, 0.4f, 0.02f );
        for ( int i = 0; i < 7; ++i )
        {
            const float x = -1.95f + i * 0.65f;
            if ( i == (int)( v % 7 ) ) continue;
            pipe( metal, Steel, { { x, 2.55f, 0.45f }, { x, 2.3f, 0.45f } }, 0.012f );
            soft( cloth, i % 3 == 1 ? Sky : Snow, place( x, 1.35f, 0.45f, 0.1f * ( rnd( i ) - 0.5f ) ), 0.26f, 0.82f,
                  0.2f, 0.16f );
            ball( cloth, Snow, x, 2.12f, 0.45f, { 0.16f, 0.2f, 0.16f } );
            box( enamel, Sun, place( x, 1.5f, 0.67f ), 0.08f, 0.1f, 0.008f );
            box( metal, Night, place( x, 1.0f, 0.665f ), 0.008f, 0.3f, 0.006f );
        }
        soft( enamel, Snow, place( 2.95f, 0.55f, 1.0f ), 0.5f, 0.55f, 0.38f, 0.05f );
        soft( enamel, Rose, place( 2.95f, 1.12f, 1.0f ), 0.56f, 0.04f, 0.44f, 0.02f );
        for ( int i = 0; i < 6; ++i )
            box( enamel, Sun, place( 2.7f + 0.1f * i, 1.2f, 0.95f + 0.06f * ( i % 2 ), 0.3f * i ), 0.06f, 0.008f,
                 0.09f );
        light( 0.0f, 3.0f, 1.3f, "soft", 4.4f, 5.4f );
        light( 2.9f, 2.0f, 1.6f, "soft", 3.0f, 4.0f );
        for ( int i = 0; i < 5; ++i ) block( -1.8f + i * 0.9f, 0.45f, 0.5f );
        block( 2.95f, 1.0f, 0.55f );
        light( 0.0f, 0.9f, 1.4f, "accent", 2.2f, 3.4f );
    }
    else if ( name == "sgtree" )
    {
        // The sculpted tree: a twisted white-washed trunk, crowns clipped into perfect spheres, swings from its arms.
        cyl( enamel, Gravel, 0.0f, 0.0f, 0.0f, 1.6f, 0.18f, 34 );
        arc( enamel, Snow, 0.0f, 0.2f, 0.0f, 1.62f, 0.0f, 2.0f * PI, 0.07f );
        pipe( enamel, Bark,
              { { 0.0f, 0.1f, 0.0f }, { 0.15f, 1.0f, 0.05f }, { -0.15f, 2.0f, 0.0f }, { 0.05f, 2.8f, 0.0f } }, 0.26f );
        const float crown[6][4] = { { -1.6f, 3.0f, 0.3f, 0.72f }, { 1.5f, 2.8f, 0.5f, 0.68f },
                                    { 0.1f, 3.8f, -0.2f, 0.95f }, { -0.8f, 3.2f, -1.1f, 0.6f },
                                    { 1.0f, 3.5f, -0.9f, 0.55f }, { 0.4f, 2.5f, 1.4f, 0.5f } };
        for ( int i = 0; i < 6; ++i )
        {
            pipe( enamel, Bark,
                  { { 0.0f, 2.1f + 0.1f * i, 0.0f },
                    { crown[i][0] * 0.6f, crown[i][1] - 0.35f, crown[i][2] * 0.6f },
                    { crown[i][0], crown[i][1], crown[i][2] } },
                  0.09f );
            ball( cloth, i % 3 == 2 ? Rose : Leaf, crown[i][0], crown[i][1], crown[i][2],
                  { crown[i][3], crown[i][3], crown[i][3] }, 0.08f, 14 );
        }
        // A swing: two ropes, a board, somebody on it.
        for ( float s : { -0.3f, 0.3f } )
            pipe( cloth, Snow, { { -1.55f + s, 2.6f, 0.9f }, { -1.55f + s, 0.75f, 1.45f } }, 0.018f );
        soft( enamel, Rose, place( -1.55f, 0.72f, 1.45f ), 0.34f, 0.03f, 0.14f, 0.02f );
        someone( cloth, Sky, Skin, -1.55f, 0.75f, 1.45f, 0.0f, true );
        for ( int i = 0; i < 20; ++i )
            box( enamel, i % 2 ? Rose : Snow,
                 place( 2.3f * cosf( i * 2.4f ) * ( 0.5f + 0.5f * rnd( i ) ), 0.015f,
                        2.3f * sinf( i * 2.4f ) * ( 0.5f + 0.5f * rnd( i ) ), i * 0.9f ),
                 0.05f, 0.004f, 0.035f );
        light( 0.0f, 2.0f, 1.6f, "amber", 4.0f, 5.0f );
        light( -2.0f, 4.0f, 1.0f, "soft", 4.4f, 6.0f );
        block( 0.0f, 0.0f, 0.95f );
        block( -1.55f, 1.45f, 0.4f );
    }
    else if ( name == "sgstand" )
    {
        // The bandstand: an eight-sided platform, slim posts, a pointed striped roof left open in front so one sees in,
        // music stands and a drum.
        cyl( enamel, Snow, 0.0f, 0.0f, 0.0f, 2.05f, 0.34f, 8 );
        cyl( enamel, Gravel, 0.0f, 0.34f, 0.0f, 1.9f, 0.06f, 8 );
        for ( int i = 0; i < 8; ++i )
        {
            const float a = i * PI / 4.0f + PI / 8.0f, x = 1.85f * cosf( a ), z = 1.85f * sinf( a );
            cyl( enamel, Snow, x, 0.4f, z, 0.06f, 2.6f, 8 );
            if ( z < 0.5f ) hoop( metal, Steel, x * 0.95f, 2.85f, z * 0.95f, 0.14f, 0.0f, 2.0f * PI, 0.02f );
        }
        for ( int i = 0; i < 16; ++i )
        {
            const float a = i * PI / 8.0f + PI / 16.0f;
            if ( sinf( a ) > 0.2f ) continue;
            pipe( enamel, i % 2 ? Rose : Snow, { { 1.95f * cosf( a ), 3.0f, 1.95f * sinf( a ) }, { 0.0f, 4.0f, 0.0f } },
                  0.2f );
        }
        arc( enamel, Sun, 0.0f, 3.02f, 0.0f, 1.95f, 0.0f, 2.0f * PI, 0.07f );
        ball( enamel, Sun, 0.0f, 4.15f, 0.0f, { 0.18f, 0.22f, 0.18f } );
        drum( enamel, Rose, -0.85f, 0.78f, 0.0f, 0.38f, 0.45f, 0.0f, 22 );
        drum( enamel, Snow, -0.85f, 0.78f, 0.03f, 0.34f, 0.48f, 0.0f, 22 );
        for ( float x : { 0.0f, 0.8f } )
        {
            cyl( metal, Night, x, 0.4f, 0.5f, 0.025f, 0.9f, 6 );
            box( metal, Night, place( x, 1.34f, 0.5f, 0.0f, -0.5f ), 0.24f, 0.17f, 0.012f );
            box( enamel, Snow, place( x, 1.35f, 0.52f, 0.0f, -0.5f ), 0.18f, 0.12f, 0.004f );
        }
        someone( cloth, Plum, Skin, 0.55f, 0.4f, -0.45f );
        hoop( metal, Sun, 0.85f, 1.35f, -0.2f, 0.22f, 0.0f, 2.0f * PI, 0.06f );
        for ( int i = 0; i < 4; ++i )
        {
            const float a = i * PI * 0.5f + PI / 8.0f;
            festoon( { 1.9f * cosf( a ), 3.0f, 1.9f * sinf( a ) },
                     { 1.9f * cosf( a + PI * 0.5f ), 3.0f, 1.9f * sinf( a + PI * 0.5f ) }, 7 );
        }
        light( 0.0f, 2.2f, 0.6f, "amber", 5.0f, 5.6f );
        light( 0.0f, 3.0f, 2.6f, "soft", 3.6f, 5.4f );
        block( 0.0f, 0.0f, 2.05f );
    }
    else if ( name == "sgpond" )
    {
        // The pond and its arched bridge: white rim, lily pads, a paper boat, ducks.
        for ( int i = 0; i < 28; ++i )
        {
            const float a = i * PI / 14.0f;
            soft( enamel, i % 2 ? Snow : Gravel, place( 3.0f * cosf( a ), 0.14f, 1.9f * sinf( a ), -a ), 0.3f, 0.14f,
                  0.26f, 0.08f );
        }
        for ( int k = 0; k < 7; ++k )
        {
            const float z = -1.6f + k * 0.533f, w = 2.85f * sqrtf( std::max( 0.0f, 1.0f - z * z / 3.4f ) );
            glow( 0.0f, 0.07f, z, { w, 0.015f, 0.27f }, Water );
        }
        for ( int i = 0; i < 9; ++i )
        {
            const float x = -2.2f + 4.4f * rnd( i ), z = -1.2f + 2.4f * rnd( i + 20 );
            if ( fabsf( x ) < 0.9f ) continue;
            cyl( enamel, Leaf, x, 0.1f, z, 0.24f, 0.02f, 12 );
            if ( i % 2 ) ball( enamel, Rose, x, 0.18f, z, { 0.09f, 0.08f, 0.09f } );
        }
        for ( int i = 0; i < 9; ++i )
        {
            const float t = ( i - 4 ) / 4.0f, z = t * 2.35f, y = 0.95f - 0.75f * t * t;
            box( enamel, Sun, place( 0.0f, y, z, 0.0f, t * 0.55f ), 0.6f, 0.04f, 0.29f );
            for ( float s : { -0.6f, 0.6f } ) cyl( enamel, Snow, s, y, z, 0.035f, 0.55f, 6 );
        }
        for ( float s : { -0.6f, 0.6f } )
        {
            std::vector<Vector3> rail;
            for ( int i = 0; i <= 12; ++i )
            {
                const float t = ( i - 6 ) / 6.0f;
                rail.push_back( { s, 1.5f - 0.75f * t * t, t * 2.35f } );
            }
            pipe( enamel, Rose, rail, 0.05f );
        }
        ball( enamel, Sun, 1.6f, 0.2f, 0.5f, { 0.22f, 0.13f, 0.14f } );
        ball( enamel, Sun, 1.76f, 0.36f, 0.5f, { 0.09f, 0.09f, 0.09f } );
        box( enamel, Snow, place( -1.7f, 0.18f, -0.4f, 0.7f ), 0.22f, 0.07f, 0.09f );
        lantern( -3.3f, -1.4f, 2.2f );
        lantern( 3.3f, 1.4f, 2.2f );
        light( -2.0f, 1.0f, 0.5f, "cold", 3.4f, 4.6f );
        light( 2.0f, 1.0f, -0.5f, "cold", 3.4f, 4.6f );
        light( 0.0f, 3.0f, 1.0f, "soft", 4.0f, 6.0f );
        for ( float x : { -2.0f, 0.0f, 2.0f } ) block( x, 0.0f, x == 0.0f ? 1.0f : 1.6f );
    }
    else if ( name == "sgtower" )
    {
        // The jump tower: a tall lattice in white, a ladder, the plank out over a painted target, a flag, someone at the
        // tip about to go.
        for ( float x : { -0.8f, 0.8f } )
            for ( float z : { -1.6f, -0.2f } ) cyl( enamel, Snow, x, 0.0f, z, 0.1f, 4.4f, 10 );
        for ( int k = 0; k < 4; ++k )
        {
            const float y = 0.4f + k * 1.0f;
            for ( float s : { -0.8f, 0.8f } ) pipe( metal, Steel, { { s, y, -1.6f }, { s, y + 1.0f, -0.2f } }, 0.03f );
            pipe( metal, Steel, { { -0.8f, y, -1.6f }, { 0.8f, y + 1.0f, -1.6f } }, 0.03f );
        }
        soft( enamel, Rose, place( 0.0f, 4.45f, -0.9f ), 1.1f, 0.08f, 1.0f, 0.03f );
        soft( enamel, Sun, place( 0.0f, 4.52f, 0.6f ), 0.34f, 0.045f, 1.1f, 0.02f );
        for ( float x : { -1.05f, 1.05f } )
        {
            for ( float z : { -1.8f, -0.9f, 0.0f } ) cyl( metal, Steel, x, 4.5f, z, 0.025f, 0.7f, 6 );
            pipe( metal, Steel, { { x, 5.2f, -1.8f }, { x, 5.2f, 0.0f } }, 0.03f );
        }
        someone( cloth, Sky, Skin, 0.0f, 4.56f, 1.45f );
        for ( float s : { -0.3f, 0.3f } ) cyl( metal, Steel, s, 0.0f, 0.02f, 0.035f, 4.5f, 8 );
        for ( int i = 0; i < 14; ++i ) rod( metal, Steel, 0.0f, 0.3f + i * 0.31f, 0.02f, 0.022f, 0.6f, 8 );
        cyl( metal, Steel, 0.8f, 4.5f, -1.6f, 0.03f, 1.3f, 8 );
        box( cloth, Rose, place( 1.15f, 5.62f, -1.6f ), 0.34f, 0.2f, 0.015f );
        // The target on the ground under the plank.
        const Color ring[4] = { Snow, Blood, Snow, Blood };
        for ( int i = 0; i < 4; ++i )
            cyl( enamel, ring[i], 0.0f, 0.01f + i * 0.008f, 1.7f, 1.25f - i * 0.3f, 0.01f, 30 );
        light( 0.0f, 2.6f, 2.0f, "amber", 5.0f, 6.0f );
        light( -2.2f, 3.0f, -0.6f, "soft", 3.0f, 5.0f );
        block( -0.8f, -0.9f, 0.6f );
        block( 0.8f, -0.9f, 0.6f );
        block( 0.0f, -0.9f, 0.5f );
    }
    else if ( name == "sgblades" )
    {
        // The ring of blades: a round stage, a turning rim of scythes on arms about a gilded hub, a rope round it.
        cyl( metal, Dark, 0.0f, 0.0f, 0.0f, 2.35f, 0.14f, 40 );
        cyl( enamel, Snow, 0.0f, 0.14f, 0.0f, 2.15f, 0.03f, 40 );
        arc( enamel, Blood, 0.0f, 0.19f, 0.0f, 1.5f, 0.0f, 2.0f * PI, 0.05f );
        lathe( enamel, Sun, 0.0f, 0.17f, 0.0f,
               { { 0.55f, 0.0f }, { 0.34f, 0.3f }, { 0.2f, 1.0f }, { 0.34f, 1.15f }, { 0.0f, 1.4f } }, 24 );
        const float turn = 0.3f + 0.4f * ( v % 4 );
        for ( int i = 0; i < 6; ++i )
        {
            const float a = turn + i * PI / 3.0f, c = cosf( a ), s = sinf( a );
            pipe( metal, Steel, { { 0.2f * c, 0.95f, 0.2f * s }, { 1.55f * c, 0.95f, 1.55f * s } }, 0.06f );
            std::vector<Vector3> edge;
            for ( int k = 0; k <= 8; ++k )
            {
                const float t = k / 8.0f, b = a + t * 0.62f, r = 1.55f + 0.55f * sinf( PI * t * 0.8f );
                edge.push_back( { r * cosf( b ), 0.95f - t * 0.06f, r * sinf( b ) } );
            }
            pipe( metal, { 214, 220, 228, 255 }, edge, 0.055f );
            box( enamel, Blood, place( 1.9f * cosf( a + 0.4f ), 0.99f, 1.9f * sinf( a + 0.4f ), -a - 0.4f ), 0.03f,
                 0.012f, 0.2f );
        }
        for ( int i = 0; i < 12; ++i )
        {
            const float a = i * PI / 6.0f, x = 2.6f * cosf( a ), z = 2.6f * sinf( a );
            cyl( enamel, Sun, x, 0.0f, z, 0.05f, 0.85f, 8 );
            ball( enamel, Sun, x, 0.9f, z, { 0.08f, 0.08f, 0.08f } );
            const float a2 = a + PI / 6.0f;
            pipe( cloth, Rose,
                  { { x, 0.8f, z },
                    { 2.55f * cosf( a + PI / 12.0f ), 0.6f, 2.55f * sinf( a + PI / 12.0f ) },
                    { 2.6f * cosf( a2 ), 0.8f, 2.6f * sinf( a2 ) } },
                  0.025f );
        }
        for ( int i = 0; i < 7; ++i )
            box( enamel, Blood,
                 place( 1.9f * ( rnd( i ) - 0.5f ) * 2.0f, 0.185f, 1.5f * ( rnd( i + 9 ) - 0.5f ) * 2.0f,
                        rnd( i + 3 ) * 6.0f ),
                 0.14f, 0.003f, 0.06f );
        light( 0.0f, 3.0f, 0.4f, "red", 4.0f, 5.6f );
        light( 0.0f, 3.2f, 2.6f, "soft", 5.0f, 6.0f );
        block( 0.0f, 0.0f, 2.45f );
    }
    else if ( name == "sgpen" )
    {
        // The beast's pen: a cage of bars with a gilded crown rail, the spiny worm coiled inside, the feeding chute.
        soft( metal, Dark, place( 0.0f, 0.1f, 0.0f ), 2.7f, 0.1f, 1.7f, 0.03f );
        box( enamel, Gravel, place( 0.0f, 0.22f, 0.0f ), 2.55f, 0.03f, 1.55f );
        for ( float s : { -1.0f, 1.0f } )
        {
            for ( int i = 0; i <= 18; ++i )
                cyl( metal, Steel, -2.55f + i * 0.283f, 0.2f, s * 1.55f, 0.028f, s > 0 ? 1.45f : 2.2f, 6 );
            for ( int i = 1; i < 11; ++i ) cyl( metal, Steel, s * 2.55f, 0.2f, -1.55f + i * 0.282f, 0.028f, 1.45f, 6 );
            rod( enamel, Sun, 0.0f, s > 0 ? 1.66f : 2.42f, s * 1.55f, 0.05f, 5.15f, 10 );
            pipe( enamel, Sun, { { s * 2.55f, 1.66f, 1.55f }, { s * 2.55f, 2.42f, -1.55f } }, 0.05f );
            for ( float z : { -1.55f, 1.55f } )
            {
                cyl( enamel, Sun, s * 2.55f, 0.0f, z, 0.09f, z > 0 ? 1.75f : 2.5f, 10 );
                ball( enamel, Rose, s * 2.55f, z > 0 ? 1.85f : 2.6f, z, { 0.14f, 0.14f, 0.14f } );
            }
        }
        // The beast: a thick segmented body in a coil, its spines, its head with two eyes.
        for ( int i = 0; i < 22; ++i )
        {
            const float t = i / 21.0f, a = t * 1.75f * PI, r = 1.25f - 0.55f * t;
            const float x = -0.2f + r * 1.35f * cosf( a ), z = r * 0.85f * sinf( a ), k = 0.2f + 0.2f * t;
            ball( enamel, i % 2 ? Plum : Color{ 140, 66, 100, 255 }, x,
                  0.25f + k + ( i > 18 ? ( i - 18 ) * 0.15f : 0.0f ), z, { k, k, k }, 0.1f, 8 );
            if ( i % 2 == 0 )
                pipe(
                    enamel, Sun,
                    { { x, 0.25f + 1.8f * k, z }, { x + 0.12f * cosf( a ), 0.45f + 2.2f * k, z + 0.12f * sinf( a ) } },
                    0.035f );
            if ( i == 21 )
                for ( float e : { -0.14f, 0.14f } ) glow( x + e, 0.7f + k, z + 0.34f, { 0.06f, 0.05f, 0.04f }, Pink );
        }
        soft( enamel, Sky, place( 3.0f, 1.1f, -0.7f, 0.0f, 0.0f ), 0.34f, 0.5f, 0.34f, 0.05f );
        pipe( metal, Steel, { { 3.0f, 0.65f, -0.7f }, { 2.5f, 0.4f, -0.7f } }, 0.14f );
        cyl( metal, Iron, 3.0f, 0.0f, -0.7f, 0.1f, 0.65f, 8 );
        light( -1.6f, 2.6f, 1.6f, "amber", 4.4f, 5.4f );
        light( 1.6f, 2.6f, 1.6f, "soft", 4.4f, 5.4f );
        light( 0.0f, 0.8f, 0.6f, "red", 2.4f, 3.4f );
        for ( float x : { -1.8f, 0.0f, 1.8f } ) block( x, 0.0f, 1.55f );
    }
    else if ( name == "sgrange" )
    {
        // The shooting stand with living targets: a counter with rifles, a gallery behind where three smiling people in
        // painted rings wait their turn.
        soft( enamel, Snow, place( 0.0f, 0.55f, 1.35f ), 2.8f, 0.5f, 0.24f, 0.06f );
        soft( enamel, Rose, place( 0.0f, 1.1f, 1.38f ), 2.9f, 0.05f, 0.34f, 0.02f );
        for ( int i = 0; i < 4; ++i )
        {
            const float x = -2.1f + i * 1.4f;
            box( metal, Night, place( x, 1.22f, 1.35f, 0.3f ), 0.04f, 0.05f, 0.45f );
            box( enamel, Bark, place( x + 0.13f, 1.2f, 1.72f, 0.3f ), 0.06f, 0.07f, 0.14f );
        }
        soft( enamel, Sky, place( 0.0f, 1.35f, -0.75f ), 2.9f, 1.35f, 0.08f, 0.03f );
        for ( int i = 0; i < 3; ++i )
        {
            const float x = -1.8f + i * 1.8f;
            drum( enamel, Snow, x, 1.45f, -0.62f, 0.78f, 0.03f, 0.0f, 30 );
            drum( enamel, Blood, x, 1.45f, -0.59f, 0.56f, 0.03f, 0.0f, 30 );
            drum( enamel, Snow, x, 1.45f, -0.56f, 0.34f, 0.03f, 0.0f, 30 );
            someone( cloth, i == 1 ? Sun : i == 2 ? Plum : Leaf, Skin, x, 0.12f, -0.3f );
            soft( metal, Dark, place( x, 0.08f, -0.3f ), 0.36f, 0.08f, 0.3f, 0.03f );
            glow( x, 2.55f, -0.55f, { 0.12f, 0.06f, 0.06f }, i == 1 ? Pink : Warm );
        }
        for ( float x : { -2.85f, 2.85f } ) cyl( enamel, Snow, x, 0.0f, 1.45f, 0.06f, 2.9f, 8 );
        for ( int i = 0; i < 15; ++i )
            box( enamel, i % 2 ? Rose : Snow, place( -2.66f + i * 0.38f, 2.96f, -0.75f, 0.0f, 0.3f ), 0.19f, 0.03f,
                 0.35f );
        festoon( { -2.85f, 2.9f, 1.45f }, { 2.85f, 2.9f, 1.45f }, 16 );
        light( -1.5f, 2.6f, 0.8f, "soft", 4.4f, 5.0f );
        light( 1.5f, 2.6f, 0.8f, "soft", 4.4f, 5.0f );
        light( 0.0f, 2.0f, 2.8f, "amber", 2.6f, 5.0f );
        for ( int i = 0; i < 6; ++i ) block( -2.4f + i * 0.96f, 1.35f, 0.5f );
        for ( int i = 0; i < 6; ++i ) block( -2.4f + i * 0.96f, -0.75f, 0.45f );
    }
    else if ( name == "sgstatues" )
    {
        // The funniest deaths in white stone, two and a half metres tall, on plinths to both sides of the way: under
        // the anvil, half in the worm, the diver, the pin cushion, the squashed one, the one who came apart.
        for ( int i = 0; i < 6; ++i )
        {
            const float x = ( i % 2 ) ? 3.0f : -3.0f, z = -2.2f + ( i / 2 ) * 2.3f, y = 0.7f;
            soft( enamel, Snow, place( x, 0.1f, z ), 0.85f, 0.1f, 0.85f, 0.03f );
            soft( enamel, i % 3 == 1 ? Plum : Night, place( x, 0.42f, z ), 0.7f, 0.3f, 0.7f, 0.06f );
            box( enamel, Sun, place( x, 0.45f, z + 0.715f ), 0.38f, 0.1f, 0.012f );
            block( x, z, 0.85f );
            if ( i == 2 )   // the diver, head down into a hoop
            {
                hoop( enamel, Sun, x, y + 0.95f, z, 0.72f, 0.0f, 2.0f * PI, 0.09f );
                pipe( enamel, Snow, { { x, y + 0.55f, z }, { x, y + 1.6f, z } }, 0.23f );
                ball( enamel, Snow, x, y + 0.3f, z, { 0.25f, 0.27f, 0.25f } );
                for ( float s : { -1.0f, 1.0f } )
                {
                    pipe( enamel, Snow, { { x, y + 1.55f, z }, { x + s * 0.55f, y + 2.6f, z } }, 0.12f );
                    pipe( enamel, Snow, { { x, y + 0.8f, z }, { x + s * 0.8f, y + 0.6f, z + 0.2f } }, 0.09f );
                }
                continue;
            }
            const float squash = i == 4 ? 0.62f : 1.0f;
            for ( float s : { -1.0f, 1.0f } )
                pipe( enamel, Snow, { { x + s * 0.3f, y, z }, { x + s * 0.16f, y + 1.1f * squash, z } }, 0.13f );
            pipe( enamel, Snow, { { x, y + 1.05f * squash, z }, { x, y + 1.85f * squash, z } }, 0.27f );
            const float head = i == 5 ? 2.55f : 2.2f * squash;
            ball( enamel, Snow, x + ( i == 5 ? 0.25f : 0.0f ), y + head, z, { 0.25f, 0.28f, 0.25f } );
            for ( float s : { -1.0f, 1.0f } )
            {
                const float up = i == 3 ? -0.5f : 0.45f;
                pipe( enamel, Snow,
                      { { x + s * 0.25f, y + 1.75f * squash, z },
                        { x + s * 0.65f, y + 1.6f * squash, z },
                        { x + s * 0.85f, y + ( 1.6f + up ) * squash, z + 0.15f } },
                      0.085f );
            }
            if ( i == 0 )   // the anvil
            {
                soft( enamel, Night, place( x, y + 2.75f, z, 0.25f, 0.0f ), 0.65f, 0.22f, 0.35f, 0.05f );
                soft( enamel, Night, place( x + 0.75f, y + 2.8f, z - 0.18f, 0.25f ), 0.25f, 0.1f, 0.14f, 0.08f );
                soft( enamel, Night, place( x, y + 2.47f, z, 0.25f ), 0.32f, 0.1f, 0.24f, 0.03f );
            }
            if ( i == 1 )   // the worm that has its legs
                for ( int k = 0; k < 9; ++k )
                {
                    const float a = k * 0.75f, r = 0.55f - k * 0.02f;
                    ball( enamel, Rose, x + r * cosf( a ), y + 0.2f + k * 0.14f, z + r * sinf( a ),
                          { 0.24f, 0.2f, 0.24f }, 0.08f, 9 );
                }
            if ( i == 3 )   // the spears
                for ( int k = 0; k < 7; ++k )
                {
                    const float a = k * 0.9f;
                    pipe( enamel, Sun,
                          { { x, y + 1.2f + 0.1f * k, z },
                            { x + 0.95f * cosf( a ), y + 1.5f + 0.17f * k, z + 0.6f * sinf( a ) } },
                          0.035f );
                }
            if ( i == 4 )   // the weight that came down
            {
                soft( enamel, Plum, place( x, y + 1.85f, z, 0.1f, 0.0f ), 0.75f, 0.32f, 0.6f, 0.1f );
                hoop( enamel, Sun, x, y + 2.25f, z, 0.18f, 0.0f, 2.0f * PI, 0.05f );
            }
            if ( i == 5 )   // the pieces in the air
                for ( int k = 0; k < 8; ++k )
                    ball( enamel, Snow, x + 0.85f * cosf( k * 0.8f ), y + 1.2f + 0.22f * k, z + 0.5f * sinf( k * 1.7f ),
                          { 0.11f, 0.09f, 0.1f }, 0.5f, 6 );
        }
        // Ribbons along the way, a lamp to each statue.
        for ( float x : { -1.85f, 1.85f } )
        {
            for ( int i = 0; i < 4; ++i )
            {
                cyl( enamel, Sun, x, 0.0f, -3.0f + i * 1.9f, 0.05f, 0.85f, 8 );
                ball( enamel, Sun, x, 0.9f, -3.0f + i * 1.9f, { 0.09f, 0.09f, 0.09f } );
                block( x, -3.0f + i * 1.9f, 0.14f );
            }
            for ( int i = 0; i < 3; ++i )
                pipe( cloth, Rose,
                      { { x, 0.8f, -3.0f + i * 1.9f }, { x, 0.55f, -2.05f + i * 1.9f }, { x, 0.8f, -1.1f + i * 1.9f } },
                      0.035f );
        }
        for ( float x : { -2.4f, 2.4f } )
        {
            light( x, 3.6f, -1.4f, "soft", 3.8f, 4.6f );
            light( x, 3.6f, 1.8f, "soft", 3.8f, 4.6f );
        }
        light( 0.0f, 2.0f, 0.0f, "accent", 2.4f, 4.0f );
    }
    else if ( name == "sgprinter" )
    {
        // The body printer: a gantry over a glass bed, a half-printed person rising out of the gel, hoses and drums.
        soft( metal, Dark, place( 0.0f, 0.22f, 0.0f ), 2.2f, 0.22f, 1.25f, 0.05f );
        soft( enamel, Snow, place( 0.0f, 0.55f, 0.0f ), 1.85f, 0.12f, 0.95f, 0.05f );
        glow( 0.0f, 0.69f, 0.0f, { 1.6f, 0.012f, 0.75f }, { 0.1f, 0.6f, 0.85f, 0.0f } );
        // The person: the legs and the trunk there, the head still a wire.
        for ( float s : { -0.17f, 0.17f } )
            pipe( enamel, Skin, { { -1.3f, 0.82f, s }, { -0.3f, 0.82f, s * 0.8f } }, 0.11f );
        soft( enamel, Skin, place( 0.15f, 0.86f, 0.0f ), 0.5f, 0.17f, 0.28f, 0.14f );
        for ( float s : { -0.38f, 0.38f } )
            pipe( enamel, Skin, { { 0.5f, 0.84f, s * 0.7f }, { -0.2f, 0.82f, s } }, 0.065f );
        for ( int k = 0; k < 3; ++k )
            hoop( metal, { 120, 220, 240, 255 }, 0.95f, 0.9f, -0.16f + k * 0.16f, 0.17f - 0.03f * fabsf( k - 1.0f ),
                  0.0f, 2.0f * PI, 0.008f );
        // The gantry and its head, a beam of light down on the neck.
        for ( float s : { -1.3f, 1.3f } ) soft( enamel, Sky, place( 0.7f, 1.35f, s ), 0.14f, 0.95f, 0.14f, 0.05f );
        soft( enamel, Sky, place( 0.7f, 2.34f, 0.0f ), 0.16f, 0.12f, 1.45f, 0.05f );
        soft( metal, Steel, place( 0.7f, 2.08f, 0.15f ), 0.24f, 0.16f, 0.22f, 0.05f );
        cyl( metal, Dark, 0.7f, 1.68f, 0.15f, 0.04f, 0.26f, 8 );
        glow( 0.7f, 1.3f, 0.15f, { 0.012f, 0.4f, 0.012f }, Print );
        for ( int i = 0; i < 2; ++i )
        {
            const float x = -2.85f, z = -0.6f + i * 1.2f;
            cyl( enamel, i ? Rose : Plum, x, 0.0f, z, 0.42f, 1.35f, 20 );
            cyl( metal, Steel, x, 1.35f, z, 0.44f, 0.08f, 20 );
            pipe( cloth, i ? Rose : Plum,
                  { { x, 1.45f, z }, { x + 0.3f, 1.9f, z }, { -1.7f, 1.0f, z * 0.7f }, { -1.5f, 0.75f, z * 0.6f } },
                  0.07f );
            block( x, z, 0.45f );
        }
        soft( metal, Dark, place( 2.85f, 0.9f, 0.3f ), 0.4f, 0.9f, 0.5f, 0.05f );
        show( "sgprinter", place( 2.85f, 1.3f, 0.3f ), 0.0f, 0.34f, 0.26f, 0.51f, false );
        block( 2.85f, 0.3f, 0.55f );
        light( 0.0f, 2.0f, 1.5f, "soft", 4.4f, 5.4f );
        light( -2.6f, 2.0f, 1.2f, "soft", 3.0f, 4.4f );
        for ( float x : { -1.4f, 0.0f, 1.4f } ) block( x, 0.0f, 1.15f );
        light( 0.0f, 0.9f, 1.4f, "accent", 2.2f, 3.4f );
    }
    else if ( name == "sgphotos" )
    {
        // The photo wall: a lit wall of framed smiling faces at the moment of their deaths, a bench in front.
        soft( enamel, Plum, place( 0.0f, 1.7f, 0.1f ), 3.6f, 1.45f, 0.08f, 0.04f );
        for ( int r = 0; r < 3; ++r )
            for ( int i = 0; i < 8; ++i )
            {
                const float x = -3.05f + i * 0.87f, y = 0.85f + r * 0.82f;
                box( enamel, ( i + r ) % 4 == 0 ? Sun : Snow, place( x, y, 0.2f ), 0.36f, 0.34f, 0.015f );
                box( enamel,
                     ( i + 2 * r ) % 3 == 0 ? Sky
                     : ( i + r ) % 3 == 0   ? Rose
                                            : Night,
                     place( x, y, 0.22f ), 0.3f, 0.28f, 0.008f );
                ball( enamel, Skin, x + 0.1f * ( rnd( i + r * 8 ) - 0.5f ), y + 0.04f, 0.245f, { 0.1f, 0.12f, 0.03f } );
                box( enamel, i % 2 ? Sun : Leaf, place( x, y - 0.17f, 0.235f ), 0.16f, 0.09f, 0.006f );
                box( enamel, Night, place( x, y + 0.02f, 0.28f ), 0.04f, 0.008f, 0.004f );
            }
        glow( 0.0f, 3.2f, 0.3f, { 3.4f, 0.035f, 0.06f }, White );
        show( "sgtitle", place( 0.0f, 3.45f, 0.12f ), 0.0f, 1.0f, 0.22f, 0.02f, false );
        soft( enamel, Rose, place( 0.0f, 0.4f, 1.35f ), 1.5f, 0.08f, 0.28f, 0.06f );
        for ( float x : { -1.2f, 1.2f } ) soft( metal, Steel, place( x, 0.17f, 1.35f ), 0.08f, 0.17f, 0.22f, 0.03f );
        light( -2.0f, 2.6f, 1.2f, "soft", 4.4f, 5.0f );
        light( 2.0f, 2.6f, 1.2f, "soft", 4.4f, 5.0f );
        for ( float x : { -1.0f, 0.0f, 1.0f } ) block( x, 1.35f, 0.4f );
        for ( float x : { -2.7f, -0.9f, 0.9f, 2.7f } ) block( x, 0.15f, 0.55f );
        light( 0.0f, 0.9f, 1.4f, "accent", 2.2f, 3.4f );
    }
    else if ( name == "sgcarts" )
    {
        // The carts of used bodies under their cloths, behind the hedges: a train of three, a hand out of one.
        for ( int i = 0; i < 3; ++i )
        {
            const float x = -2.5f + i * 2.5f, z = 0.25f * ( i % 2 ) - 0.1f;
            soft( metal, Steel, place( x, 0.55f, z ), 0.98f, 0.06f, 0.55f, 0.02f );
            for ( float dx : { -0.75f, 0.75f } )
                for ( float dz : { -0.52f, 0.52f } ) drum( metal, Night, x + dx, 0.2f, z + dz, 0.19f, 0.09f, 0.0f, 16 );
            for ( float dx : { -0.92f, 0.92f } )
                for ( float dz : { -0.5f, 0.5f } ) cyl( metal, Iron, x + dx, 0.2f, z + dz, 0.03f, 0.4f, 6 );
            // The body under the cloth: head, chest, legs, feet.
            const Color k = i == 1 ? Color{ 198, 210, 214, 255 } : Snow;
            soft( cloth, k, place( x - 0.1f, 0.73f, z ), 0.7f, 0.13f, 0.38f, 0.12f );
            ball( cloth, k, x - 0.66f, 0.86f, z, { 0.2f, 0.17f, 0.2f } );
            ball( cloth, k, x - 0.2f, 0.84f, z, { 0.34f, 0.2f, 0.32f } );
            for ( float s : { -0.14f, 0.14f } ) ball( cloth, k, x + 0.72f, 0.86f, z + s, { 0.1f, 0.16f, 0.1f } );
            for ( int m = 0; m < 3; ++m )
                box( enamel, Blood, place( x - 0.3f + m * 0.27f, 0.99f, z + 0.1f * ( m - 1 ), m * 1.3f ),
                     0.07f * rnd( i * 3 + m ) + 0.03f, 0.004f, 0.06f );
            box( enamel, Sun, place( x + 0.9f, 0.62f, z + 0.56f ), 0.1f, 0.07f, 0.006f );
            if ( i == 2 ) pipe( enamel, Skin, { { x, 0.72f, z + 0.38f }, { x + 0.05f, 0.45f, z + 0.66f } }, 0.045f );
            if ( i < 2 ) rod( metal, Iron, x + 1.25f, 0.45f, z + 0.12f, 0.03f, 0.55f, 6 );
            block( x, z, 0.9f );
        }
        pipe( metal, Iron, { { -3.5f, 0.55f, -0.1f }, { -4.0f, 1.0f, -0.1f } }, 0.035f );
        light( -1.5f, 2.6f, 1.4f, "cold", 4.4f, 5.4f );
        light( 1.8f, 2.6f, 1.4f, "cold", 3.6f, 5.4f );
    }
    else if ( name == "sgwash" )
    {
        // The cleaning station: a tiled trough, showers on their arm, hoses in coils, brushes, the drain running pink.
        soft( metal, Iron, place( 0.0f, 0.06f, 0.7f ), 2.3f, 0.06f, 1.0f, 0.02f );
        for ( int i = 0; i < 10; ++i )
            box( metal, Night, place( -2.0f + i * 0.45f, 0.125f, 0.7f ), 0.06f, 0.006f, 0.9f );
        glow( 0.4f, 0.14f, 0.9f, { 0.9f, 0.006f, 0.3f }, { 1.1f, 0.18f, 0.35f, 0.0f } );
        soft( enamel, Snow, place( 0.0f, 1.2f, -0.25f ), 2.4f, 1.2f, 0.1f, 0.04f );
        for ( int i = 0; i < 9; ++i )
            box( enamel, Sky, place( -2.1f + i * 0.52f, 1.2f, -0.14f ), 0.008f, 1.1f, 0.003f );
        for ( int k = 0; k < 4; ++k ) box( enamel, Sky, place( 0.0f, 0.4f + k * 0.52f, -0.14f ), 2.3f, 0.008f, 0.003f );
        for ( float x : { -1.2f, 1.2f } )
        {
            pipe( metal, Steel, { { x, 0.3f, -0.08f }, { x, 2.6f, -0.08f }, { x, 2.75f, 0.45f }, { x, 2.55f, 0.65f } },
                  0.045f );
            lathe( metal, Steel, x, 2.42f, 0.65f, { { 0.18f, 0.0f }, { 0.1f, 0.1f }, { 0.0f, 0.13f } }, 16 );
            for ( int i = 0; i < 6; ++i )
                glow( x + 0.1f * cosf( i ), 1.9f - 0.28f * i, 0.65f + 0.1f * sinf( i * 2.0f ),
                      { 0.008f, 0.09f, 0.008f }, Water );
            wheel( Rose, x, 1.25f, 0.06f, 0.18f );
        }
        for ( int i = 0; i < 3; ++i )
            arc( cloth, Rose, 2.55f, 0.06f + i * 0.08f, 0.6f, 0.34f - 0.02f * i, 0.0f, 2.0f * PI, 0.035f );
        pipe( cloth, Rose, { { 2.55f, 0.3f, 0.6f }, { 1.8f, 0.1f, 1.5f }, { 0.6f, 0.3f, 1.3f } }, 0.035f );
        for ( int i = 0; i < 3; ++i )
        {
            cyl( metal, Iron, -2.75f, 0.0f, 0.1f + i * 0.45f, 0.14f, 0.3f, 12 );
            pipe( enamel, Sun, { { -2.75f, 0.3f, 0.1f + i * 0.45f }, { -2.65f, 1.15f, 0.1f + i * 0.45f } }, 0.02f );
        }
        light( 0.0f, 2.8f, 1.7f, "cold", 4.4f, 5.4f );
        light( 0.4f, 0.8f, 1.2f, "red", 1.6f, 2.8f );
        for ( float x : { -1.6f, 0.0f, 1.6f } ) block( x, -0.2f, 0.4f );
        block( 2.55f, 0.6f, 0.4f );
        block( -2.75f, 0.55f, 0.5f );
    }
    else if ( name == "sglockers" )
    {
        // The staff's lockers: tall, pastel, one open with the smock and the big cartoon head inside; a bench.
        const Color k[4] = { Sky, Rose, Sun, Leaf };
        for ( int i = 0; i < 6; ++i )
        {
            const float x = -2.25f + i * 0.9f;
            soft( enamel, k[( i + v ) % 4], place( x, 1.15f, 0.34f ), 0.42f, 1.15f, 0.32f, 0.04f );
            for ( int m = 0; m < 4; ++m )
                box( metal, Night, place( x, 1.95f - m * 0.07f, 0.665f ), 0.26f, 0.012f, 0.004f );
            box( metal, Steel, place( x + 0.28f, 1.15f, 0.68f ), 0.025f, 0.12f, 0.02f );
            box( enamel, Snow, place( x, 1.65f, 0.665f ), 0.16f, 0.07f, 0.004f );
        }
        box( metal, Black, place( 0.45f, 1.1f, 0.665f ), 0.36f, 1.0f, 0.006f );
        soft( cloth, Snow, place( 0.45f, 1.05f, 0.7f ), 0.24f, 0.5f, 0.06f, 0.05f );
        soft( enamel, k[( 3 + v ) % 4], place( 1.0f, 1.15f, 0.92f, 1.3f ), 0.38f, 1.0f, 0.025f, 0.012f );
        // The mascot's head on the bench.
        soft( enamel, Sun, place( 0.0f, 0.42f, 1.55f ), 1.7f, 0.06f, 0.26f, 0.04f );
        for ( float x : { -1.4f, 1.4f } ) soft( metal, Steel, place( x, 0.18f, 1.55f ), 0.07f, 0.18f, 0.22f, 0.03f );
        ball( enamel, Snow, -0.8f, 0.9f, 1.55f, { 0.42f, 0.4f, 0.4f } );
        for ( float e : { -0.16f, 0.16f } ) ball( enamel, Night, -0.8f + e, 1.0f, 1.9f, { 0.06f, 0.09f, 0.04f } );
        for ( float e : { -0.3f, 0.3f } ) ball( enamel, Rose, -0.8f + e, 1.34f, 1.55f, { 0.18f, 0.24f, 0.1f } );
        hoop( enamel, Blood, -0.8f, 0.86f, 1.95f, 0.2f, PI, 2.0f * PI, 0.025f );
        soft( cloth, Plum, place( 0.7f, 0.56f, 1.55f ), 0.3f, 0.1f, 0.2f, 0.07f );
        light( 0.0f, 2.8f, 1.4f, "soft", 4.4f, 5.0f );
        for ( int i = 0; i < 5; ++i ) block( -1.9f + i * 0.95f, 0.35f, 0.5f );
        block( -0.8f, 1.55f, 0.5f );
        block( 0.8f, 1.55f, 0.45f );
    }
    else if ( name == "sgbench" )
    {
        // A white bench under a striped parasol.
        soft( enamel, Snow, place( 0.0f, 0.48f, 0.0f ), 1.0f, 0.06f, 0.32f, 0.02f );
        soft( enamel, Snow, place( 0.0f, 0.92f, -0.32f, 0.0f, -0.15f ), 1.0f, 0.2f, 0.04f, 0.02f );
        for ( float x : { -0.85f, 0.85f } ) box( metal, Steel, place( x, 0.24f, 0.0f ), 0.05f, 0.24f, 0.28f );
        cyl( metal, Steel, 1.25f, 0.0f, -0.2f, 0.045f, 2.2f, 8 );
        for ( int i = 0; i < 10; ++i )
            box( enamel, i % 2 ? Rose : Snow,
                 by( by( place( 1.25f, 2.22f, -0.2f, i * PI / 5.0f ), 0.0f, 0.0f, 0.42f ), 0.0f, 0.0f, 0.0f ), 0.26f,
                 0.025f, 0.42f );
        ball( enamel, Sun, 1.25f, 2.3f, -0.2f, { 0.09f, 0.09f, 0.09f } );
        block( 0.0f, 0.0f, 0.75f );
        block( 1.25f, -0.2f, 0.2f );
    }
    else if ( name == "sgcones" )
    {
        // A queue's posts with their sagging ribbon, and a sign at its head.
        for ( int i = 0; i < 4; ++i )
        {
            const float x = -1.35f + i * 0.9f;
            cyl( enamel, Night, x, 0.0f, 0.0f, 0.2f, 0.08f, 12 );
            cyl( enamel, Sun, x, 0.0f, 0.0f, 0.05f, 0.95f, 8 );
            ball( enamel, Sun, x, 1.0f, 0.0f, { 0.09f, 0.09f, 0.09f } );
            if ( i < 3 )
                pipe( cloth, Rose, { { x, 0.9f, 0.0f }, { x + 0.45f, 0.62f, 0.0f }, { x + 0.9f, 0.9f, 0.0f } },
                      0.035f );
            block( x, 0.0f, 0.2f );
        }
        soft( enamel, Snow, place( 1.35f, 1.35f, 0.02f ), 0.3f, 0.22f, 0.03f, 0.02f );
        box( enamel, Rose, place( 1.35f, 1.35f, 0.055f ), 0.2f, 0.04f, 0.004f );
    }
    else if ( name == "sgcandy" )
    {
        // A sweet cart: a glass case of bright things under a scalloped roof, two wheels.
        soft( enamel, Rose, place( 0.0f, 0.62f, 0.0f ), 0.85f, 0.3f, 0.45f, 0.1f );
        for ( float x : { -0.55f, 0.55f } )
        {
            drum( metal, Night, x, 0.34f, 0.47f, 0.34f, 0.07f, 0.0f, 16 );
            drum( enamel, Sun, x, 0.34f, 0.52f, 0.1f, 0.05f, 0.0f, 10 );
        }
        for ( int i = 0; i < 14; ++i )
            ball( enamel,
                  i % 3 == 0   ? Sun
                  : i % 3 == 1 ? Sky
                               : Snow,
                  -0.66f + ( i % 7 ) * 0.22f, 1.02f, -0.14f + 0.28f * ( i / 7 ), { 0.1f, 0.1f, 0.1f }, 0.1f, 7 );
        for ( float x : { -0.8f, 0.8f } ) cyl( metal, Steel, x, 0.9f, -0.3f, 0.03f, 1.0f, 6 );
        for ( int i = 0; i < 8; ++i )
            box( enamel, i % 2 ? Sky : Snow, place( -0.84f + i * 0.24f, 1.95f, -0.05f, 0.0f, 0.2f ), 0.12f, 0.03f,
                 0.5f );
        glow( 0.0f, 1.86f, 0.2f, { 0.6f, 0.02f, 0.04f }, Warm );
        block( 0.0f, 0.0f, 0.95f );
    }
    else if ( name == "sgsignpost" )
    {
        // A signpost whose arrows point to the ways one can go.
        cyl( metal, Night, 0.0f, 0.0f, 0.0f, 0.26f, 0.1f, 12 );
        cyl( enamel, Snow, 0.0f, 0.0f, 0.0f, 0.08f, 2.3f, 10 );
        ball( enamel, Sun, 0.0f, 2.38f, 0.0f, { 0.12f, 0.12f, 0.12f } );
        for ( int i = 0; i < 4; ++i )
        {
            const float y = 2.1f - i * 0.34f, s = ( ( i + v ) % 2 ) ? 1.0f : -1.0f;
            soft( enamel,
                  i % 3 == 0   ? Rose
                  : i % 3 == 1 ? Sky
                               : Sun,
                  place( s * 0.48f, y, 0.06f, s * 0.15f * i ), 0.46f, 0.12f, 0.03f, 0.02f );
            box( enamel, Night, place( s * 0.45f, y, 0.1f, s * 0.15f * i ), 0.28f, 0.025f, 0.004f );
        }
        block( 0.0f, 0.0f, 0.28f );
    }
    else if ( name == "sgspikes" )
    {
        // A rack of the park's own instruments: an axe, a mallet, a saw, a spear, all freshly painted.
        for ( float x : { -1.1f, 1.1f } ) box( metal, Night, place( x, 0.65f, -0.1f ), 0.06f, 0.65f, 0.2f );
        rod( metal, Steel, 0.0f, 1.2f, -0.1f, 0.05f, 2.3f, 8 );
        for ( int i = 0; i < 4; ++i )
        {
            const float x = -0.75f + i * 0.5f;
            pipe( enamel, i % 2 ? Sun : Sky, { { x, 0.1f, 0.22f }, { x, 1.45f, -0.04f } }, 0.045f );
            if ( i == 0 ) soft( metal, Steel, place( x + 0.14f, 1.38f, -0.03f ), 0.18f, 0.2f, 0.03f, 0.02f );
            if ( i == 1 ) drum( enamel, Rose, x, 1.45f, -0.04f, 0.17f, 0.34f, PI * 0.5f, 14 );
            if ( i == 2 )
                for ( int k = 0; k < 5; ++k )
                    box( metal, Steel, by( place( x, 1.0f + k * 0.13f, 0.14f ), 0.08f, 0.0f, 0.0f, 0.7f ), 0.05f, 0.05f,
                         0.012f );
            if ( i == 3 ) lathe( metal, Steel, x, 1.45f, -0.04f, { { 0.09f, 0.0f }, { 0.0f, 0.36f } }, 8 );
        }
        block( 0.0f, 0.0f, 0.85f );
    }
    else if ( name == "sgurns" )
    {
        // Small columns with ribboned urns: what was kept of the best of them.
        for ( int i = 0; i < 2; ++i )
        {
            const float x = i ? 0.55f : -0.55f, h = i ? 0.75f : 1.0f;
            lathe( enamel, Snow, x, 0.0f, 0.0f, { { 0.3f, 0.0f }, { 0.2f, 0.14f }, { 0.18f, h - 0.1f }, { 0.28f, h } },
                   14 );
            lathe( enamel, ( i + v ) % 2 ? Rose : Plum, x, h, 0.0f,
                   { { 0.1f, 0.0f },
                     { 0.27f, 0.2f },
                     { 0.22f, 0.38f },
                     { 0.09f, 0.46f },
                     { 0.13f, 0.52f },
                     { 0.0f, 0.55f } },
                   16 );
            hoop( enamel, Sun, x, h + 0.22f, 0.0f, 0.001f, 0.0f, 0.1f, 0.001f );
            arc( enamel, Sun, x, h + 0.22f, 0.0f, 0.27f, 0.0f, 2.0f * PI, 0.025f );
        }
        block( 0.0f, 0.0f, 0.85f );
    }
    else if ( name == "sgbuckets" )
    {
        // Mop, buckets, a coiled hose: what is left to be wiped.
        for ( int i = 0; i < 2; ++i )
        {
            const float x = -0.55f + i * 0.6f, z = 0.25f * i;
            lathe( enamel, i ? Sun : Sky, x, 0.0f, z,
                   { { 0.0f, 0.0f }, { 0.2f, 0.0f }, { 0.28f, 0.38f }, { 0.25f, 0.38f } }, 16 );
            glow( x, 0.3f, z, { 0.17f, 0.004f, 0.17f }, { 0.5f, 0.06f, 0.08f, 0.0f } );
        }
        pipe( enamel, Snow, { { -0.55f, 0.2f, 0.0f }, { -0.95f, 1.45f, -0.3f } }, 0.035f );
        ball( cloth, Snow, -0.55f, 0.36f, 0.0f, { 0.18f, 0.09f, 0.18f }, 0.7f, 7 );
        for ( int k = 0; k < 3; ++k )
            arc( cloth, Night, 0.75f, 0.06f + k * 0.07f, -0.2f, 0.38f - k * 0.03f, 0.0f, 2.0f * PI, 0.045f );
        block( 0.0f, 0.0f, 0.85f );
    }
    else if ( name == "sgpicnic" )
    {
        // A blanket with a basket, glasses, cake; two sitting on it.
        const Color k = v % 3 == 0 ? Rose : v % 3 == 1 ? Sky : Sun;
        box( cloth, k, place( 0.0f, 0.02f, 0.0f, 0.2f ), 0.9f, 0.012f, 0.7f );
        for ( int i = -2; i <= 2; ++i )
            box( cloth, Snow, place( 0.0f, 0.035f, i * 0.28f, 0.2f ), 0.9f, 0.002f, 0.045f );
        soft( enamel, Bark, place( 0.42f, 0.16f, -0.25f, 0.6f ), 0.22f, 0.14f, 0.16f, 0.05f );
        hoop( enamel, Bark, 0.42f, 0.3f, -0.25f, 0.15f, 0.0f, PI, 0.02f );
        cyl( enamel, Snow, -0.3f, 0.04f, -0.2f, 0.2f, 0.12f, 20 );
        cyl( enamel, Rose, -0.3f, 0.16f, -0.2f, 0.15f, 0.07f, 20 );
        for ( int i = 0; i < 3; ++i ) cyl( enamel, Sky, -0.1f + i * 0.14f, 0.04f, 0.12f * ( i % 2 ), 0.035f, 0.13f, 8 );
        someone( cloth, v % 2 ? Plum : Leaf, Skin, -0.45f, 0.04f, 0.4f, 2.4f, true );
        if ( v % 2 ) someone( cloth, Snow, Skin, 0.55f, 0.04f, 0.3f, -2.2f, true );
        block( 0.0f, 0.0f, 0.95f );
    }
    else if ( name == "sgflowers" )
    {
        bed( 0.0f, 0.0f, 0.85f, 0.55f, 18, v * 13 + 5 );
        lantern( 0.0f, -0.6f, 2.0f );
        light( 0.0f, 2.2f, -0.3f, "amber", 3.0f, 4.0f );
        block( 0.0f, 0.0f, 0.9f );
    }
    else if ( name == "sghedge" )
    {
        // A clipped hedge with ball ends.
        soft( cloth, Moss, place( 0.0f, 0.55f, 0.35f ), 1.55f, 0.55f, 0.3f, 0.14f );
        for ( float x : { -1.62f, 1.62f } ) ball( cloth, Leaf, x, 1.0f, 0.35f, { 0.36f, 0.4f, 0.36f }, 0.1f, 12 );
        for ( int i = 0; i < 8; ++i )
            ball( cloth, i % 2 ? Rose : Snow, -1.3f + i * 0.37f, 0.9f + 0.2f * rnd( i ), 0.65f,
                  { 0.06f, 0.06f, 0.06f } );
        for ( float x : { -1.1f, 0.0f, 1.1f } ) block( x, 0.35f, 0.45f );
    }
    else if ( name == "sgballoons" )
    {
        // A bunch of balloons tied to a weight.
        cyl( metal, Iron, 0.0f, 0.0f, 0.0f, 0.18f, 0.16f, 14 );
        const Color k[4] = { Rose, Sun, Sky, Snow };
        for ( int i = 0; i < 6; ++i )
        {
            const float x = 0.5f * cosf( i * 2.4f ) * ( 0.4f + 0.1f * i ),
                        z = 0.5f * sinf( i * 2.4f ) * ( 0.4f + 0.1f * i ), y = 1.9f + 0.22f * ( i % 3 );
            pipe( cloth, Night, { { 0.0f, 0.15f, 0.0f }, { x, y - 0.26f, z } }, 0.006f );
            ball( enamel, k[( i + v ) % 4], x, y, z, { 0.22f, 0.28f, 0.22f } );
        }
        block( 0.0f, 0.0f, 0.3f );
    }
    else
        return false;
    return true;
}

}   // namespace spaceopera
