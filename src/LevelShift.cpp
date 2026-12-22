/**
 * @file LevelShift.cpp
 * @brief   What the rooms of Ione's night shift are known by (sets/shift.txt), maintenance deck three of the star lifter
 *          Kael: the night desk with its duty plan, the opened control crates from the Velm core bank, the racks of
 *          the woken units, the charging cradles, the welding machine of the K series, chapter nine of the handbook on
 *          its lectern, the dosimeter board, the cot of the one reported sick, the maintenance line, the relay.
 * @details Built with a piece's frame (LevelPieces.h). Night lighting: white task lamps, the red of the emergency strips.
 * @author  Rene Weller
 */
#include "LevelPieces.h"

namespace spaceopera
{

bool Level::PieceFrame::shift( const std::string &name, unsigned v )
{
    const Color   Panel = { 96, 108, 122, 255 }, Deep = { 48, 54, 66, 255 }, Chalk = { 214, 216, 210, 255 },
                  Amber2 = { 222, 160, 52, 255 }, Green2 = { 76, 124, 108, 255 }, Red2 = { 172, 56, 46, 255 },
                  Night = { 24, 28, 34, 255 }, Blue2 = { 70, 100, 144, 255 };
    const Vector4 Task = { 3.6f, 3.8f, 4.0f, 0.0f }, Screen2 = { 0.6f, 2.6f, 3.4f, 0.0f },
                  Alert = { 5.0f, 0.4f, 0.2f, 0.0f }, Warm = { 4.6f, 2.8f, 1.0f, 0.0f },
                  Go = { 0.5f, 3.2f, 1.0f, 0.0f };
    MeshBuilder  &metal = m_kit.m_metal, &enamel = m_kit.m_enamel, &cloth = m_kit.m_cloth;
    m_painted = true;

    // A cable lying across the deck.
    auto cable = [&]( Vector3 a, Vector3 mid, Vector3 b, Color k ) { pipe( cloth, k, { a, mid, b }, 0.035f ); };
    // A control unit: a squat armoured case with a single lens and a status light.
    auto unit = [&]( float x, float y, float z, bool awake )
    {
        soft( metal, Panel, place( x, y, z ), 0.24f, 0.2f, 0.2f, 0.06f );
        soft( metal, Night, place( x, y + 0.02f, z + 0.21f ), 0.17f, 0.13f, 0.012f, 0.008f );
        soft( metal, Amber2, place( x, y + 0.22f, z ), 0.16f, 0.02f, 0.12f, 0.008f );
        glow( x, y + 0.04f, z + 0.24f, { 0.05f, 0.05f, 0.006f }, awake ? Screen2 : Alert );
    };

    if ( name == "shdesk" )
    {
        // The night desk: three screens in a curve, the duty plan lit on the wall, two chairs, one pushed back.
        soft( metal, Deep, place( 0.0f, 1.75f, 0.09f ), 2.2f, 0.85f, 0.07f, 0.03f );
        show( "shift_dienstplan", place( 0.0f, 1.75f, 0.09f ), 0.0f, 2.0f, 0.74f, 0.08f, false );
        for ( int i = -1; i <= 1; ++i )
        {
            const float x = i * 1.55f, turn = -i * 0.45f, z = 0.95f + ( i ? 0.28f : 0.0f );
            soft( metal, Panel, place( x, 0.8f, z, turn ), 0.82f, 0.05f, 0.42f, 0.03f );
            soft( metal, Deep, place( x, 0.38f, z - 0.2f, turn ), 0.7f, 0.38f, 0.1f, 0.04f );
            const Matrix scr = place( x, 1.22f, z - 0.2f, turn, -0.12f );
            soft( metal, Night, scr, 0.56f, 0.32f, 0.035f, 0.02f );
            glow( x, 1.22f, z - 0.13f, { 0.42f, 0.22f, 0.006f }, i == 0 ? Screen2 : Task );
            box( enamel, Night, place( x, 0.87f, z + 0.14f, turn ), 0.34f, 0.015f, 0.14f );
            block( x, z, 0.7f );
        }
        for ( float x : { -0.8f, 1.1f } )
        {
            const float z = x < 0.0f ? 1.85f : 2.15f;
            cyl( metal, Night, x, 0.0f, z, 0.05f, 0.46f, 8 );
            soft( cloth, Blue2, place( x, 0.5f, z, x ), 0.26f, 0.06f, 0.26f, 0.04f );
            soft( cloth, Blue2, place( x, 0.9f, z + 0.24f, x * 0.2f ), 0.25f, 0.32f, 0.05f, 0.03f );
        }
        cyl( enamel, Red2, 0.5f, 0.85f, 1.15f, 0.06f, 0.13f, 10 );
        light( 0.0f, 2.4f, 1.4f, "cold", 4.4f, 6.0f );
        light( 0.0f, 1.1f, 1.6f, "accent", 1.6f, 3.0f );
    }
    else if ( name == "shcrates" )
    {
        // Transport crates of the Velm core bank: two open with a unit bedded in foam, one still strapped.
        auto crate = [&]( float x, float z, float turn, bool open, bool awake )
        {
            const Matrix m = place( x, 0.42f, z, turn );
            soft( metal, Green2, m, 0.7f, 0.42f, 0.55f, 0.06f );
            for ( float s : { -0.5f, 0.5f } ) box( metal, Night, by( m, s, 0.0f, 0.0f ), 0.05f, 0.44f, 0.57f );
            box( m_kit.m_hazard, WHITE, by( m, 0.0f, 0.3f, 0.56f ), 0.6f, 0.07f, 0.008f );
            if ( open )
            {
                soft( cloth, Night, by( m, 0.0f, 0.44f, 0.0f ), 0.58f, 0.05f, 0.44f, 0.02f );
                soft( metal, Panel, by( m, 0.0f, 0.62f, 0.0f ), 0.3f, 0.2f, 0.26f, 0.07f );
                soft( metal, Amber2, by( m, 0.0f, 0.84f, 0.0f ), 0.2f, 0.025f, 0.17f, 0.01f );
                const Matrix lid = by( m, 0.0f, 0.82f, -0.72f );
                soft( metal, Green2, MatrixMultiply( MatrixRotateX( -1.2f ), lid ), 0.68f, 0.05f, 0.5f, 0.03f );
                drum( metal, Night, x + 0.28f * sinf( turn ), 1.04f, z + 0.28f * cosf( turn ), 0.09f, 0.04f, 0.0f, 12 );
                glow( x + 0.31f * sinf( turn ), 1.04f, z + 0.31f * cosf( turn ), { 0.045f, 0.045f, 0.012f },
                      awake ? Screen2 : Alert );
            }
            else
                soft( metal, Deep, by( m, 0.0f, 0.46f, 0.0f ), 0.68f, 0.05f, 0.53f, 0.02f );
            block( x, z, 0.75f );
        };
        crate( -2.0f, 0.0f, 0.25f, true, true );
        crate( 0.0f, 0.5f, -0.1f, true, false );
        crate( 2.0f, -0.2f, -0.3f, false, false );
        show( "shift_etikett", place( 2.0f, 0.55f, 0.4f, -0.3f ), 0.0f, 0.5f, 0.26f, 0.03f, false );
        cable( { -2.0f, 0.1f, 0.6f }, { -0.8f, 0.04f, 1.4f }, { 0.4f, 0.04f, 1.2f }, Night );
        for ( int i = 0; i < 12; ++i )
            soft( cloth, Chalk,
                  place( ( rnd( i ) - 0.5f ) * 5.4f, 0.04f, 0.8f + rnd( i + 20 ) * 0.9f, rnd( i + 40 ) * 3.0f ), 0.09f,
                  0.025f, 0.06f, 0.02f );
        light( 0.0f, 2.6f, 0.8f, "cold", 4.6f, 6.0f );
        light( -2.0f, 1.6f, 0.9f, "accent", 2.0f, 3.0f );
    }
    else if ( name == "shracks" )
    {
        // Two rows of the server frames the new units sit in; every lens lit and looking the same way.
        for ( int row = 0; row < 2; ++row )
        {
            const float z = -1.0f + row * 2.0f;
            for ( int i = 0; i < 4; ++i )
            {
                const float x = -2.85f + i * 1.9f;
                soft( metal, Deep, place( x, 1.15f, z ), 0.82f, 1.15f, 0.36f, 0.05f );
                for ( float s : { -0.76f, 0.76f } )
                    box( metal, Steel, place( x + s, 1.15f, z + 0.38f ), 0.03f, 1.1f, 0.012f );
                for ( int k = 0; k < 4; ++k )
                {
                    const float y = 0.34f + k * 0.52f;
                    soft( metal, Panel, place( x, y, z + 0.36f ), 0.66f, 0.2f, 0.05f, 0.025f );
                    const bool bad = ( i + k + row + (int)v ) % 7 == 0;
                    drum( metal, Night, x - 0.34f, y, z + 0.42f, 0.11f, 0.04f, 0.0f, 14 );
                    glow( x - 0.34f, y, z + 0.45f, { 0.05f, 0.05f, 0.006f }, bad ? Alert : Screen2 );
                    for ( int j = 0; j < 4; ++j )
                        glow( x + 0.02f + j * 0.14f, y, z + 0.42f, { 0.025f, 0.012f, 0.006f },
                              ( j + k + i ) % 3 ? Go : Warm );
                }
                pipe( metal, Night, { { x, 2.3f, z }, { x, 2.75f, z }, { x, 2.75f, 0.0f } }, 0.05f );
                block( x, z, 0.8f );
            }
        }
        box( metal, Steel, place( 0.0f, 2.8f, 0.0f ), 3.7f, 0.05f, 0.14f );
        light( -1.9f, 1.8f, 0.0f, "accent", 3.0f, 4.5f );
        light( 1.9f, 1.8f, 0.0f, "accent", 3.0f, 4.5f );
        light( 0.0f, 3.2f, 1.8f, "cold", 2.6f, 6.0f );
    }
    else if ( name == "shcradles" )
    {
        // Charging cradles of the maintenance machines: three bays, two machines slumped in them, one bay torn open.
        for ( int i = 0; i < 3; ++i )
        {
            const float x = -2.7f + i * 2.7f;
            soft( metal, Deep, place( x, 1.0f, -0.7f ), 1.1f, 1.0f, 0.14f, 0.06f );
            box( m_kit.m_hazard, WHITE, place( x, 0.02f, 0.3f ), 1.0f, 0.01f, 0.1f );
            for ( float s : { -1.0f, 1.0f } )
                pipe( metal, Amber2,
                      { { x + s, 0.0f, -0.55f }, { x + s, 2.0f, -0.55f }, { x + s * 0.55f, 2.2f, 0.0f } }, 0.07f );
            glow( x, 2.02f, -0.54f, { 0.4f, 0.04f, 0.006f }, i == 2 ? Alert : Go );
            if ( i < 2 )
            {
                // A squat tracked machine, its arm folded, head hung.
                for ( float s : { -0.45f, 0.45f } )
                    soft( metal, Night, place( x + s, 0.22f, 0.0f ), 0.18f, 0.22f, 0.55f, 0.18f );
                soft( metal, i ? Amber2 : Blue2, place( x, 0.72f, -0.05f ), 0.52f, 0.34f, 0.42f, 0.12f );
                soft( metal, Panel, place( x, 1.24f, 0.18f, 0.0f, 0.45f ), 0.26f, 0.18f, 0.2f, 0.08f );
                glow( x - 0.08f, 1.2f, 0.4f, { 0.035f, 0.03f, 0.006f }, Screen2 );
                glow( x + 0.08f, 1.2f, 0.4f, { 0.035f, 0.03f, 0.006f }, Screen2 );
                pipe( metal, Steel,
                      { { x + 0.55f, 0.85f, 0.0f }, { x + 0.85f, 0.5f, 0.35f }, { x + 0.55f, 0.18f, 0.65f } }, 0.07f );
                hoop( metal, Steel, x + 0.48f, 0.14f, 0.7f, 0.11f, 0.0f, 1.6f * PI, 0.03f );
                cable( { x, 0.9f, -0.45f }, { x + 0.2f, 1.4f, -0.55f }, { x + 0.1f, 1.9f, -0.55f }, Night );
            }
            else
            {
                cable( { x - 0.4f, 1.6f, -0.5f }, { x - 0.2f, 0.5f, 0.1f }, { x - 0.7f, 0.05f, 0.9f }, Red2 );
                cable( { x + 0.3f, 1.4f, -0.5f }, { x + 0.5f, 0.3f, 0.3f }, { x + 0.2f, 0.05f, 1.2f }, Night );
                for ( int k = 0; k < 9; ++k )
                    box( metal, k % 2 ? Panel : Deep,
                         place( x + ( rnd( k ) - 0.5f ) * 1.4f, 0.05f, rnd( k + 9 ) * 1.1f, rnd( k + 18 ) * 3.0f ),
                         0.16f, 0.03f, 0.1f );
            }
            block( x, -0.2f, 0.9f );
        }
        light( -1.4f, 2.4f, 0.8f, "cold", 3.8f, 5.0f );
        light( 2.7f, 1.8f, 0.6f, "red", 4.0f, 4.0f, 0.4f );
    }
    else if ( name == "shwelder" )
    {
        // The welding machine of the K series on its rails: a gantry, two arms, the seam still glowing.
        for ( float z : { -1.0f, 1.0f } ) box( metal, Steel, place( 0.0f, 0.05f, z ), 3.6f, 0.05f, 0.06f );
        for ( float x : { -1.6f, 1.6f } )
        {
            for ( float z : { -1.0f, 1.0f } )
            {
                drum( metal, Night, x, 0.24f, z, 0.24f, 0.14f, 0.0f, 16 );
                box( metal, Amber2, place( x, 1.35f, z ), 0.14f, 1.1f, 0.12f );
                block( x, z, 0.4f );
            }
            box( metal, Amber2, place( x, 2.45f, 0.0f ), 0.16f, 0.14f, 1.15f );
        }
        box( metal, Amber2, place( 0.0f, 2.5f, 0.0f ), 1.75f, 0.16f, 0.2f );
        soft( metal, Panel, place( 0.2f, 2.15f, 0.0f ), 0.55f, 0.3f, 0.4f, 0.1f );
        drum( metal, Night, 0.2f, 2.12f, 0.42f, 0.17f, 0.04f, 0.0f, 18 );
        glow( 0.2f, 2.12f, 0.46f, { 0.09f, 0.09f, 0.008f }, Alert );
        show( "shift_kserie", place( -1.0f, 2.5f, 0.2f ), 0.0f, 0.44f, 0.13f, 0.02f, false );
        for ( float s : { -1.0f, 1.0f } )
        {
            const Vector3 a = { 0.2f + s * 0.45f, 2.0f, 0.0f }, b = { 0.2f + s * 1.05f, 1.45f, 0.15f },
                          c = { 0.2f + s * 0.45f, 0.95f, 0.1f };
            pipe( metal, Steel, { a, b, c }, 0.09f );
            ball( metal, Night, b.x, b.y, b.z, { 0.14f, 0.14f, 0.14f } );
            lathe( metal, Night, c.x, c.y - 0.2f, c.z, { { 0.02f, 0.0f }, { 0.07f, 0.12f }, { 0.11f, 0.22f } }, 10 );
        }
        soft( metal, Deep, place( 0.2f, 0.4f, 0.1f ), 1.0f, 0.3f, 0.5f, 0.05f );
        box( metal, Steel, place( 0.2f, 0.72f, 0.1f ), 0.9f, 0.03f, 0.4f );
        glow( 0.2f, 0.76f, 0.1f, { 0.7f, 0.008f, 0.02f }, Warm );
        for ( int i = 0; i < 14; ++i )
            glow( -0.25f + rnd( i ) * 0.9f, 0.82f + rnd( i + 20 ) * 0.5f, 0.1f + ( rnd( i + 40 ) - 0.5f ) * 0.5f,
                  { 0.012f, 0.012f, 0.012f }, Warm );
        for ( float x : { -2.9f, -2.5f } ) cyl( metal, x < -2.7f ? Red2 : Blue2, x, 0.0f, -0.5f, 0.18f, 1.3f, 14 );
        cable( { -2.9f, 1.3f, -0.5f }, { -2.0f, 0.05f, 0.7f }, { -0.7f, 0.6f, 0.3f }, Night );
        block( -2.7f, -0.5f, 0.45f );
        block( 0.2f, 0.1f, 1.1f );
        light( 0.2f, 1.3f, 0.6f, "amber", 5.0f, 5.0f, 0.5f );
        light( 0.0f, 3.2f, 1.5f, "cold", 2.8f, 6.0f );
    }
    else if ( name == "shmanual" )
    {
        // Chapter nine: the instruction on a lectern, its page large on the wall, the reset levers beside it.
        soft( metal, Deep, place( 0.0f, 1.7f, 0.09f ), 1.55f, 1.05f, 0.07f, 0.03f );
        show( "shift_kapitel", place( 0.0f, 1.7f, 0.09f ), 0.0f, 1.4f, 0.94f, 0.08f, false );
        soft( metal, Panel, place( 0.0f, 0.55f, 1.0f ), 0.14f, 0.55f, 0.14f, 0.05f );
        soft( metal, Deep, place( 0.0f, 1.12f, 1.0f, 0.0f, 0.5f ), 0.55f, 0.04f, 0.38f, 0.02f );
        for ( float x : { -0.25f, 0.25f } )
            box( cloth, Chalk, place( x, 1.17f, 1.02f, 0.0f, 0.5f ), 0.23f, 0.012f, 0.32f );
        soft( metal, Night, place( 0.0f, 0.04f, 1.0f ), 0.5f, 0.04f, 0.4f, 0.02f );
        for ( float s : { -1.0f, 1.0f } )
        {
            soft( metal, Panel, place( s * 2.4f, 1.15f, 0.2f ), 0.6f, 0.85f, 0.16f, 0.06f );
            for ( int i = 0; i < 3; ++i )
            {
                const float x = s * 2.4f - 0.34f + i * 0.34f;
                box( metal, Night, place( x, 1.2f, 0.38f ), 0.05f, 0.34f, 0.012f );
                rod( metal, Steel, x, i == 1 ? 1.45f : 1.0f, 0.48f, 0.03f, 0.2f, 8 );
                ball( enamel, Red2, x, i == 1 ? 1.45f : 1.0f, 0.6f, { 0.07f, 0.07f, 0.07f } );
                glow( x, 1.75f, 0.37f, { 0.035f, 0.035f, 0.008f }, i == 1 ? Alert : Go );
            }
            box( m_kit.m_hazard, WHITE, place( s * 2.4f, 0.4f, 0.37f ), 0.5f, 0.09f, 0.008f );
            block( s * 2.4f, 0.2f, 0.7f );
        }
        light( 0.0f, 2.6f, 1.4f, "cold", 4.0f, 5.0f );
        light( -2.4f, 1.6f, 1.0f, "red", 2.4f, 3.5f );
        light( 2.4f, 1.6f, 1.0f, "red", 2.4f, 3.5f );
        block( 0.0f, 1.0f, 0.5f );
    }
    else if ( name == "shdose" )
    {
        // The dose board: cards in their slots, the reading booth with its arch, the trefoil stencilled.
        soft( metal, Deep, place( -1.9f, 1.6f, 0.09f ), 1.25f, 0.95f, 0.07f, 0.03f );
        show( "shift_dosis", place( -1.9f, 2.25f, 0.09f ), 0.0f, 0.9f, 0.26f, 0.08f, false );
        for ( int r = 0; r < 3; ++r )
            for ( int i = 0; i < 7; ++i )
            {
                const float x = -2.9f + i * 0.33f, y = 1.85f - r * 0.4f;
                box( metal, Steel, place( x, y - 0.1f, 0.2f ), 0.13f, 0.03f, 0.03f );
                if ( ( r * 7 + i + (int)v ) % 5 )
                    box( cloth, ( r + i ) % 4 ? Chalk : Amber2, place( x, y + 0.02f, 0.2f ), 0.1f, 0.14f, 0.012f );
            }
        for ( float x : { 0.9f, 2.7f } ) soft( metal, Panel, place( x, 1.3f, 0.6f ), 0.18f, 1.3f, 0.5f, 0.07f );
        soft( metal, Amber2, place( 1.8f, 2.68f, 0.6f ), 1.08f, 0.14f, 0.5f, 0.06f );
        for ( float x : { 1.12f, 2.48f } )
            for ( int i = 0; i < 5; ++i ) glow( x, 0.5f + i * 0.42f, 0.95f, { 0.015f, 0.13f, 0.05f }, Go );
        box( metal, Night, place( 1.8f, 0.03f, 0.7f ), 0.7f, 0.03f, 0.55f );
        glow( 1.8f, 2.52f, 0.9f, { 0.6f, 0.012f, 0.05f }, Task );
        show( "shift_strahlung", place( 1.8f, 2.68f, 1.12f ), 0.0f, 0.34f, 0.12f, 0.02f, false );
        soft( metal, Deep, place( -1.9f, 0.45f, 0.9f ), 0.9f, 0.05f, 0.2f, 0.02f );
        for ( float x : { -2.65f, -1.15f } ) box( metal, Night, place( x, 0.22f, 0.9f ), 0.05f, 0.22f, 0.15f );
        light( 1.8f, 2.2f, 1.2f, "green", 4.0f, 5.0f );
        light( -1.9f, 2.4f, 1.3f, "cold", 3.6f, 5.0f );
        block( -1.9f, 0.5f, 0.85f );
        block( 0.9f, 0.6f, 0.4f );
        block( 2.7f, 0.6f, 0.4f );
    }
    else if ( name == "shrest" )
    {
        // The break corner: two bunks one over the other (one empty, sick note), a table with cold coffee, lockers.
        for ( float x : { -2.9f, -1.0f } )
            for ( float z : { 0.2f, 1.1f } ) box( metal, Steel, place( x, 0.95f, z ), 0.045f, 0.95f, 0.045f );
        for ( int k = 0; k < 2; ++k )
        {
            const float y = 0.4f + k * 1.05f;
            soft( metal, Deep, place( -1.95f, y, 0.65f ), 1.0f, 0.05f, 0.5f, 0.02f );
            soft( cloth, Chalk, place( -1.95f, y + 0.12f, 0.65f ), 0.95f, 0.07f, 0.45f, 0.05f );
            soft( cloth, k ? Green2 : Blue2, place( -1.65f, y + 0.22f, 0.66f ), 0.62f, 0.07f, 0.46f, 0.05f );
            soft( cloth, Chalk, place( -2.65f, y + 0.24f, 0.65f ), 0.2f, 0.08f, 0.32f, 0.07f );
        }
        soft( metal, Panel, place( 1.0f, 0.74f, 0.9f ), 0.85f, 0.04f, 0.5f, 0.02f );
        cyl( metal, Night, 1.0f, 0.0f, 0.9f, 0.09f, 0.72f, 10 );
        for ( int i = 0; i < 3; ++i )
            cyl( enamel, i ? Chalk : Red2, 0.5f + i * 0.45f, 0.78f, 0.75f + 0.2f * ( i % 2 ), 0.065f, 0.13f, 10 );
        box( cloth, Chalk, place( 1.4f, 0.785f, 1.05f, 0.3f ), 0.16f, 0.006f, 0.22f );
        for ( float x : { 0.3f, 1.7f } )
        {
            cyl( metal, Night, x, 0.0f, 1.6f, 0.05f, 0.44f, 8 );
            cyl( cloth, Amber2, x, 0.44f, 1.6f, 0.22f, 0.08f, 14 );
        }
        for ( int i = 0; i < 4; ++i )
        {
            const float x = 2.5f + i * 0.5f;
            soft( metal, i == 2 ? Deep : Panel, place( x, 1.0f, 0.3f ), 0.23f, 1.0f, 0.28f, 0.03f );
            for ( int k = 0; k < 3; ++k )
                box( metal, Night, place( x, 1.6f + k * 0.08f, 0.59f ), 0.13f, 0.015f, 0.008f );
            block( x, 0.3f, 0.35f );
        }
        glow( -1.95f, 1.25f, 0.12f, { 0.35f, 0.02f, 0.03f }, Warm );
        light( -1.9f, 1.2f, 1.2f, "amber", 2.6f, 3.5f );
        light( 1.0f, 2.3f, 1.0f, "soft", 3.6f, 4.5f );
        block( -1.95f, 0.65f, 1.1f );
        block( 1.0f, 0.9f, 0.9f );
    }
    else if ( name == "shline" )
    {
        // The maintenance line: the junction the voice comes through, fat cable trunks running into a talk post.
        soft( metal, Deep, place( 0.0f, 1.6f, 0.14f ), 1.1f, 1.3f, 0.14f, 0.07f );
        show( "shift_leitung", place( 0.0f, 2.45f, 0.14f ), 0.0f, 0.9f, 0.3f, 0.15f, false );
        for ( int i = 0; i < 16; ++i )
            glow( -0.52f + ( i % 4 ) * 0.34f, 1.9f - ( i / 4 ) * 0.16f, 0.3f, { 0.04f, 0.025f, 0.008f },
                  ( i + (int)v ) % 3 ? Screen2 : Go );
        for ( int i = 0; i < 7; ++i )
            box( metal, Night, place( -0.36f + i * 0.12f, 0.95f, 0.3f ), 0.025f, 0.28f, 0.008f );
        for ( float s : { -1.0f, 1.0f } )
            for ( int k = 0; k < 3; ++k )
            {
                const float y = 0.5f + k * 0.85f;
                pipe( cloth, k == 1 ? Red2 : Night,
                      { { s * 4.4f, y + 0.3f, 0.2f }, { s * 2.6f, y, 0.25f }, { s * 1.1f, y + 0.1f, 0.22f } }, 0.1f );
                for ( float x : { 1.8f, 3.4f } )
                    box( metal, Steel, place( s * x, y + 0.1f, 0.22f ), 0.06f, 0.16f, 0.14f );
            }
        soft( metal, Panel, place( 0.0f, 0.5f, 1.2f ), 0.3f, 0.5f, 0.24f, 0.07f );
        soft( metal, Amber2, place( 0.0f, 1.08f, 1.2f, 0.0f, 0.4f ), 0.3f, 0.05f, 0.22f, 0.02f );
        pipe( cloth, Night, { { 0.2f, 1.12f, 1.2f }, { 0.6f, 0.4f, 1.5f }, { 0.3f, 0.95f, 1.25f } }, 0.02f );
        cable( { 0.0f, 0.3f, 1.0f }, { -0.6f, 0.03f, 0.7f }, { -0.3f, 0.4f, 0.28f }, Night );
        light( 0.0f, 2.0f, 1.3f, "accent", 4.6f, 5.0f, 0.2f );
        light( -3.0f, 2.2f, 1.4f, "cold", 2.4f, 4.5f );
        light( 3.0f, 2.2f, 1.4f, "cold", 2.4f, 4.5f );
        for ( float x : { -3.4f, -1.7f, 0.0f, 1.7f, 3.4f } ) block( x, 0.25f, 0.55f );
        block( 0.0f, 1.2f, 0.4f );
    }
    else if ( name == "shrelay" )
    {
        // The relay centre: the great drum of relays, its ring of cores, the master switch Brask wants to throw.
        lathe( metal, Deep, 0.0f, 0.0f, 0.0f,
               { { 2.3f, 0.0f }, { 2.3f, 0.18f }, { 1.7f, 0.24f }, { 1.4f, 0.55f }, { 0.0f, 0.55f } }, 32 );
        cyl( metal, Panel, 0.0f, 0.55f, 0.0f, 0.85f, 2.4f, 32 );
        for ( int k = 0; k < 5; ++k )
        {
            arc( metal, Night, 0.0f, 0.85f + k * 0.45f, 0.0f, 0.9f, 0.0f, 2.0f * PI, 0.05f );
            for ( int i = 0; i < 16; ++i )
            {
                const float a = i * PI / 8.0f;
                glow( 0.87f * cosf( a ), 1.07f + k * 0.45f, 0.87f * sinf( a ), { 0.035f, 0.05f, 0.035f },
                      ( i + k * 3 + (int)v ) % 9 ? Screen2 : Alert );
            }
        }
        ball( metal, Steel, 0.0f, 3.0f, 0.0f, { 0.8f, 0.34f, 0.8f } );
        for ( int i = 0; i < 6; ++i )
        {
            const float a = i * PI / 3.0f + 0.3f;
            unit( 1.85f * cosf( a ), 0.45f, 1.85f * sinf( a ), true );
            pipe( cloth, Night,
                  { { 1.85f * cosf( a ), 0.45f, 1.85f * sinf( a ) },
                    { 1.3f * cosf( a ), 1.3f, 1.3f * sinf( a ) },
                    { 0.85f * cosf( a ), 1.5f, 0.85f * sinf( a ) } },
                  0.05f );
        }
        for ( float x : { -3.3f, 3.3f } )
        {
            soft( metal, Red2, place( x, 0.55f, 0.6f ), 0.35f, 0.55f, 0.3f, 0.07f );
            rod( metal, Steel, x, 1.35f, 0.6f, 0.04f, 0.45f, 10 );
            box( m_kit.m_hazard, WHITE, place( x, 1.12f, 0.6f ), 0.3f, 0.012f, 0.26f );
            block( x, 0.6f, 0.55f );
        }
        light( 0.0f, 3.4f, 2.2f, "accent", 6.0f, 8.0f );
        light( -3.3f, 2.0f, 1.4f, "red", 3.0f, 4.5f );
        light( 3.3f, 2.0f, 1.4f, "red", 3.0f, 4.5f );
        block( 0.0f, 0.0f, 2.3f );
    }
    else if ( name == "shfill" )
    {
        if ( v == 0 )
        {
            // Tool rolls and a box of spanners.
            soft( metal, Red2, place( -0.35f, 0.22f, 0.35f ), 0.42f, 0.2f, 0.22f, 0.03f );
            soft( metal, Night, place( -0.35f, 0.45f, 0.35f ), 0.3f, 0.02f, 0.04f, 0.01f );
            soft( cloth, Green2, place( 0.5f, 0.05f, 0.45f, 0.2f ), 0.4f, 0.03f, 0.3f, 0.02f );
            for ( int i = 0; i < 6; ++i )
                box( metal, Steel, place( 0.2f + i * 0.12f, 0.1f, 0.45f, 0.2f ), 0.025f, 0.012f, 0.22f );
        }
        else if ( v == 1 )
        {
            // Spare core boxes stacked, each with its tag.
            for ( int i = 0; i < 5; ++i )
            {
                const float x = -0.55f + ( i % 3 ) * 0.55f, y = 0.2f + ( i / 3 ) * 0.4f;
                soft( metal, Panel, place( x, y, 0.3f ), 0.25f, 0.19f, 0.22f, 0.03f );
                box( cloth, Chalk, place( x, y, 0.53f ), 0.12f, 0.07f, 0.004f );
            }
        }
        else if ( v == 2 )
        {
            // Gas bottles chained to the wall.
            for ( int i = 0; i < 4; ++i )
            {
                const float x = -0.6f + i * 0.4f;
                cyl( metal, i % 2 ? Blue2 : Green2, x, 0.0f, 0.3f, 0.17f, 1.3f, 14 );
                ball( metal, Steel, x, 1.34f, 0.3f, { 0.1f, 0.09f, 0.1f } );
            }
            box( metal, Night, place( 0.0f, 0.95f, 0.49f ), 0.85f, 0.015f, 0.012f );
        }
        else if ( v == 3 )
        {
            // A cable drum and coils.
            for ( float z : { 0.2f, 0.65f } ) drum( metal, Amber2, -0.2f, 0.45f, z, 0.45f, 0.06f, 0.0f, 22 );
            drum( metal, Night, -0.2f, 0.45f, 0.42f, 0.26f, 0.4f, 0.0f, 16 );
            for ( int i = 0; i < 3; ++i )
                arc( cloth, Night, 0.55f, 0.04f + i * 0.06f, 0.4f, 0.3f, 0.0f, 2.0f * PI, 0.035f );
        }
        else if ( v == 4 )
        {
            // Overalls and helmets on pegs.
            box( metal, Night, place( 0.0f, 1.6f, 0.06f ), 0.85f, 0.04f, 0.03f );
            for ( int i = 0; i < 3; ++i )
            {
                const float x = -0.55f + i * 0.55f;
                soft( cloth, i == 1 ? Amber2 : Blue2, place( x, 1.05f, 0.18f ), 0.2f, 0.48f, 0.08f, 0.06f );
                ball( enamel, Chalk, x, 1.75f, 0.2f, { 0.17f, 0.13f, 0.17f } );
            }
        }
        else if ( v == 5 )
        {
            // A trolley with paper printouts and a coffee machine.
            soft( metal, Panel, place( 0.0f, 0.75f, 0.35f ), 0.6f, 0.03f, 0.3f, 0.015f );
            for ( float x : { -0.55f, 0.55f } ) box( metal, Night, place( x, 0.4f, 0.35f ), 0.03f, 0.35f, 0.26f );
            soft( metal, Red2, place( -0.25f, 1.02f, 0.3f ), 0.2f, 0.24f, 0.18f, 0.05f );
            glow( -0.25f, 1.08f, 0.49f, { 0.04f, 0.02f, 0.006f }, Warm );
            for ( int i = 0; i < 5; ++i )
                box( cloth, Chalk, place( 0.28f, 0.8f + i * 0.022f, 0.35f, 0.1f * i ), 0.2f, 0.008f, 0.15f );
        }
        else
        {
            // Fire bottles and a hose reel.
            for ( float x : { -0.5f, -0.2f } )
            {
                cyl( enamel, Red2, x, 0.0f, 0.3f, 0.12f, 0.65f, 14 );
                ball( metal, Night, x, 0.72f, 0.3f, { 0.06f, 0.07f, 0.06f } );
            }
            drum( metal, Red2, 0.4f, 0.9f, 0.14f, 0.36f, 0.12f, 0.0f, 20 );
            hoop( cloth, Night, 0.4f, 0.9f, 0.23f, 0.24f, 0.0f, 2.0f * PI, 0.05f );
        }
        block( 0.0f, 0.3f, 0.55f );
    }
    else
        return false;
    return true;
}

}   // namespace spaceopera
