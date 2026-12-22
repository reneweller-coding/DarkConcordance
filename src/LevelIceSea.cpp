/**
 * @file LevelIceSea.cpp
 * @brief   What Seren's stations on the glass sea are known by (sets/icesea.txt): the warm lock, the core drill on its
 *          tripod, the office's falling level, the tank with what glows, the pumps and the one that counts, the mouth
 *          that drinks the sea, the hot spring, the emptied hut, the colony run dry, the kegs for the next ship.
 * @details Built with a piece's frame (LevelPieces.h). Out on the floes the pieces stand on clear ice, which holds
 *          under them (Level::m_firm).
 * @author  Rene Weller
 */
#include "LevelPieces.h"

namespace spaceopera
{

bool Level::PieceFrame::iceSea( const std::string &name, unsigned v )
{
    const Color   Pale = { 216, 222, 226, 255 }, Slate = { 62, 72, 82, 255 }, Signal = { 228, 104, 38, 255 },
                  Deep = { 40, 82, 104, 255 }, Frost = { 226, 238, 246, 255 }, Grey = { 126, 134, 142, 255 },
                  Quilt = { 176, 88, 60, 255 }, Moss = { 98, 112, 104, 255 };
    const Vector4 Sea = { 0.25f, 3.6f, 3.0f, 0.0f }, Dim = { 0.05f, 0.7f, 0.6f, 0.0f },
                  Heat = { 6.0f, 1.9f, 0.4f, 0.0f }, Lit = { 4.6f, 3.9f, 2.9f, 0.0f };
    MeshBuilder  &metal = m_kit.m_metal, &enamel = m_kit.m_enamel, &cloth = m_kit.m_cloth, &rock = m_kit.m_rock;
    m_painted = true;

    // Broken ice heaped up.
    auto heap = [&]( float x, float z, float r, int n, unsigned salt )
    {
        for ( int i = 0; i < n; ++i )
        {
            const float a = i * 2.399f + salt, d = r * sqrtf( ( i + 0.5f ) / n );
            ball( enamel, i % 3 ? Frost : Color{ 178, 210, 226, 255 }, x + d * cosf( a ),
                  0.06f + 0.2f * ( 1.0f - d / r ), z + d * sinf( a ),
                  { 0.16f + 0.16f * rnd( i + salt ), 0.1f + 0.12f * rnd( i + salt + 40 ),
                    0.15f + 0.14f * rnd( i + salt + 80 ) },
                  0.6f, 5 );
        }
    };
    // A colony's lobes, alight or not.
    auto lobes = [&]( float x, float y, float z, float size, int n, bool alive )
    {
        for ( int i = 0; i < n; ++i )
        {
            const float   a = i * 2.399f, d = size * sqrtf( ( i + 0.3f ) / n );
            const Vector3 p = { x + d * cosf( a ), y + 0.12f * size * rnd( i + 5 ), z + d * sinf( a ) };
            ball( enamel,
                  alive ? Color{ 40, 130, 122, 255 }
                        : ( i % 3 ? Color{ 112, 116, 112, 255 } : Color{ 88, 94, 92, 255 } ),
                  p.x, p.y, p.z,
                  { size * ( 0.2f + 0.14f * rnd( i ) ), size * 0.12f, size * ( 0.18f + 0.14f * rnd( i + 60 ) ) }, 0.35f,
                  6 );
            if ( alive ) glow( p.x, p.y + size * 0.1f, p.z, { size * 0.05f, size * 0.03f, size * 0.05f }, Sea );
        }
    };

    if ( name == "iwarmlock" )
    {
        // The lock out onto the ice: glowing coils left and right of the door, quilted suits drying before them.
        soft( metal, Dark, place( 0.0f, 1.42f, 0.1f ), 1.35f, 1.42f, 0.16f, 0.06f );
        soft( enamel, Pale, place( 0.0f, 1.24f, 0.24f ), 1.0f, 1.18f, 0.09f, 0.3f );
        glow( 0.0f, 1.7f, 0.335f, { 0.3f, 0.17f, 0.01f }, { 0.35f, 0.7f, 1.0f, 0.0f } );
        wheel( Signal, 0.0f, 1.0f, 0.48f, 0.27f );
        glow( 0.0f, 2.72f, 0.2f, { 0.5f, 0.05f, 0.03f }, Amber );
        for ( float s : { -1.0f, 1.0f } )
        {
            soft( metal, Dark, place( s * 2.65f, 1.25f, 0.09f ), 1.02f, 1.02f, 0.08f, 0.04f );
            for ( int i = 0; i < 7; ++i )
                glow( s * 2.65f, 0.46f + i * 0.26f, 0.2f, { 0.88f, 0.03f, 0.03f }, { 4.4f, 1.2f, 0.25f, 0.0f } );
            rod( metal, Steel, s * 2.65f, 2.36f, 0.72f, 0.03f, 2.2f, 10 );
            for ( int i = 0; i < 2; ++i )
            {
                const float x = s * 2.65f - 0.46f + i * 0.92f;
                soft( cloth, i ? Quilt : Slate, place( x, 1.72f, 0.72f ), 0.26f, 0.42f, 0.14f, 0.1f );
                for ( float a : { -0.34f, 0.34f } )
                    soft( cloth, i ? Quilt : Slate, by( place( x + a, 1.66f, 0.72f ), 0.0f, 0.0f, 0.0f, a * 0.4f ),
                          0.09f, 0.4f, 0.1f, 0.05f );
                for ( float a : { -0.13f, 0.13f } )
                    soft( cloth, i ? Quilt : Slate, place( x + a, 0.94f, 0.72f ), 0.11f, 0.42f, 0.12f, 0.06f );
                for ( float y : { 1.5f, 1.75f, 2.0f } )
                    box( cloth, Pale, place( x, y, 0.865f ), 0.24f, 0.012f, 0.004f );
            }
            light( s * 2.6f, 1.6f, 1.3f, "fire", 4.6f, 5.0f, 0.05f );
            block( s * 2.2f, 0.5f, 0.55f );
            block( s * 3.1f, 0.5f, 0.55f );
        }
        block( 0.0f, 0.0f, 0.6f );
    }
    else if ( name == "icoredrill" )
    {
        // The core drill: a tripod over its hole, the hole alight from below, the cores laid out in their trays.
        for ( int i = 0; i < 3; ++i )
        {
            const float a = i * 2.0f * PI / 3.0f + 0.5f, x = 1.75f * cosf( a ), z = 1.55f * sinf( a );
            pipe( enamel, Signal, { { x, 0.05f, z }, { 0.1f * cosf( a ), 3.5f, 0.1f * sinf( a ) } }, 0.075f );
            cyl( metal, Dark, x, 0.0f, z, 0.27f, 0.07f, 16 );
            block( x, z, 0.32f );
        }
        cyl( metal, Iron, 0.0f, 3.4f, 0.0f, 0.24f, 0.24f, 16 );
        soft( enamel, Slate, place( 0.0f, 2.2f, 0.0f ), 0.3f, 0.42f, 0.27f, 0.07f );
        soft( enamel, Signal, place( 0.0f, 2.28f, 0.29f ), 0.2f, 0.2f, 0.05f, 0.03f );
        pipe( metal, Dark, { { 0.0f, 3.4f, 0.0f }, { 0.0f, 2.6f, 0.0f } }, 0.03f );
        cyl( metal, Steel, 0.0f, 0.1f, 0.0f, 0.13f, 1.72f, 14 );
        for ( int i = 0; i < 9; ++i )
            arc( metal, Iron, 0.0f, 0.2f + i * 0.17f, 0.0f, 0.21f, i * 0.7f, i * 0.7f + 4.4f, 0.03f );
        arc( enamel, Frost, 0.0f, 0.08f, 0.0f, 0.62f, 0.0f, 2.0f * PI, 0.13f );
        glow( 0.0f, 0.045f, 0.0f, { 0.42f, 0.02f, 0.42f }, Sea );
        heap( 1.05f, -1.35f, 0.62f, 16, 3 );
        // The trays.
        for ( int i = 0; i < 4; ++i )
        {
            const float z = 1.75f + i * 0.2f;
            box( metal, Dark, place( -0.35f, 0.3f, z ), 1.35f, 0.025f, 0.09f );
            for ( int k = 0; k < 3; ++k )
            {
                enamel.m_color = tone( enamel, ( i + k ) % 3 ? Frost : Color{ 134, 186, 206, 255 } );
                enamel.cylinder( lieX( -1.62f + k * 0.88f, 0.395f, z ), 0.075f, 0.78f, 12 );
            }
        }
        for ( float x : { -1.5f, 0.8f } ) box( metal, Iron, place( x, 0.14f, 2.05f ), 0.05f, 0.14f, 0.42f );
        block( 0.0f, 0.0f, 0.62f );
        block( -1.1f, 2.05f, 0.5f );
        block( 0.3f, 2.05f, 0.5f );
        light( 0.0f, 0.9f, 0.5f, "teal", 4.6f, 5.0f );
        light( 0.3f, 3.0f, 1.4f, "amber", 3.0f, 5.0f );
    }
    else if ( name == "ilevelboard" )
    {
        // The office's pride: what was pumped, and below it, in blue, how the sea has fallen.
        soft( metal, Dark, place( 0.0f, 1.74f, 0.1f ), 1.95f, 0.86f, 0.09f, 0.04f );
        show( "pegel6", place( 0.0f, 1.74f, 0.1f ), 0.0f, 1.82f, 0.76f, 0.1f, false );
        // A staff gauge in a tube beside it, the water far below its marks.
        for ( float s : { -1.0f, 1.0f } )
        {
            box( enamel, Pale, place( s * 2.5f, 1.5f, 0.08f ), 0.3f, 1.2f, 0.04f );
            for ( int i = 0; i < 12; ++i )
                box( enamel, i % 3 ? Slate : Signal,
                     place( s * 2.5f - 0.17f + ( i % 3 ? 0.0f : 0.04f ), 0.45f + i * 0.19f, 0.125f ),
                     i % 3 ? 0.07f : 0.11f, 0.012f, 0.004f );
            cyl( metal, Steel, s * 2.5f + 0.12f, 0.28f, 0.2f, 0.075f, 2.3f, 12 );
            glow( s * 2.5f + 0.12f, 0.5f, 0.27f, { 0.05f, 0.24f, 0.02f }, Sea );
        }
        desk( -0.95f, 1.05f, 0.0f, 0.88f, v, 2 );
        desk( 0.95f, 1.05f, 0.0f, 0.88f, v + 3, 1 );
        for ( float x : { -1.3f, -0.5f, 0.5f, 1.3f } ) block( x, 1.0f, 0.5f );
        light( 0.0f, 2.2f, 1.6f, "teal", 3.4f, 5.4f );
    }
    else if ( name == "itank" )
    {
        // The biologist's tank: a piece of a colony behind thick glass, the brightest thing in the station.
        soft( metal, Dark, place( 0.0f, 0.36f, 0.0f ), 2.1f, 0.36f, 0.82f, 0.05f );
        soft( metal, Dark, place( 0.0f, 2.06f, 0.0f ), 2.1f, 0.1f, 0.82f, 0.04f );
        for ( float x : { -2.02f, 2.02f } )
            for ( float z : { -0.74f, 0.74f } ) box( metal, Steel, place( x, 1.35f, z ), 0.06f, 0.64f, 0.06f );
        box( enamel, { 14, 58, 66, 255 }, place( 0.0f, 1.34f, -0.3f ), 1.98f, 0.62f, 0.4f );
        for ( int i = 0; i < 5; ++i ) lobes( -1.5f + i * 0.75f, 0.92f + 0.28f * ( i % 2 ), 0.32f, 0.44f, 6, true );
        for ( int i = 0; i < 16; ++i )
            glow( -1.9f + 3.8f * rnd( i ), 0.9f + 0.95f * rnd( i + 20 ), 0.14f, { 0.02f, 0.02f, 0.02f },
                  i % 3 ? Sea : Dim );
        for ( int i = 0; i < 3; ++i )
        {
            soft( enamel, Pale, place( -1.5f + i * 0.5f, 2.24f, 0.2f ), 0.18f, 0.09f, 0.16f, 0.03f );
            pipe( cloth, Slate,
                  { { -1.5f + i * 0.5f, 2.2f, 0.36f },
                    { -1.5f + i * 0.5f, 1.9f, 0.5f },
                    { -1.4f + i * 0.5f, 1.5f, 0.42f } },
                  0.02f );
        }
        gauge( 1.4f, 0.4f, 0.84f, 0.15f, -0.4f );
        light( 0.0f, 1.5f, 1.6f, "teal", 7.0f, 6.5f );
        light( 0.0f, 1.6f, -1.5f, "teal", 4.0f, 5.0f );
        for ( float x : { -1.5f, -0.5f, 0.5f, 1.5f } ) block( x, 0.0f, 0.85f );
    }
    else if ( name == "ipumps" )
    {
        // Three pumps drink through one pipe; on the middle one a number runs.
        for ( int i = 0; i < 3; ++i )
        {
            const float x = -2.7f + i * 2.7f;
            cyl( metal, Dark, x, 0.0f, 0.0f, 0.92f, 0.22f, 30 );
            lathe( enamel, i == 1 ? Signal : Deep, x, 0.22f, 0.0f,
                   { { 0.8f, 0.0f }, { 0.86f, 0.2f }, { 0.86f, 0.85f }, { 0.5f, 1.1f }, { 0.44f, 1.2f } }, 30 );
            for ( int k = 0; k < 10; ++k )
                cyl( metal, Steel, x + 0.76f * cosf( k * PI / 5.0f ), 1.12f, 0.76f * sinf( k * PI / 5.0f ), 0.05f, 0.1f,
                     6 );
            cyl( enamel, Grey, x, 1.42f, 0.0f, 0.46f, 0.92f, 26 );
            for ( int k = 0; k < 6; ++k ) cyl( metal, Dark, x, 1.5f + k * 0.13f, 0.0f, 0.5f, 0.045f, 26 );
            cyl( metal, Dark, x, 2.34f, 0.0f, 0.38f, 0.1f, 22 );
            pipe( enamel, Pale, { { x, 0.72f, -0.7f }, { x, 0.72f, -1.35f } }, 0.34f );
            glow( x + 0.3f, 1.7f, 0.46f, { 0.05f, 0.05f, 0.02f }, i == 1 ? Amber : Green );
            block( x, 0.0f, 1.0f );
        }
        rod( enamel, Pale, 0.0f, 0.72f, -1.5f, 0.42f, 7.8f, 28 );
        for ( float x : { -3.7f, -1.35f, 1.35f, 3.7f } )
        {
            rod( metal, Steel, x, 0.72f, -1.5f, 0.52f, 0.14f, 28 );
            block( x, -1.5f, 0.6f );
        }
        soft( metal, Dark, place( 0.0f, 0.82f, 0.88f, 0.0f, -0.12f ), 0.66f, 0.27f, 0.07f, 0.03f );
        show( "zaehler6", place( 0.0f, 0.82f, 0.88f, 0.0f, -0.12f ), 0.0f, 0.6f, 0.22f, 0.078f, false );
        light( 0.0f, 1.2f, 1.7f, "amber", 3.4f, 4.6f );
        light( -2.7f, 2.4f, 1.2f, "teal", 3.4f, 5.4f );
        light( 2.7f, 2.4f, 1.2f, "teal", 3.4f, 5.4f );
    }
    else if ( name == "iintake" )
    {
        // The mouth that drinks the sea: a pipe two people high bends down into the water; around its strainer the
        // ice is gone, floats keep it, drowned lobes hang in the bars.
        const float          z = -5.2f;
        std::vector<Vector3> bend;
        for ( int i = 0; i <= 10; ++i )
        {
            const float a = i * PI * 0.5f / 10.0f;
            bend.push_back( { 0.0f, 0.6f + 1.6f * cosf( a ), z + 1.6f - 1.6f * sinf( a ) } );
        }
        std::reverse( bend.begin(), bend.end() );
        enamel.m_color = tone( enamel, Deep );
        std::vector<Vector3> world;
        for ( const Vector3 &q : bend ) world.push_back( spot( q.x, q.y, q.z ) );
        world.push_back( spot( 0.0f, 2.2f, 1.1f ) );
        enamel.tube( world, std::vector<float>( world.size(), 0.95f ), 26 );
        for ( float at : { -3.0f, -1.4f, 0.2f, 1.1f } ) drum( metal, Steel, 0.0f, 2.2f, at, 1.1f, 0.16f, 0.0f, 30 );
        soft( metal, Dark, place( 0.0f, 0.7f, 0.8f ), 1.25f, 0.7f, 0.5f, 0.06f );
        soft( enamel, Signal, place( 0.0f, 2.2f, 1.42f ), 1.2f, 1.2f, 0.24f, 0.12f );
        for ( int i = 0; i < 12; ++i )
            drum( metal, Steel, 1.02f * cosf( i * PI / 6.0f ), 2.2f + 1.02f * sinf( i * PI / 6.0f ), 1.66f, 0.07f,
                  0.06f, 0.0f, 8 );
        show( "pegel6", place( 0.0f, 2.2f, 1.42f ), 0.0f, 0.62f, 0.27f, 0.25f, false );
        // The strainer and its floats.
        for ( int i = 0; i < 16; ++i )
        {
            const float a = i * PI / 8.0f;
            pipe( metal, Iron,
                  { { 1.0f * cosf( a ), 0.7f, z + sinf( a ) }, { 2.0f * cosf( a ), -0.5f, z + 2.0f * sinf( a ) } },
                  0.05f );
        }
        arc( enamel, Signal, 0.0f, -0.28f, z, 2.35f, 0.0f, 2.0f * PI, 0.24f );
        for ( int i = 0; i < 4; ++i )
            arc( enamel, i % 2 ? Frost : Color{ 150, 190, 208, 255 }, 0.0f, -0.36f, z, 3.1f + i * 0.55f,
                 0.3f + i * 1.5f, 3.2f + i * 1.5f, 0.03f );
        for ( int i = 0; i < 5; ++i )
            lobes( 2.2f * cosf( i * 1.25f + 0.4f ), -0.3f, z + 2.2f * sinf( i * 1.25f + 0.4f ), 0.3f, 4, i == 2 );
        glow( 0.0f, -0.34f, z, { 1.4f, 0.02f, 1.4f }, { 0.02f, 0.3f, 0.3f, 0.0f } );
        for ( float x : { -2.4f, 2.4f } )
        {
            truss( enamel, Yellow, { x, 0.1f, 0.4f }, { x, 0.4f, z }, 0.16f, 0.035f );
            soft( metal, Iron, place( x, 0.2f, 0.5f ), 0.34f, 0.2f, 0.3f, 0.05f );
            glow( x, 0.72f, z + 0.1f, { 0.07f, 0.1f, 0.07f }, Red );
            block( x, 0.5f, 0.45f );
        }
        light( 0.0f, 3.4f, -2.4f, "cold", 7.0f, 8.0f );
        light( 0.0f, 0.8f, z + 2.6f, "teal", 4.6f, 5.0f );
        for ( float x : { -0.8f, 0.0f, 0.8f } ) block( x, 0.95f, 0.72f );
    }
    else if ( name == "ispring" )
    {
        // The hot spring the settlers called home after: basins of sinter in steps, the water steaming and lit warm.
        const float r[3] = { 1.95f, 1.45f, 0.85f };
        const Color sinter[3] = { { 206, 186, 150, 255 }, { 220, 176, 120, 255 }, { 232, 206, 164, 255 } };
        for ( int i = 0; i < 3; ++i )
        {
            const float y = 0.05f + i * 0.24f, x = i * 0.18f, z = -i * 0.16f;
            for ( int k = 0; k < 18; ++k )
            {
                const float a = k * PI / 9.0f, q = r[i] * ( 0.96f + 0.1f * rnd( k + i * 20 ) );
                ball( enamel, sinter[( k + i ) % 3], x + q * cosf( a ), y, z + q * sinf( a ) * 0.86f,
                      { 0.3f, 0.2f, 0.26f }, 0.4f, 6 );
            }
            cyl( enamel, { 60, 140, 140, 255 }, x, y - 0.02f, z, r[i] * 0.86f, 0.06f, 30 );
            for ( int k = 0; k < 7; ++k )
                glow( x + r[i] * 0.6f * cosf( k * 0.9f ), y + 0.05f, z + r[i] * 0.5f * sinf( k * 0.9f ),
                      { 0.12f, 0.008f, 0.12f }, { 0.3f, 1.3f, 1.1f, 0.0f } );
        }
        // Steam: pale puffs, thin.
        for ( int i = 0; i < 5; ++i )
            glow( 0.3f + 0.5f * cosf( i * 2.1f ), 0.9f + i * 0.3f, -0.3f + 0.4f * sinf( i * 2.1f ),
                  { 0.012f, 0.13f, 0.012f }, { 0.5f, 0.6f, 0.62f, 0.0f } );
        // The settlers' rail, their towels, a lamp.
        for ( float x : { -1.9f, -0.6f } ) box( metal, Steel, place( x, 0.5f, 2.05f ), 0.03f, 0.5f, 0.03f );
        rod( metal, Steel, -1.25f, 0.98f, 2.05f, 0.03f, 1.6f, 8 );
        for ( int i = 0; i < 3; ++i )
            box( cloth,
                 i == 1 ? Quilt
                 : i    ? Deep
                        : Frost,
                 place( -1.75f + i * 0.5f, 0.76f, 2.05f ), 0.17f, 0.24f, 0.035f );
        light( 0.3f, 1.3f, 0.4f, "amber", 6.0f, 6.5f );
        light( -0.6f, 0.8f, 1.5f, "teal", 2.4f, 4.0f );
        for ( int i = 0; i < 6; ++i ) block( 1.2f * cosf( i * PI / 3.0f ), 1.05f * sinf( i * PI / 3.0f ), 0.9f );
        block( -1.25f, 2.05f, 0.5f );
    }
    else if ( name == "ihome" )
    {
        // A hut people have left: bunks stripped, the stove cold, their bags packed by the door, the letter on the wall.
        soft( enamel, Grey, place( 0.0f, 1.32f, 0.5f ), 3.55f, 0.05f, 0.5f, 0.03f );
        soft( enamel, Grey, place( 0.0f, 0.42f, 0.5f ), 3.55f, 0.06f, 0.5f, 0.03f );
        for ( int i = 0; i < 5; ++i )
            soft( enamel, Pale, place( -3.55f + i * 1.775f, 1.2f, 0.5f ), 0.06f, 1.2f, 0.52f, 0.03f );
        for ( int i = 0; i < 4; ++i )
        {
            const float x = -2.66f + i * 1.775f;
            soft( cloth, i == 2 ? Quilt : Slate, place( x, 0.55f, 0.5f ), 0.76f, 0.08f, 0.42f, 0.04f );
            soft( cloth, Moss, place( x - 0.5f, 1.44f, 0.5f ), 0.24f, 0.09f, 0.36f, 0.05f );   // (rolled up)
            glow( x + 0.55f, 1.12f, 0.96f, { 0.1f, 0.02f, 0.02f }, i == 2 ? Lit : Vector4{ 0.3f, 0.25f, 0.2f, 0.0f } );
        }
        // What a child has drawn: the sea and what glows in it.
        box( cloth, { 236, 232, 214, 255 }, place( -0.89f, 0.95f, 0.05f ), 0.32f, 0.22f, 0.005f );
        for ( int i = 0; i < 7; ++i )
            drum( enamel, i % 2 ? Color{ 40, 150, 140, 255 } : Color{ 60, 110, 180, 255 }, -1.1f + i * 0.07f,
                  0.92f + 0.05f * ( i % 3 ), 0.056f, 0.035f, 0.004f, 0.0f, 10 );
        // The bags.
        for ( int i = 0; i < 4; ++i )
            soft( cloth, i % 2 ? Quilt : Moss,
                  place( 1.2f + i * 0.55f, 0.24f + 0.05f * ( i % 2 ), 1.42f, 0.3f * ( i - 1.5f ) ), 0.24f,
                  0.24f + 0.05f * ( i % 2 ), 0.18f, 0.09f );
        light( 0.9f, 1.4f, 1.6f, "soft", 3.4f, 5.4f );
        for ( float x : { -3.0f, -1.8f, -0.6f, 0.6f, 1.8f, 3.0f } ) block( x, 0.45f, 0.62f );
        for ( float x : { 1.4f, 2.6f } ) block( x, 1.42f, 0.4f );
    }
    else if ( name == "ideadcolony" )
    {
        // The sea has sunk away here: a colony as large as a house lies grey on its back, stakes with numbers round it.
        // In the middle a last bead still glows.
        lobes( 0.0f, 0.22f, 0.0f, 2.7f, 30, false );
        lobes( -0.7f, 0.62f, -0.2f, 1.3f, 14, false );
        for ( int i = 0; i < 7; ++i )
        {
            const float          a = i * 0.9f + 0.3f;
            std::vector<Vector3> arm;
            for ( int k = 0; k < 7; ++k )
            {
                const float t = a + 0.3f * sinf( k * 0.8f + i ), d = 1.9f + k * 0.24f;
                arm.push_back( { d * cosf( t ), 0.16f - 0.016f * k, d * 0.72f * sinf( t ) } );
            }
            pipe( enamel, i % 2 ? Color{ 98, 104, 102, 255 } : Color{ 118, 122, 116, 255 }, arm, 0.07f );
        }
        glow( -0.55f, 0.86f, 0.35f, { 0.06f, 0.05f, 0.06f }, Sea );
        glow( -0.2f, 0.66f, 0.72f, { 0.04f, 0.03f, 0.04f }, Dim );
        for ( int i = 0; i < 6; ++i )
        {
            const float a = i * PI / 3.0f + 0.4f, x = 3.2f * cosf( a ), z = 2.2f * sinf( a );
            cyl( metal, Steel, x, 0.0f, z, 0.03f, 1.1f, 8 );
            box( enamel, i % 2 ? Signal : Pale, place( x + 0.17f, 0.98f, z ), 0.16f, 0.1f, 0.01f );
        }
        light( -0.5f, 1.4f, 0.8f, "teal", 1.6f, 3.6f );
        light( 1.4f, 2.8f, 1.6f, "cold", 3.0f, 6.0f );
        for ( int i = 0; i < 8; ++i ) block( 1.9f * cosf( i * PI / 4.0f ), 1.3f * sinf( i * PI / 4.0f ), 1.0f );
        block( 0.0f, 0.0f, 1.2f );
    }
    else if ( name == "ikegs" )
    {
        // What waits here for the next ship to Hesper: kegs in a rack, a face-high pane in each, one place empty.
        for ( float x : { -3.2f, -1.07f, 1.07f, 3.2f } )
            soft( metal, Dark, place( x, 1.35f, 0.5f ), 0.08f, 1.35f, 0.5f, 0.03f );
        for ( float y : { 0.12f, 1.38f, 2.64f } )
            soft( metal, Dark, place( 0.0f, y, 0.5f ), 3.25f, 0.06f, 0.52f, 0.03f );
        for ( int i = 0; i < 12; ++i )
        {
            const float x = -2.68f + ( i % 6 ) * 1.07f, y = i < 6 ? 0.2f : 1.46f;
            if ( i == 8 )
            {
                glow( x, y + 1.02f, 0.98f, { 0.2f, 0.03f, 0.01f }, Red );
                continue;
            }
            cyl( enamel, i % 4 == 1 ? Grey : Pale, x, y, 0.5f, 0.42f, 1.02f, 24 );
            for ( float h : { 0.08f, 0.88f } ) cyl( metal, Steel, x, y + h, 0.5f, 0.445f, 0.07f, 24 );
            glow( x, y + 0.6f, 0.9f, { 0.15f, 0.17f, 0.03f }, { 0.4f, 1.5f, 2.4f, 0.0f } );
            glow( x, y + 0.22f, 0.92f, { 0.08f, 0.02f, 0.02f }, Green );
        }
        light( -1.6f, 1.8f, 1.6f, "cold", 4.0f, 5.4f );
        light( 1.6f, 1.8f, 1.6f, "cold", 4.0f, 5.4f );
        for ( float x : { -2.9f, -1.7f, -0.6f, 0.6f, 1.7f, 2.9f } ) block( x, 0.45f, 0.65f );
    }
    else if ( name == "iheater" )
    {
        // A radiator on the ice: a red coil behind bars on a sledge, the ice round it wet.
        for ( float s : { -0.4f, 0.4f } ) box( metal, Steel, place( 0.0f, 0.06f, s ), 0.8f, 0.04f, 0.05f );
        soft( enamel, Signal, place( 0.0f, 0.62f, 0.0f ), 0.66f, 0.46f, 0.4f, 0.08f );
        for ( int i = 0; i < 4; ++i ) glow( 0.0f, 0.38f + i * 0.16f, 0.41f, { 0.5f, 0.035f, 0.02f }, Heat );
        for ( int i = 0; i < 6; ++i )
            box( metal, Dark, place( -0.5f + i * 0.2f, 0.62f, 0.45f ), 0.014f, 0.36f, 0.014f );
        cyl( metal, Dark, 0.42f, 1.08f, -0.1f, 0.09f, 0.6f, 12 );
        light( 0.0f, 0.9f, 0.9f, "fire", 4.0f, 4.4f, 0.08f );
        block( 0.0f, 0.0f, 0.72f );
    }
    else if ( name == "isledge" )
    {
        // A freight sledge, loaded and lashed, its tow bar in the snow.
        for ( float s : { -0.55f, 0.55f } )
        {
            box( metal, Steel, place( 0.0f, 0.07f, s ), 1.5f, 0.05f, 0.07f );
            box( metal, Steel, place( 1.62f, 0.2f, s, 0.0f, 0.0f ), 0.14f, 0.05f, 0.07f );
            for ( float x : { -1.0f, 0.0f, 1.0f } ) box( metal, Dark, place( x, 0.22f, s ), 0.05f, 0.12f, 0.05f );
        }
        box( metal, Iron, place( 0.0f, 0.36f, 0.0f ), 1.5f, 0.04f, 0.7f );
        const Color k[3] = { Signal, Deep, Moss };
        soft( enamel, k[v % 3], place( -0.62f, 0.8f, 0.0f ), 0.7f, 0.4f, 0.58f, 0.05f );
        soft( enamel, Pale, place( 0.78f, 0.68f, 0.05f, 0.08f ), 0.5f, 0.28f, 0.46f, 0.05f );
        for ( float x : { -1.0f, -0.25f, 0.8f } )
            box( cloth, Slate, place( x, x > 0.5f ? 0.97f : 1.21f, 0.0f ), 0.04f, 0.01f, 0.62f );
        pipe( metal, Dark, { { 1.7f, 0.24f, -0.4f }, { 2.4f, 0.05f, 0.0f }, { 1.7f, 0.24f, 0.4f } }, 0.03f );
        for ( float x : { -0.9f, 0.2f, 1.1f } ) block( x, 0.0f, 0.75f );
        (void)rock;
    }
    else if ( name == "iheap" )
    {
        heap( 0.0f, 0.0f, 0.95f, 26, 11 );
        cyl( enamel, Signal, 0.5f, 0.0f, 0.6f, 0.03f, 1.3f, 8 );
        box( enamel, Signal, place( 0.64f, 1.2f, 0.6f ), 0.14f, 0.09f, 0.008f );
        block( 0.0f, 0.0f, 0.85f );
    }
    else
        return false;
    return true;
}

}   // namespace spaceopera
