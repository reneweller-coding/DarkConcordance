/**
 * @file LevelKael.cpp
 * @brief   What the rooms of Kael's star lifter are known by (sets/kael.txt): the dose gate and its badge wall, the suit
 *          wash, the bunks behind their lead shutters, the mess hatch, the dose readers' couch, the open magnet coil, the
 *          capacitor bank, the coil control, the lifting lasers over the edge, the mirror bench, the cooling plant, the
 *          benches where the cores are installed, the collecting funnel with the river behind it, the spectrometer and the
 *          shield store.
 * @details Built with a piece's frame (LevelPieces.h). What hangs beside a platform lies at negative z (LevelOpen.cpp).
 *          Tall pieces register a lee (PieceFrame::lee): behind them neither the gusts nor the dose reach.
 * @author  Rene Weller
 */
#include "LevelPieces.h"

namespace spaceopera
{

bool Level::PieceFrame::starLifter( const std::string &name, unsigned v )
{
    const Color   Pale = { 196, 200, 202, 255 }, Steelblue = { 70, 84, 100, 255 }, Lead = { 92, 92, 102, 255 },
                  Oxide = { 150, 66, 40, 255 }, Signal = { 255, 96, 34, 255 }, Copper = { 198, 110, 58, 255 },
                  Glass = { 24, 30, 40, 255 }, Leaf = { 96, 160, 110, 255 };
    const Vector4 Warm = { 4.6f, 2.0f, 0.5f, 0.0f }, Lit = { 4.4f, 4.3f, 4.0f, 0.0f },
                  Plasma = { 0.3f, 0.065f, 0.01f, 0.0f }, Core = { 0.55f, 0.2f, 0.04f, 0.0f },
                  Beam = { 8.0f, 1.0f, 0.5f, 0.0f }, Coil = { 1.0f, 3.0f, 6.0f, 0.0f };
    MeshBuilder  &metal = m_kit.m_metal, &enamel = m_kit.m_enamel, &cloth = m_kit.m_cloth;
    m_painted = true;

    // A lead shutter: slats in a frame, a handle.
    auto shutter = [&]( float x, float y, float z, float hw, float hh, int open )
    {
        box( metal, Dark, place( x, y, z ), hw + 0.07f, hh + 0.07f, 0.04f );
        const int n = 6;
        for ( int i = open; i < n; ++i )
            box( enamel, i % 2 ? Lead : Color{ 108, 108, 118, 255 },
                 place( x, y - hh + ( i + 0.5f ) * ( 2.0f * hh / n ), z + 0.05f, 0.0f, 0.25f ), hw, hh / n - 0.008f,
                 0.025f );
        box( enamel, Signal, place( x, y - hh + open * ( 2.0f * hh / n ) + 0.03f, z + 0.1f ), hw * 0.3f, 0.025f,
             0.02f );
    };
    // A dose badge: a clip with its film, the film overpainted or not.
    auto badge = [&]( float x, float y, float z, bool painted )
    {
        box( metal, Steel, place( x, y, z ), 0.055f, 0.085f, 0.012f );
        box( enamel, painted ? Color{ 24, 24, 26, 255 } : Leaf, place( x, y - 0.015f, z + 0.014f ), 0.04f, 0.04f,
             0.006f );
        box( enamel, Signal, place( x, y + 0.06f, z + 0.014f ), 0.04f, 0.012f, 0.006f );
    };
    // A column of plasma: hot core in a paler glow.
    auto flow = [&]( Vector3 a, Vector3 b, float r, unsigned seed )
    {
        // Braided threads, each of many short lights: round and without steps from the camera's height.
        const int n = (int)( Vector3Distance( a, b ) * 16.0f );
        for ( int strand = 0; strand < 5; ++strand )
        {
            const float   turn = strand * 1.2566f, thick = strand ? 0.035f : 0.075f;
            const Vector4 colour = strand ? Plasma : Core;
            for ( int i = 0; i <= n; ++i )
            {
                const float   t = (float)i / n;
                const Vector3 q = Vector3Lerp( a, b, t );
                const float   wob = sinf( t * 9.0f + seed ) * r * 0.6f, phase = t * 13.0f + turn + seed;
                const float   swell = strand ? r * ( 0.8f + 0.25f * sinf( t * 23.0f + turn ) ) : 0.0f;
                glow( q.x, q.y + wob + swell * sinf( phase ), q.z + swell * cosf( phase ), { 0.04f, thick, thick },
                      colour );
            }
        }
    };

    if ( name == "kl_gate" )
    {
        // The dose gate: a frame one walks through with its counter lamps, and the wall of badges beside it.
        for ( float x : { -2.55f, -1.05f } )
        {
            soft( enamel, Steelblue, place( x, 1.3f, 0.7f ), 0.22f, 1.3f, 0.55f, 0.1f );
            for ( int i = 0; i < 7; ++i )
                glow( x + ( x < -2.0f ? 0.23f : -0.23f ), 0.35f + i * 0.3f, 1.0f, { 0.006f, 0.06f, 0.18f },
                      i > 4   ? Red
                      : i > 2 ? Amber
                              : Green );
            block( x, 0.7f, 0.45f );
        }
        soft( enamel, Steelblue, place( -1.8f, 2.75f, 0.7f ), 0.98f, 0.18f, 0.55f, 0.08f );
        show( "dose11", place( -1.8f, 2.75f, 1.26f ), 0.0f, 0.55f, 0.15f, 0.006f, false );
        for ( int i = 0; i < 7; ++i )
            box( metal, i % 2 ? Dark : Iron, place( -1.8f, 0.03f, 0.3f + i * 0.14f ), 0.55f, 0.03f, 0.05f );
        soft( metal, Dark, place( 1.3f, 1.55f, 0.08f ), 1.75f, 1.15f, 0.08f, 0.05f );
        box( enamel, Oxide, place( 1.3f, 2.78f, 0.14f ), 1.75f, 0.09f, 0.03f );
        for ( int r = 0; r < 6; ++r )
        {
            box( metal, Steel, place( 1.3f, 0.75f + r * 0.34f - 0.12f, 0.19f ), 1.6f, 0.014f, 0.03f );
            for ( int c = 0; c < 11; ++c )
                if ( rnd( r * 11 + c ) > 0.12f )
                    badge( -0.18f + c * 0.3f, 0.75f + r * 0.34f, 0.19f, rnd( r * 11 + c + 80 ) > 0.45f );
        }
        light( -1.8f, 2.5f, 1.6f, "green", 3.4f, 4.5f );
        light( 1.3f, 3.0f, 1.3f, "key", 4.0f, 5.0f );
        block( 1.3f, 0.15f, 0.55f );
    }
    else if ( name == "kl_wash" )
    {
        // The suit wash: a cabin of nozzles over a grated basin, a suit in it on its rail, the foam's tanks.
        cyl( metal, Dark, -0.7f, 0.0f, 0.95f, 1.0f, 0.1f, 28 );
        for ( int i = 0; i < 6; ++i )
            box( metal, Steel, place( -0.7f, 0.115f, 0.35f + i * 0.24f ), 0.82f, 0.014f, 0.035f );
        for ( float x : { -1.55f, 0.15f } )
        {
            cyl( enamel, Pale, x, 0.0f, 0.55f, 0.08f, 2.5f, 12 );
            for ( int i = 0; i < 4; ++i )
            {
                cyl( metal, Copper, x, 0.55f + i * 0.5f, 0.55f, 0.11f, 0.06f, 12 );
                glow( x + ( x < 0 ? 0.13f : -0.13f ), 0.58f + i * 0.5f, 0.62f, { 0.02f, 0.02f, 0.03f }, Cold );
            }
            block( x, 0.55f, 0.2f );
        }
        hoop( enamel, Pale, -0.7f, 1.65f, 0.55f, 0.85f, 0.0f, PI, 0.08f );
        rod( metal, Steel, -0.7f, 2.62f, 0.9f, 0.04f, 1.6f, 8 );
        soft( cloth, Signal, place( -0.7f, 1.35f, 0.9f ), 0.26f, 0.38f, 0.17f, 0.09f );
        ball( enamel, Pale, -0.7f, 1.92f, 0.9f, { 0.2f, 0.2f, 0.2f } );
        for ( float s : { -1.0f, 1.0f } )
        {
            soft( cloth, Signal, by( place( -0.7f, 1.3f, 0.9f ), s * 0.37f, 0.0f, 0.0f, s * 0.2f ), 0.085f, 0.32f,
                  0.09f, 0.05f );
            soft( cloth, Signal, place( -0.7f + s * 0.14f, 0.68f, 0.9f ), 0.1f, 0.34f, 0.11f, 0.06f );
        }
        for ( int i = 0; i < 2; ++i )
        {
            const float x = 0.95f + i * 0.72f;
            lathe( enamel, i ? Signal : Leaf, x, 0.1f, 0.55f,
                   { { 0.28f, 0.0f }, { 0.31f, 0.1f }, { 0.31f, 1.3f }, { 0.2f, 1.5f }, { 0.0f, 1.55f } }, 18 );
            pipe( metal, Copper, { { x, 1.65f, 0.55f }, { x, 2.3f, 0.4f }, { 0.15f, 2.45f, 0.5f } }, 0.03f );
            block( x, 0.55f, 0.35f );
        }
        light( -0.7f, 2.6f, 1.6f, "cold", 4.6f, 5.0f );
        block( -0.7f, 0.9f, 0.55f );
    }
    else if ( name == "kl_bunks" )
    {
        // The shift's bunks, two high, each behind its own lead shutter; one left half open.
        for ( int i = 0; i < 3; ++i )
        {
            const float x = -1.9f + i * 1.9f;
            soft( metal, Dark, place( x, 1.25f, 0.45f ), 0.93f, 1.25f, 0.45f, 0.05f );
            for ( int d = 0; d < 2; ++d )
            {
                const float y = 0.6f + d * 1.15f;
                const int   open = ( i + d + (int)v ) % 3 == 0 ? 4 : 0;
                if ( open )
                {
                    box( enamel, Black, place( x, y, 0.9f ), 0.76f, 0.44f, 0.012f );
                    soft( cloth, Steelblue, place( x, y - 0.3f, 0.93f ), 0.72f, 0.1f, 0.05f, 0.03f );
                    ball( cloth, Pale, x - 0.55f, y - 0.16f, 0.94f, { 0.14f, 0.09f, 0.05f } );
                    light( x, y, 1.15f, "amber", 1.6f, 2.0f );
                }
                shutter( x, y, 0.92f, 0.76f, 0.44f, open );
                glow( x + 0.84f, y + 0.3f, 0.93f, { 0.02f, 0.05f, 0.008f }, open ? Amber : Green );
            }
            block( x, 0.45f, 0.95f );
        }
        for ( float x : { -0.95f, 0.95f } )
        {
            box( metal, Steel, place( x, 1.2f, 0.94f ), 0.025f, 1.2f, 0.03f );
            for ( int i = 0; i < 6; ++i )
                box( metal, Steel, place( x + 0.12f, 0.2f + i * 0.34f, 0.95f ), 0.11f, 0.014f, 0.02f );
        }
        light( 0.0f, 2.9f, 1.7f, "key", 3.0f, 5.0f );
    }
    else if ( name == "kl_mess" )
    {
        // The mess hatch: the serving slot under its shutter, the tray rail, the urn, the portion board.
        soft( enamel, Steelblue, place( 0.0f, 1.45f, 0.14f ), 2.4f, 1.45f, 0.14f, 0.06f );
        box( enamel, Black, place( -0.4f, 1.5f, 0.29f ), 1.2f, 0.48f, 0.008f );
        for ( int i = 0; i < 3; ++i )
            soft( enamel, Pale, place( -1.2f + i * 0.8f, 1.25f, 0.31f ), 0.24f, 0.07f, 0.04f, 0.03f );
        shutter( -0.4f, 1.95f, 0.3f, 1.2f, 0.2f, 0 );
        soft( metal, Steel, place( -0.4f, 1.0f, 0.55f ), 1.4f, 0.05f, 0.3f, 0.02f );
        for ( float y : { 0.82f, 0.9f } ) rod( metal, Steel, -0.4f, y, 0.86f, 0.022f, 2.9f, 8 );
        for ( int i = 0; i < 4; ++i )
            soft( enamel, i % 2 ? Signal : Leaf, place( -1.4f + i * 0.55f, 1.09f, 0.58f ), 0.2f, 0.02f, 0.14f, 0.01f );
        lathe( metal, Copper, 1.65f, 1.06f, 0.55f,
               { { 0.22f, 0.0f }, { 0.28f, 0.1f }, { 0.28f, 0.6f }, { 0.1f, 0.74f }, { 0.0f, 0.78f } }, 18 );
        soft( enamel, Dark, place( 1.65f, 0.52f, 0.55f ), 0.4f, 0.52f, 0.3f, 0.04f );
        show( "portion11", place( 1.6f, 2.45f, 0.29f ), 0.0f, 0.6f, 0.34f, 0.006f, false );
        for ( int i = 0; i < 8; ++i )
            box( enamel, i % 2 ? Signal : Pale, place( -1.6f + i * 0.33f, 2.62f, 0.3f ), 0.16f, 0.05f, 0.01f );
        light( -0.4f, 2.35f, 1.0f, "amber", 4.4f, 4.6f );
        for ( float x : { -1.3f, 0.0f, 1.3f } ) block( x, 0.45f, 0.65f );
    }
    else if ( name == "kl_med" )
    {
        // Where the doses are read: a couch under a ring scanner, the screen with the count, the badge reader.
        soft( enamel, Pale, place( -0.4f, 0.55f, 0.9f ), 1.35f, 0.09f, 0.44f, 0.05f );
        soft( cloth, Steelblue, place( -0.4f, 0.69f, 0.9f ), 1.3f, 0.07f, 0.4f, 0.05f );
        soft( cloth, Pale, place( -1.5f, 0.82f, 0.9f ), 0.18f, 0.07f, 0.3f, 0.05f );
        for ( float x : { -1.3f, 0.5f } ) box( metal, Dark, place( x, 0.24f, 0.9f ), 0.12f, 0.24f, 0.3f );
        for ( float x : { -0.7f, -0.45f } ) hoop( enamel, Pale, x, 0.9f, 0.9f, 0.95f, -0.35f, PI + 0.35f, 0.13f );
        hoop( metal, Steel, -0.575f, 0.9f, 0.9f, 0.8f, 0.0f, PI, 0.02f );
        for ( int i = 1; i < 8; ++i )
        {
            const float a = i * PI / 8.0f;
            glow( -0.575f + 0.82f * cosf( a ), 0.9f + 0.82f * sinf( a ), 0.9f, { 0.03f, 0.03f, 0.05f }, Green );
        }
        soft( metal, Dark, place( 1.7f, 1.7f, 0.12f ), 0.8f, 0.62f, 0.1f, 0.04f );
        show( "dose11", place( 1.7f, 1.75f, 0.12f ), 0.0f, 0.72f, 0.48f, 0.11f, false );
        desk( 1.7f, 0.65f, 0.0f, 0.65f, v + 2, 1 );
        cyl( metal, Steel, 0.9f, 0.0f, 1.75f, 0.035f, 1.05f, 8 );
        soft( enamel, Signal, place( 0.9f, 1.12f, 1.75f, 0.0f, -0.4f ), 0.18f, 0.06f, 0.14f, 0.03f );
        light( -0.6f, 2.4f, 1.4f, "cold", 4.4f, 5.0f );
        light( 1.7f, 1.8f, 1.2f, "green", 2.0f, 3.0f );
        block( -1.1f, 0.9f, 0.55f );
        block( 0.2f, 0.9f, 0.55f );
        block( 1.7f, 0.55f, 0.6f );
    }
    else if ( name == "kl_coil" )
    {
        // One of the ring's coils, open: half of it stands out of the deck, as high as three people, its windings,
        // its clamps, the leads into the deck.
        const float r = 2.6f;
        for ( float z : { -0.45f, -0.15f, 0.15f, 0.45f } )
            hoop( metal, fabsf( z ) < 0.3f ? Copper : Color{ 168, 88, 48, 255 }, 0.0f, 0.1f, z, r, 0.0f, PI, 0.24f );
        for ( int i = 0; i <= 8; ++i )
        {
            const float a = i * PI / 8.0f, c = cosf( a ), s = sinf( a );
            soft( enamel, i % 4 == 0 ? Signal : Steelblue,
                  by( place( r * c, 0.1f + r * s, 0.0f ), 0.0f, 0.0f, 0.0f, a ), 0.4f, 0.12f, 0.82f, 0.04f );
            if ( i > 0 && i < 8 )
                glow( ( r - 0.45f ) * c, 0.1f + ( r - 0.45f ) * s, 0.0f, { 0.07f, 0.07f, 0.04f }, Coil );
        }
        hoop( enamel, Pale, 0.0f, 0.1f, 0.72f, r + 0.02f, 0.05f, PI - 0.05f, 0.05f );
        for ( float x : { -r, r } )
        {
            soft( metal, Dark, place( x, 0.35f, 0.0f ), 0.62f, 0.35f, 1.1f, 0.08f );
            for ( int i = 0; i < 5; ++i )
                box( enamel, i % 2 ? Black : Signal, place( x, 0.72f, -0.8f + i * 0.4f ), 0.6f, 0.012f, 0.19f );
            block( x, -0.5f, 0.75f );
            block( x, 0.5f, 0.75f );
            lee( x, 0.0f, 2.2f );
        }
        for ( float s : { -1.0f, 1.0f } )
            pipe( cloth, Black, { { s * 2.4f, 0.4f, 1.0f }, { s * 1.4f, 0.1f, 1.45f }, { s * 0.3f, 0.06f, 1.3f } },
                  0.11f );
        soft( enamel, Lead, place( 0.0f, 0.2f, 1.3f ), 0.45f, 0.2f, 0.3f, 0.06f );
        light( 0.0f, 1.5f, 1.6f, "cold", 7.0f, 7.0f, 0.25f );
        light( 0.0f, 3.6f, 1.4f, "amber", 4.0f, 6.0f );
    }
    else if ( name == "kl_caps" )
    {
        // The capacitor bank: two rows of tall cans with their porcelain collars, the bus bar over them.
        for ( int k = 0; k < 2; ++k )
        {
            const float z = -0.55f + k * 1.1f;
            for ( int i = 0; i < 5; ++i )
            {
                const float x = -2.2f + i * 1.1f;
                lathe( enamel, i == 2 && k ? Signal : Steelblue, x, 0.14f, z,
                       { { 0.38f, 0.0f }, { 0.42f, 0.08f }, { 0.42f, 1.35f }, { 0.34f, 1.48f }, { 0.0f, 1.5f } }, 20 );
                for ( int j = 0; j < 3; ++j )
                    cyl( enamel, Pale, x, 1.64f + j * 0.11f, z, 0.16f - j * 0.02f, 0.06f, 14 );
                cyl( metal, Copper, x, 1.6f, z, 0.05f, 0.45f, 8 );
                glow( x, 0.95f, z + 0.43f, { 0.03f, 0.2f, 0.012f }, rnd( k * 5 + i ) > 0.8f ? Amber : Coil );
            }
            rod( metal, Copper, 0.0f, 2.05f, z, 0.075f, 4.9f, 10 );
            box( metal, Dark, place( 0.0f, 0.07f, z ), 2.7f, 0.07f, 0.52f );
        }
        for ( float x : { -2.45f, 2.45f } ) pipe( metal, Copper, { { x, 2.05f, -0.55f }, { x, 2.05f, 0.55f } }, 0.07f );
        for ( float x : { -2.75f, 2.75f } )
        {
            soft( enamel, Yellow, place( x, 0.55f, 0.0f ), 0.08f, 0.55f, 0.9f, 0.03f );
            glow( x, 1.18f, 0.0f, { 0.05f, 0.05f, 0.05f }, Red );
        }
        light( 0.0f, 2.7f, 1.4f, "cold", 4.6f, 6.0f );
        for ( float x : { -2.2f, -1.1f, 0.0f, 1.1f, 2.2f } )
        {
            block( x, -0.55f, 0.55f );
            block( x, 0.55f, 0.55f );
        }
        lee( 0.0f, 0.0f, 2.8f );
    }
    else if ( name == "kl_ctrl" )
    {
        // The coil control: the ring of coils on the wall as a picture, dead ones dark; three desks, big handwheels.
        soft( metal, Dark, place( 0.0f, 1.95f, 0.1f ), 2.6f, 0.95f, 0.1f, 0.05f );
        show( "coils11", place( 0.0f, 1.95f, 0.1f ), 0.0f, 1.55f, 0.82f, 0.11f, false );
        for ( float s : { -1.0f, 1.0f } )
        {
            wheel( Signal, s * 2.1f, 1.9f, 0.45f, 0.34f );
            for ( int i = 0; i < 3; ++i )
                gauge( s * 2.1f - 0.34f + i * 0.34f, 2.55f, 0.22f, 0.14f, rnd( i + 10 ) - 0.5f, i == 2 );
        }
        for ( int i = -1; i <= 1; ++i )
        {
            desk( i * 1.9f, 0.95f, 0.0f, 0.82f, v + i + 3, 2 );
            block( i * 1.9f - 0.4f, 0.95f, 0.55f );
            block( i * 1.9f + 0.4f, 0.95f, 0.55f );
        }
        seat( 0.0f, 0.0f, 1.95f, 0.0f, 1.0f );
        light( 0.0f, 2.7f, 1.6f, "cold", 4.4f, 6.5f );
    }
    else if ( name == "kl_lasers" )
    {
        // The row of lifting lasers: five barrels on their cradles, aimed over the edge and down at the star.
        for ( int i = 0; i < 5; ++i )
        {
            const float x = -3.4f + i * 1.7f;
            soft( metal, Dark, place( x, 0.25f, 0.9f ), 0.5f, 0.25f, 0.6f, 0.06f );
            for ( float s : { -0.34f, 0.34f } )
                soft( enamel, Oxide, place( x + s, 0.82f, 0.8f ), 0.08f, 0.42f, 0.22f, 0.03f );
            const Matrix m = MatrixMultiply( MatrixRotateX( -PI * 0.5f - 0.28f ), place( x, 1.15f, 0.9f ) );
            enamel.m_color = tone( enamel, i % 2 ? Pale : Steelblue );
            enamel.lathe( m,
                          { { 0.0f, -0.55f },
                            { 0.34f, -0.5f },
                            { 0.34f, 0.5f },
                            { 0.22f, 0.6f },
                            { 0.22f, 2.0f },
                            { 0.3f, 2.05f },
                            { 0.3f, 2.3f },
                            { 0.18f, 2.32f },
                            { 0.0f, 2.2f } },
                          20 );
            for ( int k = 0; k < 3; ++k )
            {
                metal.m_color = Copper;
                metal.cylinder( MatrixMultiply( MatrixTranslate( 0.0f, 0.8f + k * 0.42f, 0.0f ), m ), 0.29f, 0.09f,
                                18 );
            }
            const Vector3 tip = Vector3Transform( { 0.0f, 2.35f, 0.0f }, m );
            const Vector3 far = Vector3Transform( { 0.0f, 7.5f, 0.0f }, m );
            enamel.m_color = WHITE;
            m_kit.m_glows.push_back( { tip, { 0.07f, 0.07f, 0.07f }, Core } );
            for ( int k = 0; k < 26; ++k )
                m_kit.m_glows.push_back( { Vector3Lerp( tip, far, k / 25.0f ), { 0.022f, 0.022f, 0.022f }, Beam } );
            pipe( cloth, Black, { { x, 0.9f, 1.45f }, { x + 0.3f, 0.2f, 1.9f }, { x + 0.6f, 0.07f, 1.7f } }, 0.07f );
            glow( x, 0.52f, 1.52f, { 0.14f, 0.025f, 0.01f }, i == (int)( v % 5 ) ? Red : Green );
            block( x, 0.9f, 0.65f );
        }
        light( -2.0f, 1.8f, 0.0f, "red", 4.0f, 6.0f );
        light( 2.0f, 1.8f, 0.0f, "red", 4.0f, 6.0f );
        light( 0.0f, 3.0f, 2.2f, "cold", 4.0f, 7.0f );
    }
    else if ( name == "kl_mirror" )
    {
        // The mirror workshop: a great hexagon mirror tilted on its trestle, two smaller ones, the polishing head.
        auto mirror = [&]( float x, float y, float z, float r, float tilt )
        {
            const Matrix m = MatrixMultiply( MatrixRotateX( tilt ), place( x, y, z ) );
            metal.m_color = Dark;
            metal.cylinder( m, r + 0.09f, 0.08f, 6 );
            enamel.m_color = tone( enamel, { 214, 232, 246, 255 } );
            enamel.cylinder( MatrixMultiply( MatrixTranslate( 0.0f, 0.085f, 0.0f ), m ), r, 0.02f, 6 );
            metal.m_color = Steel;
            metal.cylinder( MatrixMultiply( MatrixTranslate( 0.0f, 0.11f, 0.0f ), m ), r * 0.14f, 0.015f, 6 );
        };
        mirror( -0.7f, 1.25f, 0.8f, 1.05f, 0.9f );
        for ( float x : { -1.5f, 0.1f } )
        {
            box( enamel, Yellow, place( x, 0.55f, 0.55f ), 0.07f, 0.55f, 0.07f );
            box( metal, Dark, place( x, 0.04f, 0.8f ), 0.11f, 0.04f, 0.6f );
            block( x, 0.7f, 0.4f );
        }
        rod( metal, Steel, -0.7f, 1.05f, 0.55f, 0.06f, 1.75f, 10 );
        for ( int i = 0; i < 2; ++i )
        {
            mirror( 1.25f + i * 0.85f, 0.95f, 0.45f + i * 0.2f, 0.42f, 1.25f );
            box( metal, Iron, place( 1.25f + i * 0.85f, 0.25f, 0.45f + i * 0.2f ), 0.3f, 0.25f, 0.15f );
            block( 1.25f + i * 0.85f, 0.5f, 0.4f );
        }
        for ( int i = 0; i < 3; ++i )
        {
            mirror( -2.75f, 0.75f + i * 0.55f, 0.35f + i * 0.02f, 0.36f, 1.45f );
            box( metal, Iron, place( -2.75f, 0.45f + i * 0.55f, 0.35f ), 0.42f, 0.03f, 0.22f );
        }
        block( -2.75f, 0.35f, 0.45f );
        soft( enamel, Signal, place( -0.7f, 2.55f, 0.5f ), 0.2f, 0.18f, 0.2f, 0.05f );
        pipe( metal, Steel, { { -1.9f, 2.6f, 0.15f }, { -0.7f, 2.75f, 0.15f }, { -0.7f, 2.7f, 0.5f } }, 0.07f );
        pipe( metal, Steel, { { -0.7f, 2.4f, 0.5f }, { -0.5f, 1.85f, 0.75f } }, 0.035f );
        cyl( cloth, Leaf, -0.5f, 1.74f, 0.77f, 0.17f, 0.09f, 16 );
        soft( metal, Dark, place( -1.9f, 1.3f, 0.12f ), 0.1f, 1.3f, 0.1f, 0.02f );
        light( -0.7f, 2.9f, 1.6f, "cold", 5.0f, 5.5f );
    }
    else if ( name == "kl_cooling" )
    {
        // The cooling plant: three fans in their shrouds over a tank, the big lines with frost on them.
        soft( enamel, Steelblue, place( 0.0f, 0.65f, 0.0f ), 2.7f, 0.65f, 0.95f, 0.2f );
        for ( int i = 0; i < 3; ++i )
        {
            const float x = -1.75f + i * 1.75f;
            cyl( metal, Dark, x, 1.3f, 0.0f, 0.78f, 0.32f, 24 );
            cyl( metal, Black, x, 1.6f, 0.0f, 0.68f, 0.03f, 24 );
            for ( int k = 0; k < 5; ++k )
                box( metal, Steel, by( place( x, 1.66f, 0.0f, k * 1.2566f + i ), 0.33f, 0.0f, 0.0f ), 0.3f, 0.012f,
                     0.12f );
            cyl( metal, Iron, x, 1.62f, 0.0f, 0.12f, 0.1f, 12 );
            arc( metal, Iron, x, 1.76f, 0.0f, 0.72f, 0.0f, 2.0f * PI, 0.022f );
            gauge( x, 0.75f, 0.98f, 0.18f, rnd( i + 60 ) - 0.3f, true );
        }
        for ( float z : { -1.15f, 1.2f } )
        {
            rod( enamel, Pale, 0.0f, 0.3f, z, 0.19f, 6.0f, 14 );
            for ( float x : { -2.3f, -0.6f, 1.2f, 2.6f } ) rod( metal, Steel, x, 0.3f, z, 0.25f, 0.1f, 16 );
        }
        for ( float x : { -2.9f, 2.9f } ) wheel( Signal, x, 0.85f, 1.25f, 0.24f );
        for ( int i = 0; i < 10; ++i ) glow( -2.4f + i * 0.53f, 0.3f, 1.4f, { 0.1f, 0.016f, 0.008f }, Cold );
        light( 0.0f, 2.5f, 1.8f, "cold", 5.0f, 6.0f );
        for ( float x : { -2.2f, -0.8f, 0.8f, 2.2f } ) block( x, 0.0f, 1.0f );
        lee( 0.0f, 0.0f, 2.6f );
    }
    else if ( name == "kl_bench" )
    {
        // Where the cores are installed: three benches in a row, a core open in its cradle on each, the lamp over the
        // seventh flickering.
        for ( int i = 0; i < 3; ++i )
        {
            const float x = -2.0f + i * 2.0f;
            soft( metal, Steel, place( x, 0.82f, 0.75f ), 0.85f, 0.05f, 0.45f, 0.015f );
            for ( float s : { -0.72f, 0.72f } ) box( metal, Dark, place( x + s, 0.4f, 0.75f ), 0.07f, 0.4f, 0.36f );
            lathe( enamel, Glass, x - 0.15f, 0.87f, 0.72f,
                   { { 0.26f, 0.0f }, { 0.28f, 0.08f }, { 0.2f, 0.34f }, { 0.0f, 0.4f } }, 18 );
            hoop( metal, Copper, x - 0.15f, 1.05f, 0.72f, 0.3f, 0.0f, 2.0f * PI, 0.025f );
            column( x - 0.15f, 1.28f, 0.72f, 0.06f, 0.05f, i == 1 ? Coil : Vector4{ 0.3f, 0.6f, 0.9f, 0.0f } );
            for ( int k = 0; k < 4; ++k )
                pipe( cloth, k % 2 ? Signal : Leaf,
                      { { x - 0.15f, 1.0f, 0.72f },
                        { x + 0.35f + k * 0.08f, 1.12f - k * 0.04f, 0.55f },
                        { x + 0.3f + k * 0.12f, 1.7f, 0.2f } },
                      0.012f );
            soft( enamel, Pale, place( x + 0.55f, 0.91f, 0.95f, 0.4f ), 0.16f, 0.04f, 0.1f, 0.02f );
            pipe( metal, Dark, { { x + 0.7f, 0.87f, 0.4f }, { x + 0.6f, 1.55f, 0.35f }, { x + 0.15f, 1.65f, 0.6f } },
                  0.025f );
            soft( enamel, Yellow, place( x + 0.1f, 1.62f, 0.62f ), 0.14f, 0.06f, 0.1f, 0.04f );
            glow( x + 0.1f, 1.55f, 0.62f, { 0.09f, 0.012f, 0.06f }, Lit );
            light( x, 1.6f, 0.9f, "amber", 2.0f, 2.6f, i == 2 ? 0.7f : 0.0f );
            box( metal, Dark, place( x, 1.75f, 0.1f ), 0.75f, 0.35f, 0.05f );
            show( board( v + i ), place( x, 1.75f, 0.1f ), 0.0f, 0.62f, 0.28f, 0.06f, false );
            seat( x, 0.0f, 1.55f, 0.0f, 0.8f );
            block( x - 0.4f, 0.75f, 0.55f );
            block( x + 0.4f, 0.75f, 0.55f );
        }
        light( 0.0f, 2.8f, 1.6f, "key", 3.0f, 6.0f );
    }
    else if ( name == "kl_funnel" )
    {
        // The collecting funnel at the edge, the river of plasma behind it: twelve metres of ribs narrowing into a
        // throat, the stream burning through.
        const float z = -5.0f, y = 0.9f;
        flow( { -9.5f, y + 1.2f, z - 1.6f }, { -2.6f, y, z }, 0.55f, 3 );
        flow( { -2.6f, y, z }, { 3.2f, y, z }, 0.3f, 27 );
        flow( { 3.2f, y, z }, { 9.5f, y - 0.6f, z + 0.3f }, 0.14f, 51 );
        for ( int i = 0; i < 7; ++i )
        {
            const float x = -3.6f + i * 0.95f, r = 2.3f - i * 0.24f;
            for ( int k = 0; k < 16; ++k )
            {
                const float a = k * PI / 8.0f;
                box( enamel,
                     k % 4 == 0 ? Signal
                     : i % 2    ? Steelblue
                                : Lead,
                     MatrixMultiply( MatrixRotateX( -a ), place( x, y + r * cosf( a ), z + r * sinf( a ) ) ), 0.1f,
                     0.09f, r * 0.21f );
            }
            if ( i % 2 == 0 ) glow( x, y + r, z, { 0.05f, 0.05f, 0.05f }, Coil );
        }
        for ( int k = 0; k < 6; ++k )
        {
            const float a = k * PI / 3.0f + 0.3f;
            pipe( metal, Iron,
                  { { -3.6f, y + 2.3f * cosf( a ), z + 2.3f * sinf( a ) },
                    { 2.1f, y + 0.86f * cosf( a ), z + 0.86f * sinf( a ) } },
                  0.07f );
        }
        for ( float x : { -3.2f, 1.4f } )
        {
            soft( enamel, Yellow, place( x, 0.45f, 0.5f ), 0.55f, 0.45f, 0.45f, 0.08f );
            truss( enamel, Yellow, { x, 0.7f, 0.2f }, { x, y, z + 2.2f }, 0.22f, 0.04f );
            block( x, 0.5f, 0.65f );
        }
        for ( float x = -3.2f; x <= 2.4f; x += 1.4f ) block( x, z, 1.2f );
        soft( metal, Dark, place( 3.4f, 0.5f, 0.6f ), 0.6f, 0.5f, 0.35f, 0.06f );
        show( "spek11", place( 3.4f, 1.05f, 0.6f ), 0.0f, 0.5f, 0.3f, 0.006f, true );
        block( 3.4f, 0.6f, 0.65f );
        light( -6.0f, 2.2f, z + 2.6f, "amber", 9.0f, 9.0f, 0.2f );
        light( -1.0f, 2.6f, z + 3.0f, "amber", 9.0f, 9.0f, 0.3f );
        light( 3.6f, 2.0f, z + 3.0f, "amber", 6.0f, 8.0f );
    }
    else if ( name == "kl_spectro" )
    {
        // The spectrometer hut's instrument: a long tube on two piers into a prism box, the spectrum thrown on a screen.
        rod( enamel, Pale, -0.7f, 1.35f, 0.9f, 0.3f, 3.0f, 20 );
        for ( float x : { -2.1f, -1.2f, -0.3f, 0.6f } ) rod( metal, Copper, x, 1.35f, 0.9f, 0.34f, 0.1f, 20 );
        rod( metal, Dark, -2.35f, 1.35f, 0.9f, 0.4f, 0.28f, 18 );
        for ( float x : { -1.8f, 0.2f } )
        {
            soft( metal, Dark, place( x, 0.52f, 0.9f ), 0.22f, 0.52f, 0.35f, 0.05f );
            block( x, 0.9f, 0.55f );
        }
        soft( enamel, Steelblue, place( 1.3f, 1.3f, 0.9f ), 0.5f, 0.45f, 0.45f, 0.1f );
        box( metal, Dark, place( 1.3f, 0.42f, 0.9f ), 0.3f, 0.42f, 0.3f );
        soft( enamel, Glass, place( 1.3f, 1.82f, 0.9f, 0.5f ), 0.2f, 0.07f, 0.2f, 0.02f );
        soft( metal, Dark, place( 0.4f, 2.45f, 0.1f ), 2.0f, 0.5f, 0.08f, 0.04f );
        const Vector4 band[7] = { { 6.0f, 0.3f, 0.2f, 0.0f }, { 6.0f, 2.2f, 0.2f, 0.0f }, { 5.0f, 4.5f, 0.4f, 0.0f },
                                  { 0.5f, 4.5f, 0.6f, 0.0f }, { 0.4f, 3.0f, 4.5f, 0.0f }, { 0.5f, 0.8f, 6.0f, 0.0f },
                                  { 3.0f, 0.5f, 5.0f, 0.0f } };
        for ( int i = 0; i < 7; ++i ) glow( -1.2f + i * 0.54f, 2.45f, 0.19f, { 0.2f, 0.3f, 0.008f }, band[i] );
        for ( int i = 0; i < 9; ++i )
            box( enamel, Black, place( -1.3f + rnd( i + 7 ) * 3.6f, 2.45f, 0.205f ), 0.018f, 0.32f, 0.004f );
        desk( 1.9f, 1.9f, -0.5f, 0.55f, v + 1, 1 );
        block( 1.9f, 1.9f, 0.55f );
        light( 0.3f, 2.5f, 1.2f, "key", 3.6f, 5.0f );
        light( -2.0f, 1.8f, 1.6f, "amber", 3.0f, 4.0f );
    }
    else if ( name == "kl_shield" )
    {
        // The shield store: lead slabs on edge in their racks, the heavy aprons hung up.
        for ( int i = 0; i < 5; ++i )
        {
            const float x = -1.8f + i * 0.45f;
            soft( enamel, Lead, place( x, 0.85f, 0.55f ), 0.14f, 0.8f, 0.4f, 0.03f );
            box( enamel, Yellow, place( x, 1.55f, 0.96f ), 0.1f, 0.03f, 0.006f );
        }
        for ( float y : { 0.08f, 1.0f } ) box( metal, Dark, place( -0.9f, y, 0.98f ), 1.2f, 0.035f, 0.03f );
        rod( metal, Steel, 1.3f, 2.15f, 0.35f, 0.035f, 1.9f, 8 );
        for ( int i = 0; i < 3; ++i )
        {
            const float x = 0.65f + i * 0.65f;
            pipe( metal, Dark, { { x, 2.15f, 0.35f }, { x, 1.85f, 0.38f } }, 0.018f );
            soft( cloth, i == 1 ? Signal : Color{ 60, 84, 76, 255 }, place( x, 1.2f, 0.4f ), 0.27f, 0.62f, 0.07f,
                  0.05f );
            box( enamel, Black, place( x, 1.5f, 0.48f ), 0.1f, 0.1f, 0.006f );
            glow( x, 1.5f, 0.49f, { 0.025f, 0.025f, 0.006f }, Amber );
        }
        light( 0.0f, 2.6f, 1.6f, "key", 3.6f, 5.0f );
        for ( float x : { -1.6f, -0.7f, 0.6f, 1.7f } ) block( x, 0.5f, 0.5f );
    }
    else if ( name == "kl_f_waste" )
    {
        // What has drunk too much dose: sealed yellow drums and a bagged suit on a pallet, the trefoil on them.
        box( metal, Iron, place( 0.0f, 0.06f, 0.0f ), 1.3f, 0.06f, 0.65f );
        for ( int i = 0; i < 4; ++i )
        {
            const float x = -0.9f + i * 0.6f, z = ( i % 2 ) * 0.25f - 0.12f;
            cyl( enamel, Yellow, x, 0.12f, z, 0.27f, i == 3 ? 0.6f : 0.85f, 16 );
            cyl( metal, Dark, x, i == 3 ? 0.72f : 0.97f, z, 0.28f, 0.05f, 16 );
            for ( int k = 0; k < 3; ++k )
                box( enamel, Black, by( place( x, 0.55f, z + 0.275f ), 0.0f, 0.0f, 0.0f, k * 2.0944f ), 0.02f, 0.11f,
                     0.006f );
        }
        soft( cloth, Signal, place( 0.6f, 1.02f, 0.12f, 0.4f ), 0.38f, 0.13f, 0.24f, 0.1f );
        block( -0.65f, 0.0f, 0.65f );
        block( 0.65f, 0.0f, 0.65f );
    }
    else if ( name == "kl_f_boots" )
    {
        // Overboots in their row on a grated mat, a brush, a counter wand on its hook.
        box( metal, Black, place( 0.0f, 0.02f, 0.0f ), 1.5f, 0.02f, 0.55f );
        for ( int i = 0; i < 9; ++i )
            box( metal, Steel, place( -1.28f + i * 0.32f, 0.045f, 0.0f ), 0.022f, 0.01f, 0.53f );
        for ( int i = 0; i < 5; ++i )
            for ( float s : { -0.1f, 0.1f } )
            {
                const float x = -1.1f + i * 0.52f + s;
                soft( cloth, i % 2 ? Signal : Pale, place( x, 0.22f, -0.18f ), 0.08f, 0.17f, 0.09f, 0.04f );
                soft( metal, Dark, place( x, 0.09f, -0.08f ), 0.09f, 0.06f, 0.19f, 0.04f );
            }
        cyl( metal, Steel, 1.65f, 0.0f, -0.2f, 0.04f, 1.2f, 8 );
        soft( enamel, Leaf, place( 1.65f, 1.28f, -0.2f ), 0.16f, 0.1f, 0.09f, 0.03f );
        glow( 1.65f, 1.3f, -0.1f, { 0.06f, 0.04f, 0.008f }, Green );
        block( -0.6f, 0.0f, 0.6f );
        block( 0.6f, 0.0f, 0.6f );
    }
    else if ( name == "kl_f_laundry" )
    {
        // Washing on a line between two poles, a basket, under-suits and a child's picture pinned up.
        for ( float x : { -1.5f, 1.5f } )
        {
            cyl( metal, Steel, x, 0.0f, 0.0f, 0.04f, 1.9f, 8 );
            block( x, 0.0f, 0.2f );
        }
        rod( metal, Dark, 0.0f, 1.85f, 0.0f, 0.012f, 3.0f, 6 );
        const Color k[4] = { Pale, Steelblue, Signal, { 150, 130, 100, 255 } };
        for ( int i = 0; i < 6; ++i )
        {
            const float x = -1.2f + i * 0.48f, h = 0.25f + 0.2f * rnd( i + 1 );
            box( cloth, k[( i + v ) % 4], place( x, 1.82f - h, 0.0f, 0.12f * ( i % 3 - 1 ) ), 0.19f, h, 0.012f );
        }
        soft( cloth, Dark, place( 1.0f, 0.22f, 0.5f ), 0.35f, 0.22f, 0.26f, 0.1f );
        soft( cloth, Pale, place( 1.0f, 0.46f, 0.5f ), 0.28f, 0.09f, 0.2f, 0.07f );
        block( 1.0f, 0.5f, 0.4f );
    }
    else if ( name == "kl_f_cards" )
    {
        // An upturned cable drum for a table, cards, chips of badge film, three stools.
        cyl( metal, Iron, 0.0f, 0.0f, 0.0f, 0.3f, 0.6f, 16 );
        cyl( enamel, Steelblue, 0.0f, 0.6f, 0.0f, 0.68f, 0.08f, 24 );
        for ( int i = 0; i < 7; ++i )
            box( enamel, i % 3 ? Pale : Signal,
                 place( 0.4f * cosf( i * 0.9f ), 0.69f + i * 0.001f, 0.4f * sinf( i * 0.9f ), i * 0.7f ), 0.07f, 0.004f,
                 0.1f );
        for ( int i = 0; i < 3; ++i )
        {
            const float a = i * 2.2f + 0.6f;
            cyl( metal, Steel, 1.05f * cosf( a ), 0.0f, 1.05f * sinf( a ), 0.05f, 0.4f, 8 );
            cyl( cloth, Oxide, 1.05f * cosf( a ), 0.4f, 1.05f * sinf( a ), 0.22f, 0.09f, 14 );
        }
        cyl( metal, Copper, 0.15f, 0.68f, -0.1f, 0.07f, 0.16f, 10 );
        block( 0.0f, 0.0f, 0.8f );
    }
    else if ( name == "kl_f_windings" )
    {
        // Spare windings: great flat rings of copper bar on their sledges, stacked.
        for ( int s = 0; s < 2; ++s )
        {
            const float x = s ? 1.05f : -0.85f, r = s ? 0.7f : 0.92f;
            box( metal, Dark, place( x, 0.07f, 0.0f ), r, 0.07f, 0.16f );
            box( metal, Dark, place( x, 0.07f, 0.0f, PI * 0.5f ), r, 0.07f, 0.16f );
            for ( int k = 0; k < 4 - s; ++k )
                arc( metal, k % 2 ? Copper : Oxide, x, 0.23f + k * 0.17f, 0.0f, r, 0.0f, 2.0f * PI, 0.08f );
            box( cloth, Signal, place( x + r, 0.45f, 0.0f ), 0.1f, 0.3f, 0.05f );
            block( x, 0.0f, r );
        }
    }
    else if ( name == "kl_f_insulators" )
    {
        // Porcelain insulators in their rack, one broken on the floor.
        box( metal, Iron, place( 0.0f, 0.12f, 0.0f ), 1.35f, 0.12f, 0.4f );
        for ( int i = 0; i < 5; ++i )
        {
            const float x = -1.05f + i * 0.52f;
            for ( int j = 0; j < 6; ++j )
                cyl( enamel, Pale, x, 0.26f + j * 0.14f, 0.0f, j % 2 ? 0.1f : 0.19f, 0.09f, 14 );
            cyl( metal, Copper, x, 1.1f, 0.0f, 0.04f, 0.18f, 8 );
        }
        rod( metal, Steel, 0.0f, 0.75f, 0.24f, 0.022f, 2.7f, 6 );
        for ( int j = 0; j < 4; ++j )
            lathe( enamel, Pale, 0.4f + j * 0.19f, 0.0f, 0.75f + 0.1f * ( j % 2 ),
                   { { 0.13f, 0.0f }, { 0.06f, 0.09f }, { 0.0f, 0.1f } }, 10 );
        block( -0.7f, 0.0f, 0.6f );
        block( 0.7f, 0.0f, 0.6f );
    }
    else if ( name == "kl_f_tubes" )
    {
        // Spare laser tubes on their cradle, the glass ends capped.
        for ( float x : { -1.2f, 1.2f } ) soft( metal, Dark, place( x, 0.25f, 0.0f ), 0.12f, 0.25f, 0.6f, 0.03f );
        for ( int i = 0; i < 5; ++i )
        {
            const bool  up = i > 2;
            const float z = up ? -0.19f + ( i - 3 ) * 0.38f : -0.38f + i * 0.38f, y = up ? 0.94f : 0.62f;
            rod( enamel, i % 2 ? Pale : Steelblue, 0.0f, y, z, 0.17f, 3.0f, 14 );
            for ( float x : { -1.55f, 1.55f } ) rod( enamel, Signal, x, y, z, 0.19f, 0.14f, 14 );
            for ( float x : { -0.5f, 0.5f } ) rod( metal, Copper, x, y, z, 0.185f, 0.06f, 14 );
        }
        block( -0.8f, 0.0f, 0.7f );
        block( 0.8f, 0.0f, 0.7f );
    }
    else if ( name == "kl_f_shells" )
    {
        // Empty core shells waiting on a pallet, numbered, some with their lids off.
        box( metal, Iron, place( 0.0f, 0.08f, 0.0f ), 1.25f, 0.08f, 0.75f );
        for ( int i = 0; i < 6; ++i )
        {
            const float x = -0.8f + ( i % 3 ) * 0.8f, z = i < 3 ? -0.34f : 0.36f;
            lathe( enamel, Glass, x, 0.17f, z, { { 0.24f, 0.0f }, { 0.27f, 0.1f }, { 0.19f, 0.36f }, { 0.0f, 0.42f } },
                   16 );
            hoop( metal, Copper, x, 0.36f, z, 0.27f, 0.0f, 2.0f * PI, 0.022f );
            box( enamel, Pale, place( x, 0.32f, z + 0.27f ), 0.07f, 0.05f, 0.006f );
            if ( ( i + (int)v ) % 3 == 0 ) glow( x, 0.62f, z, { 0.05f, 0.03f, 0.05f }, Coil );
        }
        block( -0.6f, 0.0f, 0.75f );
        block( 0.6f, 0.0f, 0.75f );
    }
    else if ( name == "kl_f_samples" )
    {
        // Sample flasks of the stream in shielded carriers, glowing through their slits.
        for ( int i = 0; i < 4; ++i )
        {
            const float x = -1.05f + i * 0.7f, z = ( i % 2 ) * 0.3f - 0.15f;
            cyl( enamel, Lead, x, 0.0f, z, 0.27f, 0.7f, 14 );
            cyl( metal, Signal, x, 0.7f, z, 0.29f, 0.07f, 14 );
            hoop( metal, Steel, x, 0.82f, z, 0.17f, 0.0f, PI, 0.025f );
            glow( x, 0.38f, z + 0.27f, { 0.025f, 0.2f, 0.008f }, Plasma );
            block( x, z, 0.34f );
        }
    }
    else if ( name == "kl_f_screens" )
    {
        // Rolling shields: lead panels on castors with a slit window, set where one must stand and watch.
        for ( int i = 0; i < 3; ++i )
        {
            const float x = -1.3f + i * 1.3f, z = i == 1 ? -0.25f : 0.1f;
            soft( enamel, Lead, place( x, 0.82f, z ), 0.55f, 0.7f, 0.09f, 0.03f );
            box( enamel, Black, place( x, 1.22f, z + 0.1f ), 0.28f, 0.08f, 0.006f );
            glow( x, 1.22f, z + 0.11f, { 0.24f, 0.015f, 0.006f }, Warm );
            for ( int k = 0; k < 6; ++k )
                box( enamel, k % 2 ? Black : Signal, place( x - 0.45f + k * 0.18f, 0.24f, z + 0.1f ), 0.09f, 0.07f,
                     0.006f );
            for ( float s : { -0.45f, 0.45f } ) drum( metal, Black, x + s, 0.08f, z, 0.08f, 0.2f, 0.0f, 10 );
            block( x, z, 0.55f );
        }
    }
    else
        return false;
    return true;
}

}   // namespace spaceopera
