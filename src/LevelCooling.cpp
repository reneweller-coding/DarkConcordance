/**
 * @file LevelCooling.cpp
 * @brief   What the Cooling Guts of Velm's Third Drum are known by (sets/cooling.txt), in the order the heat takes: the
 *          hatch K-7, the plates that catch the condensate, the exchangers - glowing at one end, iced over at the other -
 *          and the heat column in its shaft; then what somebody uses the cold store for: stretchers with tags, transport
 *          shells; and the drone works: the scrap, the belt, the rack of finished lice.
 * @details Built with a piece's frame (LevelPieces.h). Hot is left (-x), cold is right: so one reads the exchangers.
 * @author  Rene Weller
 */
#include "LevelPieces.h"

namespace spaceopera
{

bool Level::PieceFrame::cooling( const std::string &name, unsigned v )
{
    const Color   Rust = { 134, 82, 54, 255 }, Frost = { 196, 222, 232, 255 }, Lagging = { 176, 168, 150, 255 },
                  Teal = { 54, 122, 128, 255 }, Deep = { 20, 62, 72, 255 }, Sheet = { 206, 208, 200, 255 },
                  Signal = { 206, 96, 40, 255 }, Shell = { 196, 200, 196, 255 }, Hot = { 150, 60, 40, 255 };
    const Vector4 Ember = { 5.2f, 1.0f, 0.22f, 0.0f }, Drop = { 0.6f, 2.6f, 3.4f, 0.0f }, Tag = { 0.4f, 3.0f, 1.0f, 0.0f };
    MeshBuilder  &metal = m_kit.m_metal, &enamel = m_kit.m_enamel, &cloth = m_kit.m_cloth, &rust = m_kit.m_rust;
    m_painted = true;

    // A drop hanging in the air, as water does at this weight.
    auto drop = [&]( float x, float y, float z, float r )
    {
        ball( enamel, Teal, x, y, z, { r, r * 1.15f, r }, 0.05f, 7 );
        glow( x - r * 0.3f, y + r * 0.4f, z + r * 0.8f, { r * 0.22f, r * 0.22f, 0.01f }, Drop );
    };
    // A louse without a mind yet: its shell, its folded legs.
    auto louse = [&]( const Matrix &m, float size, Color k, bool legs )
    {
        soft( rust, k, by( m, 0.0f, 0.0f, 0.0f ), 0.26f * size, 0.13f * size, 0.36f * size, 0.1f );
        soft( metal, Dark, by( m, 0.0f, 0.02f * size, 0.4f * size ), 0.15f * size, 0.09f * size, 0.1f * size, 0.05f );
        if ( !legs ) return;
        for ( int i = 0; i < 3; ++i )
            for ( float s : { -1.0f, 1.0f } )
                soft( metal, Iron, by( m, s * 0.34f * size, -0.03f * size, ( i - 1 ) * 0.22f * size, s * 0.9f ), 0.03f * size,
                      0.17f * size, 0.03f * size, 0.012f );
    };
    // Someone under a sheet, strapped down, a tag that glows at the feet.
    auto covered = [&]( float x, float y, float z, float spin, unsigned i )
    {
        const Matrix m = place( x, y, z, spin );
        soft( cloth, Sheet, by( m, 0.05f, 0.06f, 0.0f ), 0.86f, 0.06f, 0.27f, 0.05f );
        soft( cloth, Sheet, by( m, -0.18f, 0.15f, 0.0f ), 0.36f, 0.1f, 0.2f, 0.09f );
        soft( cloth, Sheet, by( m, 0.42f, 0.12f, 0.0f ), 0.4f, 0.07f, 0.15f, 0.06f );
        soft( cloth, Sheet, by( m, 0.8f, 0.17f, 0.0f ), 0.07f, 0.1f, 0.13f, 0.05f );
        soft( cloth, Sheet, by( m, -0.7f, 0.15f, 0.0f ), 0.12f, 0.1f, 0.11f, 0.08f );
        for ( float s : { -0.3f, 0.3f } ) box( metal, Dark, by( m, s, 0.2f, 0.0f ), 0.03f, 0.05f, 0.29f );
        box( enamel, { 224, 214, 170, 255 }, by( m, 0.9f, 0.1f, 0.14f ), 0.012f, 0.07f, 0.05f );
        const Vector3 at = Vector3Transform( { 0.92f, 0.2f, -0.06f }, m );
        m_kit.m_glows.push_back( { at, { 0.025f, 0.025f, 0.025f }, i % 4 == 3 ? Red : Tag } );
    };

    if ( name == "kg_hatch" )
    {
        // K-7: a round hatch in the wall, its lid swung aside, the crawlway behind it lit a long way in; a ladder's rungs.
        for ( int i = 0; i < 4; ++i )
        {
            drum( metal, i % 2 ? Dark : Iron, 0.0f, 1.35f, 0.03f + i * 0.05f, 1.22f - i * 0.03f, 0.05f, 0.0f, 36 );
        }
        drum( enamel, { 14, 12, 11, 255 }, 0.0f, 1.35f, 0.24f, 0.98f, 0.02f, 0.0f, 32 );
        for ( float r : { 0.82f, 0.6f, 0.42f } )
            hoop( metal, r > 0.7f ? Iron : Dark, 0.0f, 1.35f, 0.27f, r, 0.0f, 2.0f * PI, 0.03f );
        glow( 0.0f, 1.35f, 0.265f, { 0.2f, 0.2f, 0.005f }, { 3.2f, 1.5f, 0.4f, 0.0f } );
        for ( int i = 0; i < 12; ++i )
        {
            const float a = i * PI / 6.0f;
            drum( metal, Steel, 1.1f * cosf( a ), 1.35f + 1.1f * sinf( a ), 0.24f, 0.05f, 0.07f, 0.0f, 8 );
        }
        // The lid, open to the right.
        const float X = 1.75f, Z = 0.95f;
        drum( enamel, Signal, X, 1.35f, Z, 1.02f, 0.12f, 1.2f, 32 );
        drum( metal, Steel, X - 0.06f, 1.35f, Z + 0.03f, 0.84f, 0.16f, 1.2f, 32 );
        box( metal, Iron, place( 1.3f, 1.35f, 0.36f, 0.7f ), 0.2f, 0.16f, 0.07f );
        // The rungs up to it, a cable that hangs out.
        for ( int i = 0; i < 2; ++i ) rod( metal, Steel, 0.0f, 0.12f + i * 0.2f, 0.36f, 0.025f, 0.7f, 8 );
        pipe( metal, Black, { { -0.5f, 0.8f, 0.28f }, { -0.7f, 0.25f, 0.6f }, { -1.2f, 0.04f, 0.9f }, { -1.7f, 0.04f, 0.6f } }, 0.035f );
        cyl( enamel, Yellow, -1.7f, 0.0f, 0.55f, 0.26f, 0.4f, 18 );
        light( 0.0f, 1.5f, 1.2f, "amber", 2.6f, 4.6f );
        block( 1.75f, 0.9f, 0.62f );
        block( -1.7f, 0.55f, 0.35f );
        for ( float x : { -0.8f, 0.0f, 0.8f } ) block( x, 0.1f, 0.4f );
    }
    else if ( name == "kg_condenser" )
    {
        // Two sloped plates high over a basin: the warm damp of the drum comes down them as water, and hangs about.
        for ( float s : { -1.0f, 1.0f } )
        {
            for ( float z : { -0.9f, 0.9f } )
            {
                cyl( metal, Iron, s * 2.3f, 0.0f, z, 0.07f, 2.9f, 10 );
                cyl( metal, Dark, s * 2.3f, 0.0f, z, 0.17f, 0.06f, 12 );
            }
            const Matrix plate = MatrixMultiply( MatrixRotateZ( s * 0.55f ), place( s * 1.35f, 2.3f, 0.0f ) );
            soft( metal, Steel, plate, 1.12f, 0.03f, 1.05f, 0.015f );
            for ( int i = 0; i < 9; ++i ) box( metal, Iron, by( plate, -1.0f + i * 0.25f, 0.045f, 0.0f ), 0.02f, 0.03f, 1.03f );
            for ( int i = 0; i < 6; ++i )
            {
                const Vector3 at = Vector3Transform( { 1.9f * ( rnd( i + 20 * ( s > 0 ) ) - 0.5f ), 0.075f, 1.8f * ( rnd( i + 60 ) - 0.5f ) }, plate );
                m_kit.m_glows.push_back( { at, { 0.03f, 0.012f, 0.03f }, Drop } );
            }
            rod( metal, Iron, 0.0f, 2.9f, s * 0.9f, 0.05f, 4.7f, 10 );
        }
        // The gutter between them, the basin, the way to the pumps.
        box( metal, Dark, place( 0.0f, 1.68f, 0.0f ), 0.22f, 0.05f, 1.12f );
        for ( float s : { -1.0f, 1.0f } ) box( metal, Steel, place( s * 0.22f, 1.78f, 0.0f ), 0.03f, 0.12f, 1.12f );
        lathe( enamel, Lagging, 0.0f, 0.0f, 0.0f, { { 1.25f, 0.0f }, { 1.35f, 0.42f }, { 1.42f, 0.5f }, { 1.3f, 0.52f }, { 1.22f, 0.36f } }, 32 );
        cyl( enamel, Deep, 0.0f, 0.3f, 0.0f, 1.24f, 0.07f, 32 );
        for ( float r : { 0.35f, 0.7f, 1.02f } ) arc( enamel, Teal, 0.0f, 0.375f, 0.0f, r, 0.0f, 2.0f * PI, 0.012f );
        for ( int i = 0; i < 9; ++i )
            drop( 1.5f * ( rnd( i + 100 ) - 0.5f ), 0.62f + 1.0f * i / 9.0f, 1.5f * ( rnd( i + 130 ) - 0.5f ), 0.045f + 0.06f * rnd( i + 160 ) );
        pipe( metal, Rust, { { 1.3f, 0.22f, 0.3f }, { 2.0f, 0.22f, 0.3f }, { 2.0f, 0.22f, -1.4f } }, 0.12f );
        gauge( 2.3f, 1.5f, 1.02f, 0.2f, 0.4f, false );
        light( 0.0f, 1.2f, 1.6f, "teal", 2.6f, 5.0f );
        light( 0.0f, 3.2f, 0.4f, "cold", 3.0f, 5.5f );
        block( 0.0f, 0.0f, 1.45f );
        for ( float s : { -1.0f, 1.0f } )
            for ( float z : { -0.9f, 0.9f } ) block( s * 2.3f, z, 0.22f );
    }
    else if ( name == "kg_exchanger" )
    {
        // An exchanger as long as a truck. The drum's heat comes in on the left, where the fins still glow; what leaves on
        // the right has made them grow ice. Read from left to right it says what this whole place is for.
        const int Fins = 23;
        for ( float x : { -2.4f, 0.0f, 2.4f } )
        {
            box( metal, Dark, place( x, 0.3f, 0.0f ), 0.16f, 0.3f, 0.95f );
            box( metal, Iron, place( x, 0.03f, 0.0f ), 0.3f, 0.03f, 1.15f );
        }
        for ( int i = 0; i < 6; ++i )
        {
            const float t = i / 5.0f;
            const Color k = { (unsigned char)( Hot.r + ( Frost.r - Hot.r ) * t ), (unsigned char)( Hot.g + ( Frost.g - Hot.g ) * t ),
                              (unsigned char)( Hot.b + ( Frost.b - Hot.b ) * t ), 255 };
            rod( enamel, k, -2.75f + i * 1.1f, 1.45f, 0.0f, 0.82f, 1.12f, 26 );
        }
        for ( int i = 0; i < Fins; ++i )
        {
            const float t = i / ( Fins - 1.0f ), x = -3.1f + 6.2f * t;
            const Color k = t < 0.4f ? Rust : t < 0.65f ? Iron : Color{ 168, 196, 206, 255 };
            rod( metal, k, x, 1.45f, 0.0f, 1.06f + ( t > 0.72f ? 0.07f * rnd( i ) : 0.0f ), 0.05f, 26 );
            if ( t < 0.36f && i + 1 < Fins )
            {
                // Between the fins, on the side one sees: the glow, dying away.
                const float k2 = powf( 1.0f - t / 0.36f, 1.4f );
                const Vector4 g = { Ember.x * k2 + 0.12f, Ember.y * k2 + 0.02f, Ember.z * k2, 0.0f };
                for ( int a = 0; a < 5; ++a )
                {
                    const float w = 0.35f + a * 0.48f;
                    glow( x + 0.14f, 1.45f + 0.9f * sinf( w ), 0.9f * cosf( w ), { 0.055f, 0.07f, 0.07f }, g );
                }
            }
        }
        for ( int i = 0; i < 11; ++i )
        {
            const float x = 1.3f + 1.9f * rnd( i ), len = 0.12f + 0.32f * rnd( i + 30 );
            enamel.m_color = tone( enamel, Frost );
            enamel.cylinder( place( x, 0.5f - len * 0.4f, 0.75f * ( rnd( i + 60 ) - 0.3f ) ), 0.035f, len, 6 );
        }
        for ( int i = 0; i < 5; ++i )
            ball( enamel, Frost, 1.5f + 0.42f * i, 2.42f - 0.06f * rnd( i ), 0.3f * ( rnd( i + 9 ) - 0.5f ), { 0.34f, 0.12f, 0.42f }, 0.3f, 7 );
        for ( int i = 0; i < 4; ++i )
            ball( enamel, Frost, 1.4f + 0.6f * i, 0.04f, 0.9f + 0.4f * rnd( i + 40 ), { 0.36f, 0.05f, 0.26f }, 0.5f, 6 );
        // In and out: the hot line lagged and red-banded, the cold one white.
        pipe( enamel, Lagging, { { -3.3f, 1.45f, 0.0f }, { -3.72f, 1.45f, 0.0f }, { -3.72f, 3.0f, 0.0f }, { -3.72f, 3.0f, -1.5f } }, 0.27f );
        cyl( enamel, Hot, -3.72f, 1.95f, 0.0f, 0.3f, 0.12f, 18 );
        cyl( enamel, Hot, -3.72f, 2.35f, 0.0f, 0.3f, 0.12f, 18 );
        pipe( enamel, Frost, { { 3.3f, 1.45f, 0.0f }, { 3.72f, 1.45f, 0.0f }, { 3.72f, 0.0f, 0.0f } }, 0.22f );
        cyl( metal, Dark, 3.72f, 0.0f, 0.0f, 0.4f, 0.08f, 18 );
        wheel( Signal, -3.72f, 1.3f, 0.36f, 0.24f );
        gauge( -1.7f, 0.55f, 1.0f, 0.2f, 0.7f, true );
        gauge( 1.7f, 0.55f, 1.0f, 0.2f, -0.7f, false );
        light( -2.7f, 1.6f, 1.7f, "red", 2.6f, 4.6f );
        light( 2.4f, 2.0f, 1.8f, "cold", 2.6f, 4.6f );
        light( 0.0f, 3.4f, 1.0f, "white", 2.6f, 6.0f );
        for ( float x : { -3.2f, -1.9f, -0.65f, 0.65f, 1.9f, 3.2f } ) block( x, 0.0f, 1.05f );
    }
    else if ( name == "kg_column" )
    {
        // The heat column: what the exchangers take out of the drum goes down here to the outer skin. Thick as a room, it
        // comes from above and is lost in the depth; rings of light run down it, the shaft's own lamps get smaller.
        for ( int i = 0; i < 9; ++i )
        {
            const float y = -34.0f + i * 5.0f;
            cyl( i % 2 ? metal : rust, i % 2 ? Iron : WHITE, 0.0f, y, 0.0f, 1.5f, 4.7f, 28 );
            cyl( metal, Dark, 0.0f, y + 4.7f, 0.0f, 1.72f, 0.3f, 28 );
            for ( int k = 0; k < 8; ++k )
            {
                const float a = k * PI / 4.0f + 0.2f;
                box( metal, Steel, place( 1.62f * sinf( a ), y + 2.3f, 1.62f * cosf( a ), a ), 0.05f, 2.3f, 0.2f );
            }
            const float dim = 0.35f + 0.65f * i / 8.0f;
            for ( int k = 0; k < 14; ++k )
            {
                const float a = k * PI / 7.0f;
                glow( 1.76f * sinf( a ), y + 4.85f, 1.76f * cosf( a ), { 0.2f, 0.05f, 0.2f },
                      { 4.6f * dim, 1.5f * dim, 0.4f * dim, 0.0f } );
            }
        }
        for ( float s : { -1.0f, 1.0f } )
            pipe( enamel, Lagging, { { s * 1.5f, 7.0f, 0.4f }, { s * 2.3f, 6.0f, 0.4f }, { s * 2.3f, -30.0f, 0.4f } }, 0.2f );
        // Down the shaft's sides: lamps, each pair farther off.
        for ( int i = 0; i < 7; ++i )
            for ( float x : { -9.5f, -4.0f, 5.5f } )
            {
                const float y = -3.0f - 4.0f * i, k = powf( 0.78f, (float)i );
                glow( x, y, -0.9f, { 0.4f, 0.05f, 0.05f }, { 0.7f * k, 2.6f * k, 3.6f * k, 0.0f } );
                box( metal, Dark, place( x, y + 0.12f, -0.9f ), 0.55f, 0.07f, 0.1f );
            }
        light( 0.0f, 0.4f, 2.6f, "amber", 4.0f, 7.0f );
        light( 0.0f, -4.6f, 2.8f, "amber", 5.0f, 9.0f );
    }
    else if ( name == "kg_stretchers" )
    {
        // Four on two trolleys, covered, strapped, tagged: ready to be fetched. The wheels are locked.
        for ( float s : { -1.0f, 1.0f } )
        {
            const float z = s * 0.5f;
            for ( float x : { -0.85f, 0.85f } )
            {
                for ( float q : { -0.24f, 0.24f } )
                {
                    cyl( metal, Steel, x, 0.1f, z + q, 0.025f, 1.0f, 8 );
                    drum( metal, Black, x, 0.08f, z + q, 0.08f, 0.04f, PI * 0.5f, 12 );
                }
            }
            for ( float y : { 0.42f, 1.02f } )
            {
                soft( metal, Steel, place( 0.0f, y, z ), 1.0f, 0.02f, 0.3f, 0.015f );
                covered( 0.0f, y + 0.02f, z, v % 2 ? PI : 0.0f, (unsigned)( y > 0.8f ) + ( s > 0 ? 2u : 0u ) + v );
            }
        }
        light( 0.0f, 2.5f, 0.6f, "cold", 2.2f, 4.0f );
        for ( float x : { -0.7f, 0.0f, 0.7f } ) block( x, 0.0f, 0.78f );
    }
    else if ( name == "kg_shells" )
    {
        // Transport shells for people, upright in a rack by the ramp: two shut and lit, one open, lined, empty. The list.
        for ( float x : { -2.7f, -0.9f, 0.9f } ) box( metal, Iron, place( x, 1.3f, 0.12f ), 0.07f, 1.3f, 0.07f );
        rod( metal, Iron, -0.9f, 2.55f, 0.2f, 0.06f, 3.9f, 10 );
        for ( int i = 0; i < 3; ++i )
        {
            const float x = -2.1f + i * 1.2f;
            const bool  open = i == (int)( ( v + 1 ) % 3 );
            soft( enamel, Shell, place( x, 1.22f, 0.5f, 0.0f, -0.12f ), 0.46f, 1.12f, 0.3f, 0.2f );
            box( metal, Dark, place( x, 0.08f, 0.5f ), 0.52f, 0.08f, 0.42f );
            const Matrix front = place( x, 1.22f, 0.5f, 0.0f, -0.12f );
            if ( open )
            {
                soft( cloth, { 120, 74, 84, 255 }, by( front, 0.0f, 0.0f, 0.26f ), 0.36f, 1.0f, 0.06f, 0.05f );
                for ( float y : { -0.45f, 0.1f, 0.55f } ) box( metal, Dark, by( front, 0.0f, y, 0.33f ), 0.37f, 0.035f, 0.01f );
                soft( enamel, Shell, place( x + 0.62f, 1.16f, 1.0f, 1.35f, -0.1f ), 0.44f, 1.08f, 0.07f, 0.05f );
            }
            else
            {
                soft( metal, Dark, by( front, 0.0f, 0.62f, 0.29f ), 0.24f, 0.28f, 0.03f, 0.02f );
                const Vector3 at = Vector3Transform( { 0.0f, 0.62f, 0.33f }, front );
                m_kit.m_glows.push_back( { at, { fabsf( R.x ) * 0.17f + 0.01f, 0.2f, fabsf( R.z ) * 0.17f + 0.01f }, { 0.35f, 1.5f, 2.2f, 0.0f } } );
                const Vector3 led = Vector3Transform( { 0.0f, 0.1f, 0.32f }, front );
                m_kit.m_glows.push_back( { led, { 0.05f, 0.02f, 0.05f }, Tag } );
            }
        }
        // The list on its stand: how many, for whom, collected.
        cyl( metal, Iron, 1.9f, 0.0f, 0.75f, 0.05f, 1.1f, 10 );
        cyl( metal, Dark, 1.9f, 0.0f, 0.75f, 0.24f, 0.05f, 16 );
        box( metal, Dark, place( 1.9f, 1.32f, 0.75f, 0.0f, -0.35f ), 0.6f, 0.4f, 0.035f );
        show( "abholung", place( 1.9f, 1.32f, 0.75f, 0.0f, -0.35f ), 0.0f, 0.56f, 0.36f, 0.04f, false );
        light( -0.9f, 2.6f, 1.4f, "cold", 3.0f, 5.0f );
        light( 1.9f, 1.6f, 1.3f, "cold", 0.9f, 2.4f );
        for ( float x : { -2.1f, -0.9f, 0.3f } ) block( x, 0.5f, 0.55f );
        block( 1.9f, 0.75f, 0.3f );
    }
    else if ( name == "kg_scrap" )
    {
        // The scrap the press eats: shells, legs, plates heaped up; over them the grab on its rail; the belt that carries
        // it to the chute. The belt is running, and there is nobody here to have started it.
        for ( int i = 0; i < 34; ++i )
        {
            const float a = rnd( i ) * 2.0f * PI, r = 1.45f * sqrtf( rnd( i + 50 ) ), h = 1.15f * ( 1.0f - r / 1.6f );
            const Matrix m = MatrixMultiply( MatrixRotateX( 2.4f * ( rnd( i + 150 ) - 0.5f ) ),
                                             place( -1.5f + r * cosf( a ), 0.1f + h * rnd( i + 100 ), 0.1f + 0.85f * r * sinf( a ), 6.0f * rnd( i + 200 ) ) );
            if ( i % 3 == 0 )
                louse( m, 0.9f + 0.3f * rnd( i + 250 ), i % 2 ? WHITE : Color{ 200, 180, 160, 255 }, i % 2 == 0 );
            else if ( i % 3 == 1 )
                soft( metal, i % 2 ? Iron : Rust, m, 0.34f, 0.03f, 0.24f, 0.015f );
            else
                soft( rust, WHITE, m, 0.05f, 0.42f, 0.05f, 0.02f );
        }
        ball( rust, { 150, 120, 100, 255 }, -1.5f, 0.05f, 0.1f, { 1.7f, 0.7f, 1.35f }, 0.35f, 10 );
        // The grab.
        girder( metal, Iron, 0.0f, 3.35f, 0.0f, 3.0f, 0.13f, 0.1f );
        for ( float x : { -2.8f, 2.8f } ) box( metal, Iron, place( x, 1.65f, -1.35f ), 0.1f, 1.65f, 0.1f ),
            pipe( metal, Iron, { { x, 3.3f, -1.35f }, { x, 3.35f, 0.0f } }, 0.08f );
        box( enamel, Yellow, place( -0.7f, 3.1f, 0.0f ), 0.34f, 0.16f, 0.24f );
        pipe( metal, Black, { { -0.7f, 2.95f, 0.0f }, { -0.7f, 2.3f, 0.0f } }, 0.03f );
        for ( int i = 0; i < 4; ++i )
        {
            const float a = i * PI / 2.0f + 0.5f;
            pipe( metal, Dark, { { -0.7f, 2.3f, 0.0f }, { -0.7f + 0.42f * cosf( a ), 2.05f, 0.42f * sinf( a ) }, { -0.7f + 0.2f * cosf( a ), 1.62f, 0.2f * sinf( a ) } }, 0.055f );
        }
        // The belt and what lies on it, the chute with its red mouth.
        box( metal, Dark, place( 1.35f, 0.72f, 0.1f, 0.0f, 0.0f ), 1.35f, 0.06f, 0.42f );
        box( cloth, Black, place( 1.35f, 0.79f, 0.1f ), 1.33f, 0.012f, 0.36f );
        for ( float x : { 0.2f, 1.35f, 2.5f } )
            for ( float z : { -0.25f, 0.45f } ) box( metal, Iron, place( x, 0.34f, z ), 0.04f, 0.34f, 0.04f );
        for ( int i = 0; i < 3; ++i ) louse( place( 0.35f + i * 0.72f, 0.93f, 0.1f, 1.5f + 0.4f * rnd( i ) ), 0.75f, WHITE, i != 1 );
        box( metal, Iron, place( 2.85f, 1.1f, 0.1f ), 0.32f, 0.75f, 0.6f );
        box( m_kit.m_hazard, WHITE, place( 2.85f, 1.9f, 0.1f ), 0.34f, 0.06f, 0.62f );
        glow( 2.52f, 1.05f, 0.1f, { 0.012f, 0.22f, 0.32f }, Ember );
        light( 2.2f, 1.4f, 0.6f, "red", 2.2f, 4.0f );
        light( -0.9f, 3.0f, 1.4f, "amber", 3.6f, 6.0f );
        block( -1.5f, 0.1f, 1.45f );
        for ( float x : { 0.6f, 1.6f, 2.7f } ) block( x, 0.1f, 0.62f );
    }
    else if ( name == "kg_rack" )
    {
        // What the press makes, hung up by the back: ten lice in two rows, all alike, not yet switched on. One hook is free.
        for ( float x : { -1.85f, 1.85f } ) box( metal, Iron, place( x, 1.4f, 0.35f ), 0.07f, 1.4f, 0.07f );
        for ( float y : { 1.25f, 2.35f } )
        {
            rod( metal, Steel, 0.0f, y + 0.32f, 0.35f, 0.045f, 3.7f, 10 );
            for ( int i = 0; i < 5; ++i )
            {
                const float x = -1.44f + i * 0.72f;
                pipe( metal, Dark, { { x, y + 0.32f, 0.35f }, { x, y + 0.12f, 0.42f } }, 0.018f );
                if ( ( i + ( y > 2.0f ? 5 : 0 ) ) == (int)( v % 10 ) ) continue;
                louse( MatrixMultiply( MatrixRotateX( 1.35f ), place( x, y - 0.12f, 0.45f ) ), 0.95f, { 214, 206, 196, 255 }, true );
                glow( x, y - 0.42f, 0.6f, { 0.035f, 0.015f, 0.015f }, { 1.6f, 0.25f, 0.1f, 0.0f } );
            }
        }
        light( 0.0f, 2.9f, 1.5f, "amber", 2.6f, 4.6f );
        for ( float x : { -1.5f, -0.5f, 0.5f, 1.5f } ) block( x, 0.4f, 0.55f );
    }
    else
        return false;
    return true;
}

}   // namespace spaceopera
