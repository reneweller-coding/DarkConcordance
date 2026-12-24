/**
 * @file LevelHub.cpp
 * @brief   What the places between the missions are known by (sets/hub.txt): the still of the bar in Velm's Third Drum,
 *          its booths and kegs, the well where a lane warms its hands, the lift to the axis, Kiri's hoist; aboard the old
 *          survey ship its star table, its receivers, its probes; on the rich ring the bed one wakes in, the wall of
 *          parcels, the tram's halt and the round bench under the hoop of its stops.
 * @details Built with a piece's frame (LevelPieces.h). Nothing here is of wood: the drum's people cut, press and weld what
 *          they need from what a station throws away; on the ring it is white and without a seam.
 * @author  Rene Weller
 */
#include "LevelPieces.h"

namespace spaceopera
{

bool Level::PieceFrame::hub( const std::string &name, unsigned v )
{
    const Color   Copper = { 196, 118, 70, 255 }, Brass = { 190, 150, 78, 255 }, White = { 214, 218, 222, 255 };
    const Color   Felt[4] = { { 122, 52, 46, 255 }, { 52, 84, 92, 255 }, { 140, 106, 52, 255 }, { 78, 66, 92, 255 } };
    const Color   Paint[4] = { { 60, 104, 150, 255 }, { 170, 72, 50, 255 }, { 196, 160, 70, 255 }, { 84, 120, 96, 255 } };
    const Vector4 Lamp = { 4.6f, 3.0f, 1.4f, 0.0f }, Pale = { 3.0f, 3.4f, 3.8f, 0.0f };
    MeshBuilder  &metal = m_kit.m_metal, &enamel = m_kit.m_enamel, &cloth = m_kit.m_cloth;
    m_painted = true;

    if ( name == "hb_still" )
    {
        // The bar's still: a copper kettle from a cooling plant, its swan neck, the coil in a glass column, three taps.
        box( metal, Dark, place( 0.0f, 0.12f, 0.75f ), 1.9f, 0.12f, 0.6f );
        lathe( enamel, Copper, -1.05f, 0.24f, 0.75f,
               { { 0.0f, 0.0f }, { 0.44f, 0.0f }, { 0.62f, 0.2f }, { 0.64f, 0.75f }, { 0.5f, 1.02f }, { 0.2f, 1.2f }, { 0.13f, 1.5f },
                 { 0.0f, 1.5f } }, 28 );
        for ( float y : { 0.46f, 0.96f } ) arc( metal, Brass, -1.05f, y, 0.75f, 0.645f, 0.0f, 2.0f * PI, 0.022f );
        pipe( enamel, Copper, { { -1.05f, 1.7f, 0.75f }, { -1.02f, 2.1f, 0.75f }, { -0.75f, 2.3f, 0.75f }, { -0.1f, 2.15f, 0.75f },
                                { 0.25f, 1.95f, 0.75f }, { 0.25f, 1.8f, 0.75f } }, 0.085f );
        for ( int i = 0; i < 9; ++i ) arc( enamel, Copper, 0.25f, 0.5f + i * 0.15f, 0.75f, 0.16f, 0.0f, 2.0f * PI, 0.026f );
        column( 0.25f, 1.1f, 0.75f, 0.1f, 0.68f, { 1.6f, 0.9f, 0.25f, 0.0f } );
        cyl( metal, Steel, 0.25f, 0.24f, 0.75f, 0.27f, 0.1f, 22 );
        cyl( metal, Steel, 0.25f, 1.82f, 0.75f, 0.27f, 0.08f, 22 );
        for ( int i = 0; i < 4; ++i ) cyl( metal, Steel, 0.25f + 0.25f * cosf( i * PI / 2 ), 0.3f, 0.75f + 0.25f * sinf( i * PI / 2 ), 0.018f, 1.55f, 6 );
        // The taps on their rail, a tray below, three jugs.
        rod( enamel, Brass, 1.15f, 1.18f, 0.85f, 0.06f, 1.1f, 14 );
        for ( float x : { 0.68f, 1.62f } ) cyl( metal, Steel, x, 0.24f, 0.85f, 0.045f, 0.95f, 10 );
        for ( int i = 0; i < 3; ++i )
        {
            const float x = 0.82f + i * 0.33f;
            pipe( enamel, Brass, { { x, 1.18f, 0.88f }, { x, 1.16f, 1.02f }, { x, 1.02f, 1.05f } }, 0.03f );
            soft( enamel, Paint[( i + v ) % 4], place( x, 1.36f, 0.9f ), 0.035f, 0.12f, 0.035f, 0.02f );
            lathe( metal, Steel, x, 0.5f, 1.02f, { { 0.0f, 0.0f }, { 0.09f, 0.0f }, { 0.1f, 0.2f }, { 0.07f, 0.26f } }, 14 );
        }
        box( metal, Dark, place( 1.15f, 0.44f, 0.95f ), 0.62f, 0.05f, 0.26f );
        gauge( -1.05f, 0.86f, 1.4f, 0.13f, 0.35f, true );
        glow( -1.05f, 0.3f, 1.3f, { 0.24f, 0.05f, 0.02f }, { 5.0f, 1.6f, 0.3f, 0.0f } );
        light( -0.9f, 0.7f, 1.7f, "fire", 1.4f, 3.2f );
        light( 0.6f, 2.2f, 1.5f, "soft", 2.6f, 4.6f );
        for ( float x : { -1.1f, 0.1f, 1.2f } ) block( x, 0.7f, 0.68f );
    }
    else if ( name == "hb_booth" )
    {
        // A booth cut from the ring of an old pressure door: a round bench, its high back, a table, a lamp hung low.
        const Color k = Felt[( v + m_seed ) % 4];
        for ( int i = 0; i < 11; ++i )
        {
            const float a = PI + PI * ( i + 0.5f ) / 11.0f, x = 1.42f * cosf( a ), z = 1.72f + 1.42f * sinf( a );
            const Matrix m = place( x, 0.0f, z, -a - PI * 0.5f );
            soft( cloth, k, by( m, 0.0f, 0.44f, 0.0f ), 0.21f, 0.09f, 0.3f, 0.06f );
            box( metal, Dark, by( m, 0.0f, 0.18f, -0.05f ), 0.21f, 0.18f, 0.22f );
            soft( cloth, k, by( m, 0.0f, 0.95f, -0.27f ), 0.21f, 0.46f, 0.07f, 0.05f );
            box( metal, Brass, by( m, 0.0f, 1.44f, -0.3f ), 0.23f, 0.03f, 0.07f );
        }
        cyl( metal, Iron, 0.0f, 0.0f, 1.62f, 0.3f, 0.05f, 20 );
        cyl( metal, Steel, 0.0f, 0.05f, 1.62f, 0.06f, 0.68f, 12 );
        cyl( metal, Dark, 0.0f, 0.73f, 1.62f, 0.62f, 0.05f, 30 );
        arc( metal, Brass, 0.0f, 0.755f, 1.62f, 0.62f, 0.0f, 2.0f * PI, 0.02f );
        for ( int i = 0; i < 4; ++i )
            lathe( metal, Steel, 0.36f * cosf( i * 1.7f + v ), 0.78f, 1.62f + 0.34f * sinf( i * 1.7f + v ),
                   { { 0.0f, 0.0f }, { 0.045f, 0.0f }, { 0.055f, 0.12f }, { 0.04f, 0.12f } }, 10 );
        pipe( metal, Dark, { { 0.0f, 2.9f, 0.05f }, { 0.0f, 2.95f, 0.9f }, { 0.0f, 2.5f, 1.62f }, { 0.0f, 1.95f, 1.62f } }, 0.022f );
        lathe( enamel, Copper, 0.0f, 1.72f, 1.62f, { { 0.3f, 0.0f }, { 0.31f, 0.02f }, { 0.12f, 0.2f }, { 0.04f, 0.24f } }, 24 );
        glow( 0.0f, 1.71f, 1.62f, { 0.12f, 0.02f, 0.12f }, Lamp );
        light( 0.0f, 1.55f, 1.62f, "soft", 2.8f, 3.6f );
        block( 0.0f, 1.62f, 0.55f );
        for ( float x : { -1.3f, 1.3f } ) block( x, 1.3f, 0.35f );
        block( 0.0f, 0.4f, 0.5f );
        block( -0.8f, 0.55f, 0.4f );
        block( 0.8f, 0.55f, 0.4f );
    }
    else if ( name == "hb_kegs" )
    {
        // Pressure kegs in a rack, their hoses in one bundle to the bar; two empties on the floor.
        for ( float x : { -1.4f, 0.0f, 1.4f } ) box( metal, Iron, place( x, 1.05f, 0.45f ), 0.04f, 1.05f, 0.36f );
        for ( int row = 0; row < 3; ++row )
        {
            for ( float z : { 0.2f, 0.7f } ) box( metal, Iron, place( 0.0f, 0.18f + row * 0.7f, z ), 1.4f, 0.03f, 0.03f );
            for ( int i = 0; i < 4; ++i )
            {
                const float x = -1.05f + i * 0.7f, y = 0.47f + row * 0.7f;
                if ( ( i * 3 + row + v ) % 7 == 3 ) continue;
                drum( metal, Steel, x, y, 0.12f, 0.27f, 0.66f, 0.0f, 22 );
                for ( float z : { 0.2f, 0.62f } ) drum( metal, Dark, x, y, z, 0.285f, 0.05f, 0.0f, 22 );
                drum( enamel, Paint[( i + row * 2 + v ) % 4], x, y, 0.775f, 0.15f, 0.012f, 0.0f, 18 );
                pipe( metal, Black, { { x, y + 0.02f, 0.8f }, { x + 0.12f, y + 0.2f, 0.92f }, { x + 0.33f, y + 0.24f, 0.9f }, { 1.55f, 2.2f, 0.6f } }, 0.014f );
            }
        }
        cyl( metal, Steel, -1.0f, 0.0f, 1.25f, 0.27f, 0.62f, 22 );
        drum( metal, Steel, 0.2f, 0.27f, 1.1f, 0.27f, 0.6f, 1.2f, 22 );
        light( 0.0f, 2.3f, 1.4f, "cold", 1.6f, 3.6f );
        for ( float x : { -1.0f, 0.0f, 1.0f } ) block( x, 0.45f, 0.5f );
        block( -1.0f, 1.25f, 0.3f );
    }
    else if ( name == "hb_warm" )
    {
        // The well of the lane: a riser of the heat exchangers comes up here. Fins round it, a bench round the fins.
        cyl( metal, Dark, 0.0f, 0.0f, 0.0f, 0.95f, 0.1f, 30 );
        cyl( metal, Iron, 0.0f, 0.1f, 0.0f, 0.34f, 2.9f, 22 );
        for ( int i = 0; i < 14; ++i )
        {
            const float a = i * 2.0f * PI / 14;
            box( metal, Iron, place( 0.52f * cosf( a ), 1.15f, 0.52f * sinf( a ), -a ), 0.2f, 0.92f, 0.018f );
        }
        for ( float y : { 0.42f, 1.15f, 1.88f } ) arc( enamel, Copper, 0.0f, y, 0.0f, 0.74f, 0.0f, 2.0f * PI, 0.032f );
        column( 0.0f, 1.15f, 0.0f, 0.36f, 0.86f, { 3.4f, 0.95f, 0.16f, 0.0f } );
        for ( int i = 0; i < 4; ++i )
            pipe( enamel, Paint[1], { { 0.3f * cosf( i * PI / 2 ), 2.6f, 0.3f * sinf( i * PI / 2 ) }, { 1.1f * cosf( i * PI / 2 ), 2.85f, 1.1f * sinf( i * PI / 2 ) },
                                      { 1.8f * cosf( i * PI / 2 ), 3.1f, 1.8f * sinf( i * PI / 2 ) } }, 0.07f );
        // The bench: four pieces of a ring, a gap to step up between them.
        for ( int q = 0; q < 4; ++q )
            for ( int i = 0; i < 4; ++i )
            {
                const float  a = q * PI / 2 + 0.38f + i * 0.27f;
                const Matrix m = place( 1.42f * cosf( a ), 0.0f, 1.42f * sinf( a ), -a + PI * 0.5f );
                soft( enamel, { 132, 138, 134, 255 }, by( m, 0.0f, 0.43f, 0.0f ), 0.2f, 0.035f, 0.21f, 0.03f );
                if ( i % 3 == 0 ) box( metal, Dark, by( m, 0.0f, 0.2f, 0.0f ), 0.03f, 0.2f, 0.16f );
            }
        // Somebody's gloves and a pot left to warm.
        soft( cloth, Felt[v % 4], place( 1.25f, 0.5f, 0.65f, 0.4f ), 0.09f, 0.025f, 0.05f, 0.02f );
        lathe( metal, Steel, -0.62f, 0.1f, 0.62f, { { 0.0f, 0.0f }, { 0.13f, 0.0f }, { 0.14f, 0.18f }, { 0.12f, 0.18f } }, 16 );
        light( 0.0f, 1.3f, 1.1f, "fire", 3.2f, 6.0f );
        light( 0.0f, 1.3f, -1.1f, "fire", 2.4f, 5.0f );
        block( 0.0f, 0.0f, 0.85f );
        for ( int q = 0; q < 4; ++q ) block( 1.42f * cosf( q * PI / 2 + PI / 4 ), 1.42f * sinf( q * PI / 2 + PI / 4 ), 0.34f );
    }
    else if ( name == "hb_lift" )
    {
        // The lift to the axis: its gate of two leaves, the counterweight in its rails, cables up into the dark.
        for ( float x : { -2.7f, -1.7f, 1.7f, 2.7f } ) box( metal, Iron, place( x, 1.6f, 0.3f ), 0.1f, 1.6f, 0.2f );
        girder( metal, Iron, 0.0f, 3.05f, 0.3f, 2.8f, 0.2f, 0.16f );
        box( metal, Black, place( 0.0f, 1.3f, 0.04f ), 1.6f, 1.3f, 0.03f );
        for ( float s : { -1.0f, 1.0f } )
        {
            box( enamel, Yellow, place( s * 0.8f, 1.25f, 0.24f ), 0.78f, 1.25f, 0.05f );
            for ( int i = 0; i < 4; ++i ) box( metal, Black, by( place( s * 0.8f, 0.2f, 0.3f ), -0.6f + i * 0.4f, 0.0f, 0.0f, 0.7f ), 0.07f, 0.24f, 0.006f );
            box( metal, Dark, place( s * 0.8f, 1.5f, 0.3f ), 0.42f, 0.32f, 0.02f );
            for ( int i = 0; i < 5; ++i ) box( metal, Iron, place( s * 0.8f - 0.32f + i * 0.16f, 1.5f, 0.33f ), 0.014f, 0.3f, 0.014f );
            // The counterweights, one up, one down.
            const float y = s < 0.0f ? 2.1f : 0.7f;
            box( enamel, Paint[1], place( s * 2.2f, y, 0.3f ), 0.36f, 0.5f, 0.16f );
            for ( int i = 0; i < 3; ++i ) box( metal, Dark, place( s * 2.2f, y - 0.3f + i * 0.3f, 0.47f ), 0.33f, 0.02f, 0.01f );
            for ( float dx : { -0.12f, 0.12f } ) cyl( metal, Steel, s * 2.2f + dx, y + 0.5f, 0.3f, 0.016f, 3.4f - y, 6 );
        }
        box( metal, Dark, place( 0.0f, 2.78f, 0.36f ), 0.95f, 0.17f, 0.05f );
        for ( int i = 0; i < 7; ++i )
            glow( -0.72f + i * 0.24f, 2.78f, 0.42f, { 0.07f, 0.07f, 0.01f }, i == 2 ? Vector4{ 5.0f, 3.0f, 0.8f, 0.0f } : Vector4{ 0.35f, 0.25f, 0.12f, 0.0f } );
        cyl( metal, Iron, 1.95f, 0.0f, 0.95f, 0.05f, 1.05f, 10 );
        box( enamel, Yellow, place( 1.95f, 1.12f, 0.95f, 0.0f, -0.3f ), 0.13f, 0.17f, 0.07f );
        glow( 1.95f, 1.16f, 1.04f, { 0.03f, 0.03f, 0.02f }, Green );
        light( 0.0f, 2.4f, 1.6f, "key", 3.4f, 5.6f );
        for ( float x : { -2.4f, -0.8f, 0.8f, 2.4f } ) block( x, 0.25f, 0.5f );
    }
    else if ( name == "hb_ward" )
    {
        // Two beds of the poor clinic under one rail: one scanner has to do for both, lamps clipped on, a drip.
        rod( metal, Steel, 0.0f, 2.35f, 1.0f, 0.045f, 3.7f, 12 );
        for ( float x : { -1.8f, 1.8f } ) pipe( metal, Steel, { { x, 0.0f, 0.15f }, { x, 2.35f, 0.15f }, { x, 2.35f, 1.0f } }, 0.045f );
        for ( float s : { -1.0f, 1.0f } )
        {
            const float x = s * 0.98f;
            box( metal, Iron, place( x, 0.34f, 1.0f ), 0.44f, 0.04f, 0.92f );
            for ( float dx : { -0.38f, 0.38f } )
                for ( float z : { 0.25f, 1.75f } ) cyl( metal, Steel, x + dx, 0.0f, z, 0.025f, 0.34f, 8 );
            soft( cloth, White, place( x, 0.45f, 1.0f ), 0.43f, 0.08f, 0.9f, 0.05f );
            soft( cloth, White, place( x, 0.58f, 0.36f ), 0.28f, 0.07f, 0.17f, 0.05f );
            soft( cloth, Felt[( v + ( s > 0 ) ) % 4], place( x, 0.55f, 1.35f ), 0.44f, 0.05f, 0.5f, 0.04f );
            box( metal, Iron, place( x, 0.75f, 0.1f ), 0.42f, 0.3f, 0.025f );
        }
        // Someone is in the left one.
        soft( cloth, Felt[v % 4], place( -0.98f, 0.66f, 1.2f ), 0.25f, 0.13f, 0.62f, 0.11f );
        ball( enamel, { 176, 132, 104, 255 }, -0.98f, 0.72f, 0.4f, { 0.12f, 0.12f, 0.13f } );
        ball( cloth, { 60, 46, 38, 255 }, -0.98f, 0.75f, 0.35f, { 0.135f, 0.12f, 0.12f } );
        // The scanner on the rail: an arch above the bed that needs it.
        box( enamel, White, place( -0.98f, 2.2f, 1.0f ), 0.16f, 0.14f, 0.2f );
        hoop( enamel, White, -0.98f, 0.95f, 0.95f, 0.66f, 0.1f, PI - 0.1f, 0.075f );
        cyl( metal, Steel, -0.98f, 1.6f, 0.97f, 0.04f, 0.55f, 10 );
        glow( -0.98f, 1.53f, 0.95f, { 0.3f, 0.012f, 0.03f }, Cold );
        cyl( metal, Steel, 0.0f, 0.0f, 0.5f, 0.02f, 1.75f, 8 );
        soft( enamel, { 150, 190, 196, 255 }, place( 0.06f, 1.6f, 0.5f ), 0.07f, 0.13f, 0.03f, 0.025f );
        pipe( metal, Steel, { { 0.05f, 1.45f, 0.5f }, { -0.2f, 0.95f, 0.7f }, { -0.7f, 0.75f, 0.95f } }, 0.008f );
        light( -0.98f, 1.4f, 1.3f, "cold", 1.4f, 3.0f );
        light( 0.6f, 2.2f, 1.4f, "white", 2.4f, 4.4f );
        for ( float x : { -0.98f, 0.98f } )
            for ( float z : { 0.4f, 1.0f, 1.6f } ) block( x, z, 0.42f );
    }
    else if ( name == "hb_hoist" )
    {
        // Kiri's hoist: the leg of a loading suit hangs in chains over a bench, opened down to its muscles of cable.
        for ( float x : { -1.75f, 1.75f } )
        {
            for ( float s : { -1.0f, 1.0f } ) pipe( metal, Yellow, { { x, 0.0f, s * 0.8f }, { x, 2.75f, s * 0.08f } }, 0.055f );
            box( metal, Dark, place( x, 0.03f, 0.0f ), 0.1f, 0.03f, 0.95f );
        }
        girder( metal, Yellow, 0.0f, 2.8f, 0.0f, 1.9f, 0.1f, 0.08f );
        box( metal, Dark, place( -0.25f, 2.6f, 0.0f ), 0.2f, 0.12f, 0.12f );
        for ( float x : { -0.42f, -0.08f } ) cyl( metal, Steel, x, 1.95f, 0.0f, 0.018f, 0.6f, 6 );
        // The leg: hip joint, thigh with its lid off, knee, shin, foot.
        drum( enamel, Hull, -0.25f, 1.82f, -0.2f, 0.27f, 0.4f, 0.0f, 24 );
        drum( metal, Steel, -0.25f, 1.82f, 0.2f, 0.16f, 0.05f, 0.0f, 20 );
        for ( float x : { -0.42f, -0.08f } ) box( enamel, Orange, place( x, 1.38f, 0.0f ), 0.035f, 0.32f, 0.17f );
        for ( int i = 0; i < 5; ++i )
            pipe( cloth, i % 2 ? Color{ 158, 62, 50, 255 } : Color{ 196, 170, 120, 255 },
                  { { -0.37f + i * 0.06f, 1.64f, 0.1f }, { -0.38f + i * 0.065f, 1.35f, 0.17f }, { -0.36f + i * 0.055f, 1.06f, 0.1f } }, 0.026f );
        drum( enamel, Hull, -0.25f, 0.98f, -0.17f, 0.2f, 0.34f, 0.0f, 22 );
        soft( enamel, Orange, place( -0.22f, 0.62f, 0.02f, 0.0f, 0.12f ), 0.17f, 0.3f, 0.16f, 0.05f );
        soft( metal, Dark, place( -0.22f, 0.24f, 0.14f ), 0.2f, 0.08f, 0.34f, 0.04f );
        // Her bench beside it: the lid, a lamp on an arm, a tray of screws.
        box( metal, Iron, place( 1.02f, 0.8f, 0.1f ), 0.58f, 0.035f, 0.55f );
        for ( float x : { 0.52f, 1.52f } )
            for ( float z : { -0.35f, 0.55f } ) box( metal, Dark, place( x, 0.39f, z ), 0.03f, 0.39f, 0.03f );
        soft( enamel, Orange, place( 1.02f, 0.9f, 0.18f, 0.5f ), 0.3f, 0.045f, 0.18f, 0.04f );
        box( metal, Steel, place( 1.4f, 0.86f, -0.2f ), 0.14f, 0.025f, 0.1f );
        pipe( metal, Dark, { { 0.62f, 0.83f, -0.3f }, { 0.58f, 1.5f, -0.25f }, { 0.3f, 1.8f, 0.15f } }, 0.02f );
        glow( 0.26f, 1.77f, 0.2f, { 0.07f, 0.02f, 0.05f }, Lamp );
        light( 0.2f, 1.6f, 0.6f, "soft", 2.6f, 3.6f );
        light( 1.0f, 2.3f, 0.6f, "white", 1.6f, 3.6f );
        block( -0.25f, 0.05f, 0.42f );
        block( 1.02f, 0.1f, 0.62f );
        for ( float x : { -1.75f, 1.75f } )
            for ( float z : { -0.6f, 0.6f } ) block( x, z, 0.2f );
    }
    else if ( name == "hb_orrery" )
    {
        // The star table of the survey ship: brass rings of a mapped system over a drum of charts, its sun alight.
        cyl( metal, Dark, 0.0f, 0.0f, 0.0f, 1.15f, 0.16f, 34 );
        cyl( enamel, { 48, 62, 74, 255 }, 0.0f, 0.16f, 0.0f, 0.95f, 0.58f, 34 );
        for ( int i = 0; i < 16; ++i )
        {
            const float a = i * PI / 8;
            box( metal, Brass, place( 0.955f * cosf( a ), 0.45f, 0.955f * sinf( a ), -a + PI * 0.5f ), 0.13f, 0.1f, 0.008f );
        }
        cyl( metal, Black, 0.0f, 0.74f, 0.0f, 1.12f, 0.05f, 36 );
        arc( enamel, Brass, 0.0f, 0.8f, 0.0f, 1.1f, 0.0f, 2.0f * PI, 0.03f );
        cyl( metal, Brass, 0.0f, 0.79f, 0.0f, 0.04f, 0.5f, 10 );
        glow( 0.0f, 1.32f, 0.0f, { 0.095f, 0.095f, 0.095f }, { 7.0f, 4.6f, 1.8f, 0.0f } );
        glow( 0.0f, 1.32f, 0.0f, { 0.12f, 0.06f, 0.06f }, { 7.0f, 4.6f, 1.8f, 0.0f } );
        glow( 0.0f, 1.32f, 0.0f, { 0.06f, 0.06f, 0.12f }, { 7.0f, 4.6f, 1.8f, 0.0f } );
        const float Orbit[5] = { 0.3f, 0.46f, 0.64f, 0.84f, 1.04f }, Size[5] = { 0.03f, 0.045f, 0.05f, 0.1f, 0.075f };
        const Color World[5] = { { 170, 140, 120, 255 }, { 210, 180, 120, 255 }, { 70, 120, 160, 255 }, { 196, 140, 96, 255 }, { 140, 176, 190, 255 } };
        for ( int i = 0; i < 5; ++i )
        {
            const float a = 6.28f * rnd( i + v * 7 ), y = 1.32f - i * 0.06f, x = Orbit[i] * cosf( a ), z = Orbit[i] * sinf( a );
            arc( enamel, Brass, 0.0f, y, 0.0f, Orbit[i], 0.0f, 2.0f * PI, 0.009f );
            ball( enamel, World[i], x, y, z, { Size[i], Size[i], Size[i] } );
            cyl( metal, Brass, x, 0.79f, z, 0.008f, y - 0.79f, 6 );
            if ( i == 3 ) arc( enamel, { 214, 190, 140, 255 }, x, y, z, 0.16f, 0.0f, 2.0f * PI, 0.012f );
        }
        light( 0.0f, 1.6f, 0.4f, "soft", 2.8f, 4.4f );
        block( 0.0f, 0.0f, 1.1f );
    }
    else if ( name == "hb_radio" )
    {
        // Receivers from four centuries, wired to one another: dials, a paper strip, the big loop aerial above them.
        box( metal, Dark, place( 0.0f, 0.42f, 0.42f ), 1.85f, 0.42f, 0.38f );
        box( metal, Iron, place( 0.0f, 0.86f, 0.46f ), 1.9f, 0.025f, 0.44f );
        const Color Case[4] = { { 92, 104, 84, 255 }, { 148, 134, 104, 255 }, { 64, 76, 92, 255 }, { 120, 60, 48, 255 } };
        const float at[4] = { -1.38f, -0.48f, 0.42f, 1.34f }, half[4] = { 0.4f, 0.44f, 0.38f, 0.46f }, high[4] = { 0.34f, 0.24f, 0.4f, 0.28f };
        for ( int i = 0; i < 4; ++i )
        {
            const float y = 0.88f + high[i];
            soft( enamel, Case[( i + v ) % 4], place( at[i], y, 0.32f ), half[i], high[i], 0.26f, 0.03f );
            gauge( at[i] - half[i] * 0.45f, y + high[i] * 0.3f, 0.585f, high[i] * 0.42f, 1.6f * rnd( i ) - 0.8f, i == 2 );
            glow( at[i] + half[i] * 0.4f, y + high[i] * 0.35f, 0.585f, { half[i] * 0.42f, high[i] * 0.36f, 0.006f },
                  i % 2 ? Vector4{ 0.3f, 2.2f, 1.0f, 0.0f } : Vector4{ 2.8f, 1.5f, 0.35f, 0.0f } );
            for ( int j = 0; j < 4; ++j )
                drum( metal, j % 2 ? Steel : Black, at[i] - half[i] * 0.7f + j * half[i] * 0.46f, y - high[i] * 0.55f, 0.585f, 0.045f, 0.05f, 0.0f, 12 );
        }
        for ( int i = 0; i < 3; ++i )
            pipe( metal, Black, { { at[i] + 0.2f, 1.45f, 0.2f }, { at[i] + 0.5f, 1.75f + 0.1f * i, 0.14f }, { at[i + 1] - 0.1f, 1.45f, 0.2f } }, 0.018f );
        hoop( enamel, Copper, 0.1f, 2.35f, 0.3f, 0.5f, 0.0f, 2.0f * PI, 0.035f );
        hoop( enamel, Copper, 0.1f, 2.35f, 0.24f, 0.42f, 0.0f, 2.0f * PI, 0.02f );
        cyl( metal, Steel, 0.1f, 1.5f, 0.3f, 0.03f, 0.4f, 8 );
        // The strip of paper, down to the floor.
        for ( int i = 0; i < 5; ++i ) box( cloth, { 206, 200, 182, 255 }, place( 1.0f, 0.84f - i * 0.19f, 0.93f + 0.03f * ( i % 2 ), 0.0f, i % 2 ? 0.2f : -0.2f ), 0.09f, 0.1f, 0.003f );
        seat( 0.0f, 0.0f, 1.3f, 0.0f, 0.75f );
        light( 0.0f, 1.5f, 1.1f, "amber", 2.2f, 3.8f );
        light( 0.8f, 1.3f, 0.95f, "teal", 0.8f, 2.0f );
        for ( float x : { -1.4f, -0.5f, 0.5f, 1.4f } ) block( x, 0.4f, 0.48f );
        block( 0.0f, 1.3f, 0.35f );
    }
    else if ( name == "hb_probes" )
    {
        // Survey probes in their cradles: a gold-foiled body, a dish, folded legs; one place is empty, one is dented.
        for ( float y : { 0.12f, 2.55f } ) box( metal, Iron, place( 0.0f, y, 0.42f ), 1.9f, 0.05f, 0.4f );
        for ( int i = 0; i < 3; ++i )
        {
            const float x = -1.25f + i * 1.25f;
            for ( float s : { -0.55f, 0.55f } ) cyl( metal, Iron, x + s, 0.12f, 0.1f, 0.035f, 2.45f, 8 );
            if ( i == (int)( ( v + 2 ) % 4 ) )
            {
                for ( float y : { 0.9f, 1.7f } ) hoop( metal, Orange, x, y, 0.42f, 0.36f, PI * 1.1f, PI * 1.9f, 0.03f );
                continue;
            }
            soft( enamel, { 206, 162, 76, 255 }, place( x, 1.12f, 0.44f, 0.15f * ( rnd( i ) - 0.5f ) ), 0.3f, 0.4f, 0.26f, 0.05f );
            for ( int j = 0; j < 4; ++j ) box( enamel, { 170, 126, 52, 255 }, place( x, 0.86f + j * 0.18f, 0.705f ), 0.28f, 0.012f, 0.006f );
            lathe( enamel, White, x, 1.6f, 0.44f, { { 0.05f, 0.0f }, { 0.3f, 0.12f }, { 0.42f, 0.28f }, { 0.4f, 0.29f }, { 0.28f, 0.16f }, { 0.0f, 0.06f } }, 26 );
            cyl( metal, Steel, x, 1.64f, 0.44f, 0.014f, 0.42f, 6 );
            for ( float s : { -1.0f, 1.0f } ) pipe( metal, Steel, { { x + s * 0.28f, 0.86f, 0.62f }, { x + s * 0.4f, 0.55f, 0.72f }, { x + s * 0.3f, 0.22f, 0.66f } }, 0.022f );
            drum( metal, Black, x, 1.2f, 0.69f, 0.085f, 0.06f, 0.0f, 16 );
            glow( x + 0.18f, 1.42f, 0.71f, { 0.02f, 0.02f, 0.01f }, i % 2 ? Green : Amber );
        }
        light( 0.0f, 2.3f, 1.4f, "white", 2.2f, 4.2f );
        for ( float x : { -1.25f, 0.0f, 1.25f } ) block( x, 0.45f, 0.58f );
    }
    else if ( name == "hb_wake" )
    {
        // The bed one wakes in: a shell without a seam, a ring of light that has watched every breath for eleven days.
        soft( enamel, White, place( 0.0f, 0.3f, 0.0f ), 0.62f, 0.3f, 1.12f, 0.16f );
        soft( cloth, { 196, 210, 214, 255 }, place( 0.0f, 0.64f, 0.05f ), 0.5f, 0.07f, 0.98f, 0.06f );
        soft( cloth, White, place( 0.0f, 0.75f, -0.72f ), 0.32f, 0.08f, 0.18f, 0.06f );
        soft( cloth, { 120, 158, 168, 255 }, place( 0.16f, 0.74f, 0.55f, 0.35f ), 0.42f, 0.05f, 0.34f, 0.05f );
        hoop( enamel, White, 0.0f, 0.95f, -0.3f, 1.02f, -0.5f, PI + 0.5f, 0.09f );
        for ( int i = 0; i < 13; ++i )
        {
            const float a = -0.3f + ( PI + 0.6f ) * i / 12;
            glow( 0.94f * cosf( a ), 0.95f + 0.94f * sinf( a ), -0.3f, { 0.05f, 0.05f, 0.03f }, { 1.0f, 2.8f, 3.4f, 0.0f } );
        }
        for ( float s : { -1.0f, 1.0f } ) box( metal, Steel, place( s * 0.86f, 0.1f, -0.3f ), 0.16f, 0.1f, 0.2f );
        glow( 0.0f, 0.03f, 0.0f, { 0.6f, 0.015f, 1.1f }, { 0.4f, 1.2f, 1.5f, 0.0f } );
        light( 0.0f, 2.0f, 0.4f, "white", 3.0f, 4.6f );
        for ( float z : { -0.7f, 0.0f, 0.7f } ) block( 0.0f, z, 0.62f );
    }
    else if ( name == "hb_mirror" )
    {
        // The mirror of the clinic: as tall as a man, a light round it, a basin before it that fills by itself.
        soft( enamel, White, place( 0.0f, 1.35f, 0.05f ), 0.72f, 1.05f, 0.05f, 0.04f );
        glow( 0.0f, 1.4f, 0.09f, { 0.62f, 0.94f, 0.012f }, { 1.5f, 1.8f, 2.0f, 0.0f } );
        box( metal, { 172, 186, 196, 255 }, place( 0.0f, 1.4f, 0.11f ), 0.56f, 0.88f, 0.015f );
        lathe( enamel, White, 0.0f, 0.0f, 0.5f, { { 0.0f, 0.0f }, { 0.2f, 0.0f }, { 0.11f, 0.2f }, { 0.12f, 0.6f }, { 0.36f, 0.84f }, { 0.34f, 0.86f }, { 0.1f, 0.74f }, { 0.0f, 0.74f } }, 26 );
        glow( 0.0f, 0.78f, 0.5f, { 0.2f, 0.004f, 0.2f }, { 0.4f, 1.6f, 1.9f, 0.0f } );
        light( 0.0f, 1.5f, 0.9f, "white", 1.8f, 3.2f );
        block( 0.0f, 0.5f, 0.36f );
    }
    else if ( name == "hb_parcels" )
    {
        // Where one gets what one needs: a wall of lit pigeon-holes, a parcel in most, a shelf that slides them out.
        soft( enamel, White, place( 0.0f, 1.45f, 0.3f ), 2.3f, 1.45f, 0.3f, 0.06f );
        for ( int r = 0; r < 4; ++r )
            for ( int c = 0; c < 9; ++c )
            {
                const float x = -1.92f + c * 0.48f, y = 1.05f + r * 0.46f;
                const int   h = ( c * 7 + r * 5 + (int)v ) % 11;
                glow( x, y, 0.6f, { 0.2f, 0.18f, 0.006f }, h < 2 ? Vector4{ 0.25f, 0.3f, 0.32f, 0.0f } : Vector4{ 1.6f, 1.35f, 1.0f, 0.0f } );
                if ( h < 2 ) continue;
                soft( cloth, h % 3 == 0 ? Color{ 176, 148, 108, 255 } : h % 3 == 1 ? Color{ 150, 176, 170, 255 } : Color{ 186, 176, 156, 255 },
                      place( x + 0.02f, y - 0.05f, 0.64f, 0.2f * ( rnd( h + c ) - 0.5f ) ), 0.12f + 0.01f * ( h % 4 ), 0.09f + 0.01f * ( h % 3 ), 0.05f, 0.02f );
                box( cloth, { 120, 56, 50, 255 }, place( x + 0.02f, y - 0.05f, 0.695f ), 0.012f, 0.09f, 0.003f );
            }
        soft( enamel, White, place( 0.0f, 0.78f, 0.78f ), 1.5f, 0.04f, 0.3f, 0.03f );
        for ( float x : { -1.3f, 1.3f } ) box( metal, Steel, place( x, 0.38f, 0.75f ), 0.04f, 0.38f, 0.2f );
        glow( 0.0f, 0.75f, 1.08f, { 1.45f, 0.012f, 0.008f }, Pale );
        soft( cloth, { 176, 148, 108, 255 }, place( 0.35f, 0.93f, 0.8f, 0.3f ), 0.2f, 0.11f, 0.14f, 0.03f );
        light( 0.0f, 2.0f, 1.7f, "soft", 3.4f, 5.0f );
        for ( float x : { -1.8f, -0.9f, 0.0f, 0.9f, 1.8f } ) block( x, 0.5f, 0.55f );
    }
    else if ( name == "hb_halt" )
    {
        // Where one waits for the ring line: a round bench about a post, over it the ring itself as a hoop with its fourteen
        // halts, this one lit; what people have put down beside the bench.
        lathe( enamel, { 58, 74, 82, 255 }, 0.0f, 0.0f, 0.0f, { { 0.62f, 0.0f }, { 0.62f, 0.08f }, { 0.5f, 0.12f }, { 0.46f, 0.36f }, { 0.0f, 0.36f } }, 34 );
        for ( int i = 0; i < 18; ++i )
        {
            const float a = i * PI / 9;
            soft( enamel, Felt[0], place( 0.98f * cosf( a ), 0.45f, 0.98f * sinf( a ), -a ), 0.28f, 0.025f, 0.155f, 0.018f );
            if ( i % 3 == 0 ) pipe( metal, Brass, { { 0.55f * cosf( a ), 0.1f, 0.55f * sinf( a ) }, { 1.1f * cosf( a ), 0.08f, 1.1f * sinf( a ) }, { 1.14f * cosf( a ), 0.42f, 1.14f * sinf( a ) } }, 0.024f );
        }
        arc( metal, Brass, 0.0f, 0.44f, 0.0f, 1.26f, 0.0f, 2.0f * PI, 0.02f );
        lathe( enamel, White, 0.0f, 0.36f, 0.0f, { { 0.3f, 0.0f }, { 0.13f, 0.2f }, { 0.1f, 1.0f }, { 0.09f, 2.2f }, { 0.16f, 2.34f }, { 0.0f, 2.42f } }, 24 );
        for ( float y : { 0.75f, 1.6f } ) arc( metal, Brass, 0.0f, y, 0.0f, 0.13f, 0.0f, 2.0f * PI, 0.02f );
        // The hoop, a little tilted, so that one reads it from below.
        auto halt = [&]( float a ) { return Vector3{ 0.95f * cosf( a ), 2.32f - 0.22f * sinf( a ), 0.9f * sinf( a ) }; };
        std::vector<Vector3> round;
        for ( int i = 0; i <= 42; ++i ) round.push_back( halt( i * PI / 21 ) );
        pipe( metal, Brass, round, 0.034f );
        for ( int i = 0; i < 4; ++i ) pipe( metal, Steel, { { 0.0f, 2.55f, 0.0f }, halt( i * PI * 0.5f + 0.2f ) }, 0.012f );
        for ( int i = 0; i < 14; ++i )
        {
            const Vector3 p = halt( i * PI / 7 );
            ball( enamel, White, p.x, p.y, p.z, { 0.06f, 0.06f, 0.06f } );
            glow( p.x, p.y + 0.05f, p.z, i == 3 ? Vector3{ 0.06f, 0.03f, 0.06f } : Vector3{ 0.02f, 0.02f, 0.02f }, i == 3 ? Vector4{ 5.0f, 2.4f, 0.5f, 0.0f } : Vector4{ 1.6f, 1.3f, 0.7f, 0.0f } );
        }
        soft( enamel, { 176, 148, 108, 255 }, place( 1.6f, 0.22f, 0.5f, 0.5f ), 0.3f, 0.2f, 0.12f, 0.04f );
        arc( metal, Dark, 1.6f, 0.43f, 0.5f, 0.07f, 0.0f, 2.0f * PI, 0.012f );
        soft( enamel, Paint[0], place( 1.45f, 0.13f, -0.55f, -0.3f ), 0.24f, 0.12f, 0.17f, 0.05f );
        light( 0.0f, 2.1f, 0.7f, "soft", 3.0f, 4.4f );
        block( 0.0f, 0.0f, 1.2f );
        block( 1.6f, 0.5f, 0.24f );
    }
    else if ( name == "hb_tram" )
    {
        // The halt of the ring's tram: a wave of a roof on two stems, a bench grown out of one of them, a map of the ring.
        for ( float x : { -1.7f, 1.7f } )
            pipe( enamel, White, { { x, 0.0f, 0.35f }, { x, 1.6f, 0.3f }, { x, 2.5f, 0.55f }, { x, 2.75f, 1.1f } }, 0.1f );
        for ( int i = 0; i < 15; ++i )
        {
            const float x = -2.8f + i * 0.4f;
            box( enamel, White, place( x, 2.78f + 0.1f * sinf( i * 0.6f ), 1.05f, 0.0f, 0.08f ), 0.2f, 0.035f, 0.95f );
            if ( i % 2 ) glow( x, 2.73f + 0.1f * sinf( i * 0.6f ), 1.2f, { 0.14f, 0.012f, 0.05f }, Pale );
        }
        soft( enamel, White, place( 0.0f, 0.44f, 0.55f ), 1.5f, 0.05f, 0.24f, 0.05f );
        for ( float x : { -1.2f, 1.2f } ) box( metal, Steel, place( x, 0.2f, 0.5f ), 0.05f, 0.2f, 0.16f );
        box( metal, Dark, place( 0.0f, 1.55f, 0.08f ), 0.92f, 0.52f, 0.05f );
        hoop( enamel, { 90, 170, 190, 255 }, 0.0f, 1.55f, 0.15f, 0.4f, 0.0f, 2.0f * PI, 0.022f );
        for ( int i = 0; i < 8; ++i ) glow( 0.4f * cosf( i * PI / 4 ), 1.55f + 0.4f * sinf( i * PI / 4 ), 0.17f, { 0.03f, 0.03f, 0.01f }, i == 1 ? Vector4{ 5.0f, 2.4f, 0.5f, 0.0f } : Pale );
        light( 0.0f, 2.5f, 1.6f, "white", 3.4f, 5.4f );
        for ( float x : { -1.7f, -0.8f, 0.0f, 0.8f, 1.7f } ) block( x, 0.45f, 0.36f );
    }
    else
    {
        m_painted = false;
        return false;
    }
    return true;
}

}   // namespace spaceopera
