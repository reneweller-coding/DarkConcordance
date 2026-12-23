/**
 * @file LevelTesh.cpp
 * @brief   What the object of Tesh is known by (sets/tesh.txt): the salvage crew's air dome, sample crates and cutting
 *          rig; the halls' strange forms (a pendulum between two mouths, a field of leaning ribs, a hollow sphere with a
 *          smaller one in it, a stair of two-metre steps, a well of light upside down); the cut-open wall, the conveyor
 *          and the foreman's desk; the counting wall, the cradle and the listening funnel.
 * @details Built with a piece's frame (LevelPieces.h). What the crew brought is yellow and patched; what was there before
 *          is smooth, black, cold, lit only by its own thin lines.
 * @author  Rene Weller
 */
#include "LevelPieces.h"

namespace spaceopera
{

bool Level::PieceFrame::tesh( const std::string &name, unsigned v )
{
    const Color   Void = { 36, 32, 52, 255 }, Deep = { 74, 70, 110, 255 }, Steel2 = { 110, 130, 170, 255 },
                  Hazard = { 214, 166, 58, 255 }, Orange2 = { 224, 110, 42, 255 }, Pale = { 206, 208, 214, 255 };
    const Vector4 Teal = { 0.9f, 5.0f, 4.4f, 0.0f }, Violet = { 3.0f, 1.8f, 6.0f, 0.0f },
                  White = { 6.0f, 6.2f, 6.8f, 0.0f }, Warm = { 6.0f, 3.4f, 1.2f, 0.0f },
                  Cut = { 9.0f, 2.6f, 0.4f, 0.0f };
    // (The small things give a third of the light: the one large thing of a hall is the brightest.)
    const Vector4 Teal3 = { 0.3f, 1.65f, 1.47f, 0.0f }, Violet3 = { 1.0f, 0.6f, 2.0f, 0.0f };
    MeshBuilder  &metal = m_kit.m_metal, &enamel = m_kit.m_enamel, &cloth = m_kit.m_cloth;
    m_painted = true;

    // A thin line of light along a path: what the object is lit by.
    auto vein = [&]( const std::vector<Vector3> &path, Vector4 k, float r, int per )
    {
        for ( size_t i = 0; i + 1 < path.size(); ++i )
            for ( int s = 0; s <= per; ++s )
            {
                const float t = (float)s / per;
                glow( path[i].x + ( path[i + 1].x - path[i].x ) * t, path[i].y + ( path[i + 1].y - path[i].y ) * t,
                      path[i].z + ( path[i + 1].z - path[i].z ) * t, { r, r, r }, k );
            }
    };
    // A smooth black body.
    auto black = [&]( float x, float y, float z, float hx, float hy, float hz, float round )
    { soft( enamel, Void, place( x, y, z ), hx, hy, hz, round ); };
    // A salvage crew's lamp on a tripod.
    auto work = [&]( float x, float z, float high )
    {
        for ( int i = 0; i < 3; ++i )
            pipe( metal, Iron,
                  { { x + 0.45f * cosf( i * 2.094f ), 0.0f, z + 0.45f * sinf( i * 2.094f ) }, { x, high * 0.55f, z } },
                  0.028f );
        cyl( metal, Steel, x, high * 0.5f, z, 0.035f, high * 0.5f, 8 );
        soft( enamel, Hazard, place( x, high + 0.12f, z + 0.04f, 0.0f, 0.3f ), 0.34f, 0.17f, 0.1f, 0.04f );
        glow( x, high + 0.08f, z + 0.17f, { 0.26f, 0.1f, 0.02f }, White );
    };
    // A heater of the crew: an orange drum with glowing slots.
    auto heater = [&]( float x, float z )
    {
        cyl( enamel, Orange2, x, 0.0f, z, 0.34f, 0.9f, 18 );
        cyl( metal, Dark, x, 0.9f, z, 0.4f, 0.07f, 18 );
        for ( int i = -1; i <= 1; ++i ) glow( x + i * 0.14f, 0.45f, z + 0.345f, { 0.035f, 0.2f, 0.012f }, Warm );
    };

    if ( name == "tsdome" )
    {
        const Mark from = mark();
        // The crew's air dome: ribbed yellow-white fabric over a ring, its round lock, hoses to a compressor.
        cyl( metal, Iron, 0.0f, 0.0f, 0.0f, 2.2f, 0.2f, 34 );
        lathe( enamel, Pale, 0.0f, 0.2f, 0.0f,
               { { 2.05f, 0.0f }, { 1.98f, 0.55f }, { 1.6f, 1.25f }, { 0.95f, 1.75f }, { 0.0f, 1.95f } }, 34 );
        for ( int i = 0; i < 8; ++i )
        {
            const float          a = i * PI / 4.0f + PI / 8.0f;
            std::vector<Vector3> rib;
            const float          pts[5][2] = {
                { 2.09f, 0.2f }, { 2.02f, 0.75f }, { 1.64f, 1.45f }, { 0.97f, 1.96f }, { 0.1f, 2.16f }
            };
            for ( const auto &p : pts ) rib.push_back( { p[0] * cosf( a ), p[1], p[0] * sinf( a ) } );
            pipe( metal, Hazard, rib, 0.05f );
        }
        soft( enamel, Hazard, place( 0.0f, 0.85f, 1.9f ), 0.72f, 0.75f, 0.38f, 0.2f );
        drum( metal, Dark, 0.0f, 0.85f, 2.3f, 0.55f, 0.06f, 0.0f, 24 );
        wheel( Orange2, 0.0f, 0.85f, 2.42f, 0.3f );
        glow( 0.0f, 1.68f, 2.3f, { 0.2f, 0.05f, 0.012f }, Warm );
        for ( float a : { 0.6f, 2.5f } )
        {
            drum( metal, Dark, 1.93f * cosf( a ), 0.95f, 1.93f * sinf( a ), 0.24f, 0.1f, -a + PI * 0.5f, 18 );
            glow( 2.0f * cosf( a ), 0.95f, 2.0f * sinf( a ), { 0.11f, 0.11f, 0.02f }, Warm );
        }
        soft( enamel, Orange2, place( -2.8f, 0.5f, 0.8f ), 0.5f, 0.5f, 0.42f, 0.08f );
        pipe( cloth, Black, { { -2.8f, 0.9f, 0.8f }, { -2.4f, 1.3f, 0.4f }, { -1.7f, 0.9f, 0.2f } }, 0.11f );
        work( 2.9f, 1.3f, 2.6f );
        light( 0.0f, 1.6f, 3.0f, "amber", 4.6f, 5.4f );
        light( 2.6f, 2.8f, 1.6f, "cold", 5.0f, 6.0f );
        light( -2.6f, 2.0f, 1.2f, "amber", 3.0f, 4.4f );
        block( 0.0f, 0.0f, 2.2f );
        block( -2.8f, 0.8f, 0.6f );
        grow( from, 1.35f );   // (it has to fill its field)
    }
    else if ( name == "tscrates" )
    {
        // Samples: a rack of sealed yellow cases with black chunks of the object in the open ones, a weighing plate.
        for ( float x : { -2.4f, 0.0f, 2.4f } ) box( metal, Steel, place( x, 1.1f, -0.55f ), 0.05f, 1.1f, 0.05f );
        for ( int r = 0; r < 3; ++r )
        {
            box( metal, Iron, place( 0.0f, 0.35f + r * 0.75f, -0.35f ), 2.45f, 0.03f, 0.42f );
            for ( int i = 0; i < 6; ++i )
            {
                if ( rnd( r * 6 + i ) > 0.86f ) continue;
                const float x = -2.0f + i * 0.8f, y = 0.66f + r * 0.75f;
                soft( enamel, ( i + r ) % 4 == 1 ? Orange2 : Hazard, place( x, y, -0.35f ), 0.33f, 0.27f, 0.36f,
                      0.04f );
                box( enamel, Pale, place( x, y, 0.02f ), 0.16f, 0.09f, 0.006f );
                box( metal, Black, place( x - 0.04f, y, 0.03f ), 0.08f, 0.012f, 0.002f );
                glow( x + 0.22f, y + 0.18f, 0.02f, { 0.025f, 0.025f, 0.012f }, ( i + r ) % 5 ? Warm : Teal );
            }
        }
        soft( metal, Dark, place( -1.0f, 0.1f, 1.2f ), 1.1f, 0.1f, 0.75f, 0.03f );
        black( -1.2f, 0.55f, 1.2f, 0.45f, 0.35f, 0.4f, 0.12f );
        vein( { { -1.6f, 0.92f, 1.2f }, { -0.8f, 0.92f, 1.2f } }, Violet, 0.022f, 8 );
        soft( metal, Dark, place( 1.0f, 0.7f, 1.2f ), 0.1f, 0.7f, 0.1f, 0.02f );
        soft( enamel, Hazard, place( 1.0f, 1.5f, 1.2f, 0.0f, -0.3f ), 0.36f, 0.24f, 0.05f, 0.02f );
        show( "tsweight", place( 1.0f, 1.5f, 1.2f, 0.0f, -0.3f ), 0.0f, 0.3f, 0.19f, 0.056f, false );
        heater( 2.8f, 0.9f );
        work( -2.9f, 0.9f, 2.5f );
        light( -0.6f, 2.8f, 1.6f, "cold", 4.6f, 5.6f );
        light( 2.8f, 1.2f, 1.6f, "amber", 3.4f, 4.4f );
        for ( int i = 0; i < 5; ++i ) block( -2.0f + i * 1.0f, -0.35f, 0.55f );
        block( -1.0f, 1.2f, 0.8f );
        block( 2.8f, 0.9f, 0.4f );
    }
    else if ( name == "tsrig" )
    {
        const Mark from = mark();
        // The cutting rig: a yellow frame on skids, the laser head on its arm, the gas bottles, a cable drum.
        for ( float z : { -0.9f, 0.9f } ) soft( metal, Dark, place( 0.0f, 0.12f, z ), 2.2f, 0.12f, 0.16f, 0.04f );
        for ( float x : { -1.7f, 1.7f } )
            for ( float z : { -0.9f, 0.9f } ) box( enamel, Hazard, place( x, 1.45f, z ), 0.09f, 1.35f, 0.09f );
        for ( float z : { -0.9f, 0.9f } ) girder( enamel, Hazard, 0.0f, 2.85f, z, 1.8f, 0.11f, 0.1f );
        for ( float x : { -1.7f, 0.2f, 1.7f } ) box( metal, Steel, place( x, 2.85f, 0.0f ), 0.07f, 0.07f, 0.9f );
        soft( enamel, Orange2, place( 0.2f, 2.45f, 0.0f ), 0.34f, 0.3f, 0.34f, 0.06f );
        pipe( metal, Steel, { { 0.2f, 2.2f, 0.0f }, { 0.55f, 1.7f, 0.1f }, { 0.4f, 1.25f, 0.2f } }, 0.09f );
        cyl( metal, Dark, 0.4f, 0.95f, 0.2f, 0.17f, 0.34f, 14 );
        column( 0.4f, 0.55f, 0.2f, 0.028f, 0.4f, Cut );
        glow( 0.4f, 0.16f, 0.2f, { 0.2f, 0.03f, 0.2f }, Cut );
        black( 0.55f, 0.16f, 0.2f, 0.8f, 0.14f, 0.55f, 0.06f );
        for ( int i = 0; i < 3; ++i )
        {
            cyl( enamel, i == 1 ? Orange2 : Steel2, -2.6f, 0.0f, -0.6f + i * 0.5f, 0.21f, 1.3f, 14 );
            cyl( metal, Steel, -2.6f, 1.3f, -0.6f + i * 0.5f, 0.07f, 0.12f, 8 );
        }
        drum( metal, Dark, 2.75f, 0.62f, 0.0f, 0.6f, 0.7f, PI * 0.5f, 26 );
        for ( float s : { -0.4f, 0.4f } ) drum( enamel, Hazard, 2.75f + s, 0.62f, 0.0f, 0.68f, 0.05f, PI * 0.5f, 26 );
        pipe( cloth, Black,
              { { 2.75f, 1.2f, 0.0f }, { 2.0f, 3.1f, 0.0f }, { 0.4f, 3.0f, 0.0f }, { 0.25f, 2.7f, 0.0f } }, 0.06f );
        for ( int i = 0; i < 9; ++i )
            glow( 0.4f + 0.6f * cosf( i * 2.4f ) * rnd( i ), 0.3f + 0.4f * rnd( i + 9 ),
                  0.2f + 0.5f * sinf( i * 2.4f ) * rnd( i ), { 0.02f, 0.02f, 0.02f }, Cut );
        work( 2.0f, 1.8f, 2.4f );
        light( 0.4f, 0.9f, 0.9f, "fire", 6.0f, 4.6f, 0.3f );
        light( -1.6f, 3.2f, 1.6f, "cold", 4.4f, 5.6f );
        light( 2.2f, 2.6f, 2.0f, "amber", 3.4f, 4.8f );
        for ( float x : { -1.4f, 0.0f, 1.4f } ) block( x, 0.0f, 1.1f );
        block( -2.6f, 0.0f, 0.65f );
        block( 2.75f, 0.0f, 0.65f );
        grow( from, 1.3f );   // (it has to fill its field)
    }
    else if ( name == "tspendulum" )
    {
        // Two mouths facing one another, rings within rings, and between them a weight on a long arm, stopped halfway.
        for ( float s : { -1.0f, 1.0f } )
        {
            black( s * 3.4f, 0.3f, 0.0f, 0.7f, 0.3f, 1.3f, 0.2f );
            for ( int k = 0; k < 4; ++k )
            {
                const float          r = 1.55f - k * 0.27f, x = s * ( 3.0f + k * 0.24f );
                std::vector<Vector3> ring;
                for ( int i = 0; i <= 28; ++i )
                {
                    const float a = i * PI / 14.0f;
                    ring.push_back( { x, 1.7f + r * sinf( a ), r * cosf( a ) } );
                }
                pipe( enamel, k % 2 ? Deep : Void, ring, 0.2f - k * 0.02f );
            }
            vein( { { s * 3.75f, 1.7f, -0.2f }, { s * 3.75f, 1.7f, 0.2f } }, Teal, 0.16f, 3 );
            lathe( enamel, Void, s * 3.7f, 1.7f, 0.0f,
                   { { 0.0f, -0.4f }, { 0.5f, -0.2f }, { 0.55f, 0.2f }, { 0.0f, 0.4f } }, 18 );
            light( s * 2.6f, 1.7f, 0.9f, "accent", 3.0f, 4.6f );
            block( s * 3.3f, 0.0f, 1.15f );
        }
        // The pivot high up, the arm and the weight.
        black( 0.0f, 4.7f, -0.4f, 0.4f, 0.24f, 0.5f, 0.18f );
        pipe( enamel, Deep, { { 0.0f, 4.6f, -0.3f }, { 1.05f, 1.5f, 0.1f } }, 0.11f );
        lathe( enamel, Void, 1.15f, 0.55f, 0.1f,
               { { 0.0f, 0.0f }, { 0.55f, 0.3f }, { 0.8f, 0.85f }, { 0.55f, 1.3f }, { 0.0f, 1.45f } }, 30 );
        arc( enamel, Steel2, 1.15f, 1.4f, 0.1f, 0.81f, 0.0f, 2.0f * PI, 0.035f );
        vein( { { 0.0f, 4.45f, -0.25f }, { 1.02f, 1.7f, 0.12f } }, Violet, 0.04f, 20 );
        // The track it would swing along, scored into the floor.
        for ( int i = 0; i < 25; ++i )
            glow( -2.5f + i * 0.21f, 0.015f, 0.1f, { 0.06f, 0.008f, 0.012f + 0.02f * ( i % 2 ) }, Teal );
        light( 1.15f, 2.4f, 1.4f, "key", 5.0f, 5.6f );
        light( -1.2f, 2.2f, 1.2f, "key", 3.6f, 5.0f );
        block( 1.1f, 0.1f, 0.85f );
    }
    else if ( name == "tsribs" )
    {
        // A field of ribs, all leaning the same way, each a little taller than the one before.
        for ( int row = 0; row < 3; ++row )
            for ( int i = 0; i < 7; ++i )
            {
                const float          x = -3.0f + i * 0.95f + 0.3f * row, z = -1.5f + row * 1.5f, h = 1.0f + i * 0.34f;
                std::vector<Vector3> rib;
                for ( int k = 0; k <= 7; ++k )
                {
                    const float t = k / 7.0f;
                    rib.push_back( { x + 1.15f * t * t * ( h / 3.0f ), h * sinf( t * PI * 0.5f ), z } );
                }
                pipe( enamel, ( i + row ) % 3 ? Void : Deep, rib, 0.17f );
                vein( { { rib[6].x, rib[6].y + 0.18f, z }, { rib[7].x, rib[7].y + 0.16f, z } }, i % 2 ? Teal : Violet,
                      0.05f, 2 );
                block( x + 0.2f, z, 0.3f );
            }
        for ( int i = 0; i < 9; ++i ) glow( -3.4f + i * 0.85f, 0.015f, 0.75f, { 0.25f, 0.008f, 0.025f }, Violet );
        for ( float x : { -2.5f, 0.0f, 2.5f } ) light( x, 2.6f, 1.6f, "accent", 3.4f, 5.0f );
        light( 0.0f, 3.6f, -0.8f, "key", 4.0f, 6.0f );
    }
    else if ( name == "tssphere" )
    {
        // A hollow sphere of black bands, a smaller one floating at its middle, touching nothing.
        const float cy = 2.35f, r = 2.0f;
        for ( int m = 0; m < 6; ++m )
        {
            const float          a = m * PI / 6.0f;
            std::vector<Vector3> ring;
            for ( int i = 0; i <= 36; ++i )
            {
                const float t = i * PI / 18.0f;
                ring.push_back( { r * cosf( t ) * cosf( a ), cy + r * sinf( t ), r * cosf( t ) * sinf( a ) } );
            }
            pipe( enamel, m % 2 ? Deep : Void, ring, 0.085f );
        }
        for ( float h : { -1.2f, 0.0f, 1.2f } )
            arc( enamel, Void, 0.0f, cy + h, 0.0f, sqrtf( r * r - h * h ), 0.0f, 2.0f * PI, 0.09f );
        ball( enamel, Steel2, 0.0f, cy, 0.0f, { 0.62f, 0.62f, 0.62f }, 0.0f, 16 );
        std::vector<Vector3> eq;
        for ( int i = 0; i <= 24; ++i )
            eq.push_back( { 0.66f * cosf( i * PI / 12.0f ), cy, 0.66f * sinf( i * PI / 12.0f ) } );
        vein( eq, Teal, 0.04f, 2 );
        lathe( enamel, Void, 0.0f, 0.0f, 0.0f, { { 1.5f, 0.0f }, { 1.3f, 0.2f }, { 0.55f, 0.3f }, { 0.0f, 0.22f } },
               36 );
        std::vector<Vector3> floor;
        for ( int i = 0; i <= 30; ++i )
            floor.push_back( { 1.75f * cosf( i * PI / 15.0f ), 0.02f, 1.75f * sinf( i * PI / 15.0f ) } );
        vein( floor, Violet, 0.022f, 1 );
        light( 0.0f, 2.4f, 0.0f, "accent", 6.0f, 5.0f );
        light( -2.4f, 3.0f, 2.0f, "key", 3.6f, 5.4f );
        light( 2.4f, 3.0f, 2.0f, "key", 3.6f, 5.4f );
        block( 0.0f, 0.0f, 1.8f );
    }
    else if ( name == "tsstair" )
    {
        // A stair whose steps are as high as a person and a half; it goes up to nothing.
        for ( int i = 0; i < 3; ++i )
        {
            const float h = 1.7f * ( i + 1 ), z = 0.9f - i * 1.15f;
            black( 0.0f, h * 0.5f, z, 2.6f - i * 0.12f, h * 0.5f, 0.56f, 0.12f );
            vein( { { -2.45f + i * 0.12f, h + 0.01f, z + 0.55f }, { 2.45f - i * 0.12f, h + 0.01f, z + 0.55f } },
                  i == 1 ? Violet : Teal, 0.035f, 36 );
        }
        // What might be the marks of a foot, if it had five toes and one were a metre long.
        for ( int i = 0; i < 5; ++i )
            glow( -0.9f + i * 0.45f, 0.015f, 2.1f + 0.14f * fabsf( i - 2.0f ),
                  { 0.08f, 0.008f, 0.22f - 0.03f * ( i % 2 ) }, Violet );
        for ( float x : { -2.8f, 2.8f } )
        {
            black( x, 0.4f, 1.1f, 0.14f, 0.4f, 0.14f, 0.06f );
            glow( x, 0.86f, 1.1f, { 0.09f, 0.06f, 0.09f }, Teal );
            light( x, 1.4f, 2.2f, "key", 4.0f, 5.0f );
        }
        light( 0.0f, 3.6f, 2.4f, "accent", 5.0f, 6.5f );
        for ( float x : { -1.8f, 0.0f, 1.8f } )
        {
            block( x, 0.7f, 0.9f );
            block( x, -0.9f, 0.9f );
        }
    }
    else if ( name == "tswell" )
    {
        // A well of light, upside down: a flat dish in the floor, drops of light rising, a black collar hanging high
        // that takes them in.
        lathe( enamel, Void, 0.0f, 0.0f, 0.0f,
               { { 2.0f, 0.0f }, { 1.9f, 0.3f }, { 1.45f, 0.34f }, { 1.3f, 0.1f }, { 0.0f, 0.06f } }, 40 );
        std::vector<Vector3> lip;
        for ( int i = 0; i <= 32; ++i )
            lip.push_back( { 1.66f * cosf( i * PI / 16.0f ), 0.35f, 1.66f * sinf( i * PI / 16.0f ) } );
        vein( lip, Teal, 0.03f, 2 );
        for ( int k = 0; k < 3; ++k )
            column( 0.0f, 0.09f + k * 0.012f, 0.0f, 1.1f - k * 0.38f, 0.012f, k == 2 ? White : Violet );
        for ( int i = 0; i < 46; ++i )
        {
            const float t = rnd( i ), a = rnd( i + 60 ) * 2.0f * PI, d = ( 1.1f - 0.8f * t ) * rnd( i + 120 );
            const float s = 0.025f + 0.04f * ( 1.0f - t );
            glow( d * cosf( a ), 0.3f + 3.5f * t, d * sinf( a ), { s, s * ( 1.0f + 3.0f * t ), s },
                  i % 4 ? Violet : Teal );
        }
        for ( int k = 0; k < 2; ++k )
            arc( enamel, k ? Deep : Void, 0.0f, 4.1f + k * 0.34f, 0.0f, 1.0f + k * 0.36f, 0.0f, 2.0f * PI, 0.2f );
        for ( int i = 0; i < 3; ++i )
        {
            const float a = PI * 1.2f + i * PI * 0.3f;
            pipe( enamel, Void,
                  { { 2.6f * cosf( a ), 0.0f, 2.6f * sinf( a ) },
                    { 2.3f * cosf( a ), 3.0f, 2.3f * sinf( a ) },
                    { 1.35f * cosf( a ), 4.4f, 1.35f * sinf( a ) } },
                  0.16f );
            block( 2.6f * cosf( a ), 2.6f * sinf( a ), 0.3f );
        }
        light( 0.0f, 0.9f, 0.0f, "accent", 6.0f, 5.0f, 0.06f );
        light( 0.0f, 3.6f, 0.4f, "key", 5.0f, 5.6f );
        light( 0.0f, 2.0f, 3.0f, "key", 2.6f, 5.0f );
        block( 0.0f, 0.0f, 1.9f );
    }
    else if ( name == "tscut" )
    {
        // The wall the crew has opened: a slab of the object with a square bite out of it, its edges still glowing, the
        // pieces on skids, the scaffold in front.
        black( -2.55f, 1.6f, -0.2f, 1.45f, 1.6f, 0.45f, 0.08f );
        black( 2.55f, 1.6f, -0.2f, 1.45f, 1.6f, 0.45f, 0.08f );
        black( 0.0f, 3.0f, -0.2f, 1.12f, 0.3f, 0.45f, 0.06f );
        box( enamel, Deep, place( 0.0f, 1.35f, -0.55f ), 1.1f, 1.35f, 0.04f );
        for ( int i = 0; i < 4; ++i )
            vein( { { -0.9f, 0.4f + i * 0.6f, -0.48f }, { 0.9f, 0.6f + i * 0.5f, -0.48f } }, Violet, 0.022f, 14 );
        for ( float s : { -1.08f, 1.08f } ) vein( { { s, 0.05f, 0.27f }, { s, 2.68f, 0.27f } }, Cut, 0.045f, 26 );
        vein( { { -1.08f, 2.68f, 0.27f }, { 1.08f, 2.68f, 0.27f } }, Cut, 0.045f, 20 );
        for ( float x : { -2.4f, -1.4f, 1.4f, 2.4f } )
            box( metal, Steel, place( x, 1.5f, 0.85f ), 0.045f, 1.5f, 0.045f );
        for ( float y : { 1.35f, 2.55f } )
            for ( float s : { -1.9f, 1.9f } )
            {
                box( metal, Iron, place( s, y, 0.6f ), 0.6f, 0.03f, 0.36f );
                rod( enamel, Hazard, s, y + 0.55f, 0.93f, 0.025f, 1.1f, 6 );
            }
        for ( int i = 0; i < 2; ++i )
        {
            const float x = -0.75f + i * 1.6f;
            soft( metal, Dark, place( x, 0.1f, 1.7f, 0.1f * i ), 0.65f, 0.1f, 0.55f, 0.03f );
            black( x, 0.6f, 1.7f, 0.52f, 0.4f, 0.45f, 0.05f );
            box( enamel, Hazard, place( x, 1.02f, 1.7f ), 0.06f, 0.012f, 0.47f );
            glow( x, 0.55f, 2.17f, { 0.46f, 0.012f, 0.012f }, Violet );
            block( x, 1.7f, 0.65f );
        }
        work( -3.2f, 1.8f, 2.6f );
        work( 3.2f, 1.8f, 2.6f );
        heater( 2.4f, 1.5f );
        light( 0.0f, 1.6f, 1.0f, "fire", 4.6f, 4.6f, 0.15f );
        light( -2.6f, 2.8f, 2.4f, "cold", 4.4f, 5.6f );
        light( 2.6f, 2.8f, 2.4f, "cold", 4.4f, 5.6f );
        for ( float x : { -3.3f, -2.2f, -1.2f, 1.2f, 2.2f, 3.3f } ) block( x, 0.0f, 0.75f );
        block( 2.4f, 1.5f, 0.4f );
    }
    else if ( name == "tsconveyor" )
    {
        const Mark from = mark();
        // The crew's belt carrying black chunks to the lock, its motor, the press that stamps a weight on each.
        for ( float x : { -3.0f, -1.0f, 1.0f, 3.0f } )
        {
            for ( float z : { -0.4f, 0.4f } ) box( metal, Iron, place( x, 0.3f, z ), 0.06f, 0.3f, 0.06f );
            block( x, 0.0f, 0.7f );
        }
        soft( metal, Dark, place( 0.0f, 0.66f, 0.0f ), 3.4f, 0.08f, 0.55f, 0.03f );
        for ( int i = 0; i < 20; ++i )
            box( metal, Black, place( -3.2f + i * 0.34f, 0.755f, 0.0f ), 0.11f, 0.008f, 0.48f );
        for ( float z : { -0.6f, 0.6f } ) box( enamel, Hazard, place( 0.0f, 0.78f, z ), 3.4f, 0.09f, 0.04f );
        for ( float x : { -3.4f, 3.4f } ) rod( metal, Steel, x, 0.66f, 0.0f, 0.18f, 0.16f, 16 );
        for ( int i = 0; i < 5; ++i )
        {
            const float x = -2.6f + i * 1.3f, s = 0.22f + 0.1f * rnd( i );
            black( x, 0.76f + s, 0.03f * ( i % 3 ), s + 0.05f, s, s, 0.06f );
            vein( { { x - s * 0.7f, 0.77f + 2.0f * s, 0.0f }, { x + s * 0.7f, 0.77f + 2.0f * s, 0.0f } },
                  i % 2 ? Violet : Teal, 0.018f, 6 );
        }
        for ( float z : { -0.85f, 0.85f } ) box( enamel, Orange2, place( 1.9f, 1.2f, z ), 0.14f, 1.2f, 0.1f );
        soft( enamel, Orange2, place( 1.9f, 2.45f, 0.0f ), 0.3f, 0.18f, 1.0f, 0.05f );
        cyl( metal, Steel, 1.9f, 1.75f, 0.0f, 0.1f, 0.55f, 10 );
        soft( metal, Dark, place( 1.9f, 1.65f, 0.0f ), 0.28f, 0.1f, 0.34f, 0.03f );
        soft( enamel, Hazard, place( -3.9f, 0.55f, 0.0f ), 0.42f, 0.55f, 0.55f, 0.1f );
        gauge( -3.9f, 0.7f, 0.57f, 0.2f, 0.4f, true );
        work( 3.5f, -1.3f, 2.5f );
        light( -1.6f, 2.6f, 1.4f, "amber", 4.4f, 5.4f );
        light( 2.2f, 2.6f, 1.6f, "cold", 4.4f, 5.4f );
        block( -3.9f, 0.0f, 0.55f );
        grow( from, 1.2f );   // (it has to fill its field)
    }
    else if ( name == "tsdesk" )
    {
        const Mark from = mark();
        // The foreman's desk: a plank of steel on two cases, screens, the weight tally board, a heater, a generator.
        for ( float x : { -1.3f, 1.3f } ) soft( enamel, Hazard, place( x, 0.45f, 0.5f ), 0.4f, 0.45f, 0.5f, 0.05f );
        soft( metal, Steel, place( 0.0f, 0.95f, 0.5f ), 1.85f, 0.045f, 0.65f, 0.02f );
        for ( int i = 0; i < 3; ++i )
        {
            const float x = -1.1f + i * 1.1f, spin = ( 1 - i ) * 0.35f;
            soft( metal, Dark, place( x, 1.4f, 0.25f, spin ), 0.48f, 0.34f, 0.05f, 0.02f );
            show( i == 1 ? "tsweight" : "cams", place( x, 1.4f, 0.25f, spin ), 0.0f, 0.43f, 0.29f, 0.056f, false );
        }
        for ( int i = 0; i < 4; ++i )
            box( enamel, Pale, place( -0.7f + i * 0.45f, 1.005f, 0.75f, 0.2f * ( i - 2 ) ), 0.14f, 0.006f, 0.19f );
        someone( cloth, Orange2, { 206, 164, 134, 255 }, 0.2f, 0.45f, 1.35f, PI, true );
        cyl( metal, Iron, 0.2f, 0.0f, 1.35f, 0.24f, 0.45f, 14 );
        soft( enamel, Steel2, place( -2.9f, 0.55f, 0.4f ), 0.62f, 0.55f, 0.5f, 0.08f );
        for ( int i = 0; i < 6; ++i )
            box( metal, Black, place( -3.3f + i * 0.16f, 0.6f, 0.91f ), 0.04f, 0.32f, 0.006f );
        glow( -2.9f, 1.13f, 0.6f, { 0.07f, 0.03f, 0.07f }, Teal );
        pipe( cloth, Black, { { -2.9f, 0.5f, -0.1f }, { -1.6f, 0.05f, -0.2f }, { 0.0f, 0.4f, 0.1f } }, 0.06f );
        heater( 2.5f, 0.6f );
        work( 2.7f, -0.6f, 2.7f );
        light( 0.0f, 2.6f, 1.4f, "amber", 5.0f, 5.4f );
        light( -2.8f, 2.2f, 1.6f, "cold", 3.4f, 4.6f );
        for ( float x : { -1.2f, 0.0f, 1.2f } ) block( x, 0.5f, 0.7f );
        block( 0.2f, 1.35f, 0.3f );
        block( -2.9f, 0.4f, 0.65f );
        block( 2.5f, 0.6f, 0.4f );
        grow( from, 1.3f );   // (it has to fill its field)
    }
    else if ( name == "tscounting" )
    {
        // The counting wall: hundreds of small hollows in rows, lit up to a point and no further.
        black( 0.0f, 1.8f, 0.0f, 4.2f, 1.8f, 0.3f, 0.12f );
        const int upto = 90 + (int)( 40.0f * rnd( 1 ) );
        for ( int c = 0; c < 24; ++c )
            for ( int r = 0; r < 9; ++r )
            {
                const float x = -3.9f + c * 0.34f, y = 0.35f + r * 0.35f;
                const int   n = c * 9 + r;
                drum( enamel, Deep, x, y, 0.31f, 0.13f, 0.03f, 0.0f, 10 );
                if ( n < upto )
                    glow( x, y, 0.335f, { 0.055f, 0.055f, 0.012f }, c % 6 == 5 ? Violet : Teal );
                else if ( n == upto )
                    glow( x, y, 0.34f, { 0.1f, 0.1f, 0.016f }, White );
            }
        for ( int i = 0; i < 20; ++i )
            glow( -3.8f + i * 0.4f, 0.015f, 1.2f, { 0.035f, 0.008f, 0.14f + 0.1f * ( i % 5 == 4 ) }, Violet );
        for ( float x : { -2.8f, 0.0f, 2.8f } ) light( x, 2.0f, 1.6f, "accent", 3.6f, 4.8f );
        for ( int i = 0; i < 8; ++i ) block( -3.7f + i * 1.06f, 0.0f, 0.6f );
    }
    else if ( name == "tscradle" )
    {
        const Mark from = mark();
        // The cradle: a long curved trough on three feet, shaped for something with a heavy head and no limbs.
        for ( int i = 0; i < 15; ++i )
        {
            const float t = ( i - 7 ) / 7.0f, x = t * 2.7f, w = 0.55f + 0.75f * ( 1.0f - fabsf( t + 0.35f ) * 0.7f ),
                        y = 0.95f + 0.55f * t * t;
            std::vector<Vector3> rib;
            for ( int k = 0; k <= 10; ++k )
            {
                const float a = PI + k * PI / 10.0f;
                rib.push_back( { x, y + w * 0.75f + w * 0.75f * sinf( a ), w * cosf( a ) } );
            }
            pipe( enamel, i % 3 ? Void : Deep, rib, 0.13f );
            if ( i % 2 == 0 )
                vein( { { x, y + 0.14f, -0.15f }, { x, y + 0.14f, 0.15f } }, i < 7 ? Teal : Violet, 0.05f, 4 );
        }
        for ( float s : { -0.9f, 0.9f } )
        {
            std::vector<Vector3> rim;
            for ( int i = 0; i < 15; ++i )
            {
                const float t = ( i - 7 ) / 7.0f, w = 0.55f + 0.75f * ( 1.0f - fabsf( t + 0.35f ) * 0.7f );
                rim.push_back( { t * 2.7f, 0.95f + 0.55f * t * t + w * 0.75f, s > 0 ? w : -w } );
            }
            pipe( enamel, Steel2, rim, 0.075f );
        }
        for ( float x : { -1.9f, 0.4f, 2.1f } )
        {
            lathe( enamel, Void, x, 0.0f, 0.0f, { { 0.5f, 0.0f }, { 0.22f, 0.2f }, { 0.15f, 0.95f }, { 0.3f, 1.15f } },
                   18 );
            block( x, 0.0f, 0.95f );
        }
        light( -1.2f, 2.4f, 0.0f, "accent", 5.0f, 4.6f );
        light( 1.6f, 2.6f, 1.6f, "key", 4.0f, 5.0f );
        light( -2.0f, 3.0f, 2.0f, "key", 3.0f, 5.0f );
        grow( from, 1.35f );   // (it has to fill its field)
    }
    else if ( name == "tsfunnel" )
    {
        // The listening funnel: a horn as wide as the hall is high, turned into the room, rings going down into it.
        const float cy = 2.0f;
        for ( int k = 0; k < 8; ++k )
        {
            const float          r = 2.0f - k * 0.21f, z = 1.0f - k * 0.3f - 0.02f * k * k;
            std::vector<Vector3> ring;
            for ( int i = 0; i <= 36; ++i )
            {
                const float a = i * PI / 18.0f;
                ring.push_back( { r * cosf( a ), cy + r * sinf( a ) * 0.92f, z } );
            }
            pipe( enamel, k % 2 ? Deep : Void, ring, 0.19f - k * 0.012f );
            if ( k % 2 == 1 ) vein( ring, k > 4 ? Violet : Teal, 0.022f, 1 );
        }
        ball( enamel, Steel2, 0.0f, cy, -1.6f, { 0.22f, 0.22f, 0.22f } );
        glow( 0.0f, cy, -1.36f, { 0.11f, 0.11f, 0.02f }, White );
        black( 0.0f, 0.12f, -0.2f, 1.6f, 0.12f, 1.2f, 0.06f );
        for ( int i = 1; i < 4; ++i )
        {
            std::vector<Vector3> wave;
            for ( int s = 0; s <= 14; ++s )
            {
                const float a = PI * 0.18f + s * PI * 0.64f / 14.0f;
                wave.push_back( { ( 1.0f + i * 0.75f ) * cosf( a ), 0.02f, 0.4f + ( 0.6f + i * 0.6f ) * sinf( a ) } );
            }
            vein( wave, Violet, 0.02f, 2 );
        }
        light( 0.0f, 2.0f, 0.2f, "accent", 5.0f, 4.6f );
        light( -2.8f, 2.4f, 2.2f, "key", 3.6f, 5.2f );
        light( 2.8f, 2.4f, 2.2f, "key", 3.6f, 5.2f );
        for ( float x : { -1.5f, 0.0f, 1.5f } ) block( x, 0.2f, 0.85f );
    }
    else if ( name == "tsshards" )
    {
        // Three thin leaves of the black stuff, leaning the same way.
        for ( int i = 0; i < 3; ++i )
        {
            const float x = -0.7f + i * 0.7f, h = 0.9f + 0.45f * i;
            soft( enamel, i == 1 ? Deep : Void, place( x, h * 0.9f, 0.0f, 0.3f, -0.0f ), 0.1f, h, 0.42f, 0.09f );
            vein( { { x + 0.11f, 0.15f, 0.2f }, { x + 0.11f, 1.7f * h, 0.1f } }, i % 2 ? Violet3 : Teal3, 0.022f, 14 );
        }
        block( 0.0f, 0.0f, 0.95f );
    }
    else if ( name == "tsdiscs" )
    {
        // Flat discs let into the floor and standing a hand high, a ring of light in each.
        const float d[3][3] = { { -0.55f, -0.2f, 0.75f }, { 0.65f, 0.25f, 0.55f }, { -0.1f, 0.75f, 0.35f } };
        for ( int i = 0; i < 3; ++i )
        {
            lathe( enamel, Void, d[i][0], 0.0f, d[i][1],
                   { { d[i][2], 0.0f }, { d[i][2] * 0.95f, 0.14f }, { 0.0f, 0.12f } }, 30 );
            std::vector<Vector3> ring;
            for ( int k = 0; k <= 22; ++k )
                ring.push_back( { d[i][0] + d[i][2] * 0.66f * cosf( k * PI / 11.0f ), 0.15f,
                                  d[i][1] + d[i][2] * 0.66f * sinf( k * PI / 11.0f ) } );
            vein( ring, ( i + v ) % 2 ? Violet3 : Teal3, 0.022f, 1 );
        }
    }
    else if ( name == "tsarch" )
    {
        // A low bow out of the floor and into it again.
        arc( enamel, Void, 0.0f, 0.0f, 0.0f, 1.25f, 0.0f, PI, 0.24f );
        std::vector<Vector3> in;
        for ( int k = 0; k <= 20; ++k )
            in.push_back( { 0.98f * cosf( k * PI / 20.0f ), 0.98f * sinf( k * PI / 20.0f ), 0.0f } );
        vein( in, v % 2 ? Teal3 : Violet3, 0.025f, 2 );
        for ( float x : { -1.25f, 1.25f } )
        {
            lathe( enamel, Deep, x, 0.0f, 0.0f, { { 0.42f, 0.0f }, { 0.28f, 0.14f }, { 0.0f, 0.2f } }, 18 );
            block( x, 0.0f, 0.42f );
        }
    }
    else if ( name == "tsbeads" )
    {
        // Black balls in a row, each smaller than the last, none quite touching the floor.
        float x = -1.1f;
        for ( int i = 0; i < 5; ++i )
        {
            const float r = 0.5f - 0.08f * i;
            ball( enamel, i % 2 ? Deep : Void, x, r + 0.22f, 0.0f, { r, r, r }, 0.0f, 14 );
            glow( x, 0.02f, 0.0f, { r * 0.6f, 0.008f, r * 0.6f }, i % 2 ? Violet3 : Teal3 );
            x += r + 0.38f - 0.03f * i;
        }
        block( -0.5f, 0.0f, 0.7f );
        block( 0.7f, 0.0f, 0.5f );
    }
    else if ( name == "tscable" )
    {
        // The crew's cable and a coil of it, a marker flag stuck where someone found something.
        for ( int k = 0; k < 3; ++k ) arc( cloth, Black, -0.5f, 0.06f + k * 0.08f, 0.0f, 0.001f, 0.0f, 0.1f, 0.001f );
        std::vector<Vector3> coil;
        for ( int i = 0; i <= 60; ++i )
            coil.push_back( { -0.5f + ( 0.5f - i * 0.004f ) * cosf( i * 0.42f ), 0.06f + i * 0.004f,
                              ( 0.5f - i * 0.004f ) * sinf( i * 0.42f ) } );
        pipe( cloth, Black, coil, 0.045f );
        pipe( cloth, Black, { { -0.1f, 0.2f, 0.2f }, { 0.5f, 0.05f, 0.55f }, { 1.3f, 0.05f, 0.3f } }, 0.045f );
        cyl( metal, Steel, 0.85f, 0.0f, -0.2f, 0.025f, 1.2f, 6 );
        box( cloth, Orange2, place( 1.07f, 1.05f, -0.2f ), 0.22f, 0.13f, 0.008f );
        block( -0.5f, 0.0f, 0.6f );
    }
    else if ( name == "tscase" )
    {
        // Instrument cases, one open with its screen lit.
        soft( enamel, Hazard, place( -0.55f, 0.24f, 0.0f, 0.3f ), 0.5f, 0.24f, 0.34f, 0.07f );
        soft( enamel, Orange2, place( 0.6f, 0.2f, 0.1f, -0.2f ), 0.45f, 0.2f, 0.32f, 0.07f );
        soft( enamel, Orange2, place( 0.6f, 0.62f, -0.22f, -0.2f, -0.35f ), 0.45f, 0.24f, 0.04f, 0.02f );
        glow( 0.6f, 0.63f, -0.16f, { 0.3f, 0.14f, 0.01f }, Teal );
        box( metal, Dark, place( -0.55f, 0.52f, 0.0f, 0.3f ), 0.2f, 0.035f, 0.05f );
        block( 0.0f, 0.0f, 0.95f );
    }
    else if ( name == "tsnode" )
    {
        // A smooth knob grown out of the floor, one thin ring of light round it.
        const float s = 0.8f + 0.35f * rnd( v );
        lathe( enamel, v % 2 ? Deep : Void, 0.0f, 0.0f, 0.0f,
               { { 0.7f * s, 0.0f },
                 { 0.55f * s, 0.25f * s },
                 { 0.3f * s, 0.7f * s },
                 { 0.36f * s, 1.05f * s },
                 { 0.0f, 1.25f * s } },
               24 );
        std::vector<Vector3> ring;
        for ( int i = 0; i <= 20; ++i )
            ring.push_back( { 0.33f * s * cosf( i * PI / 10.0f ), 0.72f * s, 0.33f * s * sinf( i * PI / 10.0f ) } );
        vein( ring, v % 3 ? Teal3 : Violet3, 0.022f, 2 );
        light( 0.0f, 1.6f * s, 0.4f, "key", 0.9f, 3.6f );
        block( 0.0f, 0.0f, 0.65f * s );
    }
    else if ( name == "tsworklamp" )
    {
        work( 0.0f, 0.0f, 2.6f );
        if ( v % 2 )
            heater( 0.6f, 0.2f );
        else
            soft( enamel, Hazard, place( 0.6f, 0.24f, 0.2f, 0.3f ), 0.3f, 0.24f, 0.24f, 0.05f );
        light( 0.0f, 2.4f, 0.7f, "cold", 4.4f, 5.4f );
        block( 0.2f, 0.0f, 0.75f );
    }
    else
        return false;
    return true;
}

}   // namespace spaceopera
