/**
 * @file LevelSkin.cpp
 * @brief   What the rooms on the outer skin of Velm are known by (sets/skin.txt): the suits on their rail, the round
 *          outer lock, the tool issue, the radiator panels, the coolant valves, the welder's bench, the dish and its mast,
 *          the relay racks, the maintenance crawler, the docking clamps with their can, the crane's arm, the harbour
 *          watch, the warning mast of the waiting berth, the cable drums and the air filling stand.
 * @details Built with a piece's frame (LevelPieces.h). What hangs beside a platform lies at negative z (LevelOpen.cpp).
 *          Tall pieces register a lee (PieceFrame::lee): behind them the star's storms do not burn.
 * @author  Rene Weller
 */
#include "LevelPieces.h"

namespace spaceopera
{

bool Level::PieceFrame::outerSkin( const std::string &name, unsigned v )
{
    const Color   Pale = { 208, 210, 206, 255 }, Slate = { 70, 76, 86, 255 }, Hazard = { 255, 122, 30, 255 },
                  Grey = { 118, 124, 134, 255 }, Navy = { 46, 58, 82, 255 }, Copper = { 190, 112, 66, 255 },
                  Glass = { 30, 40, 56, 255 };
    const Vector4 Lit = { 4.4f, 4.3f, 4.0f, 0.0f }, Warm = { 4.0f, 1.5f, 0.35f, 0.0f },
                  Arc = { 7.0f, 8.6f, 12.0f, 0.0f };
    MeshBuilder  &metal = m_kit.m_metal, &enamel = m_kit.m_enamel, &cloth = m_kit.m_cloth;
    m_painted = true;

    // A pressure suit hung up: trunk, pack, helmet with its visor, arms, legs.
    auto suit = [&]( float x, float y, float z, float spin, Color k )
    {
        const Matrix m = place( x, y, z, spin );
        soft( cloth, k, by( m, 0.0f, 0.0f, 0.0f ), 0.25f, 0.36f, 0.17f, 0.09f );
        soft( enamel, Slate, by( m, 0.0f, 0.04f, -0.22f ), 0.2f, 0.3f, 0.09f, 0.04f );
        ball( enamel, k, x, y + 0.56f, z, { 0.21f, 0.2f, 0.21f } );
        soft( enamel, Glass, by( m, 0.0f, 0.57f, 0.16f ), 0.14f, 0.1f, 0.055f, 0.05f );
        for ( float s : { -1.0f, 1.0f } )
        {
            soft( cloth, k, by( m, s * 0.34f, -0.08f, 0.02f, s * 0.14f ), 0.085f, 0.34f, 0.09f, 0.06f );
            ball( enamel, Hazard, x + s * 0.4f * cosf( spin ), y - 0.46f, z - s * 0.4f * sinf( spin ),
                  { 0.085f, 0.09f, 0.085f } );
            soft( cloth, k, by( m, s * 0.13f, -0.65f, 0.0f ), 0.1f, 0.33f, 0.11f, 0.06f );
            soft( metal, Dark, by( m, s * 0.14f, -0.99f, 0.05f ), 0.11f, 0.08f, 0.15f, 0.04f );
        }
        box( enamel, Hazard, by( m, 0.0f, 0.14f, 0.175f ), 0.2f, 0.035f, 0.005f );
    };
    // A radiator panel standing on its feet: a frame full of thin fins, the coolant pipes hot along its foot.
    auto panel = [&]( float x, float z, float half, float high )
    {
        for ( float s : { -1.0f, 1.0f } )
        {
            box( metal, Iron, place( x + s * half, high * 0.5f, z ), 0.07f, high * 0.5f, 0.11f );
            soft( metal, Dark, place( x + s * half, 0.09f, z ), 0.2f, 0.09f, 0.34f, 0.03f );
        }
        box( enamel, Slate, place( x, high * 0.55f, z ), half, high * 0.42f, 0.025f );
        const int n = (int)( half * 2.0f / 0.2f );
        for ( int i = 1; i < n; ++i )
            box( enamel, i % 2 ? Grey : Color{ 92, 98, 110, 255 }, place( x - half + i * 0.2f, high * 0.55f, z ),
                 0.018f, high * 0.42f, 0.09f );
        rod( enamel, Pale, x, high * 0.99f, z, 0.075f, half * 2.0f, 12 );
        rod( metal, Copper, x, 0.19f, z, 0.1f, half * 2.0f + 0.16f, 12 );
        for ( float s : { -0.8f, -0.2f, 0.4f } )
            glow( x + s * half, 0.19f, z + 0.11f, { half * 0.13f, 0.03f, 0.012f }, Warm );
        for ( float s = -half + 0.5f; s <= half; s += 0.9f )
        {
            block( x + s, z, 0.45f );
            lee( x + s, z, 1.9f );
        }
    };
    // A round red-striped beacon on a short post.
    auto lamp = [&]( float x, float y, float z, Vector4 colour )
    {
        cyl( metal, Dark, x, y - 0.14f, z, 0.09f, 0.12f, 10 );
        glow( x, y, z, { 0.06f, 0.07f, 0.06f }, colour );
    };

    if ( name == "sk_suits" )
    {
        // Two rails of suits back to back under one frame, the helmets on the shelf above, the charging bench below.
        for ( float x : { -2.5f, 2.5f } )
        {
            box( metal, Steel, place( x, 1.35f, 0.0f ), 0.07f, 1.35f, 0.07f );
            soft( metal, Dark, place( x, 0.07f, 0.0f ), 0.3f, 0.07f, 0.75f, 0.03f );
        }
        for ( float z : { -0.45f, 0.45f } ) rod( metal, Steel, 0.0f, 2.2f, z, 0.05f, 5.1f, 10 );
        rod( enamel, Hazard, 0.0f, 2.62f, 0.0f, 0.09f, 5.1f, 12 );
        for ( int i = 0; i < 6; ++i )
        {
            const float x = -2.05f + i * 0.82f;
            for ( float s : { -1.0f, 1.0f } )
            {
                if ( ( i + (int)v + ( s > 0 ? 3 : 0 ) ) % 7 == 0 ) continue;   // (a gap: someone is outside)
                pipe( metal, Dark, { { x, 2.2f, s * 0.45f }, { x, 1.95f, s * 0.45f } }, 0.02f );
                suit( x, 1.18f, s * 0.45f, s > 0 ? 0.0f : PI, ( i % 3 == 1 ) ? Color{ 226, 118, 46, 255 } : Pale );
            }
        }
        soft( enamel, Navy, place( 0.0f, 0.12f, 0.0f ), 2.35f, 0.12f, 0.24f, 0.03f );
        for ( int i = 0; i < 6; ++i )
            glow( -2.05f + i * 0.82f, 0.19f, 0.25f, { 0.07f, 0.018f, 0.012f }, i % 4 ? Green : Red );
        light( 0.0f, 3.0f, 1.0f, "cold", 5.0f, 6.0f );
        for ( float x : { -1.9f, -0.65f, 0.65f, 1.9f } ) block( x, 0.0f, 0.75f );
    }
    else if ( name == "sk_lock" )
    {
        // The outer lock: a round hatch as tall as two people in its collar, the locking lugs, the wheel, the lamps.
        soft( metal, Dark, place( 0.0f, 1.75f, 0.14f ), 2.2f, 1.75f, 0.14f, 0.1f );
        hoop( enamel, Hazard, 0.0f, 1.7f, 0.36f, 1.55f, 0.0f, 2.0f * PI, 0.17f );
        hoop( metal, Steel, 0.0f, 1.7f, 0.48f, 1.36f, 0.0f, 2.0f * PI, 0.1f );
        drum( enamel, Grey, 0.0f, 1.7f, 0.33f, 1.28f, 0.22f, 0.0f, 36 );
        drum( enamel, Pale, 0.0f, 1.7f, 0.46f, 0.9f, 0.06f, 0.0f, 32 );
        for ( int i = 0; i < 8; ++i )
        {
            const float a = i * PI / 4.0f;
            soft( metal, Steel, by( place( 1.38f * cosf( a ), 1.7f + 1.38f * sinf( a ), 0.55f ), 0.0f, 0.0f, 0.0f, a ),
                  0.22f, 0.11f, 0.1f, 0.03f );
            box( metal, Iron, by( place( 0.55f * cosf( a ), 1.7f + 0.55f * sinf( a ), 0.5f ), 0.0f, 0.0f, 0.0f, a ),
                 0.34f, 0.05f, 0.03f );
        }
        wheel( Hazard, 0.0f, 1.7f, 0.72f, 0.46f );
        soft( enamel, Glass, place( 0.0f, 2.62f, 0.5f ), 0.22f, 0.14f, 0.04f, 0.04f );
        for ( float s : { -1.0f, 1.0f } )
        {
            box( metal, Steel, place( s * 2.45f, 1.5f, 0.2f ), 0.14f, 1.5f, 0.14f );
            for ( int i = 0; i < 6; ++i )
                box( enamel, i % 2 ? Black : Hazard, place( s * 2.45f, 0.25f + i * 0.5f, 0.35f ), 0.145f, 0.12f,
                     0.012f );
            lamp( s * 2.45f, 3.2f, 0.25f, s > 0 ? Green : Red );
            block( s * 2.45f, 0.2f, 0.3f );
        }
        gauge( -1.82f, 2.55f, 0.34f, 0.24f, v % 2 ? 0.4f : -0.3f, true );
        gauge( -1.82f, 1.95f, 0.34f, 0.18f, 0.1f );
        show( "flare3", place( 1.86f, 2.3f, 0.3f ), 0.0f, 0.34f, 0.25f, 0.012f, false );
        // The ramp up to the sill, its treads.
        for ( int i = 0; i < 4; ++i )
            box( metal, i % 2 ? Iron : Steel, place( 0.0f, 0.17f - i * 0.04f, 0.45f + i * 0.34f ), 1.15f,
                 0.16f - i * 0.04f, 0.17f );
        light( 0.0f, 2.9f, 1.5f, "amber", 5.0f, 6.5f );
        for ( float x : { -1.4f, 0.0f, 1.4f } ) block( x, 0.3f, 0.65f );
    }
    else if ( name == "sk_tools" )
    {
        // The issue counter: a shutter half up, the racks of tools behind, tethers on their reels, the list.
        soft( metal, Dark, place( 0.0f, 1.3f, 0.08f ), 2.3f, 1.3f, 0.08f, 0.04f );
        for ( float y : { 0.9f, 1.5f, 2.1f } )
        {
            box( metal, Steel, place( 0.0f, y - 0.22f, 0.32f ), 2.1f, 0.025f, 0.16f );
            for ( int i = 0; i < 8; ++i )
            {
                const float x = -1.85f + i * 0.53f;
                if ( y > 2.0f )
                    soft( enamel, i % 3 ? Hazard : Navy, place( x, y - 0.04f, 0.32f ), 0.17f, 0.16f, 0.13f, 0.04f );
                else if ( i % 2 )
                {
                    drum( enamel, Grey, x, y, 0.3f, 0.17f, 0.12f );
                    hoop( cloth, Hazard, x, y, 0.38f, 0.13f, 0.0f, 2.0f * PI, 0.022f );
                }
                else
                {
                    cyl( enamel, Yellow, x, y - 0.2f, 0.3f, 0.07f, 0.42f, 12 );
                    box( metal, Steel, place( x, y + 0.26f, 0.3f ), 0.12f, 0.035f, 0.05f );
                }
            }
        }
        for ( int i = 0; i < 4; ++i )
            box( enamel, i % 2 ? Pale : Grey, place( 0.0f, 2.68f - i * 0.09f, 0.48f ), 2.3f, 0.043f, 0.02f );
        soft( enamel, Slate, place( -0.35f, 0.52f, 0.95f ), 1.8f, 0.5f, 0.26f, 0.05f );
        soft( enamel, Hazard, place( -0.35f, 1.04f, 0.95f ), 1.88f, 0.045f, 0.32f, 0.02f );
        soft( enamel, Pale, place( -1.4f, 1.2f, 0.95f, 0.4f ), 0.18f, 0.12f, 0.2f, 0.05f );
        show( "list3", place( 0.5f, 1.09f, 0.95f ), 0.0f, 0.34f, 0.22f, 0.006f, true );
        light( 0.0f, 2.6f, 1.4f, "key", 4.0f, 5.0f );
        for ( float x : { -1.7f, -0.4f, 0.9f } ) block( x, 0.75f, 0.7f );
    }
    else if ( name == "sk_radiator" )
    {
        // Three panels in rows: cover from the flares, ways between them.
        for ( int i = 0; i < 3; ++i ) panel( i == 1 ? 0.35f : -0.25f, -1.8f + i * 1.8f, 2.5f, 2.3f - 0.1f * i );
        for ( float x : { -3.1f, 3.1f } )
        {
            pipe( metal, Copper, { { x, 0.19f, -1.8f }, { x, 0.19f, 1.8f } }, 0.11f );
            wheel( Hazard, x, 0.55f, 1.95f, 0.22f );
        }
        light( 0.0f, 0.9f, 0.9f, "amber", 4.0f, 5.0f );
        light( 0.0f, 3.2f, 2.6f, "cold", 4.0f, 7.0f );
    }
    else if ( name == "sk_valve" )
    {
        // The coolant's stand: two expansion spheres, the manifold between them, three wheels, the gauges.
        for ( float x : { -2.1f, 2.1f } )
        {
            ball( enamel, Pale, x, 1.3f, 0.9f, { 0.85f, 0.85f, 0.85f }, 0.0f, 16 );
            hoop( enamel, Hazard, x, 1.3f, 0.9f, 0.87f, 0.0f, 2.0f * PI, 0.05f );
            for ( float s : { -0.55f, 0.55f } ) box( metal, Iron, place( x + s, 0.3f, 0.9f ), 0.09f, 0.3f, 0.2f );
            block( x, 0.9f, 0.9f );
        }
        for ( int i = 0; i < 3; ++i )
        {
            const float x = -0.7f + i * 0.7f;
            pipe( enamel, i == 1 ? Hazard : Grey,
                  { { x, 0.0f, 0.3f }, { x, 1.75f, 0.3f }, { x, 1.9f, 0.45f }, { x, 1.9f, 0.9f } }, 0.14f );
            for ( float y : { 0.3f, 1.5f } ) cyl( metal, Steel, x, y, 0.3f, 0.2f, 0.09f, 14 );
            wheel( i == 1 ? Pale : Hazard, x, 1.05f, 0.66f, 0.3f );
            gauge( x, 2.3f, 0.5f, 0.2f, rnd( i + 3 ) - 0.5f, i == 1 );
            block( x, 0.4f, 0.4f );
        }
        rod( enamel, Grey, 0.0f, 1.9f, 0.9f, 0.16f, 4.2f, 14 );
        rod( metal, Copper, 0.0f, 0.34f, 0.3f, 0.11f, 3.4f, 12 );
        box( metal, Dark, place( 0.0f, 0.03f, 1.15f ), 1.3f, 0.03f, 0.35f );
        light( 0.0f, 2.8f, 1.9f, "amber", 4.2f, 5.5f );
    }
    else if ( name == "sk_weld" )
    {
        // The welder's bench under its hood: a seam in the clamps, the torch still burning, the curtain, the bottles.
        soft( metal, Steel, place( 0.0f, 0.82f, 0.85f ), 1.35f, 0.07f, 0.55f, 0.02f );
        for ( float x : { -1.2f, 1.2f } )
            for ( float z : { 0.42f, 1.28f } ) box( metal, Dark, place( x, 0.39f, z ), 0.06f, 0.39f, 0.06f );
        rod( metal, Copper, -0.2f, 1.04f, 0.9f, 0.16f, 1.5f, 16 );
        for ( float x : { -0.75f, 0.35f } ) box( enamel, Hazard, place( x, 0.98f, 0.9f ), 0.07f, 0.12f, 0.2f );
        pipe( metal, Dark, { { 0.95f, 0.95f, 0.75f }, { 0.55f, 1.2f, 0.88f }, { 0.3f, 1.18f, 0.9f } }, 0.035f );
        glow( 0.27f, 1.18f, 0.9f, { 0.06f, 0.05f, 0.05f }, Arc );
        for ( int i = 0; i < 14; ++i )
            glow( 0.27f + ( rnd( i + 5 ) - 0.5f ) * 0.9f, 0.9f + rnd( i + 25 ) * 0.35f,
                  0.9f + ( rnd( i + 45 ) - 0.5f ) * 0.8f, { 0.015f, 0.015f, 0.015f },
                  Vector4{ 8.0f, 5.0f, 1.8f, 0.0f } );
        light( 0.3f, 1.5f, 1.2f, "cold", 5.0f, 5.0f, 0.5f );
        soft( enamel, Slate, place( 0.0f, 2.45f, 0.6f ), 1.25f, 0.18f, 0.55f, 0.08f );
        cyl( metal, Grey, 0.0f, 2.6f, 0.4f, 0.22f, 0.8f, 14 );
        for ( int i = 0; i < 7; ++i )
            box( cloth, i % 2 ? Color{ 150, 70, 36, 255 } : Color{ 132, 60, 32, 255 },
                 place( 1.85f, 1.15f, 0.18f + i * 0.2f, 0.0f ), 0.025f + ( i % 2 ) * 0.02f, 1.0f, 0.1f );
        rod( metal, Steel, 1.85f, 2.18f, 0.8f, 0.03f, 0.1f, 8 );
        for ( int i = 0; i < 2; ++i )
        {
            const float x = -1.95f + i * 0.4f;
            lathe( enamel, i ? Color{ 66, 110, 160, 255 } : Color{ 176, 60, 40, 255 }, x, 0.0f, 0.4f,
                   { { 0.17f, 0.0f }, { 0.18f, 1.25f }, { 0.12f, 1.4f }, { 0.0f, 1.45f } }, 16 );
            cyl( metal, Steel, x, 1.45f, 0.4f, 0.04f, 0.16f, 8 );
        }
        ball( enamel, Slate, -0.95f, 1.08f, 0.85f, { 0.19f, 0.2f, 0.2f } );
        box( enamel, Glass, place( -0.95f, 1.1f, 1.05f ), 0.11f, 0.05f, 0.012f );
        for ( float x : { -0.9f, 0.3f, 1.2f } ) block( x, 0.85f, 0.6f );
        block( -1.75f, 0.4f, 0.35f );
    }
    else if ( name == "sk_dish" )
    {
        // The great dish leaning on its yoke, and beside it the mast with its rods and red lamps.
        cyl( metal, Dark, -1.5f, 0.0f, 0.0f, 1.1f, 0.3f, 24 );
        cyl( enamel, Slate, -1.5f, 0.3f, 0.0f, 0.45f, 0.9f, 18 );
        for ( float s : { -1.0f, 1.0f } )
            box( metal, Steel, place( -1.5f + s * 0.55f, 1.55f, 0.0f ), 0.09f, 0.55f, 0.16f );
        rod( metal, Dark, -1.5f, 1.9f, 0.0f, 0.12f, 1.4f, 12 );
        const Matrix m = MatrixMultiply( MatrixRotateX( 0.95f ), place( -1.5f, 2.15f, 0.1f ) );
        enamel.m_color = tone( enamel, Pale );
        enamel.lathe( m,
                      { { 0.0f, 0.0f },
                        { 0.7f, 0.1f },
                        { 1.3f, 0.36f },
                        { 1.75f, 0.66f },
                        { 1.78f, 0.7f },
                        { 1.2f, 0.42f },
                        { 0.6f, 0.2f },
                        { 0.0f, 0.12f } },
                      32 );
        for ( int i = 0; i < 3; ++i )
        {
            const float   a = i * 2.0944f + 0.5f;
            const Vector3 rim = Vector3Transform( { 1.55f * cosf( a ), 0.56f, 1.55f * sinf( a ) }, m );
            const Vector3 eye = Vector3Transform( { 0.0f, 1.45f, 0.0f }, m );
            metal.m_color = Dark;
            metal.tube( { rim, eye }, { 0.025f, 0.025f }, 6 );
        }
        metal.m_color = tone( metal, Hazard );
        metal.cylinder( MatrixMultiply( MatrixTranslate( 0.0f, 1.3f, 0.0f ), m ), 0.14f, 0.28f, 12 );
        truss( enamel, Hazard, { 2.0f, 0.0f, -0.3f }, { 2.0f, 4.6f, -0.3f }, 0.2f, 0.035f );
        for ( int i = 0; i < 3; ++i )
        {
            const float y = 2.4f + i * 0.8f, w = 0.85f - i * 0.2f;
            rod( metal, Steel, 2.0f, y, -0.3f, 0.035f, w * 2.0f, 8 );
            for ( float s : { -1.0f, 0.0f, 1.0f } )
                box( metal, Steel, place( 2.0f + s * w, y, -0.3f ), 0.02f, 0.02f, 0.3f );
        }
        lamp( 2.0f, 4.8f, -0.3f, Red );
        soft( enamel, Grey, place( 1.9f, 0.45f, 0.75f ), 0.5f, 0.45f, 0.3f, 0.05f );
        for ( int i = 0; i < 4; ++i )
            glow( 1.62f + i * 0.19f, 0.66f, 1.06f, { 0.05f, 0.025f, 0.012f }, i % 3 ? Green : Amber );
        pipe( cloth, Black, { { -0.5f, 0.1f, 0.6f }, { 0.4f, 0.05f, 1.1f }, { 1.5f, 0.3f, 0.8f } }, 0.07f );
        light( 0.0f, 3.0f, 2.0f, "cold", 5.0f, 7.0f );
        block( -1.5f, 0.0f, 1.15f );
        block( 2.0f, -0.3f, 0.45f );
        block( 1.9f, 0.75f, 0.55f );
        lee( -1.5f, 0.0f, 2.4f );
    }
    else if ( name == "sk_relay" )
    {
        // The relay: a wall of racks with their patch cables, the call desk, the line's picture.
        for ( int i = 0; i < 5; ++i )
        {
            const float x = -2.2f + i * 1.1f;
            soft( metal, Dark, place( x, 1.25f, 0.34f ), 0.5f, 1.25f, 0.32f, 0.04f );
            box( enamel, i == 2 ? Navy : Slate, place( x, 1.25f, 0.665f ), 0.44f, 1.15f, 0.008f );
            if ( i == 2 )
            {
                show( "relay3", place( x, 1.7f, 0.665f ), 0.0f, 0.4f, 0.28f, 0.014f, false );
                for ( int j = 0; j < 5; ++j )
                    pipe( cloth, j % 2 ? Hazard : Pale,
                          { { x - 0.3f + j * 0.15f, 1.15f, 0.69f },
                            { x - 0.1f + j * 0.05f, 0.65f + 0.07f * j, 0.86f },
                            { x + 0.3f - j * 0.12f, 1.05f, 0.69f } },
                          0.014f );
                continue;
            }
            for ( int j = 0; j < 8; ++j )
            {
                box( metal, Steel, place( x, 0.3f + j * 0.27f, 0.685f ), 0.4f, 0.012f, 0.012f );
                for ( int k = 0; k < 4; ++k )
                    if ( rnd( i * 40 + j * 5 + k ) > 0.55f )
                        glow( x - 0.27f + k * 0.18f, 0.41f + j * 0.27f, 0.69f, { 0.035f, 0.022f, 0.008f },
                              rnd( i + j + k ) > 0.8f ? Amber : Green );
            }
        }
        rod( metal, Steel, 0.0f, 2.62f, 0.35f, 0.06f, 5.5f, 10 );
        for ( float x : { -2.0f, 0.3f, 2.3f } )
            pipe( cloth, Black, { { x, 2.62f, 0.35f }, { x + 0.25f, 3.0f, 0.2f }, { x + 0.3f, 3.3f, 0.0f } }, 0.06f );
        light( 0.0f, 2.3f, 1.6f, "green", 2.4f, 5.0f );
        light( 1.5f, 2.6f, 2.0f, "cold", 3.0f, 5.0f );
        for ( float x : { -2.2f, -1.1f, 0.0f, 1.1f, 2.2f } ) block( x, 0.34f, 0.55f );
    }
    else if ( name == "sk_crawler" )
    {
        // The maintenance crawler on its rail: six wheels, the cab lit, its arm folded over the plate it was mending.
        for ( float z : { -0.62f, 0.62f } )
        {
            rod( metal, Steel, 0.0f, 0.14f, z, 0.08f, 7.4f, 8 );
            for ( int i = 0; i < 8; ++i ) box( metal, Dark, place( -3.3f + i * 0.94f, 0.04f, z ), 0.14f, 0.04f, 0.22f );
        }
        for ( float x : { -1.9f, -0.6f, 0.7f } )
            for ( float z : { -0.68f, 0.68f } )
            {
                drum( metal, Black, x, 0.42f, z, 0.3f, 0.22f, 0.0f, 20 );
                drum( enamel, Hazard, x, 0.42f, z * 1.18f, 0.13f, 0.04f, 0.0f, 12 );
            }
        soft( enamel, Hazard, place( -0.6f, 0.78f, 0.0f ), 1.75f, 0.24f, 0.6f, 0.08f );
        soft( enamel, Pale, place( -1.55f, 1.42f, 0.0f ), 0.66f, 0.42f, 0.55f, 0.2f );
        soft( enamel, Glass, place( -1.55f, 1.5f, 0.52f ), 0.5f, 0.24f, 0.05f, 0.05f );
        glow( -1.55f, 1.34f, 0.585f, { 0.4f, 0.03f, 0.008f }, Lit );
        soft( enamel, Slate, place( 0.3f, 1.2f, -0.12f ), 0.55f, 0.2f, 0.4f, 0.06f );
        for ( int i = 0; i < 3; ++i ) cyl( enamel, Pale, -0.1f + i * 0.32f, 1.35f, -0.2f, 0.12f, 0.3f, 12 );
        cyl( metal, Dark, 1.0f, 1.0f, 0.1f, 0.28f, 0.22f, 16 );
        const Vector3 a = { 1.0f, 1.2f, 0.1f }, b = { 1.55f, 2.6f, 0.0f }, c = { 3.05f, 1.55f, 0.2f },
                      d = { 3.1f, 0.6f, 0.3f };
        pipe( enamel, Hazard, { a, b }, 0.13f );
        pipe( enamel, Hazard, { b, c }, 0.1f );
        pipe( metal, Steel, { c, d }, 0.06f );
        for ( const Vector3 &q : { a, b, c } ) ball( metal, Dark, q.x, q.y, q.z, { 0.17f, 0.17f, 0.17f }, 0.0f, 8 );
        soft( metal, Steel, place( d.x, d.y - 0.1f, d.z ), 0.2f, 0.08f, 0.2f, 0.02f );
        glow( d.x, 0.36f, d.z, { 0.06f, 0.05f, 0.05f }, Arc );
        box( enamel, Grey, place( 3.1f, 0.14f, 0.3f ), 0.6f, 0.03f, 0.55f );
        lamp( -1.55f, 2.02f, 0.0f, Amber );
        light( 3.0f, 1.2f, 1.0f, "cold", 3.5f, 4.5f, 0.4f );
        light( -1.4f, 2.4f, 1.2f, "amber", 3.0f, 5.0f );
        for ( float x : { -1.9f, -0.6f, 0.7f } ) block( x, 0.0f, 0.8f );
        lee( -0.8f, 0.0f, 2.0f );
    }
    else if ( name == "sk_clamps" )
    {
        // A cargo can hanging in the freight ring's docking clamps over its landing frame: the two yellow portals, their
        // jaws round the can's ends, the feed line, the release stand.
        const float y = 1.75f;
        soft( enamel, v % 2 ? Color{ 96, 108, 128, 255 } : Color{ 150, 80, 48, 255 }, place( 0.0f, y, 0.0f ), 2.6f,
              0.85f, 0.85f, 0.14f );
        for ( int i = 0; i < 8; ++i ) box( enamel, Slate, place( -2.1f + i * 0.6f, y, 0.0f ), 0.07f, 0.89f, 0.89f );
        for ( float s : { -1.0f, 1.0f } )
        {
            soft( metal, Dark, place( s * 2.7f, y, 0.0f ), 0.13f, 0.72f, 0.72f, 0.08f );
            drum( enamel, Hazard, s * 2.78f, y, 0.0f, 0.24f, 0.1f );
        }
        show( "can3", place( 0.33f, y, 0.0f ), 0.0f, 0.5f, 0.25f, 0.91f, false );
        for ( float x : { -1.8f, 1.8f } )
        {
            for ( float z : { -1.4f, 1.4f } )
            {
                soft( metal, Dark, place( x, 0.16f, z ), 0.36f, 0.16f, 0.3f, 0.05f );
                truss( enamel, Hazard, { x, 0.3f, z }, { x, 3.35f, z * 0.8f }, 0.13f, 0.035f );
                block( x, z, 0.4f );
            }
            soft( enamel, Hazard, place( x, 3.45f, 0.0f ), 0.3f, 0.18f, 1.3f, 0.06f );
            for ( float s : { -1.0f, 1.0f } )
            {
                box( metal, Steel, place( x, y + 1.25f, s * 0.55f ), 0.1f, 0.55f, 0.1f );
                soft( metal, Steel, place( x, y + s * 0.02f + 0.55f, s * 1.0f, 0.0f, 0.0f ), 0.22f, 0.55f, 0.1f,
                      0.04f );
                soft( enamel, Hazard, place( x, y - 0.05f, s * 0.98f ), 0.26f, 0.16f, 0.14f, 0.04f );
            }
            lamp( x, 3.75f, 0.0f, Green );
        }
        for ( float z : { -0.8f, 0.8f } ) box( metal, Iron, place( 0.0f, 0.04f, z ), 2.6f, 0.04f, 0.09f );
        for ( int i = 0; i < 9; ++i )
            box( enamel, i % 2 ? Black : Hazard, place( -2.0f + i * 0.5f, 0.012f, 0.0f ), 0.22f, 0.012f, 0.7f );
        pipe( cloth, Black, { { -2.6f, 0.1f, 1.5f }, { -1.0f, 0.3f, 1.1f }, { -0.6f, 1.0f, 0.75f } }, 0.1f );
        desk( 3.3f, 0.9f, -0.5f, 0.55f, v, 1 );
        block( 3.3f, 0.9f, 0.55f );
        block( -0.9f, 0.0f, 0.9f );
        block( 0.9f, 0.0f, 0.9f );
        lee( 0.0f, 0.0f, 2.6f );
        light( -1.5f, 3.0f, 2.0f, "cold", 5.0f, 6.0f );
        light( 1.8f, 3.0f, 2.0f, "amber", 4.0f, 6.0f );
    }
    else if ( name == "sk_crane" )
    {
        // The harbour crane: a turret on its ring, the long arm up and out, a pallet of foil bales on the hook.
        cyl( metal, Dark, -1.9f, 0.0f, 0.3f, 1.05f, 0.22f, 28 );
        cyl( enamel, Hazard, -1.9f, 0.22f, 0.3f, 0.82f, 0.5f, 24 );
        soft( enamel, Hazard, place( -2.0f, 1.3f, 0.3f ), 0.8f, 0.6f, 0.65f, 0.14f );
        soft( enamel, Glass, place( -2.0f, 1.45f, 0.93f ), 0.55f, 0.28f, 0.05f, 0.05f );
        glow( -2.0f, 1.22f, 0.98f, { 0.45f, 0.028f, 0.008f }, Lit );
        soft( metal, Iron, place( -2.95f, 1.45f, 0.3f ), 0.3f, 0.5f, 0.6f, 0.06f );
        truss( enamel, Hazard, { -1.55f, 1.8f, 0.3f }, { 2.4f, 4.1f, 0.0f }, 0.22f, 0.045f );
        pipe( metal, Steel, { { -1.3f, 0.9f, 0.3f }, { 0.0f, 2.7f, 0.2f } }, 0.11f );
        ball( metal, Dark, 2.45f, 4.14f, 0.0f, { 0.24f, 0.24f, 0.24f } );
        pipe( metal, Dark, { { 2.45f, 4.0f, 0.0f }, { 2.45f, 1.9f, 0.0f } }, 0.025f );
        for ( float s : { -1.0f, 1.0f } )
            pipe( metal, Dark, { { 2.45f, 1.9f, 0.0f }, { 2.45f + s * 0.75f, 1.1f, 0.0f } }, 0.018f );
        box( metal, Iron, place( 2.45f, 0.4f, 0.0f ), 0.95f, 0.06f, 0.7f );
        for ( int i = 0; i < 2; ++i )
            for ( int j = 0; j < 2; ++j )
                soft( cloth, ( i + j + (int)v ) % 2 ? Color{ 190, 176, 120, 255 } : Pale,
                      place( 2.0f + i * 0.9f, 0.76f, -0.33f + j * 0.66f, 0.04f * i ), 0.4f, 0.3f, 0.3f, 0.12f );
        for ( float x : { 2.0f, 2.9f } ) box( cloth, Hazard, place( x, 1.07f, 0.0f ), 0.04f, 0.012f, 0.66f );
        lamp( 2.45f, 4.55f, 0.0f, Red );
        light( 2.4f, 2.6f, 1.6f, "cold", 4.5f, 6.0f );
        light( -2.2f, 2.8f, 1.6f, "amber", 3.0f, 5.0f );
        block( -1.9f, 0.3f, 1.1f );
        block( 2.45f, 0.0f, 0.95f );
        lee( -2.0f, 0.3f, 2.2f );
    }
    else if ( name == "sk_watch" )
    {
        // The harbour watch: its board of berths across the wall, two desks, the seat that is empty.
        soft( metal, Dark, place( 0.0f, 1.9f, 0.1f ), 2.6f, 0.9f, 0.1f, 0.05f );
        show( "berth3", place( -0.72f, 1.9f, 0.1f ), 0.0f, 1.65f, 0.74f, 0.11f, false );
        show( "cams", place( 1.74f, 1.9f, 0.1f ), 0.0f, 0.74f, 0.55f, 0.11f, false );
        for ( int i = -1; i <= 1; i += 2 )
        {
            desk( i * 1.35f, 0.95f, 0.0f, 1.05f, v + i + 1, 2 );
            block( i * 1.35f - 0.5f, 0.95f, 0.6f );
            block( i * 1.35f + 0.5f, 0.95f, 0.6f );
        }
        seat( 0.6f, 0.0f, 1.95f, 0.3f, 1.0f );
        for ( int i = 0; i < 7; ++i )
            glow( -2.2f + i * 0.3f, 0.95f + 0.0f, 0.215f, { 0.05f, 0.035f, 0.01f }, i == 4 ? Red : Green );
        light( 0.0f, 2.5f, 1.6f, "cold", 4.0f, 6.0f );
    }
    else if ( name == "sk_mast" )
    {
        // The warning mast over the waiting berth: its turning lamps, the horns, the board with the minutes left.
        cyl( metal, Dark, 0.0f, 0.0f, 0.0f, 0.9f, 0.2f, 24 );
        truss( metal, Steel, { 0.0f, 0.2f, 0.0f }, { 0.0f, 4.2f, 0.0f }, 0.22f, 0.04f );
        cyl( enamel, Slate, 0.0f, 4.2f, 0.0f, 0.55f, 0.1f, 20 );
        column( 0.0f, 4.55f, 0.0f, 0.3f, 0.24f, Warm );
        cyl( enamel, Hazard, 0.0f, 4.8f, 0.0f, 0.42f, 0.14f, 20 );
        lamp( 0.0f, 5.1f, 0.0f, Red );
        for ( float s : { -1.0f, 1.0f } )
        {
            enamel.m_color = tone( enamel, Hazard );
            enamel.lathe( MatrixMultiply( MatrixRotateZ( -s * PI * 0.5f ), place( s * 0.25f, 3.6f, 0.1f ) ),
                          { { 0.1f, 0.0f }, { 0.14f, 0.25f }, { 0.34f, 0.55f }, { 0.3f, 0.55f }, { 0.0f, 0.1f } }, 18 );
        }
        soft( enamel, Dark, place( 0.0f, 2.3f, 0.36f ), 1.15f, 0.68f, 0.1f, 0.05f );
        show( "flare3", place( 0.0f, 2.3f, 0.36f ), 0.0f, 1.05f, 0.58f, 0.11f, false );
        for ( float s : { -1.0f, 1.0f } )
        {
            // A bench for those who wait, a bollard with a line.
            soft( enamel, Navy, place( s * 1.9f, 0.46f, 0.3f ), 0.85f, 0.08f, 0.3f, 0.03f );
            soft( enamel, Navy, place( s * 1.9f, 0.82f, 0.02f ), 0.85f, 0.28f, 0.06f, 0.03f );
            for ( float x : { -0.7f, 0.7f } ) box( metal, Dark, place( s * 1.9f + x, 0.2f, 0.25f ), 0.06f, 0.2f, 0.2f );
            cyl( metal, Iron, s * 1.4f, 0.0f, 1.45f, 0.2f, 0.42f, 14 );
            cyl( enamel, Hazard, s * 1.4f, 0.42f, 1.45f, 0.27f, 0.12f, 14 );
            block( s * 1.9f, 0.3f, 0.6f );
            block( s * 1.4f, 1.45f, 0.3f );
        }
        // The berth painted on the deck, and at both ends a screen of armoured slats with its flood lamp.
        for ( int i = 0; i < 24; ++i )
            for ( float z : { -0.75f, 2.0f } )
                box( enamel, i % 2 ? Hazard : Slate, place( -4.4f + i * 0.383f, 0.012f, z ), 0.19f, 0.012f, 0.1f );
        for ( float s : { -1.0f, 1.0f } )
        {
            for ( float x : { 3.0f, 4.3f } ) box( metal, Iron, place( s * x, 1.15f, -0.2f ), 0.07f, 1.15f, 0.09f );
            for ( int i = 0; i < 6; ++i )
                box( enamel, i == 5 ? Hazard : Grey, place( s * 3.65f, 0.45f + i * 0.34f, -0.2f ), 0.72f, 0.13f,
                     0.035f );
            glow( s * 3.65f, 2.5f, -0.1f, { 0.45f, 0.05f, 0.04f }, Lit );
            light( s * 3.65f, 2.4f, 0.9f, "key", 4.0f, 5.0f );
            block( s * 3.65f, -0.2f, 0.75f );
            lee( s * 3.65f, -0.2f, 1.8f );
        }
        hoop( cloth, Pale, -1.4f, 0.22f, 1.45f, 0.28f, 0.0f, PI, 0.035f );
        light( 0.0f, 3.9f, 1.4f, "amber", 7.0f, 8.0f, 0.35f );
        block( 0.0f, 0.0f, 0.9f );
    }
    else if ( name == "sk_spools" )
    {
        // Four cable drums taller than a man, standing on their rims in a rack, their faces to the aisle, one with its
        // end run out over the floor.
        for ( int i = 0; i < 4; ++i )
        {
            const float x = -3.15f + i * 2.1f, r = 1.0f;
            auto        disc = [&]( MeshBuilder &mb, Color k, float z, float radius, float depth, int sides )
            {
                mb.m_color = tone( mb, k );
                mb.cylinder( lieZ( x, r + 0.15f, z ), radius, depth, sides );
            };
            disc( enamel, i % 2 ? Hazard : Grey, -0.1f, r, 0.14f, 28 );
            disc( cloth, i % 2 ? Color{ 66, 92, 134, 255 } : Color{ 170, 104, 62, 255 }, 0.04f, r * 0.8f, 0.9f, 24 );
            disc( enamel, i % 2 ? Hazard : Grey, 0.94f, r, 0.14f, 28 );
            disc( metal, Dark, 1.11f, 0.24f, 0.12f, 14 );
            for ( int k = 0; k < 6; ++k )
            {
                const float t = k * PI / 3.0f + i;
                pipe( metal, Steel,
                      { { x, r + 0.15f, 1.13f }, { x + cosf( t ) * 0.62f, r + 0.15f + sinf( t ) * 0.62f, 1.13f } },
                      0.045f );
            }
            block( x, 0.5f, 0.8f );
        }
        for ( float x : { -4.2f, -2.1f, 0.0f, 2.1f, 4.2f } )
            for ( float z : { -0.25f, 1.2f } ) pipe( metal, Iron, { { x, 0.0f, z }, { x, 1.25f, z } }, 0.07f );
        for ( float z : { -0.25f, 1.2f } ) rod( metal, Iron, 0.0f, 1.25f, z, 0.06f, 8.4f, 10 );
        pipe( cloth, Black,
              { { 1.05f, 0.5f, 0.6f }, { 1.2f, 0.06f, 1.9f }, { 2.6f, 0.06f, 2.3f }, { 3.8f, 0.06f, 1.9f } }, 0.07f );
        light( -1.5f, 3.2f, 2.4f, "key", 3.6f, 6.0f );
        light( 1.8f, 3.2f, 2.4f, "amber", 3.0f, 5.0f );
    }
    else if ( name == "sk_air" )
    {
        // The filling stand: a bank of blue bottles on the line, the compressor, the gauge board.
        soft( metal, Dark, place( 0.0f, 1.45f, 0.08f ), 2.1f, 0.75f, 0.07f, 0.04f );
        for ( int i = 0; i < 7; ++i )
        {
            const float x = -1.55f + i * 0.42f;
            lathe( enamel, { 64, 128, 210, 255 }, x, 0.1f, 0.48f,
                   { { 0.16f, 0.0f }, { 0.17f, 0.95f }, { 0.11f, 1.1f }, { 0.0f, 1.14f } }, 16 );
            cyl( metal, Steel, x, 1.22f, 0.48f, 0.045f, 0.1f, 8 );
            pipe( metal, Steel, { { x, 1.32f, 0.48f }, { x, 1.7f, 0.2f } }, 0.016f );
        }
        rod( metal, Copper, -0.3f, 1.7f, 0.2f, 0.06f, 2.8f, 10 );
        gauge( -1.0f, 2.05f, 0.18f, 0.2f, 0.5f );
        gauge( -0.45f, 2.05f, 0.18f, 0.2f, -0.6f, true );
        soft( enamel, Pale, place( 1.75f, 0.55f, 0.6f ), 0.45f, 0.55f, 0.42f, 0.09f );
        drum( metal, Iron, 1.75f, 0.62f, 1.04f, 0.26f, 0.08f );
        glow( 1.75f, 1.0f, 1.03f, { 0.2f, 0.03f, 0.008f }, Cold );
        for ( int i = 0; i < 7; ++i )
            glow( -1.55f + i * 0.42f, 0.86f, 0.66f, { 0.03f, 0.03f, 0.012f }, i == 5 ? Amber : Green );
        light( 0.0f, 2.3f, 1.5f, "cold", 4.2f, 5.0f );
        for ( float x : { -1.4f, -0.4f, 0.6f, 1.7f } ) block( x, 0.5f, 0.5f );
    }
    else if ( name == "sk_f_helmets" )
    {
        // A rack of helmets on pegs, gloves in the tray under it.
        for ( float x : { -1.3f, 1.3f } ) box( metal, Iron, place( x, 0.9f, 0.3f ), 0.05f, 0.9f, 0.05f );
        for ( float y : { 1.0f, 1.55f } )
        {
            box( metal, Steel, place( 0.0f, y - 0.2f, 0.35f ), 1.35f, 0.025f, 0.2f );
            for ( int i = 0; i < 5; ++i )
            {
                if ( ( i + (int)v + (int)( y * 3 ) ) % 6 == 0 ) continue;
                const float x = -1.05f + i * 0.52f;
                ball( enamel, i % 3 ? Pale : Hazard, x, y, 0.36f, { 0.19f, 0.18f, 0.19f } );
                soft( enamel, Glass, place( x, y, 0.52f ), 0.12f, 0.08f, 0.05f, 0.04f );
            }
        }
        soft( enamel, Navy, place( 0.0f, 0.4f, 0.42f ), 1.3f, 0.14f, 0.28f, 0.04f );
        for ( int i = 0; i < 8; ++i )
            soft( cloth, i % 2 ? Hazard : Grey, place( -1.05f + i * 0.3f, 0.57f, 0.42f, 0.4f * ( i % 3 ) ), 0.09f,
                  0.04f, 0.14f, 0.03f );
        for ( float x : { -0.8f, 0.8f } ) block( x, 0.35f, 0.5f );
    }
    else if ( name == "sk_f_hoses" )
    {
        // Air hoses lying in loops from their manifold on the deck.
        soft( enamel, Slate, place( -1.0f, 0.3f, 0.0f ), 0.24f, 0.3f, 0.34f, 0.05f );
        gauge( -1.0f, 0.42f, 0.36f, 0.1f, 0.3f );
        for ( int i = 0; i < 3; ++i )
        {
            std::vector<Vector3> path;
            for ( int k = 0; k <= 22; ++k )
            {
                const float t = k / 22.0f;
                path.push_back( { -0.8f + t * 2.0f + 0.25f * sinf( t * 9.0f + i ), 0.05f + 0.02f * i,
                                  ( i - 1 ) * 0.45f * t + 0.3f * sinf( t * 13.0f + i * 2.0f ) } );
            }
            pipe( cloth, i == 1 ? Hazard : Color{ 40, 90, 160, 255 }, path, 0.04f );
            cyl( metal, Steel, path.back().x, 0.02f, path.back().z, 0.08f, 0.14f, 10 );
        }
        block( -1.0f, 0.0f, 0.4f );
    }
    else if ( name == "sk_f_bins" )
    {
        // A rolling tool cart with its open drawers and parts bins.
        soft( enamel, Hazard, place( 0.0f, 0.55f, 0.0f ), 0.8f, 0.4f, 0.4f, 0.04f );
        for ( int i = 0; i < 3; ++i ) box( metal, Dark, place( 0.0f, 0.35f + i * 0.2f, 0.41f ), 0.72f, 0.012f, 0.006f );
        soft( enamel, Hazard, place( 0.0f, 0.55f, 0.56f ), 0.72f, 0.07f, 0.16f, 0.02f );
        for ( int i = 0; i < 6; ++i )
        {
            const float x = -0.6f + i * 0.24f;
            box( enamel, i % 2 ? Navy : Grey, place( x, 1.02f, -0.1f ), 0.1f, 0.07f, 0.16f );
            for ( int k = 0; k < 3; ++k )
                cyl( metal, Steel, x - 0.04f + k * 0.04f, 1.06f, -0.14f + k * 0.07f, 0.022f, 0.09f, 8 );
        }
        rod( metal, Steel, 0.2f, 1.0f, 0.25f, 0.025f, 0.9f, 8 );
        for ( float x : { -0.65f, 0.65f } )
            for ( float z : { -0.3f, 0.3f } ) drum( metal, Black, x, 0.1f, z, 0.1f, 0.07f, 0.0f, 10 );
        block( 0.0f, 0.0f, 0.75f );
    }
    else if ( name == "sk_f_fins" )
    {
        // Spare radiator fins stacked flat on trestles, a few leaning.
        for ( float x : { -1.3f, 1.3f } ) box( metal, Dark, place( x, 0.2f, 0.0f ), 0.1f, 0.2f, 0.65f );
        for ( int i = 0; i < 6; ++i )
        {
            box( enamel, i % 2 ? Grey : Slate, place( 0.05f * ( i % 3 ), 0.44f + i * 0.075f, 0.0f, 0.03f * ( i % 3 ) ),
                 1.6f, 0.022f, 0.55f );
            box( metal, Copper, place( 1.64f, 0.44f + i * 0.075f, 0.0f ), 0.03f, 0.022f, 0.55f );
        }
        for ( int i = 0; i < 3; ++i )
            box( enamel, Grey,
                 MatrixMultiply( MatrixRotateX( -0.35f ), place( -0.9f + i * 0.9f, 0.5f, 0.82f + i * 0.02f ) ), 0.4f,
                 0.55f, 0.022f );
        block( -0.8f, 0.1f, 0.85f );
        block( 0.8f, 0.1f, 0.85f );
    }
    else if ( name == "sk_f_coolant" )
    {
        // Coolant drums in a drip tray, one with its pump and hose.
        box( metal, Iron, place( 0.0f, 0.06f, 0.0f ), 1.25f, 0.06f, 0.75f );
        for ( int i = 0; i < 5; ++i )
        {
            const float x = -0.82f + ( i % 3 ) * 0.82f - ( i > 2 ? -0.4f : 0.0f ), z = i < 3 ? -0.32f : 0.36f;
            cyl( enamel, i == 1 ? Hazard : Color{ 54, 120, 150, 255 }, x, 0.12f, z, 0.32f, 0.85f, 18 );
            for ( float y : { 0.35f, 0.75f } ) cyl( metal, Steel, x, y, z, 0.335f, 0.035f, 18 );
            cyl( metal, Dark, x, 0.97f, z, 0.07f, 0.05f, 10 );
        }
        pipe( cloth, Black,
              { { -0.82f, 1.02f, -0.32f }, { -0.5f, 1.45f, 0.2f }, { 0.5f, 0.1f, 0.9f }, { 1.2f, 0.06f, 1.0f } },
              0.05f );
        block( -0.55f, 0.0f, 0.75f );
        block( 0.55f, 0.0f, 0.75f );
    }
    else if ( name == "sk_f_cot" )
    {
        // The welder's cot with a blanket, the thermos and the helmet by it, a picture taped to the post.
        soft( metal, Dark, place( 0.0f, 0.32f, 0.55f ), 1.15f, 0.06f, 0.45f, 0.02f );
        for ( float x : { -1.05f, 1.05f } ) box( metal, Dark, place( x, 0.15f, 0.55f ), 0.04f, 0.15f, 0.4f );
        soft( cloth, Color{ 112, 92, 72, 255 }, place( 0.2f, 0.46f, 0.55f ), 0.85f, 0.09f, 0.43f, 0.07f );
        soft( cloth, Pale, place( -0.88f, 0.47f, 0.55f ), 0.2f, 0.08f, 0.3f, 0.06f );
        soft( enamel, Navy, place( 1.55f, 0.35f, 0.55f ), 0.28f, 0.35f, 0.28f, 0.04f );
        cyl( metal, Steel, 1.5f, 0.7f, 0.5f, 0.09f, 0.34f, 12 );
        cyl( enamel, Hazard, 1.66f, 0.7f, 0.65f, 0.07f, 0.11f, 12 );
        box( enamel, Pale, place( -0.5f, 1.3f, 0.06f ), 0.2f, 0.15f, 0.006f );
        light( 1.55f, 1.4f, 0.8f, "amber", 2.2f, 3.0f );
        block( -0.55f, 0.55f, 0.55f );
        block( 0.55f, 0.55f, 0.55f );
        block( 1.55f, 0.55f, 0.35f );
    }
    else if ( name == "sk_f_cables" )
    {
        // Coils of cable stacked on the floor, their plugs out.
        for ( int i = 0; i < 4; ++i )
        {
            const float x = -0.9f + ( i % 2 ) * 1.0f + i * 0.25f, z = ( i / 2 ) * 0.8f - 0.4f;
            for ( int k = 0; k < 4; ++k )
                arc( cloth,
                     i % 3 == 0   ? Hazard
                     : i % 3 == 1 ? Black
                                  : Navy,
                     x, 0.06f + k * 0.075f, z, 0.4f - k * 0.018f, 0.0f, 2.0f * PI, 0.04f );
            soft( metal, Steel, place( x + 0.46f, 0.07f, z + 0.1f ), 0.1f, 0.06f, 0.06f, 0.01f );
            block( x, z, 0.45f );
        }
    }
    else if ( name == "sk_f_panels" )
    {
        // Spare reflector segments of the dishes on edge in their rack.
        for ( float x : { -1.2f, 1.2f } )
        {
            box( metal, Dark, place( x, 0.07f, 0.0f ), 0.08f, 0.07f, 0.8f );
            box( metal, Iron, place( x, 0.6f, -0.75f ), 0.05f, 0.55f, 0.05f );
        }
        for ( int i = 0; i < 4; ++i )
        {
            const Matrix m = MatrixMultiply( MatrixRotateX( -0.28f ), place( 0.0f, 0.75f, -0.55f + i * 0.36f ) );
            box( enamel, i % 2 ? Pale : Color{ 170, 178, 190, 255 }, m, 1.05f - 0.08f * i, 0.62f, 0.02f );
            box( metal, Iron, by( m, 0.0f, 0.0f, 0.03f ), 1.0f - 0.08f * i, 0.025f, 0.012f );
        }
        block( -0.7f, 0.0f, 0.8f );
        block( 0.7f, 0.0f, 0.8f );
    }
    else if ( name == "sk_f_trench" )
    {
        // An open cable trench: its covers lifted and stacked, the lines in it.
        box( metal, Black, place( 0.0f, 0.012f, 0.0f ), 2.4f, 0.012f, 0.32f );
        for ( int i = 0; i < 4; ++i )
            pipe( cloth, i % 2 ? Hazard : Color{ 40, 90, 160, 255 },
                  { { -2.4f, 0.05f, -0.2f + i * 0.13f },
                    { 0.0f, 0.08f, -0.18f + i * 0.12f },
                    { 2.4f, 0.05f, -0.2f + i * 0.13f } },
                  0.035f );
        for ( float z : { -0.38f, 0.38f } ) box( metal, Steel, place( 0.0f, 0.035f, z ), 2.45f, 0.035f, 0.04f );
        for ( int i = 0; i < 3; ++i )
            box( metal, i % 2 ? Iron : Steel, place( 1.6f, 0.05f + i * 0.07f, 0.95f, 0.1f * i ), 0.55f, 0.03f, 0.36f );
        block( 1.6f, 0.95f, 0.5f );
    }
    else if ( name == "sk_f_sleepers" )
    {
        // What the crawler's track is mended with: sleepers in a stack, a spare wheel, clamps.
        for ( int i = 0; i < 9; ++i )
        {
            const int row = i / 3;
            box( metal, row % 2 ? Iron : Dark,
                 place( -0.6f + ( i % 3 ) * 0.6f, 0.11f + row * 0.17f, 0.0f, row % 2 * 0.05f ), 0.17f, 0.075f, 0.85f );
        }
        drum( metal, Black, 1.6f, 0.45f, 0.0f, 0.45f, 0.24f, PI * 0.5f, 20 );
        drum( enamel, Hazard, 1.6f, 0.45f, 0.0f, 0.2f, 0.28f, PI * 0.5f, 12 );
        for ( int i = 0; i < 5; ++i )
            hoop( metal, Steel, -1.6f + 0.08f * i, 0.03f, -0.5f + i * 0.25f, 0.12f, 0.0f, PI, 0.03f );
        block( 0.0f, 0.0f, 0.95f );
        block( 1.6f, 0.0f, 0.45f );
    }
    else if ( name == "sk_f_bales" )
    {
        // Foil bales of freight under a net, lashed down.
        for ( int i = 0; i < 5; ++i )
        {
            const bool  up = i > 2;
            const float x = up ? -0.45f + ( i - 3 ) * 0.9f : -0.95f + i * 0.95f;
            soft( cloth, i % 2 ? Color{ 196, 180, 120, 255 } : Color{ 170, 176, 188, 255 },
                  place( x, up ? 0.92f : 0.32f, 0.0f, 0.05f * ( i % 3 ) ), 0.45f, 0.3f, 0.5f, 0.17f );
        }
        for ( float x : { -0.95f, 0.0f, 0.95f } )
            pipe( cloth, Hazard,
                  { { x, 0.03f, 0.62f },
                    { x, 0.66f, 0.52f },
                    { x * 0.8f, 1.26f, 0.0f },
                    { x, 0.66f, -0.52f },
                    { x, 0.03f, -0.62f } },
                  0.025f );
        block( -0.75f, 0.0f, 0.75f );
        block( 0.75f, 0.0f, 0.75f );
    }
    else if ( name == "sk_f_lines" )
    {
        // Mooring: two bollards, the line between them laid in figures of eight.
        for ( float x : { -1.4f, 1.4f } )
        {
            cyl( metal, Iron, x, 0.0f, 0.0f, 0.3f, 0.12f, 16 );
            cyl( metal, Dark, x, 0.12f, 0.0f, 0.18f, 0.45f, 16 );
            cyl( enamel, Hazard, x, 0.57f, 0.0f, 0.27f, 0.12f, 16 );
            block( x, 0.0f, 0.35f );
        }
        for ( int k = 0; k < 3; ++k )
        {
            std::vector<Vector3> path;
            for ( int i = 0; i <= 32; ++i )
            {
                const float t = i * 2.0f * PI / 32.0f;
                path.push_back( { sinf( t ) * ( 0.95f - k * 0.1f ), 0.05f + k * 0.08f, sinf( 2.0f * t ) * 0.3f } );
            }
            pipe( cloth, k == 1 ? Hazard : Pale, path, 0.045f );
        }
    }
    else if ( name == "sk_f_bags" )
    {
        // What the waiting crews leave: kit bags, a case with a sticker, a flask.
        const Color k[4] = { Navy, Color{ 120, 100, 70, 255 }, Hazard, Grey };
        for ( int i = 0; i < 4; ++i )
        {
            const float x = -0.95f + i * 0.62f;
            soft( cloth, k[( i + v ) % 4], place( x, 0.24f, ( i % 2 ) * 0.3f - 0.15f, 0.5f * ( i % 3 ) - 0.4f ), 0.3f,
                  0.22f, 0.46f, 0.17f );
            hoop( cloth, Black, x, 0.45f, ( i % 2 ) * 0.3f - 0.15f, 0.14f, 0.0f, PI, 0.022f );
        }
        soft( enamel, Color{ 70, 96, 90, 255 }, place( 1.45f, 0.3f, 0.0f, 0.3f ), 0.3f, 0.3f, 0.2f, 0.05f );
        box( enamel, Pale, place( 1.45f, 0.38f, 0.22f, 0.3f ), 0.1f, 0.08f, 0.006f );
        cyl( metal, Steel, 1.4f, 0.6f, 0.0f, 0.08f, 0.26f, 10 );
        block( -0.4f, 0.0f, 0.75f );
        block( 0.9f, 0.0f, 0.65f );
    }
    else
        return false;
    return true;
}

}   // namespace spaceopera
