/**
 * @file LevelKessel.cpp
 * @brief   What the rooms of Kessel are known by (sets/kessel.txt), the settlement on Odile as Corvin tells it: the
 *          skimmers' van, the house fronts with their numbers, the upturned boat by the tomatoes, the poster that sells
 *          what nobody can pay, the supper left, the loading frame, the device with the chairs it waits for, the door
 *          with the yellow boat, the bins with a bicycle frame behind them, the square's pump.
 * @details Built with a piece's frame (LevelPieces.h). It has rained since the first day: what stands out of doors has
 *          a puddle and a wet shine.
 * @author  Rene Weller
 */
#include "LevelPieces.h"

namespace spaceopera
{

bool Level::PieceFrame::kessel( const std::string &name, unsigned v )
{
    const Color   Plank = { 128, 100, 76, 255 }, Wet = { 46, 62, 80, 255 }, Slate = { 70, 78, 92, 255 },
                  Whitewash = { 182, 186, 190, 255 }, Teal = { 62, 116, 120, 255 }, Ochre = { 196, 150, 70, 255 },
                  Brick = { 150, 76, 60, 255 }, Coat = { 236, 190, 34, 255 }, Linen = { 214, 212, 200, 255 },
                  Leaf = { 74, 128, 66, 255 }, Tomato = { 206, 54, 40, 255 }, Night = { 30, 34, 44, 255 },
                  Rust = { 124, 84, 62, 255 }, Skin = { 216, 168, 136, 255 };
    const Vector4 Window = { 5.0f, 3.2f, 1.3f, 0.0f }, Pale = { 0.9f, 1.6f, 2.6f, 0.0f },
                  Hum = { 1.0f, 3.6f, 4.6f, 0.0f }, Alert = { 5.0f, 0.5f, 0.2f, 0.0f };
    MeshBuilder  &metal = m_kit.m_metal, &enamel = m_kit.m_enamel, &cloth = m_kit.m_cloth, &rock = m_kit.m_rock;
    m_painted = true;

    // Rain stands where it falls.
    auto puddle = [&]( float x, float z, float hx, float hz )
    {
        soft( enamel, Wet, place( x, 0.012f, z ), hx, 0.01f, hz, 0.008f );
        for ( int i = 0; i < 7; ++i )
            glow( x + ( rnd( 600 + i ) - 0.5f ) * 1.5f * hx, 0.028f, z + ( rnd( 640 + i ) - 0.5f ) * 1.5f * hz,
                  { 0.07f, 0.003f, 0.01f }, Pale );
    };
    // A house's door with its frame, step, lamp and number plate.
    auto door = [&]( float x, float z, Color k, const std::string &plate, bool lit )
    {
        soft( enamel, Night, place( x, 1.08f, z ), 0.5f, 1.08f, 0.05f, 0.02f );
        soft( enamel, k, place( x, 1.05f, z + 0.07f ), 0.42f, 1.0f, 0.04f, 0.03f );
        for ( float y : { 0.6f, 1.45f } ) box( enamel, Night, place( x, y, z + 0.12f ), 0.3f, 0.012f, 0.006f );
        ball( metal, Steel, x + 0.28f, 1.0f, z + 0.15f, { 0.045f, 0.045f, 0.045f } );
        soft( metal, Iron, place( x, 0.08f, z + 0.35f ), 0.62f, 0.08f, 0.28f, 0.03f );
        show( plate, place( x, 2.45f, z + 0.1f ), 0.0f, 0.34f, 0.2f, 0.02f, false );
        glow( x + 0.66f, 1.95f, z + 0.12f, { 0.07f, 0.1f, 0.05f }, lit ? Window : Pale );
    };
    // A window with a cross frame, its shutters and sill.
    auto window = [&]( float x, float y, float z, bool lit )
    {
        box( enamel, Night, place( x, y, z ), 0.42f, 0.36f, 0.03f );
        if ( lit ) glow( x, y, z + 0.035f, { 0.36f, 0.3f, 0.008f }, Window );
        box( enamel, Whitewash, place( x, y, z + 0.06f ), 0.02f, 0.36f, 0.01f );
        box( enamel, Whitewash, place( x, y, z + 0.06f ), 0.42f, 0.02f, 0.01f );
        soft( enamel, Whitewash, place( x, y - 0.42f, z + 0.1f ), 0.52f, 0.035f, 0.12f, 0.015f );
        for ( float s : { -0.55f, 0.55f } ) box( enamel, Teal, place( x + s, y, z + 0.02f ), 0.1f, 0.38f, 0.02f );
    };
    // A sloped roof edge of corrugated sheet.
    auto eaves = [&]( float x, float y, float z, float half, Color k )
    {
        box( metal, k, place( x, y, z, 0.0f, 0.42f ), half, 0.03f, 0.34f );
        for ( int i = 0; i < (int)( half * 4.0f ); ++i )
            box( metal, Rust, place( x - half + 0.2f + i * 0.5f, y + 0.035f, z, 0.0f, 0.42f ), 0.05f, 0.02f, 0.34f );
    };
    // A plain chair of boards, turned and maybe fallen.
    auto chair = [&]( float x, float z, float spin, bool fallen )
    {
        const Matrix m = place( x, fallen ? 0.22f : 0.0f, z, spin, fallen ? 1.45f : 0.0f );
        soft( enamel, Plank, by( m, 0.0f, 0.45f, 0.0f ), 0.22f, 0.03f, 0.22f, 0.012f );
        soft( enamel, Plank, by( m, 0.0f, 0.82f, -0.19f ), 0.22f, 0.22f, 0.025f, 0.012f );
        for ( float sx : { -0.18f, 0.18f } )
            for ( float sz : { -0.18f, 0.18f } ) box( enamel, Night, by( m, sx, 0.22f, sz ), 0.025f, 0.22f, 0.025f );
    };

    if ( name == "kvvan" )
    {
        // The skimmers' van: a box on six wheels, its side open on the racks of the devices, the lamp bar lit.
        puddle( 0.0f, 0.4f, 3.8f, 1.55f );
        soft( enamel, Color{ 62, 70, 86, 255 }, place( -0.4f, 1.25f, -0.2f ), 2.3f, 0.82f, 0.9f, 0.2f );
        soft( enamel, Color{ 62, 70, 86, 255 }, place( 2.5f, 0.98f, -0.2f ), 0.75f, 0.58f, 0.88f, 0.24f );
        soft( enamel, Wet, place( 2.8f, 1.28f, 0.66f ), 0.36f, 0.22f, 0.05f, 0.03f );
        glow( 3.27f, 0.82f, 0.28f, { 0.012f, 0.08f, 0.14f }, Window );
        glow( 3.27f, 0.82f, -0.68f, { 0.012f, 0.08f, 0.14f }, Window );
        for ( float x : { -2.0f, -0.6f, 2.4f } )
            for ( float z : { -1.16f, 0.74f } )
            {
                drum( metal, Black, x, 0.42f, z, 0.42f, 0.24f, 0.0f, 20 );
                drum( metal, Steel, x, 0.42f, z + ( z > 0 ? 0.13f : -0.13f ), 0.17f, 0.05f, 0.0f, 12 );
            }
        box( enamel, Night, place( -0.55f, 1.32f, 0.71f ), 1.55f, 0.62f, 0.012f );
        for ( int k = 0; k < 2; ++k )
        {
            box( metal, Steel, place( -0.55f, 0.92f + k * 0.55f, 0.84f ), 1.55f, 0.025f, 0.14f );
            for ( int i = 0; i < 6; ++i )
            {
                const float x = -1.82f + i * 0.5f;
                soft( enamel, i % 2 ? Teal : Slate, place( x, 1.1f + k * 0.55f, 0.86f ), 0.17f, 0.16f, 0.11f, 0.04f );
                glow( x, 1.12f + k * 0.55f, 0.98f, { 0.035f, 0.035f, 0.008f }, ( i + k + (int)v ) % 5 ? Hum : Alert );
            }
        }
        box( enamel, Color{ 62, 70, 86, 255 }, place( -0.55f, 2.3f, 1.15f, 0.0f, -0.35f ), 1.62f, 0.03f, 0.45f );
        for ( int i = 0; i < 5; ++i )
            glow( -1.6f + i * 0.5f, 2.14f, -0.2f, { 0.14f, 0.05f, 0.14f }, i % 2 ? Alert : Window );
        show( "kessel_van", place( 1.55f, 1.35f, 0.74f ), 0.0f, 0.46f, 0.24f, 0.012f, false );
        light( -0.5f, 1.8f, 1.8f, "cold", 4.0f, 6.0f );
        light( 3.4f, 1.0f, 0.3f, "amber", 2.6f, 4.0f );
        for ( float x : { -2.2f, -0.9f, 0.4f, 1.7f, 2.8f } ) block( x, -0.2f, 1.0f );
    }
    else if ( name == "kvfronts" )
    {
        // Three house fronts with their numbers: thirty-one lit, thirty-two dark, thirty-three with a small drawing.
        for ( int i = 0; i < 3; ++i )
        {
            const float x = -2.9f + i * 2.9f;
            const Color wall = i == 0 ? Whitewash : i == 1 ? Color{ 150, 160, 176, 255 } : Color{ 178, 162, 134, 255 };
            soft( enamel, wall, place( x, 1.35f, 0.04f ), 1.38f, 1.35f, 0.05f, 0.02f );
            door( x - 0.55f, 0.1f, i == 1 ? Slate : i == 2 ? Teal : Brick, "haus" + std::to_string( 31 + i ), i != 1 );
            window( x + 0.62f, 1.55f, 0.1f, i != 1 );
            eaves( x, 2.92f, 0.3f, 1.42f, i % 2 ? Slate : Brick );
            pipe( metal, Iron,
                  { { x + 1.42f, 2.85f, 0.14f }, { x + 1.42f, 0.35f, 0.14f }, { x + 1.42f, 0.15f, 0.45f } }, 0.06f );
            if ( i != 1 )
            {
                cyl( metal, Rust, x + 0.95f, 0.0f, 0.45f, 0.26f, 0.72f, 16 );
                hoop( metal, Iron, x + 0.95f, 0.36f, 0.45f, 0.27f, 0.0f, 2.0f * PI, 0.02f );
                puddle( x + 0.95f, 0.85f, 0.3f, 0.22f );
            }
            soft( enamel, Plank, place( x + 0.62f, 1.05f, 0.28f ), 0.4f, 0.07f, 0.09f, 0.02f );
            for ( int k = 0; k < 4; ++k )
                ball( enamel, k % 2 ? Tomato : Leaf, x + 0.38f + k * 0.16f, 1.18f, 0.28f, { 0.08f, 0.07f, 0.08f }, 0.4f,
                      6 );
        }
        puddle( 0.0f, 1.25f, 4.0f, 0.5f );
        light( -2.9f, 2.2f, 1.2f, "amber", 3.0f, 4.5f );
        light( 2.9f, 2.2f, 1.2f, "amber", 2.6f, 4.5f );
        light( 0.0f, 3.0f, 2.0f, "cold", 3.2f, 6.0f );
        for ( float x : { -3.6f, -2.4f, -1.2f, 0.0f, 1.2f, 2.4f, 3.6f } ) block( x, 0.2f, 0.62f );
    }
    else if ( name == "kvboat" )
    {
        // The boat upturned beside the tomatoes: the key lies under it, as the note says.
        puddle( 0.0f, 0.0f, 3.4f, 1.6f );
        const Matrix hull = place( -1.4f, 0.34f, 0.0f, 0.3f, 0.06f );
        soft( enamel, Coat, hull, 1.55f, 0.3f, 0.62f, 0.26f );
        soft( enamel, Coat, by( hull, 0.1f, 0.24f, 0.0f ), 1.2f, 0.18f, 0.36f, 0.17f );
        box( enamel, Plank, by( hull, 0.0f, 0.44f, 0.0f ), 1.3f, 0.03f, 0.05f );
        soft( enamel, Coat, by( hull, 1.55f, 0.04f, 0.0f, -0.2f ), 0.34f, 0.2f, 0.32f, 0.16f );
        for ( float x : { -1.0f, 1.0f } ) box( enamel, Night, by( hull, x, -0.22f, 0.0f ), 0.08f, 0.14f, 0.66f );
        soft( metal, Ochre, place( -0.35f, 0.05f, 1.0f, 0.7f ), 0.14f, 0.012f, 0.03f, 0.008f );
        hoop( metal, Ochre, -0.52f, 0.06f, 1.0f, 0.06f, 0.0f, 2.0f * PI, 0.014f );
        for ( float z : { -0.65f, 0.65f } )
        {
            soft( enamel, Plank, place( 1.85f, 0.13f, z ), 1.3f, 0.13f, 0.4f, 0.03f );
            box( rock, Color{ 72, 56, 44, 255 }, place( 1.85f, 0.27f, z ), 1.22f, 0.02f, 0.33f );
            for ( int i = 0; i < 6; ++i )
            {
                const float x = 0.8f + i * 0.42f;
                cyl( metal, Iron, x, 0.25f, z, 0.018f, 0.95f, 6 );
                for ( int k = 0; k < 3; ++k )
                    ball( enamel, Leaf, x, 0.45f + k * 0.24f, z, { 0.19f - k * 0.03f, 0.14f, 0.19f - k * 0.03f }, 0.55f,
                          7 );
                for ( int k = 0; k < 3; ++k )
                    ball( enamel, Tomato, x + ( rnd( i * 3 + k ) - 0.5f ) * 0.3f, 0.45f + k * 0.2f, z + 0.17f,
                          { 0.06f, 0.06f, 0.06f } );
            }
            block( 1.0f, z, 0.55f );
            block( 2.0f, z, 0.55f );
            block( 2.8f, z, 0.5f );
        }
        cyl( metal, Teal, 0.4f, 0.0f, 1.3f, 0.17f, 0.3f, 14 );
        pipe( metal, Teal, { { 0.55f, 0.1f, 1.3f }, { 0.9f, 0.34f, 1.3f } }, 0.035f );
        // A lantern on its post over the beds.
        cyl( metal, Dark, -0.1f, 0.0f, -1.3f, 0.05f, 2.2f, 8 );
        glow( -0.1f, 2.28f, -1.3f, { 0.12f, 0.14f, 0.12f }, Window );
        light( -0.1f, 2.3f, -0.6f, "amber", 4.4f, 6.0f );
        light( 1.9f, 2.4f, 0.6f, "cold", 3.0f, 5.0f );
        block( -1.4f, 0.0f, 1.05f );
        block( -2.4f, -0.3f, 0.6f );
    }
    else if ( name == "kvposter" )
    {
        // The poster: security for everyone, four thousand a month. The booth that sells it, locked.
        for ( float x : { -2.5f, 0.3f } ) cyl( metal, Iron, x, 0.0f, 0.3f, 0.09f, 1.5f, 10 );
        soft( metal, Night, place( -1.1f, 2.3f, 0.3f ), 1.9f, 1.12f, 0.09f, 0.04f );
        show( "kessel_werbung", place( -1.1f, 2.3f, 0.3f ), 0.0f, 1.78f, 1.02f, 0.1f, false );
        for ( float x : { -2.3f, -1.1f, 0.1f } )
        {
            pipe( metal, Dark, { { x, 3.45f, 0.3f }, { x, 3.6f, 0.75f } }, 0.02f );
            glow( x, 3.58f, 0.75f, { 0.14f, 0.03f, 0.06f }, Window );
        }
        soft( enamel, Teal, place( 2.5f, 1.05f, 0.45f ), 0.85f, 1.05f, 0.55f, 0.12f );
        box( enamel, Night, place( 2.5f, 1.45f, 1.01f ), 0.6f, 0.34f, 0.012f );
        glow( 2.5f, 1.45f, 1.02f, { 0.54f, 0.3f, 0.006f }, Vector4{ 0.3f, 0.9f, 1.3f, 0.0f } );
        for ( int i = 0; i < 4; ++i )
            box( metal, Steel, place( 2.05f + i * 0.3f, 1.45f, 1.06f ), 0.012f, 0.34f, 0.012f );
        soft( enamel, Coat, place( 2.5f, 2.3f, 0.6f, 0.0f, 0.25f ), 1.05f, 0.05f, 0.7f, 0.03f );
        for ( int i = 0; i < 18; ++i )
            box( cloth, i % 3 ? Linen : Color{ 140, 190, 214, 255 },
                 place( -3.1f + 0.34f * i + ( rnd( i ) - 0.5f ) * 0.3f, 0.015f, 0.75f + 0.8f * rnd( i + 20 ),
                        rnd( i + 40 ) * 3.0f ),
                 0.1f, 0.004f, 0.14f );
        puddle( -0.3f, 1.2f, 3.6f, 0.55f );
        light( -1.1f, 3.2f, 1.6f, "amber", 4.4f, 6.0f );
        light( 2.5f, 1.7f, 1.6f, "cold", 3.0f, 4.0f );
        block( -2.5f, 0.3f, 0.3f );
        block( 0.3f, 0.3f, 0.3f );
        block( 2.5f, 0.45f, 0.9f );
    }
    else if ( name == "kvtable" )
    {
        // A supper left in the middle: the family's table, the stove behind, the shelf, two cases packed by the door.
        const Color stripes[2] = { Color{ 62, 116, 150, 255 }, Linen };
        soft( enamel, Plank, place( 0.0f, 0.76f, 0.0f ), 1.3f, 0.045f, 0.72f, 0.025f );
        for ( int i = 0; i < 6; ++i )
            box( cloth, stripes[i % 2], place( -0.62f + i * 0.25f, 0.81f, 0.0f ), 0.125f, 0.006f, 0.55f );
        for ( float x : { -1.15f, 1.15f } )
            for ( float z : { -0.6f, 0.6f } ) box( enamel, Plank, place( x, 0.38f, z ), 0.06f, 0.38f, 0.06f );
        cyl( metal, Steel, 0.0f, 0.81f, 0.0f, 0.22f, 0.22f, 18 );
        for ( float x : { -0.8f, -0.3f, 0.45f, 0.9f } )
        {
            const float z = x < 0.0f ? 0.34f : -0.34f;
            cyl( enamel, Whitewash, x, 0.82f, z, 0.14f, 0.03f, 16 );
            cyl( enamel, Teal, x + 0.2f, 0.82f, z, 0.05f, 0.12f, 10 );
        }
        for ( int i = 0; i < 4; ++i )
            chair( i % 2 ? 0.6f : -0.6f, i < 2 ? 1.1f : -1.1f, i < 2 ? PI : 0.0f, i == (int)( v % 4 ) );
        // The stove with its glowing door and pipe, the dresser with its crockery.
        soft( metal, Dark, place( -2.6f, 0.55f, -0.6f ), 0.55f, 0.55f, 0.42f, 0.07f );
        glow( -2.6f, 0.42f, -0.17f, { 0.2f, 0.13f, 0.012f }, Vector4{ 6.0f, 2.2f, 0.5f, 0.0f } );
        pipe( metal, Iron, { { -2.6f, 1.1f, -0.7f }, { -2.6f, 2.8f, -0.7f } }, 0.1f );
        cyl( metal, Rust, -2.75f, 1.12f, -0.45f, 0.18f, 0.16f, 14 );
        soft( enamel, Teal, place( 2.55f, 0.95f, -0.8f ), 0.75f, 0.95f, 0.26f, 0.04f );
        for ( float y : { 1.0f, 1.45f } )
        {
            box( enamel, Night, place( 2.55f, y, -0.52f ), 0.65f, 0.14f, 0.01f );
            for ( int i = 0; i < 5; ++i )
                cyl( enamel, i % 2 ? Whitewash : Coat, 2.1f + i * 0.22f, y - 0.13f, -0.45f, 0.08f, 0.16f, 10 );
        }
        for ( int i = 0; i < 2; ++i )
        {
            const float x = 2.3f + i * 0.45f, z = 0.6f + i * 0.25f;
            soft( enamel, i ? Brick : Ochre, place( x, 0.24f, z, 0.2f * i ), 0.17f, 0.24f, 0.34f, 0.06f );
            hoop( metal, Iron, x, 0.5f, z, 0.09f, 0.0f, PI, 0.018f );
        }
        lathe( enamel, Coat, 0.0f, 2.0f, 0.0f,
               { { 0.42f, 0.0f }, { 0.34f, 0.12f }, { 0.08f, 0.28f }, { 0.03f, 0.32f } } );
        glow( 0.0f, 2.0f, 0.0f, { 0.2f, 0.02f, 0.2f }, Window );
        pipe( cloth, Night, { { 0.0f, 2.32f, 0.0f }, { 0.0f, 3.0f, 0.0f } }, 0.012f );
        light( 0.0f, 1.85f, 0.0f, "amber", 4.6f, 4.5f );
        light( -2.4f, 1.0f, 0.5f, "red", 1.6f, 3.0f );
        block( 0.0f, 0.0f, 1.0f );
        block( -2.6f, -0.6f, 0.65f );
        block( 2.55f, -0.7f, 0.75f );
    }
    else if ( name == "kvcrane" )
    {
        // "The crane": Dreier's lifting frame with its slings, stretchers on a rack under it, warning lamps.
        puddle( 0.0f, 0.0f, 3.8f, 1.8f );
        for ( float x : { -3.1f, 3.1f } )
            for ( float z : { -1.2f, 1.2f } )
            {
                truss( metal, Ochre, { x, 0.3f, z }, { x, 3.5f, z * 0.6f }, 0.14f, 0.03f );
                drum( metal, Black, x, 0.3f, z, 0.3f, 0.2f, 0.0f, 16 );
                block( x, z, 0.55f );
            }
        truss( metal, Ochre, { -3.3f, 3.55f, 0.0f }, { 3.3f, 3.55f, 0.0f }, 0.22f, 0.045f );
        soft( enamel, Slate, place( 0.4f, 3.25f, 0.0f ), 0.5f, 0.22f, 0.45f, 0.08f );
        for ( float x : { -0.05f, 0.85f } )
        {
            pipe( metal, Dark, { { x, 3.1f, 0.0f }, { x, 1.7f, 0.0f } }, 0.02f );
            hoop( metal, Steel, x, 1.56f, 0.0f, 0.14f, PI, 2.0f * PI, 0.03f );
        }
        soft( cloth, Teal, place( 0.4f, 1.3f, 0.0f ), 0.72f, 0.06f, 0.34f, 0.05f );
        for ( float x0 : { -1.75f, 2.0f } )
        {
            for ( int k = 0; k < 3; ++k )
            {
                const float y = 0.35f + k * 0.42f;
                soft( cloth, Linen, place( x0, y, 0.0f ), 0.8f, 0.04f, 0.34f, 0.03f );
                for ( float s : { -0.38f, 0.38f } ) rod( metal, Steel, x0, y, s, 0.025f, 1.9f, 8 );
                if ( k < 2 ) soft( cloth, Slate, place( x0, y + 0.12f, 0.0f ), 0.6f, 0.09f, 0.24f, 0.08f );
            }
            for ( float x : { x0 - 0.85f, x0 + 0.85f } )
                box( metal, Iron, place( x, 0.65f, 0.0f ), 0.04f, 0.65f, 0.4f );
            block( x0, 0.0f, 0.95f );
        }
        glow( -3.1f, 3.75f, 0.0f, { 0.08f, 0.08f, 0.08f }, Alert );
        glow( 3.1f, 3.75f, 0.0f, { 0.08f, 0.08f, 0.08f }, Alert );
        light( 0.4f, 2.8f, 0.8f, "cold", 5.0f, 6.5f );
        light( -1.8f, 1.6f, 1.4f, "amber", 2.6f, 4.0f );
        light( 2.0f, 1.6f, 1.4f, "amber", 2.6f, 4.0f );
    }
    else if ( name == "kvdevice" )
    {
        // The device on its cart, a ring of coils; three chairs wait for it, the band over the nearest. It hums.
        puddle( 0.0f, 0.3f, 3.6f, 1.4f );
        soft( metal, Dark, place( -2.0f, 0.5f, 0.0f ), 0.75f, 0.32f, 0.55f, 0.08f );
        for ( float x : { -2.55f, -1.45f } )
            for ( float z : { -0.58f, 0.58f } ) drum( metal, Black, x, 0.18f, z, 0.18f, 0.1f, 0.0f, 14 );
        cyl( enamel, Teal, -2.0f, 0.82f, 0.0f, 0.42f, 0.95f, 24 );
        for ( int k = 0; k < 5; ++k )
        {
            arc( metal, Ochre, -2.0f, 0.92f + k * 0.18f, 0.0f, 0.47f, 0.0f, 2.0f * PI, 0.035f );
            glow( -2.0f, 1.01f + k * 0.18f, 0.44f, { 0.12f, 0.012f, 0.012f }, Hum );
        }
        ball( metal, Steel, -2.0f, 1.96f, 0.0f, { 0.28f, 0.22f, 0.28f } );
        glow( -2.0f, 2.22f, 0.0f, { 0.09f, 0.09f, 0.09f }, Hum );
        for ( int i = 0; i < 3; ++i )
        {
            const float x = -0.3f + i * 1.4f;
            soft( metal, Iron, place( x, 0.45f, 0.1f ), 0.34f, 0.07f, 0.34f, 0.03f );
            soft( metal, Iron, place( x + 0.3f, 1.0f, 0.1f ), 0.06f, 0.56f, 0.3f, 0.03f );
            for ( float z : { -0.16f, 0.36f } )
            {
                box( metal, Iron, place( x - 0.15f, 0.22f, z ), 0.04f, 0.22f, 0.04f );
                box( metal, Steel, place( x, 0.7f, z + ( z > 0 ? 0.08f : -0.08f ) ), 0.3f, 0.03f, 0.04f );
            }
            arc( enamel, Night, x + 0.12f, 1.72f, 0.1f, 0.24f, 0.0f, 2.0f * PI, 0.055f );
            glow( x - 0.1f, 1.72f, 0.1f, { 0.015f, 0.03f, 0.08f }, i == 0 ? Alert : Hum );
            pipe( cloth, Night,
                  { { -2.0f, 2.05f, 0.0f }, { -1.0f + i * 0.5f, 2.5f, -0.3f }, { x + 0.12f, 1.78f, 0.1f } }, 0.028f );
            block( x, 0.1f, 0.55f );
        }
        pipe( cloth, Night, { { -2.3f, 0.45f, 0.5f }, { -3.0f, 0.04f, 0.9f }, { -3.5f, 0.04f, 0.3f } }, 0.035f );
        light( -2.0f, 2.2f, 0.9f, "cold", 4.6f, 5.0f, 0.3f );
        light( 1.1f, 2.4f, 1.1f, "red", 3.0f, 5.0f );
        block( -2.0f, 0.0f, 0.85f );
    }
    else if ( name == "kvdoor33" )
    {
        // Number thirty-three: the house front with its door, on it the child's drawing of a yellow boat.
        soft( enamel, Color{ 178, 162, 134, 255 }, place( 0.0f, 1.5f, 0.04f ), 2.8f, 1.5f, 0.05f, 0.02f );
        door( -0.35f, 0.1f, Teal, "haus33", true );
        show( "kessel_boot", place( -0.35f, 1.55f, 0.22f ), 0.0f, 0.36f, 0.3f, 0.02f, false );
        window( 1.55f, 1.55f, 0.1f, true );
        window( -1.9f, 1.55f, 0.1f, false );
        eaves( 0.0f, 3.2f, 0.34f, 2.9f, Brick );
        for ( float x : { -0.85f, -0.66f } ) soft( enamel, Coat, place( x, 0.26f, 0.45f ), 0.07f, 0.1f, 0.1f, 0.035f );
        for ( float x : { -2.3f, 2.3f } )
        {
            soft( enamel, Plank, place( x, 0.2f, 0.5f ), 0.4f, 0.2f, 0.28f, 0.03f );
            for ( int k = 0; k < 3; ++k )
                ball( enamel, k % 2 ? Tomato : Leaf, x - 0.2f + k * 0.2f, 0.5f, 0.5f, { 0.16f, 0.14f, 0.16f }, 0.5f,
                      7 );
        }
        puddle( 0.45f, 1.1f, 1.5f, 0.48f );
        soft( metal, Coat, place( 0.6f, 0.09f, 1.1f, 0.5f ), 0.2f, 0.06f, 0.09f, 0.04f );
        box( cloth, Linen, place( 0.6f, 0.26f, 1.1f, 0.5f ), 0.01f, 0.13f, 0.07f );
        light( -0.35f, 2.3f, 1.3f, "amber", 4.2f, 5.0f );
        light( 1.6f, 1.6f, 1.2f, "amber", 2.4f, 3.5f );
        for ( float x : { -2.3f, -1.1f, 0.0f, 1.1f, 2.3f } ) block( x, 0.2f, 0.62f );
    }
    else if ( name == "kvbins" )
    {
        // Refuse bins and sacks along the wall; a bicycle frame held out from behind them, something yellow trembles.
        for ( int i = 0; i < 4; ++i )
        {
            const float x = -2.85f + i * 1.15f;
            const Color k = i % 2 ? Teal : Slate;
            soft( metal, k, place( x, 0.55f, 0.45f, ( rnd( i ) - 0.5f ) * 0.25f ), 0.48f, 0.55f, 0.38f, 0.07f );
            soft( metal, Dark, place( x, 1.18f, i == 2 ? 0.25f : 0.45f, 0.0f, i == 2 ? -0.65f : 0.0f ), 0.52f, 0.05f,
                  0.42f, 0.025f );
            for ( float s : { -0.3f, 0.3f } ) drum( metal, Black, x + s, 0.1f, 0.84f, 0.1f, 0.08f, 0.0f, 10 );
            block( x, 0.45f, 0.62f );
        }
        for ( int i = 0; i < 4; ++i )
            ball( cloth, i % 2 ? Night : Color{ 80, 90, 80, 255 }, 0.9f + 0.2f * i, 0.24f + 0.18f * ( i == 2 ),
                  0.7f - 0.12f * i, { 0.34f, 0.27f, 0.3f }, 0.3f, 8 );
        soft( cloth, Coat, place( 2.55f, 0.4f, 0.55f ), 0.22f, 0.34f, 0.18f, 0.12f );
        ball( cloth, Coat, 2.55f, 0.92f, 0.55f, { 0.2f, 0.2f, 0.2f }, 0.05f, 10 );
        ball( enamel, Skin, 2.55f, 0.9f, 0.72f, { 0.11f, 0.12f, 0.06f } );
        for ( float x : { 2.35f, 2.75f } ) soft( enamel, Coat, place( x, 0.1f, 0.62f ), 0.09f, 0.1f, 0.14f, 0.04f );
        const std::vector<std::vector<Vector3>> bike = {
            { { 2.05f, 0.4f, 1.1f }, { 2.55f, 0.95f, 1.05f }, { 3.1f, 0.5f, 1.0f } },
            { { 2.05f, 0.4f, 1.1f }, { 2.6f, 0.35f, 1.08f }, { 3.1f, 0.5f, 1.0f } },
            { { 2.55f, 0.95f, 1.05f }, { 2.6f, 0.35f, 1.08f } },
            { { 3.1f, 0.5f, 1.0f }, { 3.0f, 1.12f, 1.0f }, { 3.22f, 1.16f, 1.0f } }
        };
        for ( const auto &p : bike ) pipe( metal, Brick, p, 0.04f );
        box( metal, Black, place( 2.55f, 1.01f, 1.05f ), 0.14f, 0.025f, 0.05f );
        eaves( 0.0f, 2.55f, 0.35f, 3.3f, Slate );
        puddle( 0.2f, 1.3f, 3.2f, 0.45f );
        light( 2.5f, 2.0f, 1.4f, "amber", 4.0f, 4.5f );
        light( -1.8f, 2.3f, 1.3f, "cold", 2.8f, 5.0f );
        block( 2.55f, 0.7f, 0.55f );
    }
    else if ( name == "kvpump" )
    {
        // The square of Kessel: the pump on its stone ring, the trough, buckets, lamp posts with lit heads.
        puddle( 0.0f, 0.2f, 3.4f, 2.4f );
        lathe( rock, Color{ 134, 136, 142, 255 }, 0.0f, 0.0f, 0.0f,
               { { 1.5f, 0.0f }, { 1.5f, 0.42f }, { 1.28f, 0.42f }, { 1.22f, 0.1f }, { 0.0f, 0.1f } } );
        cyl( enamel, Wet, 0.0f, 0.1f, 0.0f, 1.22f, 0.2f, 28 );
        for ( int i = 0; i < 8; ++i )
            glow( 0.9f * cosf( i * 0.8f ), 0.31f, 0.9f * sinf( i * 0.8f ), { 0.1f, 0.004f, 0.012f }, Pale );
        cyl( metal, Teal, 0.0f, 0.1f, 0.0f, 0.18f, 1.55f, 14 );
        ball( metal, Teal, 0.0f, 1.72f, 0.0f, { 0.26f, 0.22f, 0.26f } );
        pipe( metal, Teal, { { 0.0f, 1.42f, 0.0f }, { 0.0f, 1.45f, 0.55f }, { 0.0f, 1.25f, 0.65f } }, 0.07f );
        pipe( metal, Iron, { { 0.0f, 1.7f, 0.0f }, { -0.55f, 2.05f, -0.1f }, { -0.95f, 1.75f, -0.15f } }, 0.045f );
        for ( int i = 0; i < 3; ++i )
            cyl( metal, Rust, 2.05f + 0.1f * ( i % 2 ), 0.0f, -0.8f + i * 0.55f, 0.2f, 0.36f, 14 );
        for ( float x : { -2.8f, 2.8f } )
        {
            cyl( metal, Dark, x, 0.0f, -1.6f, 0.07f, 3.0f, 10 );
            soft( metal, Dark, place( x, 3.05f, -1.6f ), 0.28f, 0.05f, 0.28f, 0.03f );
            glow( x, 2.92f, -1.6f, { 0.16f, 0.09f, 0.16f }, Window );
            light( x, 2.8f, -1.2f, "amber", 4.6f, 7.0f );
            block( x, -1.6f, 0.3f );
        }
        block( 0.0f, 0.0f, 1.55f );
    }
    else if ( name == "kvfill" )
    {
        if ( v == 0 )
        {
            // The crew's own crates of sealed cores, stencilled, each with its lamp.
            for ( int i = 0; i < 3; ++i )
            {
                const float x = -0.55f + i * 0.55f;
                soft( metal, Color{ 62, 70, 86, 255 },
                      place( x, 0.22f + ( i == 1 ? 0.45f : 0.0f ), i == 1 ? 0.05f : 0.25f ), 0.26f, 0.22f, 0.26f,
                      0.03f );
                glow( x, 0.3f + ( i == 1 ? 0.45f : 0.0f ), i == 1 ? 0.32f : 0.52f, { 0.06f, 0.02f, 0.008f }, Hum );
            }
        }
        else if ( v == 1 )
        {
            // Rain barrels under their spout.
            for ( float x : { -0.45f, 0.4f } )
            {
                cyl( metal, Rust, x, 0.0f, 0.35f, 0.34f, 0.85f, 18 );
                for ( float y : { 0.2f, 0.65f } ) arc( metal, Iron, x, y, 0.35f, 0.35f, 0.0f, 2.0f * PI, 0.02f );
                cyl( enamel, Wet, x, 0.83f, 0.35f, 0.3f, 0.03f, 18 );
            }
            pipe( metal, Iron, { { -0.45f, 2.2f, 0.05f }, { -0.45f, 1.3f, 0.3f } }, 0.05f );
            puddle( 0.0f, 0.85f, 0.7f, 0.3f );
        }
        else if ( v == 2 )
        {
            // Pots of herbs and a watering can on a step.
            soft( enamel, Plank, place( 0.0f, 0.2f, 0.35f ), 0.8f, 0.2f, 0.3f, 0.04f );
            for ( int i = 0; i < 4; ++i )
            {
                const float x = -0.55f + i * 0.37f;
                lathe( enamel, Brick, x, 0.4f, 0.35f, { { 0.0f, 0.0f }, { 0.1f, 0.01f }, { 0.14f, 0.17f } }, 12 );
                ball( enamel, Leaf, x, 0.68f, 0.35f, { 0.14f, 0.13f, 0.14f }, 0.6f, 7 );
            }
        }
        else if ( v == 3 )
        {
            // Washing that will never dry, on a line between two posts.
            for ( float x : { -0.9f, 0.9f } ) cyl( metal, Iron, x, 0.0f, 0.2f, 0.04f, 1.8f, 8 );
            pipe( cloth, Night, { { -0.9f, 1.75f, 0.2f }, { 0.0f, 1.6f, 0.2f }, { 0.9f, 1.75f, 0.2f } }, 0.012f );
            const Color k[3] = { Linen, Teal, Coat };
            for ( int i = 0; i < 3; ++i )
                soft( cloth, k[i], place( -0.55f + i * 0.55f, 1.25f, 0.2f ), 0.22f, 0.34f, 0.02f, 0.01f );
        }
        else if ( v == 4 )
        {
            // A handcart with its load under a tarp.
            soft( metal, Rust, place( 0.0f, 0.45f, 0.0f ), 0.7f, 0.16f, 0.42f, 0.05f );
            for ( float x : { -0.45f, 0.45f } )
                for ( float z : { -0.5f, 0.5f } ) drum( metal, Black, x, 0.28f, z, 0.28f, 0.07f, 0.0f, 16 );
            soft( cloth, Teal, place( -0.05f, 0.78f, 0.0f, 0.2f ), 0.58f, 0.2f, 0.36f, 0.18f );
            pipe( metal, Iron,
                  { { 0.7f, 0.45f, 0.3f }, { 1.05f, 0.75f, 0.3f }, { 1.05f, 0.75f, -0.3f }, { 0.7f, 0.45f, -0.3f } },
                  0.03f );
        }
        else if ( v == 5 )
        {
            // Firewood stacked under a sheet.
            for ( int r = 0; r < 3; ++r )
                for ( int i = 0; i < 6 - r; ++i )
                {
                    cloth.m_color = Plank;
                    metal.m_color = Plank;
                    drum( metal, ( i + r ) % 2 ? Plank : Color{ 158, 124, 88, 255 }, -0.55f + i * 0.22f + r * 0.11f,
                          0.11f + r * 0.19f, 0.3f, 0.11f, 0.5f, 0.0f, 10 );
                }
            soft( cloth, Slate, place( 0.0f, 0.74f, 0.3f, 0.0f, 0.2f ), 0.75f, 0.02f, 0.36f, 0.01f );
        }
        else
        {
            // Jars and tins on a cellar shelf.
            glow( 0.0f, 1.95f, 0.3f, { 0.12f, 0.08f, 0.12f }, Vector4{ 5.0f, 3.2f, 1.1f, 0.0f } );
            light( 0.0f, 1.8f, 0.9f, "amber", 3.0f, 4.5f );
            soft( metal, Dark, place( 0.0f, 0.9f, 0.14f ), 0.9f, 0.9f, 0.06f, 0.02f );
            const Color k[4] = { Tomato, Ochre, Leaf, Whitewash };
            for ( int r = 0; r < 3; ++r )
            {
                box( enamel, Plank, place( 0.0f, 0.3f + r * 0.55f, 0.32f ), 0.86f, 0.025f, 0.14f );
                for ( int i = 0; i < 6; ++i )
                    cyl( enamel, k[( i + r + (int)v ) % 4], -0.7f + i * 0.28f, 0.33f + r * 0.55f, 0.32f, 0.09f, 0.22f,
                         10 );
            }
        }
        block( 0.0f, 0.3f, 0.6f );
    }
    else
        return false;
    return true;
}

}   // namespace spaceopera
