/**
 * @file LevelCover.cpp
 * @brief   What one takes cover behind (the map's blocks, FinHeight high) in a place built to a plan: containers, tanks,
 *          pumps, racks, boulders ... after the room's kind, instead of the Cooling Guts' heat exchangers everywhere.
 * @details The block's cells are a rectangle; it is built once, in a frame whose x runs along its longer side. It fills
 *          its cells and is flat on top: what stands in the way is what one sees, and one may stand on it. A level's
 *          `cover <kind>` chooses one kind for the whole place.
 * @author  Rene Weller
 */
#include "Level.h"
#include "MeshBuilder.h"

#include <raymath.h>

#include <cmath>
#include <map>
#include <string>
#include <vector>

namespace spaceopera
{

namespace
{
/** @brief The kind a theme's rooms have by themselves ("": the heat exchanger). */
const char *coverOf( ThemeE theme )
{
    switch ( theme )
    {
    case ThemeE::EXCHANGER: return "";
    case ThemeE::CARGO:
    case ThemeE::HOLD:
    case ThemeE::YARD:
    case ThemeE::CONTAINER: return "stack";
    case ThemeE::HULL:
    case ThemeE::STATION:
    case ThemeE::COLDSTORE:
    case ThemeE::PODS: return "tank";
    case ThemeE::WORKS:
    case ThemeE::DECK: return "pump";
    case ThemeE::GANGWAY:
    case ThemeE::BRIDGE:
    case ThemeE::VAULT:
    case ThemeE::CLINIC: return "cabinet";
    case ThemeE::SERVER:
    case ThemeE::CRYO: return "rack";
    case ThemeE::FURNACE: return "slabs";
    case ThemeE::SHAFT:
    case ThemeE::DUSK:
    case ThemeE::MOON:
    case ThemeE::SNOW:
    case ThemeE::ICE: return "rock";
    case ThemeE::ALIEN: return "monolith";
    case ThemeE::NET: return "cube";
    case ThemeE::PARK: return "planter";
    case ThemeE::ARENA: return "podium";
    case ThemeE::HALL:
    case ThemeE::BAR: return "partition";
    case ThemeE::PRISON: return "cell";
    default: return "crates";
    }
}
}   // namespace

bool Level::cover( int r0, int c0, int r1, int c1, DressKit &kit )
{
    const std::string kind = !m_cover.empty() ? m_cover : ( m_sections.empty() ? "" : coverOf( theme( r0, c0 ) ) );
    if ( kind.empty() || kind == "exchanger" ) return false;
    const bool   across = r1 - r0 > c1 - c0;   // the longer side runs from north to south
    const float  hx = ( across ? r1 - r0 + 1 : c1 - c0 + 1 ) * CellSize * 0.5f - 0.05f,
                 hz = ( across ? c1 - c0 + 1 : r1 - r0 + 1 ) * CellSize * 0.5f - 0.05f, H = FinHeight;
    const Matrix base =
        spaceopera::place( { ( c0 + c1 + 1 ) * CellSize * 0.5f, 0.0f, ( r0 + r1 + 1 ) * CellSize * 0.5f },
                           { 0.0f, across ? PI * 0.5f : 0.0f, 0.0f } );
    const unsigned v = (unsigned)( r0 * 7919 + c0 * 104729 ) * 2654435761u >> 7;
    MeshBuilder   &metal = kit.m_metal, &enamel = kit.m_enamel;
    const Color    Dark = { 40, 42, 46, 255 }, Steel = { 128, 132, 136, 255 }, Pale = { 206, 206, 198, 255 },
                   Yellow = { 214, 168, 48, 255 };
    auto           at = [&]( float x, float y, float z, Vector3 turn = { 0.0f, 0.0f, 0.0f } )
    { return MatrixMultiply( spaceopera::place( { x, y, z }, turn ), base ); };
    auto box = [&]( MeshBuilder &b, Color k, float x, float y, float z, float w, float h, float d, float spin = 0.0f )
    {
        b.m_color = k;
        b.box( at( x, y, z, { 0.0f, spin, 0.0f } ), { w, h, d } );
        b.m_color = WHITE;
    };
    auto soft = [&]( MeshBuilder &b, Color k, float x, float y, float z, float w, float h, float d, float round )
    {
        b.m_color = k;
        b.roundedBox( at( x, y, z ), { w, h, d }, round, 2 );
        b.m_color = WHITE;
    };
    auto glow = [&]( float x, float y, float z, float w, float h, float d, Vector4 light )
    {
        const Vector3 p = Vector3Transform( { x, y, z }, base );
        kit.m_glows.push_back( { p, across ? Vector3{ d, h, w } : Vector3{ w, h, d }, light } );
    };
    // How many of a width fit a length (at least one), and the i-th one's middle.
    auto fit = []( float half, float width ) { return std::max( 1, (int)( half * 2.0f / width + 0.5f ) ); };
    auto mid = []( float half, int n, int i ) { return -half + ( i + 0.5f ) * 2.0f * half / n; };

    if ( kind == "stack" )
    {
        // Containers side by side: corrugated sides in the lines' colours, corner castings, the locking bars of the doors.
        static const Color Lines[] = { { 104, 34, 22, 255 }, { 18, 54, 70, 255 },    { 140, 90, 18, 255 },
                                       { 34, 60, 34, 255 },  { 108, 108, 100, 255 }, { 62, 30, 52, 255 } };
        const int          n = fit( hz, 2.0f );
        for ( int i = 0; i < n; ++i )
        {
            const float z = mid( hz, n, i ), d = hz / n - 0.04f;
            const Color k = Lines[( v + i * 5 ) % 6];
            box( enamel, k, 0.0f, H * 0.5f, z, hx - 0.08f, H * 0.5f - 0.1f, d - 0.06f );
            const int ribs = fit( hx - 0.2f, 0.34f );
            for ( int q = 0; q < ribs; ++q )
                for ( float s : { -1.0f, 1.0f } )
                    box( enamel, k, mid( hx - 0.2f, ribs, q ), H * 0.5f, z + s * ( d - 0.04f ), 0.09f, H * 0.5f - 0.16f,
                         0.04f );
            for ( float s : { -1.0f, 1.0f } )
            {
                for ( float y : { 0.07f, H - 0.07f } )
                {
                    box( metal, Dark, 0.0f, y, z + s * d, hx, 0.07f, 0.05f );
                    box( metal, Dark, s * hx, y, z, 0.05f, 0.07f, d );
                    for ( float e : { -1.0f, 1.0f } ) box( metal, Steel, e * hx, y, z + s * d, 0.1f, 0.075f, 0.1f );
                }
                for ( float o : { -0.55f, -0.2f, 0.2f, 0.55f } )
                    box( metal, Steel, hx - 0.02f, H * 0.5f, z + o * d, 0.03f, H * 0.5f - 0.18f, 0.025f );
                box( enamel, Pale, -hx * 0.4f, H * 0.68f, z + s * ( d + 0.005f ), 0.34f, 0.17f, 0.006f );
            }
        }
    }
    else if ( kind == "tank" )
    {
        // Tanks lying in their saddles, a walk of grating over them.
        const int n = fit( hz, 2.4f );
        for ( int i = 0; i < n; ++i )
        {
            const float z = mid( hz, n, i ), rad = std::min( hz / n - 0.05f, 1.06f );
            const Color k = i % 2 ? Color{ 168, 172, 170, 255 } : Color{ 190, 184, 168, 255 };
            enamel.m_color = k;
            const float          half = hx - 0.1f, y = rad + 0.16f;
            std::vector<Vector2> profile = { { 0.0f, 0.0f },
                                             { rad * 0.6f, 0.05f },
                                             { rad * 0.9f, 0.2f },
                                             { rad, 0.45f },
                                             { rad, 2.0f * half - 0.45f },
                                             { rad * 0.9f, 2.0f * half - 0.2f },
                                             { rad * 0.6f, 2.0f * half - 0.05f },
                                             { 0.0f, 2.0f * half } };
            enamel.lathe( at( -half, y, z, { 0.0f, 0.0f, -PI * 0.5f } ), profile, 22 );
            enamel.m_color = WHITE;
            for ( float x : { -0.55f, 0.55f } )
            {
                box( metal, Dark, x * hx, 0.32f, z, 0.16f, 0.32f, rad * 0.86f );
                metal.m_color = Steel;
                metal.cylinder( at( x * hx - 0.05f, y, z, { 0.0f, 0.0f, -PI * 0.5f } ), rad + 0.025f, 0.1f, 22 );
                metal.m_color = WHITE;
            }
            box( enamel, Yellow, 0.0f, y, z + ( rad + 0.012f ), 0.3f, 0.2f, 0.012f );
            glow( hx * 0.3f, y + 0.25f, z + rad * 0.98f, 0.03f, 0.2f, 0.02f, { 0.6f, 3.4f, 2.2f, 0.0f } );
        }
        box( kit.m_grate, WHITE, 0.0f, H - 0.05f, 0.0f, hx, 0.05f, hz * 0.2f );
        for ( float x : { -0.85f, 0.0f, 0.85f } )
            for ( float s : { -1.0f, 1.0f } )
                box( metal, Steel, x * hx, H * 0.5f, s * hz * 0.2f, 0.04f, H * 0.5f - 0.1f, 0.04f );
    }
    else if ( kind == "pump" )
    {
        // Pump sets: a housing with ribs and its motor, a manifold with wheels, the grating to reach them.
        box( metal, Dark, 0.0f, 0.14f, 0.0f, hx, 0.14f, hz );
        const int n = fit( hx, 2.0f );
        for ( int i = 0; i < n; ++i )
        {
            const float x = mid( hx, n, i ), w = hx / n;
            soft( enamel, i % 2 ? Color{ 34, 66, 56, 255 } : Color{ 138, 66, 20, 255 }, x, 1.0f, -hz * 0.1f, w * 0.72f,
                  0.72f, hz * 0.66f, 0.16f );
            for ( int q = 0; q < 6; ++q )
                box( metal, Steel, x - w * 0.5f + q * w * 0.2f, 1.0f, -hz * 0.1f, 0.025f, 0.8f, hz * 0.7f );
            metal.m_color = Steel;
            metal.cylinder( at( x, 0.28f, hz * 0.78f ), 0.14f, H - 0.4f, 12 );
            metal.cylinder( at( x, 1.3f, hz * 0.6f, { PI * 0.5f, 0.0f, 0.0f } ), 0.12f, hz * 0.36f, 12 );
            metal.m_color = Color{ 170, 48, 36, 255 };
            metal.cylinder( at( x, 1.3f, hz * 0.9f, { PI * 0.5f, 0.0f, 0.0f } ), 0.24f, 0.04f, 14 );
            metal.m_color = WHITE;
            glow( x + w * 0.4f, 1.5f, hz * 0.57f, 0.05f, 0.05f, 0.02f,
                  i % 2 ? Vector4{ 0.6f, 4.0f, 1.2f, 0.0f } : Vector4{ 5.0f, 2.6f, 0.4f, 0.0f } );
        }
        // Over them: the collecting pipe with its flanges, and a walk along the back.
        kit.m_rust.cylinder( at( -hx, 2.2f, hz * 0.3f, { 0.0f, 0.0f, -PI * 0.5f } ), 0.2f, hx * 2.0f, 14 );
        metal.m_color = Steel;
        for ( int i = 0; i <= n; ++i )
            metal.cylinder(
                at( -hx + 0.02f + i * ( 2.0f * hx - 0.14f ) / n, 2.2f, hz * 0.3f, { 0.0f, 0.0f, -PI * 0.5f } ), 0.29f,
                0.1f, 14 );
        metal.m_color = WHITE;
        box( kit.m_grate, WHITE, 0.0f, H - 0.05f, -hz * 0.72f, hx, 0.05f, hz * 0.26f );
        for ( float x : { -1.0f, 0.0f, 1.0f } )
            for ( float z : { -0.94f, -0.5f } )
                box( metal, Steel, x * ( hx - 0.06f ), H * 0.5f, z * hz, 0.05f, H * 0.5f - 0.08f, 0.05f );
    }
    else if ( kind == "cabinet" || kind == "rack" )
    {
        // Switch cabinets with their doors, or racks full of lights, back to back under a cable tray.
        const bool rack = kind == "rack";
        box( metal, Dark, 0.0f, 0.07f, 0.0f, hx, 0.07f, hz );
        const int n = fit( hx, rack ? 0.8f : 1.0f );
        for ( int i = 0; i < n; ++i )
        {
            const float x = mid( hx, n, i ), w = hx / n;
            soft( enamel,
                  rack ? Color{ 46, 50, 58, 255 }
                       : ( ( v + i ) % 5 == 0 ? Color{ 150, 84, 52, 255 } : Color{ 164, 170, 168, 255 } ),
                  x, 1.2f, 0.0f, w - 0.02f, 1.08f, hz - 0.04f, 0.03f );
            for ( float s : { -1.0f, 1.0f } )
                if ( rack )
                    for ( int q = 0; q < 6; ++q )
                    {
                        box( metal, Dark, x, 0.45f + q * 0.3f, s * ( hz - 0.02f ), w * 0.84f, 0.1f, 0.02f );
                        const float lit = 0.2f + 0.6f * ( ( v + i * 7 + q * 3 ) % 5 ) / 5.0f;
                        glow( x - w * 0.8f * ( 1.0f - lit ), 0.45f + q * 0.3f, s * hz, w * 0.8f * lit, 0.014f, 0.006f,
                              ( v + i + q ) % 7 == 0 ? Vector4{ 5.0f, 2.2f, 0.4f, 0.0f }
                                                     : Vector4{ 0.8f, 2.8f, 3.6f, 0.0f } );
                    }
                else
                {
                    box( metal, Dark, x + w * 0.7f, 1.2f, s * ( hz - 0.01f ), 0.025f, 0.16f, 0.03f );
                    box( metal, Dark, x, 1.95f, s * ( hz - 0.025f ), w * 0.6f, 0.09f, 0.012f );
                    glow( x - w * 0.5f, 1.65f, s * ( hz - 0.02f ), 0.03f, 0.03f, 0.01f,
                          ( v + i * 3 ) % 4 ? Vector4{ 0.6f, 4.0f, 1.4f, 0.0f } : Vector4{ 5.5f, 1.4f, 0.4f, 0.0f } );
                }
        }
        box( metal, Steel, 0.0f, H - 0.08f, 0.0f, hx, 0.03f, hz );
        for ( float s : { -0.45f, 0.45f } ) box( metal, Dark, 0.0f, H - 0.03f, s * hz, hx, 0.03f, 0.12f );
    }
    else if ( kind == "slabs" )
    {
        // Slabs from the caster, stacked on bearers; the topmost but one still hot at its edges.
        const float t = 0.26f;
        for ( int i = 0; i * ( t + 0.1f ) < H - 0.3f; ++i )
        {
            const float y = 0.1f + i * ( t + 0.1f ) + t * 0.5f, o = ( ( v >> i ) % 3 - 1.0f ) * 0.05f;
            box( metal, Color{ 104, 96, 92, 255 }, o, y, -o, hx - 0.08f, t * 0.5f, hz - 0.08f );
            for ( float x : { -0.7f, 0.0f, 0.7f } )
                box( metal, Dark, x * hx, y - t * 0.5f - 0.05f, 0.0f, 0.09f, 0.05f, hz - 0.12f );
            if ( i == 4 )
                for ( float s : { -1.0f, 1.0f } )
                    glow( o, y, s * ( hz - 0.07f ) - o, hx - 0.1f, t * 0.4f, 0.012f, { 7.0f, 1.8f, 0.3f, 0.0f } ),
                        glow( s * ( hx - 0.07f ) + o, y, -o, 0.012f, t * 0.4f, hz - 0.1f, { 7.0f, 1.8f, 0.3f, 0.0f } );
        }
        box( metal, Color{ 112, 102, 96, 255 }, 0.0f, H - 0.07f, 0.0f, hx - 0.05f, 0.07f, hz - 0.05f );
    }
    else if ( kind == "rock" )
    {
        // Boulders grown together, worn flat on top.
        MeshBuilder &rock = kit.m_rock;
        rock.m_color = WHITE;
        const int n = fit( hx, 4.4f );
        for ( int i = 0; i < n; ++i )
        {
            const unsigned w = v + i * 31;
            const float    x = mid( hx, n, i ), sway = ( w % 5 - 2.0f ) * 0.06f;
            rock.blob( at( x + sway, H * 0.36f, -sway, { 0.0f, ( w % 7 ) * 0.9f, 0.0f } ),
                       { std::min( hx / n, hz ) * 1.12f, H * 0.66f, std::min( hx / n, hz ) * 1.12f }, 0.3f, w, 12,
                       true );
            for ( int q = 0; q < 5; ++q )
            {
                const float a = q * 1.2566f + ( w % 9 ) * 0.4f, far = 0.78f + ( ( w >> q ) % 3 ) * 0.08f,
                            size = 0.45f + ( ( w >> ( q + 2 ) ) % 4 ) * 0.14f;
                rock.blob(
                    at( x + cosf( a ) * hx / n * far, size * 0.45f, sinf( a ) * hz * far, { 0.0f, a * 2.0f, 0.0f } ),
                    { size * 1.15f, size, size }, 0.32f, w + q * 7, 7, true );
            }
        }
    }
    else if ( kind == "monolith" )
    {
        // Two smooth bodies that nearly touch, a seam of light between them.
        for ( float s : { -1.0f, 1.0f } )
            soft( metal, Color{ 34, 34, 44, 255 }, 0.0f, H * 0.5f, s * hz * 0.52f, hx - 0.02f, H * 0.5f - 0.01f,
                  hz * 0.46f, 0.2f );
        glow( 0.0f, H * 0.5f, 0.0f, hx * 0.8f, H * 0.34f, 0.02f, { 0.9f, 1.6f, 3.4f, 0.0f } );
        glow( 0.0f, H - 0.06f, 0.0f, hx * 0.82f, 0.02f, hz * 0.04f, { 0.9f, 1.6f, 3.4f, 0.0f } );
    }
    else if ( kind == "cube" )
    {
        // A thing nobody finished thinking of: a dark block, its edges drawn in light.
        box( enamel, Color{ 30, 34, 44, 255 }, 0.0f, H * 0.5f, 0.0f, hx - 0.03f, H * 0.5f - 0.02f, hz - 0.03f );
        const Vector4 Line = { 1.6f, 2.2f, 2.8f, 0.0f };
        for ( float s : { -1.0f, 1.0f } )
            for ( float t : { -1.0f, 1.0f } )
            {
                glow( 0.0f, t > 0.0f ? H - 0.02f : 0.03f, s * ( hz - 0.02f ), hx, 0.018f, 0.018f, Line );
                glow( s * ( hx - 0.02f ), t > 0.0f ? H - 0.02f : 0.03f, 0.0f, 0.018f, 0.018f, hz, Line );
                glow( s * ( hx - 0.02f ), H * 0.5f, t * ( hz - 0.02f ), 0.018f, H * 0.5f, 0.018f, Line );
            }
    }
    else if ( kind == "planter" )
    {
        // A trough of welded plate, a clipped hedge in it.
        box( metal, Color{ 92, 96, 92, 255 }, 0.0f, 0.36f, 0.0f, hx, 0.36f, hz );
        for ( float s : { -1.0f, 1.0f } )
            box( metal, Steel, 0.0f, 0.7f, s * hz, hx, 0.05f, 0.05f ),
                box( metal, Steel, s * hx, 0.7f, 0.0f, 0.05f, 0.05f, hz );
        const int n = fit( hx, 0.9f ), m = fit( hz, 0.9f );
        for ( int i = 0; i < n; ++i )
            for ( int j = 0; j < m; ++j )
            {
                const unsigned w = v + i * 13 + j * 29;
                enamel.m_color = Color{ (unsigned char)( 52 + w % 18 ), (unsigned char)( 88 + w % 26 ), 46, 255 };
                enamel.blob( at( mid( hx, n, i ), 1.55f, mid( hz, m, j ), { 0.0f, w % 5 * 1.1f, 0.0f } ),
                             { hx / n * 1.2f, 0.94f, hz / m * 1.2f }, 0.14f, w, 6 );
            }
        enamel.m_color = WHITE;
    }
    else if ( kind == "podium" )
    {
        // A show's podium: padded panels in two colours, a rim of bulbs, a pale top.
        const Color Two[] = { { 128, 20, 18, 255 }, { 184, 160, 112, 255 } };
        const int   n = fit( hx, 0.8f ), m = fit( hz, 0.8f );
        box( enamel, Color{ 60, 48, 52, 255 }, 0.0f, H * 0.5f, 0.0f, hx - 0.12f, H * 0.5f - 0.02f, hz - 0.12f );
        for ( float s : { -1.0f, 1.0f } )
        {
            for ( int i = 0; i < n; ++i )
                soft( enamel, Two[i % 2], mid( hx, n, i ), H * 0.47f, s * ( hz - 0.09f ), hx / n - 0.015f, H * 0.42f,
                      0.09f, 0.05f );
            for ( int i = 0; i < m; ++i )
                soft( enamel, Two[i % 2], s * ( hx - 0.09f ), H * 0.47f, mid( hz, m, i ), 0.09f, H * 0.42f,
                      hz / m - 0.015f, 0.05f );
            for ( int i = 0; i < n * 2; ++i )
                glow( mid( hx, n * 2, i ), H - 0.14f, s * hz, 0.04f, 0.04f, 0.03f, { 5.0f, 3.4f, 1.4f, 0.0f } );
            for ( int i = 0; i < m * 2; ++i )
                glow( s * hx, H - 0.14f, mid( hz, m * 2, i ), 0.03f, 0.04f, 0.04f, { 5.0f, 3.4f, 1.4f, 0.0f } );
        }
        box( enamel, Two[1], 0.0f, H - 0.05f, 0.0f, hx - 0.03f, 0.05f, hz - 0.03f );
    }
    else if ( kind == "partition" )
    {
        // A council's or a bar's low block: upholstered panels between metal ribs, a brass edge, a line of light at its foot.
        const Color Brass = { 176, 140, 78, 255 }, Pad = { 78, 40, 48, 255 };
        box( enamel, Color{ 48, 50, 54, 255 }, 0.0f, H * 0.5f, 0.0f, hx - 0.1f, H * 0.5f - 0.02f, hz - 0.1f );
        const int n = fit( hx, 0.9f ), m = fit( hz, 0.9f );
        for ( float s : { -1.0f, 1.0f } )
        {
            for ( int i = 0; i < n; ++i )
                soft( kit.m_cloth, Pad, mid( hx, n, i ), 1.3f, s * ( hz - 0.09f ), hx / n - 0.04f, 0.95f, 0.08f,
                      0.06f );
            for ( int i = 0; i < m; ++i )
                soft( kit.m_cloth, Pad, s * ( hx - 0.09f ), 1.3f, mid( hz, m, i ), 0.08f, 0.95f, hz / m - 0.04f,
                      0.06f );
            box( metal, Brass, 0.0f, H - 0.08f, s * hz, hx, 0.05f, 0.04f );
            box( metal, Brass, s * hx, H - 0.08f, 0.0f, 0.04f, 0.05f, hz );
            glow( 0.0f, 0.12f, s * ( hz - 0.05f ), hx - 0.1f, 0.02f, 0.02f, { 2.6f, 1.9f, 1.1f, 0.0f } );
            glow( s * ( hx - 0.05f ), 0.12f, 0.0f, 0.02f, 0.02f, hz - 0.1f, { 2.6f, 1.9f, 1.1f, 0.0f } );
        }
        box( enamel, Color{ 62, 64, 68, 255 }, 0.0f, H - 0.03f, 0.0f, hx - 0.04f, 0.03f, hz - 0.04f );
    }
    else if ( kind == "cell" )
    {
        // A holding cell on skids: plate all round, a barred slit, its hatch with a wheel, a red lamp.
        soft( metal, Color{ 98, 100, 104, 255 }, 0.0f, H * 0.5f + 0.05f, 0.0f, hx - 0.05f, H * 0.5f - 0.05f, hz - 0.05f,
              0.08f );
        for ( float s : { -1.0f, 1.0f } )
        {
            box( metal, Dark, 0.0f, 0.07f, s * hz * 0.7f, hx, 0.07f, 0.12f );
            box( enamel, Color{ 18, 18, 20, 255 }, -hx * 0.35f, 1.75f, s * ( hz - 0.045f ), hx * 0.4f, 0.22f, 0.02f );
            for ( int i = 0; i < 6; ++i )
                box( metal, Steel, -hx * 0.35f + ( i - 2.5f ) * hx * 0.13f, 1.75f, s * ( hz - 0.02f ), 0.02f, 0.24f,
                     0.02f );
            soft( metal, Color{ 132, 126, 112, 255 }, hx * 0.5f, 1.15f, s * ( hz - 0.04f ), hx * 0.28f, 0.88f, 0.04f,
                  0.03f );
            metal.m_color = Yellow;
            metal.lathe(
                at( hx * 0.5f, 1.2f, s * ( hz + 0.02f ), { PI * 0.5f, 0.0f, 0.0f } ),
                { { 0.13f, -0.02f }, { 0.18f, -0.02f }, { 0.18f, 0.02f }, { 0.13f, 0.02f }, { 0.13f, -0.02f } }, 14 );
            metal.m_color = WHITE;
            glow( hx * 0.5f, 2.2f, s * ( hz - 0.02f ), 0.09f, 0.03f, 0.02f, { 6.0f, 0.5f, 0.3f, 0.0f } );
        }
    }
    else
    {
        // Lashed cargo: cases in two layers on a pallet, straps over them.
        static const Color Cases[] = {
            { 120, 104, 74, 255 }, { 88, 98, 90, 255 }, { 142, 134, 116, 255 }, { 72, 86, 100, 255 }
        };
        box( metal, Dark, 0.0f, 0.06f, 0.0f, hx, 0.06f, hz );
        const int n = fit( hx, 1.3f ), m = fit( hz, 1.3f );
        for ( int k = 0; k < 2; ++k )
            for ( int i = 0; i < n; ++i )
                for ( int j = 0; j < m; ++j )
                {
                    const unsigned w = v + k * 11 + i * 7 + j * 5;
                    const float    x = mid( hx, n, i ), z = mid( hz, m, j ), y = 0.12f + ( k + 0.5f ) * 1.18f;
                    soft( enamel, Cases[w % 4], x, y, z, hx / n - 0.03f, 0.575f, hz / m - 0.03f, 0.05f );
                    for ( float s : { -1.0f, 1.0f } )
                    {
                        box( metal, Dark, x, y + 0.2f, z + s * ( hz / m - 0.02f ), hx / n * 0.32f, 0.05f, 0.02f );
                        box( metal, Steel, x + s * hx / n * 0.8f, y, z, 0.03f, 0.58f, hz / m - 0.015f );
                    }
                }
        for ( float x : { -0.5f, 0.5f } )
        {
            box( kit.m_cloth, Yellow, x * hx, H - 0.01f, 0.0f, 0.05f, 0.012f, hz );
            for ( float s : { -1.0f, 1.0f } )
                box( kit.m_cloth, Yellow, x * hx, H * 0.5f, s * hz, 0.05f, H * 0.5f, 0.012f );
        }
    }
    metal.m_color = enamel.m_color = WHITE;
    return true;
}

}   // namespace spaceopera
