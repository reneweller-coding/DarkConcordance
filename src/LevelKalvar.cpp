/**
 * @file LevelKalvar.cpp
 * @brief   What the rooms of Kalvar are known by (sets/kalvar.txt), the mining world of Dorra's tale: the barricade gun
 *          built from a drill head, the water tank by the wounded, the field desk with its report, the loudspeaker mast
 *          and its leaflets, the graves, the burnt clearance hauler, the ore conveyor under its headframe, the night
 *          shift's board, the charges, the station with its lit windows.
 * @details Built with a piece's frame (LevelPieces.h). Ochre rock and iron; nothing here is new, everything was
 *          something else before the rising.
 * @author  Rene Weller
 */
#include "LevelPieces.h"

namespace spaceopera
{

bool Level::PieceFrame::kalvar( const std::string &name, unsigned v )
{
    const Color   Ochre = { 184, 126, 70, 255 }, Umber = { 118, 82, 56, 255 }, Steel2 = { 128, 126, 122, 255 },
                  Yellow2 = { 214, 164, 48, 255 }, Brick2 = { 162, 62, 44, 255 }, Blue = { 74, 96, 116, 255 },
                  Canvas = { 164, 148, 112, 255 }, Paper = { 222, 214, 186, 255 }, Night = { 34, 30, 28, 255 },
                  Olive = { 100, 112, 78, 255 }, Stone = { 150, 128, 108, 255 };
    const Vector4 Lamp = { 5.2f, 3.0f, 1.0f, 0.0f }, Pale = { 1.2f, 2.6f, 3.8f, 0.0f },
                  Alert = { 5.0f, 0.5f, 0.2f, 0.0f }, Go = { 0.6f, 3.0f, 1.0f, 0.0f };
    MeshBuilder  &metal = m_kit.m_metal, &enamel = m_kit.m_enamel, &cloth = m_kit.m_cloth, &rock = m_kit.m_rock;
    m_painted = true;

    // Rocks and rubble about a point.
    auto rubble = [&]( float x, float z, float spread, int n )
    {
        for ( int i = 0; i < n; ++i )
        {
            const float s = 0.08f + 0.16f * rnd( 200 + i );
            ball( rock, i % 2 ? Stone : Umber, x + ( rnd( 230 + i ) - 0.5f ) * spread, s * 0.6f,
                  z + ( rnd( 260 + i ) - 0.5f ) * spread * 0.6f, { s * 1.2f, s * 0.8f, s }, 0.5f, 6 );
        }
    };
    // A hanging miner's lamp on a short post.
    auto lantern = [&]( float x, float z, float h, Vector4 c )
    {
        cyl( metal, Night, x, 0.0f, z, 0.04f, h, 8 );
        soft( metal, Night, place( x, h + 0.02f, z ), 0.16f, 0.03f, 0.16f, 0.015f );
        glow( x, h - 0.12f, z, { 0.09f, 0.11f, 0.09f }, c );
    };
    // Stacked sacks of fill: the barricade.
    auto sacks = [&]( float x0, float x1, float z, int rows )
    {
        for ( int r = 0; r < rows; ++r )
            for ( float x = x0 + 0.3f * ( r % 2 ); x <= x1; x += 0.62f )
                soft( cloth, r % 2 ? Canvas : Color{ 146, 126, 94, 255 }, place( x, 0.12f + r * 0.2f, z ), 0.3f, 0.11f,
                      0.19f, 0.09f );
    };

    if ( name == "klgun" )
    {
        // The barricade gun: a drill head's barrel on a cart axle behind its sacks, a shield of ore skip plate.
        sacks( -3.3f, 3.4f, 1.1f, 3 );
        for ( float x : { -3.0f, -1.8f, -0.6f, 0.6f, 1.8f, 3.0f } ) block( x, 1.1f, 0.5f );
        for ( float z : { -0.75f, 0.35f } )
        {
            drum( metal, Night, 0.0f, 0.55f, z, 0.55f, 0.16f, 0.0f, 22 );
            drum( metal, Ochre, 0.0f, 0.55f, z + ( z > 0 ? 0.09f : -0.09f ), 0.2f, 0.04f, 0.0f, 12 );
        }
        soft( metal, Umber, place( 0.0f, 0.95f, -0.2f ), 0.7f, 0.22f, 0.45f, 0.08f );
        metal.m_color = Steel2;
        metal.cylinder( lieZ( 0.0f, 1.28f, -0.5f ), 0.2f, 2.0f, 16 );
        for ( float z : { 0.4f, 0.9f } ) hoop( metal, Night, 0.0f, 1.28f, z, 0.23f, 0.0f, 2.0f * PI, 0.05f );
        lathe( metal, Yellow2, 0.0f, 1.28f, 1.55f, { { 0.3f, 0.0f }, { 0.22f, 0.03f }, { 0.0f, 0.04f } } );
        for ( int i = 0; i < 6; ++i )
        {
            const float a = i * PI / 3.0f;
            drum( metal, Night, 0.26f * cosf( a ), 1.28f + 0.26f * sinf( a ), 1.5f, 0.06f, 0.16f, 0.0f, 8 );
        }
        for ( float s : { -1.0f, 1.0f } )
        {
            const Matrix m = place( s * 1.05f, 1.35f, 0.35f, s * 0.2f );
            soft( metal, Ochre, m, 0.65f, 0.72f, 0.06f, 0.03f );
            box( metal, Yellow2, by( m, 0.0f, 0.55f, 0.07f ), 0.6f, 0.06f, 0.008f );
            for ( int i = 0; i < 4; ++i )
                drum( metal, Night, s * 1.05f - 0.4f + i * 0.27f, 0.85f, 0.45f, 0.035f, 0.04f, 0.0f, 8 );
        }
        for ( int i = 0; i < 4; ++i )
        {
            const float x = -2.5f + ( i % 2 ) * 0.7f, z = -0.9f + ( i / 2 ) * 0.55f;
            soft( metal, Olive, place( x, 0.18f + ( i == 3 ? 0.36f : 0.0f ), z ), 0.3f, 0.18f, 0.22f, 0.02f );
        }
        for ( int i = 0; i < 7; ++i ) cyl( metal, Yellow2, 1.9f + i * 0.14f, 0.0f, -0.55f, 0.05f, 0.42f, 8 );
        lantern( 2.9f, -0.7f, 1.8f, Lamp );
        lantern( -3.1f, -0.7f, 1.8f, Lamp );
        rubble( 0.0f, 1.55f, 6.0f, 14 );
        light( 0.0f, 2.6f, 0.8f, "amber", 4.4f, 6.0f );
        light( 2.9f, 1.7f, -0.3f, "amber", 2.4f, 4.0f );
        block( 0.0f, -0.2f, 1.1f );
        block( -2.2f, -0.6f, 0.75f );
    }
    else if ( name == "klwater" )
    {
        // Water for four days: the tank on its trestle with its gauge, three cots of the wounded before it.
        for ( float x : { -1.3f, 1.3f } )
            for ( float z : { -1.25f, -0.65f } ) box( metal, Night, place( x, 0.55f, z ), 0.06f, 0.55f, 0.06f );
        metal.m_color = Blue;
        metal.cylinder( lieX( -1.7f, 1.6f, -0.95f ), 0.6f, 3.4f, 24 );
        for ( float x : { -1.0f, 0.0f, 1.0f } ) arc( metal, Night, x, 1.6f, -0.95f, 0.0f, 0.0f, 0.1f, 0.01f );
        for ( float x : { -1.0f, 0.7f } )
        {
            metal.m_color = Steel2;
            metal.cylinder( lieX( x, 1.6f, -0.95f ), 0.62f, 0.08f, 24 );
        }
        cyl( enamel, Paper, 2.0f, 0.5f, -0.9f, 0.09f, 1.5f, 10 );
        cyl( enamel, Blue, 2.0f, 0.5f, -0.9f, 0.1f, 0.62f, 10 );
        glow( 2.0f, 1.14f, -0.8f, { 0.09f, 0.012f, 0.012f }, Alert );
        pipe( metal, Night, { { -0.4f, 1.0f, -0.55f }, { -0.4f, 0.72f, -0.3f } }, 0.04f );
        cyl( metal, Steel2, -0.4f, 0.4f, -0.25f, 0.14f, 0.24f, 12 );
        for ( int i = 0; i < 3; ++i )
        {
            const float x = -2.1f + i * 2.1f;
            soft( metal, Night, place( x, 0.38f, 0.55f ), 0.4f, 0.06f, 0.9f, 0.03f );
            soft( cloth, Canvas, place( x, 0.5f, 0.55f ), 0.37f, 0.07f, 0.86f, 0.05f );
            soft( cloth, i == 1 ? Brick2 : Olive, place( x, 0.62f, 0.75f ), 0.36f, 0.08f, 0.55f, 0.07f );
            soft( cloth, Paper, place( x, 0.62f, -0.15f ), 0.22f, 0.08f, 0.18f, 0.08f );
            ball( enamel, Color{ 204, 156, 122, 255 }, x, 0.76f, -0.12f, { 0.14f, 0.12f, 0.15f } );
            box( cloth, Paper, place( x, 0.82f, -0.14f ), 0.15f, 0.025f, 0.11f );
            block( x, 0.55f, 0.6f );
        }
        someone( cloth, Olive, Color{ 204, 156, 122, 255 }, 1.05f, 0.0f, 0.6f, -1.6f );
        lantern( -2.9f, -0.4f, 1.9f, Lamp );
        lantern( 2.9f, -0.4f, 1.9f, Lamp );
        light( 0.0f, 2.4f, 0.6f, "soft", 4.0f, 6.0f );
        light( 2.0f, 1.9f, -0.2f, "cold", 2.0f, 3.5f );
        block( 0.0f, -0.95f, 1.0f );
        block( -1.2f, -0.95f, 0.8f );
        block( 1.2f, -0.95f, 0.8f );
    }
    else if ( name == "kldesk" )
    {
        // The leader's table: the report, a map of the valley drawn on the board above, the radio, the rifles racked.
        soft( metal, Umber, place( 0.0f, 1.65f, 0.08f ), 2.5f, 1.0f, 0.07f, 0.03f );
        show( "kalvar_karte", place( 0.0f, 1.65f, 0.08f ), 0.0f, 2.3f, 0.88f, 0.08f, false );
        soft( enamel, Canvas, place( 0.0f, 0.82f, 0.95f ), 1.5f, 0.05f, 0.55f, 0.02f );
        for ( float x : { -1.35f, 1.35f } )
            for ( float z : { 0.55f, 1.35f } ) box( metal, Night, place( x, 0.4f, z ), 0.05f, 0.4f, 0.05f );
        box( cloth, Paper, place( -0.25f, 0.885f, 0.95f, 0.2f ), 0.28f, 0.008f, 0.2f );
        box( cloth, Paper, place( 0.4f, 0.885f, 1.05f, -0.3f ), 0.2f, 0.008f, 0.26f );
        cyl( metal, Steel2, 0.9f, 0.87f, 0.75f, 0.08f, 0.14f, 10 );
        soft( metal, Olive, place( -1.0f, 1.08f, 0.85f ), 0.3f, 0.21f, 0.2f, 0.04f );
        glow( -1.1f, 1.14f, 1.06f, { 0.09f, 0.03f, 0.006f }, Go );
        pipe( metal, Steel2, { { -0.8f, 1.25f, 0.8f }, { -0.7f, 2.1f, 0.7f } }, 0.012f );
        for ( float s : { -1.0f, 1.0f } )
        {
            const float x = s * 3.2f;
            box( metal, Night, place( x, 1.3f, 0.08f ), 0.55f, 0.06f, 0.06f );
            for ( int i = 0; i < 3; ++i )
            {
                pipe( metal, Steel2, { { x - 0.3f + i * 0.3f, 0.2f, 0.36f }, { x - 0.3f + i * 0.3f, 1.5f, 0.14f } },
                      0.035f );
                soft( metal, Umber, place( x - 0.3f + i * 0.3f, 0.3f, 0.36f ), 0.05f, 0.2f, 0.09f, 0.02f );
            }
            block( x, 0.3f, 0.5f );
        }
        soft( enamel, Umber, place( 1.9f, 0.45f, 1.55f ), 0.28f, 0.04f, 0.28f, 0.02f );
        cyl( metal, Night, 1.9f, 0.0f, 1.55f, 0.05f, 0.42f, 8 );
        lantern( 1.9f, 0.6f, 1.6f, Lamp );
        light( 0.0f, 2.3f, 1.4f, "amber", 4.4f, 6.0f );
        for ( float x : { -1.0f, 0.0f, 1.0f } ) block( x, 0.95f, 0.65f );
    }
    else if ( name == "klmast" )
    {
        // The Concordance's mast: loudspeakers, a floodlight, and its leaflets all over the ground.
        soft( metal, Night, place( 0.0f, 0.25f, 0.0f ), 0.9f, 0.25f, 0.9f, 0.08f );
        for ( float x : { -0.45f, 0.45f } )
            for ( float z : { -0.45f, 0.45f } ) block( x, z, 0.5f );
        truss( metal, Steel2, { 0.0f, 0.5f, 0.0f }, { 0.0f, 4.6f, 0.0f }, 0.22f, 0.04f );
        for ( float s : { -1.0f, 1.0f } )
            for ( int i = 0; i < 2; ++i )
            {
                const float y = 2.9f + i * 0.7f;
                pipe( metal, Night, { { 0.0f, y, 0.0f }, { s * 0.6f, y, 0.2f } }, 0.04f );
                lathe( metal, Paper, s * 0.72f, y - 0.18f, 0.2f, { { 0.1f, 0.0f }, { 0.16f, 0.18f }, { 0.34f, 0.4f } },
                       18 );
            }
        soft( metal, Night, place( 0.0f, 4.75f, 0.25f, 0.0f, 0.35f ), 0.45f, 0.2f, 0.16f, 0.04f );
        glow( 0.0f, 4.72f, 0.45f, { 0.34f, 0.12f, 0.02f }, Pale );
        show( "kalvar_flugblatt", place( 0.0f, 1.55f, 0.3f ), 0.0f, 0.58f, 0.74f, 0.02f, false );
        for ( int i = 0; i < 46; ++i )
            box( cloth, i % 5 ? Paper : Color{ 196, 204, 214, 255 },
                 place( ( rnd( i ) - 0.5f ) * 7.6f, 0.016f + 0.0008f * i, ( rnd( i + 90 ) - 0.5f ) * 3.6f,
                        rnd( i + 180 ) * 6.0f ),
                 0.14f, 0.003f, 0.19f );
        for ( float x : { -3.5f, 3.5f } )
        {
            soft( metal, Olive, place( x, 0.3f, -0.7f, 0.3f ), 0.55f, 0.3f, 0.36f, 0.05f );
            for ( int i = 0; i < 6; ++i )
                box( cloth, Paper, place( x + ( rnd( i + 7 ) - 0.5f ) * 0.4f, 0.62f + i * 0.015f, -0.7f, rnd( i ) ),
                     0.14f, 0.004f, 0.19f );
            block( x, -0.7f, 0.7f );
        }
        light( 0.0f, 4.0f, 2.0f, "cold", 7.0f, 9.0f );
    }
    else if ( name == "klgraves" )
    {
        // The graves: two rows of cairns, a helmet with its lamp on each, a drill bit stood up as a marker.
        for ( int row = 0; row < 2; ++row )
            for ( int i = 0; i < 5; ++i )
            {
                const float x = -3.2f + i * 1.6f + row * 0.25f, z = -0.95f + row * 1.9f;
                soft( rock, Umber, place( x, 0.1f, z ), 0.44f, 0.12f, 0.72f, 0.09f );
                for ( int k = 0; k < 6; ++k )
                    ball( rock, k % 2 ? Stone : Ochre, x + ( rnd( row * 30 + i * 6 + k ) - 0.5f ) * 0.45f, 0.24f,
                          z - 0.45f + k * 0.18f, { 0.18f, 0.12f, 0.14f }, 0.45f, 6 );
                pipe( metal, Steel2, { { x, 0.0f, z - 0.82f }, { x, 1.15f, z - 0.82f } }, 0.045f );
                for ( int k = 0; k < 3; ++k )
                    hoop( metal, Night, x, 0.82f + k * 0.11f, z - 0.82f, 0.09f - k * 0.02f, 0.0f, 2.0f * PI, 0.025f );
                const bool shining = ( row * 5 + i + (int)v ) % 4 != 0;
                ball( enamel, i % 2 ? Yellow2 : Color{ 208, 200, 188, 255 }, x, 1.24f, z - 0.82f,
                      { 0.2f, 0.15f, 0.2f } );
                glow( x, 1.24f, z - 0.62f, { 0.045f, 0.035f, 0.015f },
                      shining ? Lamp : Vector4{ 0.2f, 0.2f, 0.2f, 0.0f } );
                block( x, z, 0.65f );
            }
        lantern( 3.9f, 0.0f, 2.2f, Lamp );
        rubble( 0.0f, 0.0f, 7.0f, 16 );
        light( -2.0f, 2.2f, 0.0f, "amber", 2.8f, 5.0f );
        light( 3.6f, 2.2f, 0.3f, "amber", 3.2f, 5.0f );
        light( 0.0f, 3.4f, 1.6f, "cold", 2.8f, 7.0f );
    }
    else if ( name == "klhauler" )
    {
        // A clearance crawler, burnt out: its tracks, the ram, the hatch blown, still smouldering.
        for ( float z : { -1.15f, 1.15f } )
        {
            soft( metal, Night, place( 0.0f, 0.45f, z ), 2.7f, 0.45f, 0.34f, 0.4f );
            for ( int i = 0; i < 6; ++i )
                drum( metal, Steel2, -2.2f + i * 0.88f, 0.42f, z + ( z > 0 ? 0.36f : -0.36f ), 0.24f, 0.05f, 0.0f, 14 );
        }
        soft( metal, Color{ 78, 66, 58, 255 }, place( -0.3f, 1.1f, 0.0f ), 2.2f, 0.45f, 0.9f, 0.16f );
        soft( metal, Color{ 92, 96, 100, 255 }, place( -0.9f, 1.75f, 0.0f ), 1.0f, 0.34f, 0.75f, 0.12f );
        drum( metal, Night, -0.9f, 2.1f, 0.0f, 0.01f, 0.01f );
        cyl( metal, Night, -0.9f, 2.08f, 0.0f, 0.36f, 0.05f, 18 );
        soft( metal, Color{ 92, 96, 100, 255 }, place( -0.2f, 2.3f, 0.35f, 0.3f, 0.9f ), 0.34f, 0.04f, 0.34f, 0.02f );
        soft( metal, Yellow2, place( 2.9f, 0.9f, 0.0f, 0.0f ), 0.18f, 0.65f, 1.55f, 0.04f );
        for ( int i = 0; i < 5; ++i ) box( metal, Night, place( 3.09f, 0.9f, -1.2f + i * 0.6f ), 0.012f, 0.6f, 0.12f );
        for ( float z : { -0.9f, 0.9f } ) pipe( metal, Steel2, { { 1.8f, 1.0f, z }, { 2.8f, 0.9f, z } }, 0.09f );
        show( "kalvar_raeum", place( -0.9f, 1.15f, 0.92f ), 0.0f, 0.6f, 0.2f, 0.02f, false );
        glow( -0.9f, 1.92f, 0.0f, { 0.24f, 0.06f, 0.24f }, Vector4{ 5.0f, 1.6f, 0.3f, 0.0f } );
        for ( int i = 0; i < 7; ++i )
        {
            const float y = 2.2f + i * 0.28f;
            ball( cloth, Color{ 60, 56, 54, 255 }, -0.9f + ( rnd( i ) - 0.5f ) * 0.5f, y,
                  ( rnd( i + 3 ) - 0.5f ) * 0.4f, { 0.14f + i * 0.03f, 0.12f + i * 0.02f, 0.14f + i * 0.03f }, 0.5f,
                  6 );
        }
        rubble( 0.0f, 1.8f, 6.0f, 18 );
        light( -0.9f, 2.3f, 0.6f, "red", 5.0f, 6.0f, 0.5f );
        light( 2.4f, 2.0f, 1.6f, "cold", 3.0f, 6.0f );
        for ( float x : { -2.1f, -0.7f, 0.7f, 2.1f, 3.0f } ) block( x, 0.0f, 1.4f );
    }
    else if ( name == "klconveyor" )
    {
        // The headframe over its shaft, the wheel turning no more, the ore belt running out to the skip.
        for ( float x : { -3.4f, -1.4f } )
            for ( float z : { -0.9f, 0.9f } )
            {
                truss( metal, Ochre, { x, 0.0f, z }, { -2.4f + ( x + 2.4f ) * 0.3f, 4.4f, z * 0.4f }, 0.11f, 0.028f );
                block( x, z, 0.4f );
            }
        truss( metal, Ochre, { -2.8f, 4.4f, 0.0f }, { -2.0f, 4.4f, 0.0f }, 0.14f, 0.03f );
        hoop( metal, Night, -2.4f, 4.9f, 0.0f, 0.55f, 0.0f, 2.0f * PI, 0.07f );
        for ( int i = 0; i < 6; ++i )
        {
            const float a = i * PI / 3.0f;
            pipe( metal, Steel2,
                  { { -2.4f, 4.9f, 0.0f }, { -2.4f + 0.55f * cosf( a ), 4.9f + 0.55f * sinf( a ), 0.0f } }, 0.025f );
        }
        for ( float x : { -2.75f, -2.05f } ) pipe( metal, Night, { { x, 4.9f, 0.0f }, { x, 0.5f, 0.0f } }, 0.015f );
        soft( metal, Night, place( -2.4f, 0.55f, 0.0f ), 0.6f, 0.55f, 0.6f, 0.06f );
        box( m_kit.m_hazard, WHITE, place( -2.4f, 0.55f, 0.61f ), 0.6f, 0.14f, 0.012f );
        // The belt.
        for ( float z : { -0.45f, 0.45f } ) rod( metal, Steel2, 1.2f, 0.72f, z, 0.05f, 4.8f, 8 );
        box( cloth, Night, place( 1.2f, 0.74f, 0.0f ), 2.4f, 0.04f, 0.4f );
        for ( int i = 0; i < 11; ++i )
        {
            const float x = -0.9f + i * 0.4f;
            ball( rock, i % 3 ? Ochre : Color{ 112, 118, 130, 255 }, x, 0.9f, ( rnd( i + 4 ) - 0.5f ) * 0.3f,
                  { 0.18f, 0.14f, 0.16f }, 0.55f, 6 );
        }
        for ( float x : { -0.8f, 0.8f, 2.4f, 3.4f } )
            for ( float z : { -0.45f, 0.45f } ) box( metal, Night, place( x, 0.36f, z ), 0.05f, 0.36f, 0.05f );
        soft( metal, Umber, place( 4.0f, 0.45f, 0.0f ), 0.55f, 0.35f, 0.62f, 0.06f );
        for ( float z : { -0.64f, 0.64f } ) drum( metal, Night, 4.0f, 0.16f, z, 0.16f, 0.06f, 0.0f, 12 );
        rubble( 4.0f, 0.0f, 0.8f, 10 );
        lantern( -0.6f, -1.3f, 2.4f, Lamp );
        lantern( 2.6f, -1.3f, 2.4f, Lamp );
        light( -2.4f, 3.6f, 1.6f, "cold", 4.6f, 7.0f );
        light( 1.8f, 2.4f, 0.9f, "amber", 4.0f, 6.0f );
        for ( float x : { -0.6f, 0.8f, 2.2f, 3.4f, 4.0f } ) block( x, 0.0f, 0.7f );
    }
    else if ( name == "klboard" )
    {
        // The night shift's board: forty-one lamps, all of them lit, and the helmets gone from half the hooks.
        soft( metal, Night, place( 0.0f, 1.8f, 0.08f ), 3.0f, 1.15f, 0.07f, 0.04f );
        show( "kalvar_schicht", place( 0.0f, 2.62f, 0.08f ), 0.0f, 1.3f, 0.26f, 0.08f, false );
        for ( int i = 0; i < 41; ++i )
        {
            const int   row = i / 14, col = i % 14;
            const float x = -2.6f + col * 0.4f, y = 2.1f - row * 0.4f;
            box( enamel, Paper, place( x, y - 0.11f, 0.16f ), 0.15f, 0.05f, 0.008f );
            drum( metal, Steel2, x, y + 0.04f, 0.17f, 0.075f, 0.05f, 0.0f, 10 );
            glow( x, y + 0.04f, 0.22f, { 0.045f, 0.045f, 0.012f }, Lamp );
        }
        for ( int i = 0; i < 9; ++i )
        {
            const float x = -2.6f + i * 0.65f;
            box( metal, Steel2, place( x, 0.95f, 0.18f ), 0.02f, 0.02f, 0.1f );
            if ( ( i + (int)v ) % 2 ) ball( enamel, i % 3 ? Yellow2 : Paper, x, 0.86f, 0.3f, { 0.18f, 0.14f, 0.18f } );
        }
        soft( metal, Umber, place( 0.0f, 0.34f, 0.65f ), 2.6f, 0.05f, 0.22f, 0.02f );
        for ( float x : { -2.2f, 0.0f, 2.2f } ) box( metal, Night, place( x, 0.16f, 0.65f ), 0.05f, 0.16f, 0.16f );
        // The punch clock, stopped at night.
        soft( metal, Brick2, place( 3.55f, 1.5f, 0.2f ), 0.3f, 0.45f, 0.16f, 0.06f );
        drum( enamel, Paper, 3.55f, 1.66f, 0.38f, 0.2f, 0.03f, 0.0f, 20 );
        box( metal, Night, place( 3.55f, 1.72f, 0.41f ), 0.012f, 0.1f, 0.004f );
        box( metal, Night, place( 3.61f, 1.66f, 0.41f ), 0.07f, 0.012f, 0.004f );
        light( 0.0f, 2.6f, 1.4f, "amber", 4.6f, 6.0f );
        for ( float x : { -2.2f, -1.1f, 0.0f, 1.1f, 2.2f, 3.4f } ) block( x, 0.35f, 0.6f );
    }
    else if ( name == "klcharges" )
    {
        // Twelve charges laid out as practised, their wires to the one box with its handle.
        for ( int i = 0; i < 12; ++i )
        {
            const float x = -2.25f + ( i % 6 ) * 0.9f, z = -0.75f + ( i / 6 ) * 0.8f;
            soft( cloth, Canvas, place( x, 0.13f, z ), 0.28f, 0.13f, 0.22f, 0.05f );
            for ( int k = 0; k < 3; ++k ) cyl( enamel, Brick2, x - 0.13f + k * 0.13f, 0.24f, z, 0.055f, 0.14f, 10 );
            glow( x, 0.4f, z, { 0.02f, 0.02f, 0.02f }, Alert );
            pipe( cloth, i % 2 ? Night : Brick2,
                  { { x, 0.2f, z + 0.2f }, { x * 0.6f, 0.03f, 0.85f }, { 0.0f, 0.03f, 1.25f } }, 0.012f );
            block( x, z, 0.4f );
        }
        soft( metal, Olive, place( 0.0f, 0.22f, 1.45f ), 0.34f, 0.22f, 0.24f, 0.04f );
        pipe( metal, Steel2, { { 0.0f, 0.44f, 1.45f }, { 0.0f, 0.78f, 1.45f } }, 0.03f );
        rod( metal, Brick2, 0.0f, 0.8f, 1.45f, 0.045f, 0.45f, 10 );
        glow( 0.16f, 0.3f, 1.7f, { 0.03f, 0.03f, 0.008f }, Go );
        for ( float x : { -3.3f, 3.3f } )
        {
            soft( metal, Umber, place( x, 0.45f, -0.5f ), 0.4f, 0.45f, 0.6f, 0.06f );
            box( m_kit.m_hazard, WHITE, place( x, 0.93f, -0.5f ), 0.36f, 0.012f, 0.55f );
            lantern( x, 0.5f, 1.5f, Lamp );
            block( x, -0.5f, 0.6f );
        }
        light( 0.0f, 2.2f, 0.8f, "red", 4.0f, 6.0f );
        light( 3.0f, 1.8f, 0.8f, "amber", 2.6f, 4.0f );
        block( 0.0f, 1.45f, 0.45f );
    }
    else if ( name == "klstation" )
    {
        // Deep Seven: the front of the lifting station with its rows of lit windows, pipes, the ore chute, the gate.
        soft( metal, Color{ 112, 84, 66, 255 }, place( 0.0f, 2.2f, 0.12f ), 6.2f, 2.2f, 0.14f, 0.08f );
        for ( int row = 0; row < 3; ++row )
            for ( int i = 0; i < 11; ++i )
            {
                const float x = -5.2f + i * 1.04f;
                if ( fabsf( x ) < 1.3f && row < 2 ) continue;
                box( metal, Night, place( x, 1.3f + row * 1.15f, 0.28f ), 0.34f, 0.3f, 0.02f );
                glow( x, 1.3f + row * 1.15f, 0.31f, { 0.27f, 0.23f, 0.008f }, ( row + i ) % 7 ? Lamp : Pale );
                box( metal, Steel2, place( x, 1.3f + row * 1.15f, 0.34f ), 0.015f, 0.3f, 0.008f );
            }
        soft( metal, Night, place( 0.0f, 1.15f, 0.3f ), 1.15f, 1.15f, 0.06f, 0.04f );
        for ( int i = 0; i < 8; ++i )
            box( metal, i % 2 ? Night : Yellow2, place( -1.0f + i * 0.29f, 1.15f, 0.38f ), 0.07f, 1.1f, 0.012f );
        show( "kalvar_tiefe7", place( 0.0f, 2.75f, 0.28f ), 0.0f, 1.2f, 0.34f, 0.03f, false );
        for ( float s : { -1.0f, 1.0f } )
        {
            pipe( metal, Steel2, { { s * 5.8f, 0.0f, 0.6f }, { s * 5.8f, 4.6f, 0.6f }, { s * 2.4f, 4.6f, 0.6f } },
                  0.2f );
            glow( s * 2.4f, 4.35f, 0.8f, { 0.1f, 0.06f, 0.1f }, Alert );
            truss( metal, Ochre, { s * 4.4f, 0.0f, 1.2f }, { s * 2.0f, 3.2f, 0.4f }, 0.16f, 0.035f );
            light( s * 3.4f, 3.0f, 2.2f, "amber", 5.0f, 8.0f );
        }
        rubble( 0.0f, 1.4f, 10.0f, 22 );
        light( 0.0f, 3.6f, 2.0f, "cold", 3.4f, 8.0f );
        for ( float x : { -5.2f, -3.8f, -2.4f, -1.0f, 0.4f, 1.8f, 3.2f, 4.6f, 5.8f } ) block( x, 0.3f, 0.7f );
    }
    else if ( name == "klfill" )
    {
        if ( v == 0 )
        {
            // Ammunition boxes, one open.
            for ( int i = 0; i < 4; ++i )
                soft( metal, Olive, place( -0.5f + ( i % 2 ) * 0.75f, 0.17f + ( i / 2 ) * 0.34f, 0.3f, i * 0.07f ),
                      0.33f, 0.16f, 0.22f, 0.02f );
            for ( int i = 0; i < 5; ++i ) cyl( metal, Yellow2, -0.6f + i * 0.11f, 0.68f, 0.3f, 0.035f, 0.12f, 8 );
        }
        else if ( v == 1 )
        {
            // Water drums, a ladle.
            for ( float x : { -0.45f, 0.35f } )
            {
                cyl( metal, Blue, x, 0.0f, 0.35f, 0.34f, 0.9f, 18 );
                for ( float y : { 0.25f, 0.65f } ) arc( metal, Steel2, x, y, 0.35f, 0.35f, 0.0f, 2.0f * PI, 0.02f );
            }
            pipe( metal, Steel2, { { 0.75f, 0.0f, 0.4f }, { 0.85f, 1.1f, 0.2f } }, 0.02f );
        }
        else if ( v == 2 )
        {
            // Bedrolls and packs along the wall.
            for ( int i = 0; i < 3; ++i )
            {
                const float x = -0.66f + i * 0.66f;
                soft( cloth, i % 2 ? Olive : Canvas, place( x, 0.24f, 0.3f ), 0.24f, 0.24f, 0.2f, 0.1f );
                metal.m_color = Umber;
                drum( cloth, i % 2 ? Canvas : Umber, x, 0.6f, 0.3f, 0.14f, 0.4f, PI * 0.5f, 12 );
            }
        }
        else if ( v == 3 )
        {
            // Worn drill bits stood against the rock, each as long as a child.
            for ( int i = 0; i < 4; ++i )
            {
                const float x = -0.65f + i * 0.42f;
                pipe( metal, Steel2, { { x, 0.0f, 0.55f }, { x + 0.05f, 1.45f, 0.15f } }, 0.06f );
                lathe( metal, Night, x, 0.0f, 0.55f, { { 0.02f, 0.0f }, { 0.14f, 0.18f }, { 0.07f, 0.3f } }, 10 );
            }
        }
        else if ( v == 4 )
        {
            // Helmets on a shelf with their lamps.
            soft( metal, Umber, place( 0.0f, 1.1f, 0.16f ), 0.9f, 0.04f, 0.16f, 0.015f );
            for ( int i = 0; i < 4; ++i )
            {
                const float x = -0.62f + i * 0.42f;
                ball( enamel, i % 2 ? Yellow2 : Paper, x, 1.26f, 0.2f, { 0.18f, 0.14f, 0.18f } );
                glow( x, 1.26f, 0.38f, { 0.035f, 0.03f, 0.01f }, i == 1 ? Lamp : Vector4{ 0.3f, 0.3f, 0.3f, 0.0f } );
            }
            for ( float x : { -0.8f, 0.8f } ) box( metal, Night, place( x, 0.55f, 0.12f ), 0.04f, 0.55f, 0.04f );
        }
        else if ( v == 5 )
        {
            // An ore skip on its rails, half full.
            soft( metal, Ochre, place( 0.0f, 0.55f, 0.35f ), 0.62f, 0.3f, 0.36f, 0.05f );
            for ( float x : { -0.42f, 0.42f } ) drum( metal, Night, x, 0.2f, 0.74f, 0.2f, 0.06f, 0.0f, 14 );
            for ( float z : { 0.15f, 0.6f } ) box( metal, Steel2, place( 0.0f, 0.03f, z ), 0.95f, 0.025f, 0.03f );
            rubble( 0.0f, 0.35f, 0.8f, 6 );
            for ( int i = 0; i < 4; ++i )
                ball( rock, Stone, -0.35f + i * 0.23f, 0.9f, 0.35f, { 0.17f, 0.13f, 0.15f }, 0.55f, 6 );
        }
        else if ( v == 6 )
        {
            // A fall of rock from the roof, a broken prop.
            rubble( 0.0f, 0.45f, 1.7f, 16 );
            pipe( metal, Umber, { { -0.7f, 0.1f, 0.5f }, { 0.5f, 0.55f, 0.15f } }, 0.08f );
        }
        else
        {
            // A miner's lamp post with a jacket over it, a tin of tobacco.
            lantern( 0.0f, 0.35f, 1.7f, Lamp );
            soft( cloth, Blue, place( 0.0f, 1.2f, 0.42f ), 0.26f, 0.32f, 0.08f, 0.06f );
            soft( metal, Brick2, place( 0.45f, 0.08f, 0.4f, 0.5f ), 0.14f, 0.08f, 0.1f, 0.02f );
            light( 0.0f, 1.6f, 0.9f, "amber", 1.6f, 3.0f );
        }
        block( 0.0f, 0.3f, 0.6f );
    }
    else
        return false;
    return true;
}

}   // namespace spaceopera
