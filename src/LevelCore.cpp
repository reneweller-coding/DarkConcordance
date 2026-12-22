/**
 * @file LevelCore.cpp
 * @brief   What the rooms round the Mill's core are known by (sets/core.txt): the lock between the heat and the cold,
 *          the silos of racks with a thousand people in each, the two clocks that run thirty to one, the bench where a
 *          core gets its frame, the shift board, the breakers; the Lullaby under its glass, the couches one goes in
 *          from, the Collegium's forward post; at the end the core itself.
 * @details Built with a piece's frame (LevelPieces.h).
 * @author  Rene Weller
 */
#include "LevelPieces.h"

namespace spaceopera
{

bool Level::PieceFrame::core( const std::string &name, unsigned v )
{
    const Color   Slate = { 56, 64, 76, 255 }, Night = { 32, 36, 44, 255 }, Pale = { 204, 210, 210, 255 },
                  Foil = { 188, 192, 196, 255 }, Rime = { 212, 228, 236, 255 }, Copper = { 196, 116, 62, 255 },
                  Grey = { 124, 132, 140, 255 }, Violet = { 98, 74, 132, 255 }, Rust = { 176, 74, 52, 255 };
    const Vector4 Core = { 0.6f, 2.2f, 3.6f, 0.0f }, Lilac = { 2.2f, 1.0f, 4.2f, 0.0f },
                  White = { 3.4f, 3.7f, 3.9f, 0.0f }, Ochre = { 3.4f, 2.0f, 0.6f, 0.0f };
    MeshBuilder  &metal = m_kit.m_metal, &enamel = m_kit.m_enamel, &cloth = m_kit.m_cloth;

    // A rack's face at z, `hw` to either side of x: its door, its lights in rows of different length.
    auto rack = [&]( float x, float z, float hw, float spin, unsigned i )
    {
        const Matrix m = place( x, 1.2f, z, spin );
        const float  s = cosf( spin ) > 0.0f ? 1.0f : -1.0f;
        box( metal, Dark, m, hw, 1.2f, 0.38f );
        box( enamel, Night, by( m, 0.0f, 0.0f, 0.385f ), hw * 0.9f, 1.12f, 0.01f );
        for ( int k = 0; k < 8; ++k )
        {
            const float   q = rnd( i * 16 + k ), len = hw * ( 0.18f + 0.6f * q );
            const Vector4 c = q > 0.93f ? Red : ( q > 0.8f ? Ochre : ( q > 0.55f ? Green : Core ) );
            glow( x - s * ( hw * 0.82f - len ), 0.22f + k * 0.27f, z + s * 0.4f, { len, 0.012f, 0.008f },
                  Vector4{ c.x * 0.7f, c.y * 0.7f, c.z * 0.7f, 0.0f } );
        }
        box( metal, Steel, by( m, hw * 0.78f, 0.0f, 0.41f ), 0.015f, 0.16f, 0.02f );
    };
    // A core: a stub of a cylinder, its light on top.
    auto stub = [&]( float x, float y, float z, float k )
    {
        cyl( metal, Dark, x, y, z, 0.075f * k, 0.15f * k, 12 );
        glow( x, y + 0.16f * k, z, { 0.045f * k, 0.015f * k, 0.045f * k }, Core );
    };

    m_painted = true;
    if ( name == "coldlock" )
    {
        // Between the Mill's heat and the cold in here: a quilted gate, the column of what it is outside, the column
        // of what it is inside, silver coats on their hooks.
        for ( float s : { -1.0f, 1.0f } )
        {
            soft( enamel, Slate, place( s * 1.72f, 1.45f, 0.4f ), 0.3f, 1.45f, 0.4f, 0.05f );
            for ( int i = 0; i < 7; ++i )
                box( enamel, i % 2 ? Night : Yellow, place( s * 1.44f, 0.2f + i * 0.4f, 0.805f ), 0.05f, 0.2f, 0.006f );
        }
        soft( enamel, Slate, place( 0.0f, 2.85f, 0.4f ), 2.02f, 0.22f, 0.42f, 0.05f );
        glow( 0.0f, 2.85f, 0.83f, { 0.9f, 0.05f, 0.01f }, Core );
        // The gate: two leaves of quilt, a hand's breadth apart; the cold light in the gap.
        glow( -0.1f, 1.35f, 0.2f, { 0.09f, 1.25f, 0.02f }, White );
        for ( float s : { -1.0f, 1.0f } )
        {
            const float x = s < 0.0f ? -0.84f : 0.72f;
            box( metal, Iron, place( x, 1.32f, 0.3f ), 0.64f, 1.3f, 0.07f );
            for ( int r = 0; r < 5; ++r )
                for ( int c = 0; c < 2; ++c )
                    soft( enamel, Foil, place( x - 0.31f + c * 0.62f, 0.3f + r * 0.52f, 0.4f ), 0.28f, 0.235f, 0.07f,
                          0.07f );
            soft( metal, Steel, place( x - s * 0.52f, 1.3f, 0.52f ), 0.035f, 0.42f, 0.04f, 0.02f );
        }
        // What it is outside, what it is inside.
        for ( float s : { -1.0f, 1.0f } )
        {
            const float x = s * 1.72f, high = s < 0.0f ? 0.82f : 0.14f;
            soft( metal, Black, place( x + s * 0.02f, 1.6f, 0.82f ), 0.12f, 0.98f, 0.03f, 0.02f );
            glow( x + s * 0.02f, 0.68f + high, 0.86f, { 0.055f, high, 0.012f },
                  s < 0.0f ? Vector4{ 6.0f, 1.9f, 0.4f, 0.0f } : Core );
            for ( int i = 0; i < 9; ++i )
                box( enamel, Pale, place( x + s * 0.17f, 0.72f + i * 0.22f, 0.83f ), i % 4 ? 0.03f : 0.055f, 0.008f,
                     0.01f );
        }
        light( -1.75f, 1.6f, 1.5f, "fire", 3.0f, 3.8f );
        light( 0.3f, 1.6f, 1.4f, "cold", 4.2f, 5.0f );
        // Coats against the one, frost from the other.
        pipe( metal, Steel, { { -2.95f, 2.0f, 0.2f }, { -2.1f, 2.0f, 0.2f } }, 0.025f );
        for ( int i = 0; i < 3; ++i )
        {
            const float x = -2.82f + i * 0.3f;
            soft( cloth, i == 1 ? Orange : Foil, place( x, 1.38f, 0.28f, 0.3f * ( rnd( i ) - 0.5f ) ), 0.12f, 0.56f,
                  0.16f, 0.08f );
            ball( cloth, i == 1 ? Orange : Foil, x, 1.94f, 0.28f, { 0.1f, 0.1f, 0.12f }, 0.0f, 8 );
        }
        for ( int i = 0; i < 3; ++i )
        {
            soft( enamel, i == 1 ? Pale : Grey, place( 2.5f, 0.24f + i * 0.46f, 0.42f, 0.12f * ( i - 1 ) ), 0.34f,
                  0.21f, 0.28f, 0.05f );
            box( enamel, Color{ 70, 132, 176, 255 }, place( 2.5f, 0.24f + i * 0.46f, 0.71f, 0.12f * ( i - 1 ) ), 0.2f,
                 0.05f, 0.006f );
        }
        for ( int i = 0; i < 7; ++i )
            ball( cloth, Rime, 0.3f + i * 0.4f, 0.04f, 0.75f + 0.3f * rnd( i + 20 ), { 0.3f, 0.05f, 0.18f }, 0.4f );
        for ( int i = 0; i < 8; ++i ) block( -2.7f + i * 0.77f, 0.35f, 0.5f );
    }
    else if ( name == "racksilo" )
    {
        // One of the racks, in the round: a thousand and twenty-four people, a ring for the arm that changes them.
        cyl( enamel, Slate, 0.0f, 0.0f, 0.0f, 1.75f, 0.1f, 44 );
        cyl( metal, Dark, 0.0f, 0.1f, 0.0f, 1.24f, 2.42f, 36 );
        cyl( enamel, Slate, 0.0f, 2.5f, 0.0f, 1.36f, 0.14f, 40 );
        cyl( enamel, Night, 0.0f, 2.64f, 0.0f, 0.8f, 0.2f, 30 );
        for ( int i = 0; i < 12; ++i )
        {
            const float a = i * PI / 6.0f;
            box( enamel, Slate, place( 1.25f * sinf( a ), 1.3f, 1.25f * cosf( a ), a ), 0.05f, 1.2f, 0.05f );
        }
        for ( int r = 0; r < 6; ++r )
            for ( int i = 0; i < 36; ++i )
            {
                if ( i % 3 == 0 ) continue;
                const float   a = i * PI / 18.0f, q = rnd( r * 40 + i );
                const Vector4 k = q > 0.95f ? Red : ( q > 0.84f ? Ochre : Core );
                glow( 1.255f * sinf( a ), 0.42f + r * 0.36f, 1.255f * cosf( a ), { 0.035f, 0.035f, 0.035f },
                      Vector4{ k.x * 0.75f, k.y * 0.75f, k.z * 0.75f, 0.0f } );
            }
        for ( float y : { 0.24f, 2.34f } ) arc( metal, Steel, 0.0f, y, 0.0f, 1.5f, 0.0f, 2.0f * PI, 0.035f );
        // The arm, a core in its grip.
        const float a = 0.7f + ( rnd( 901 ) - 0.5f ) * 0.5f, ax = 1.5f * sinf( a ), az = 1.5f * cosf( a );
        const float ay = 0.8f + 1.0f * rnd( 902 );
        box( enamel, Orange, place( ax, 1.3f, az, a ), 0.09f, 1.06f, 0.05f );
        soft( enamel, Orange, place( ax, ay, az, a ), 0.2f, 0.16f, 0.13f, 0.04f );
        for ( float s : { -1.0f, 1.0f } )
            box( metal, Steel, by( place( ax, ay, az, a ), s * 0.12f, 0.0f, 0.2f ), 0.02f, 0.05f, 0.13f );
        stub( 1.73f * sinf( a ), ay - 0.08f, 1.73f * cosf( a ), 1.0f );
        for ( int i = 0; i < 5; ++i )
            pipe( metal, i % 2 ? Iron : Dark,
                  { { 0.16f * ( i - 2 ), 2.8f, 0.0f },
                    { 0.22f * ( i - 2 ), 3.05f, -0.4f },
                    { 0.22f * ( i - 2 ), 3.12f, -1.8f } },
                  0.055f );
        // Its number.
        const Matrix m = place( -0.62f, 1.5f, 1.32f, -0.35f );
        soft( enamel, Slate, m, 0.4f, 0.26f, 0.05f, 0.03f );
        show( "rack", m, 0.0f, 0.36f, 0.22f, 0.056f, false );
        light( -0.3f, 1.4f, 2.1f, "cold", 3.4f, 4.6f );
        light( 1.8f, 1.5f, -0.6f, "cold", 2.2f, 3.8f );
        block( 0.0f, 0.0f, 1.55f );
    }
    else if ( name == "rackwall" )
    {
        // Racks side by side along the wall, a tray of cables over them.
        for ( int i = 0; i < 4; ++i ) rack( -1.47f + i * 0.98f, 0.42f, 0.46f, 0.0f, i );
        box( metal, Iron, place( 0.0f, 2.56f, 0.36f ), 1.95f, 0.03f, 0.24f );
        for ( int i = 0; i < 4; ++i )
            pipe( metal, i % 2 ? Dark : Iron, { { -1.95f, 2.63f, 0.2f + i * 0.1f }, { 1.95f, 2.63f, 0.2f + i * 0.1f } },
                  0.035f );
        light( 0.0f, 1.3f, 1.4f, "cold", 1.8f, 3.4f );
        for ( float x : { -1.4f, -0.47f, 0.47f, 1.4f } ) block( x, 0.4f, 0.52f );
    }
    else if ( name == "datarow" )
    {
        // Racks back to back, the cold coming up through the grating before them.
        for ( int i = 0; i < 4; ++i )
        {
            rack( -1.41f + i * 0.94f, 0.4f, 0.44f, 0.0f, i );
            rack( -1.41f + i * 0.94f, -0.4f, 0.44f, PI, i + 8 );
        }
        soft( enamel, Slate, place( 0.0f, 2.46f, 0.0f ), 1.92f, 0.07f, 0.8f, 0.04f );
        for ( float s : { -1.0f, 1.0f } )
        {
            soft( enamel, Violet, place( s * 1.9f, 1.2f, 0.0f ), 0.03f, 1.2f, 0.8f, 0.02f );
            glow( 0.0f, 0.02f, s * 0.92f, { 1.8f, 0.012f, 0.05f }, Core );
        }
        light( 0.0f, 0.9f, 1.4f, "cold", 2.2f, 3.6f );
        for ( float x : { -1.4f, -0.47f, 0.47f, 1.4f } ) block( x, 0.0f, 0.85f );
    }
    else if ( name == "clocks" )
    {
        // Outside three years, in here thirty: one clock at rest, one whose hands are everywhere at once.
        for ( float s : { -1.0f, 1.0f } )
        {
            const float x = s * 1.72f, y = 1.82f;
            const bool  fast = s > 0.0f;
            drum( metal, Dark, x, y, 0.06f, 1.1f, 0.18f, 0.0f, 48 );
            drum( enamel, fast ? Night : Pale, x, y, 0.2f, 1.0f, 0.06f, 0.0f, 48 );
            hoop( enamel, fast ? Rust : Slate, x, y, 0.27f, 1.0f, 0.0f, 2.0f * PI, 0.04f );
            const Matrix m = place( x, y, 0.28f );
            for ( int i = 0; i < 30; ++i )
                box( enamel, fast ? Pale : Night, by( by( m, 0.0f, 0.0f, 0.0f, i * PI / 15.0f ), 0.0f, 0.88f, 0.0f ),
                     0.012f, i % 5 ? 0.035f : 0.075f, 0.006f );
            if ( fast )
                for ( int i = 0; i < 30; ++i )
                {
                    const float a = i * PI / 15.0f;
                    glow( x + 0.42f * sinf( a ), y + 0.42f * cosf( a ), 0.285f, { 0.03f, 0.03f, 0.006f },
                          Vector4{ 0.4f + 4.6f * i / 30.0f, 0.1f + 0.9f * i / 30.0f, 0.05f, 0.0f } );
                    box( enamel, Rust, by( by( m, 0.0f, 0.0f, 0.004f, a ), 0.0f, 0.38f, 0.0f ), 0.008f, 0.36f, 0.004f );
                }
            else
            {
                box( enamel, Night, by( by( m, 0.0f, 0.0f, 0.01f, -0.5f ), 0.0f, 0.28f, 0.0f ), 0.035f, 0.32f, 0.008f );
                box( enamel, Night, by( by( m, 0.0f, 0.0f, 0.02f, -2.2f ), 0.0f, 0.36f, 0.0f ), 0.022f, 0.42f, 0.008f );
            }
            drum( metal, Steel, x, y, 0.3f, 0.07f, 0.05f, 0.0f, 16 );
            light( x, 1.9f, 1.4f, fast ? "red" : "soft", 3.2f, 4.2f );
        }
        // Between them the ratio, under them the desk that keeps it.
        const Matrix r = place( 0.0f, 2.0f, 0.24f );
        soft( enamel, Slate, r, 0.5f, 0.62f, 0.06f, 0.04f );
        show( "ratio", r, 0.0f, 0.45f, 0.56f, 0.066f, false );
        desk( -1.0f, 1.1f, 0.0f, 0.94f, v, 2 );
        desk( 1.0f, 1.1f, 0.0f, 0.94f, v + 2, 2 );
        for ( int i = 0; i < 6; ++i ) block( -2.4f + i * 0.96f, i % 5 ? 0.9f : 0.3f, 0.6f );
    }
    else if ( name == "corebench" )
    {
        // Where a core gets its frame: the large one opened in its cradle, three arms over it, a tray of those that
        // wait, the board they go into.
        soft( enamel, Slate, place( 0.0f, 0.42f, 0.0f ), 1.15f, 0.42f, 0.72f, 0.06f );
        soft( enamel, Pale, place( 0.0f, 0.88f, 0.0f ), 1.25f, 0.05f, 0.82f, 0.04f );
        for ( float s : { -1.0f, 1.0f } ) box( metal, Iron, place( s * 0.42f, 1.05f, 0.0f ), 0.05f, 0.15f, 0.36f );
        metal.m_color = Dark;
        metal.cylinder( lieX( -0.72f, 1.36f, 0.0f ), 0.3f, 1.44f, 28 );
        for ( float x : { -0.5f, 0.0f, 0.5f } )
        {
            enamel.m_color = tone( enamel, Copper );
            enamel.cylinder( lieX( x - 0.04f, 1.36f, 0.0f ), 0.32f, 0.08f, 28 );
        }
        for ( float x : { -0.25f, 0.25f } ) glow( x, 1.6f, 0.1f, { 0.14f, 0.07f, 0.17f }, Core );
        glow( -0.735f, 1.36f, 0.0f, { 0.01f, 0.17f, 0.17f }, Core );
        for ( int i = 0; i < 3; ++i )
        {
            const float x = -0.95f + i * 0.95f;
            cyl( enamel, Orange, x, 0.93f, -0.6f, 0.1f, 0.14f, 18 );
            pipe( enamel, Orange, { { x, 1.05f, -0.6f }, { x + 0.1f, 1.95f, -0.62f } }, 0.055f );
            ball( metal, Iron, x + 0.1f, 1.97f, -0.62f, { 0.09f, 0.09f, 0.09f }, 0.0f, 10 );
            pipe( enamel, Orange, { { x + 0.1f, 1.97f, -0.62f }, { x * 0.5f, 2.02f, -0.1f } }, 0.042f );
            pipe( metal, Steel, { { x * 0.5f, 2.02f, -0.1f }, { x * 0.45f, 1.74f, 0.02f } }, 0.02f );
            glow( x * 0.45f, 1.72f, 0.02f, { 0.02f, 0.02f, 0.02f }, White );
        }
        soft( metal, Dark, place( 0.85f, 0.96f, 0.5f ), 0.32f, 0.03f, 0.2f, 0.02f );
        for ( int i = 0; i < 6; ++i ) stub( 0.65f + 0.2f * ( i % 3 ), 0.98f, 0.4f + 0.2f * ( i / 3 ), 0.8f );
        // The board: twelve places, not all taken.
        const Matrix m = place( 0.0f, 1.65f, -1.5f );
        box( enamel, Slate, m, 1.4f, 0.85f, 0.08f );
        for ( float s : { -1.0f, 1.0f } ) box( metal, Iron, place( s * 1.2f, 0.45f, -1.52f ), 0.05f, 0.45f, 0.1f );
        for ( int i = 0; i < 12; ++i )
        {
            const float x = -1.05f + ( i % 4 ) * 0.7f, y = 1.13f + ( i / 4 ) * 0.52f;
            drum( metal, Black, x, y, -1.42f, 0.17f, 0.05f, 0.0f, 20 );
            if ( rnd( i + 60 ) < 0.62f )
            {
                drum( metal, Iron, x, y, -1.38f, 0.12f, 0.12f, 0.0f, 16 );
                glow( x, y, -1.25f, { 0.06f, 0.06f, 0.012f }, Core );
            }
        }
        light( 0.0f, 2.4f, 0.3f, "white", 4.4f, 4.6f );
        light( 0.0f, 1.6f, -0.9f, "cold", 2.4f, 3.4f );
        for ( float x : { -0.8f, 0.0f, 0.8f } )
        {
            block( x, 0.0f, 0.75f );
            block( x * 1.3f, -1.5f, 0.45f );
        }
    }
    else if ( name == "shiftdesk" )
    {
        // Two thousand on each shift, a row for each hall; nobody sits at the desks, and in the last row somebody has
        // written by hand.
        const Matrix m = place( 0.0f, 2.12f, 0.2f, 0.0f, -0.1f );
        box( metal, Dark, m, 2.86f, 0.78f, 0.06f );
        show( "shift", m, 0.0f, 2.76f, 0.69f, 0.066f, false );
        for ( int i = 0; i < 3; ++i )
        {
            const float x = ( i - 1 ) * 1.95f;
            desk( x, 0.85f, 0.0f, 0.88f, v + i, 2 );
            seat( x + ( i == 2 ? 0.2f : 0.0f ), 0.0f, 1.66f, i == 2 ? 1.1f : 0.0f, 0.86f );
            block( x - 0.45f, 0.75f, 0.55f );
            block( x + 0.45f, 0.75f, 0.55f );
        }
        cyl( enamel, Rust, -1.3f, 0.96f, 0.62f, 0.045f, 0.1f, 12 );
        light( -1.4f, 1.9f, 1.3f, "cold", 2.8f, 4.6f );
        light( 1.4f, 1.9f, 1.3f, "amber", 2.4f, 4.4f );
    }
    else if ( name == "breakers" )
    {
        // What the core lives on: four breakers with handles as long as an arm, bars of copper over them.
        for ( int i = 0; i < 4; ++i )
        {
            const float x = -2.16f + i * 1.44f;
            const bool  open = i == (int)( v % 4u );
            soft( enamel, i % 2 ? Color{ 74, 96, 92, 255 } : Color{ 66, 88, 86, 255 }, place( x, 1.0f, 0.42f ), 0.62f,
                  1.0f, 0.4f, 0.04f );
            box( metal, Black, place( x, 1.42f, 0.825f ), 0.42f, 0.36f, 0.01f );
            for ( int k = 0; k < 3; ++k )
            {
                drum( enamel, Pale, x - 0.27f + k * 0.27f, 1.42f, 0.83f, 0.1f, 0.02f, 0.0f, 20 );
                box( enamel, Rust,
                     by( place( x - 0.27f + k * 0.27f, 1.42f, 0.86f ), 0.0f, 0.03f, 0.0f, open ? 1.1f : -0.5f ), 0.008f,
                     0.06f, 0.004f );
            }
            // The handle.
            drum( metal, Dark, x, 0.72f, 0.82f, 0.13f, 0.1f, 0.0f, 20 );
            const Matrix h = place( x, 0.72f, 0.95f );
            box( enamel, Orange, by( by( h, 0.0f, 0.0f, 0.0f, open ? 2.2f : 0.0f ), 0.0f, 0.22f, 0.0f ), 0.035f, 0.26f,
                 0.03f );
            ball( enamel, Rust, x - ( open ? 0.42f * sinf( 2.2f ) : 0.0f ),
                  0.72f + ( open ? 0.42f * cosf( 2.2f ) : 0.46f ), 0.95f, { 0.065f, 0.065f, 0.065f }, 0.0f, 10 );
            glow( x + 0.44f, 1.86f, 0.825f, { 0.05f, 0.03f, 0.01f }, open ? Red : Green );
            // Insulators, the bars.
            for ( int k = 0; k < 3; ++k )
            {
                const float px = x - 0.32f + k * 0.32f, z = 0.25f + k * 0.2f;
                for ( int r = 0; r < 3; ++r )
                    cyl( enamel, Copper, px, 2.02f + r * 0.1f, z, 0.075f - 0.01f * r, 0.05f, 14 );
                box( enamel, Color{ 214, 134, 76, 255 }, place( px, 2.42f, z ), 0.03f, 0.14f, 0.03f );
            }
            block( x, 0.4f, 0.75f );
        }
        for ( int k = 0; k < 3; ++k )
            box( enamel, Color{ 214, 134, 76, 255 }, place( 0.0f, 2.6f, 0.25f + k * 0.2f ), 2.9f, 0.06f, 0.028f );
        for ( int i = 0; i < 12; ++i )
            box( m_kit.m_hazard, WHITE, place( -2.7f + i * 0.49f, 0.004f, 1.25f ), 0.245f, 0.004f, 0.09f );
        const float sx = -2.16f + ( v % 4u ) * 1.44f;
        light( sx, 2.3f, 1.1f, "red", 2.6f, 3.6f, 0.2f );
        light( 0.0f, 2.1f, 1.8f, "amber", 3.0f, 5.4f );
    }
    else if ( name == "lullaby" )
    {
        // The Lullaby: a small console under a dome in the middle of a large empty ring, two keys, a cradle's bow. It
        // puts forty thousand to sleep.
        cyl( enamel, Night, 0.0f, 0.0f, 0.0f, 1.85f, 0.08f, 48 );
        cyl( enamel, Slate, 0.0f, 0.08f, 0.0f, 0.95f, 0.08f, 40 );
        for ( int i = 0; i < 40; ++i )
            glow( 1.68f * cosf( i * PI / 20.0f ), 0.085f, 1.68f * sinf( i * PI / 20.0f ), { 0.035f, 0.012f, 0.035f },
                  Vector4{ 2.6f, 0.6f, 0.9f, 0.0f } );
        for ( int i = 0; i < 4; ++i )
        {
            const float a = PI * 0.25f + i * PI * 0.5f, x = 1.4f * cosf( a ), z = 1.4f * sinf( a );
            cyl( metal, Steel, x, 0.08f, z, 0.045f, 0.95f, 12 );
            glow( x, 1.06f, z, { 0.05f, 0.03f, 0.05f }, Red );
            if ( i != 0 ) arc( m_kit.m_hazard, WHITE, 0.0f, 0.92f, 0.0f, 1.4f, a, a + PI * 0.5f, 0.022f );
            block( x, z, 0.12f );
        }
        lathe(
            enamel, Pale, 0.0f, 0.16f, 0.0f,
            { { 0.42f, 0.0f }, { 0.36f, 0.12f }, { 0.26f, 0.5f }, { 0.44f, 0.78f }, { 0.5f, 0.84f }, { 0.0f, 0.86f } },
            36 );
        // The cradle's bow with the core of it: a small red light, rocking.
        hoop( enamel, Color{ 188, 60, 70, 255 }, 0.0f, 1.52f, 0.0f, 0.3f, PI * 1.08f, PI * 1.92f, 0.035f );
        glow( 0.0f, 1.42f, 0.0f, { 0.1f, 0.05f, 0.07f }, Vector4{ 5.6f, 0.8f, 1.4f, 0.0f } );
        for ( float s : { -1.0f, 1.0f } )
        {
            soft( metal, Black, place( s * 0.32f, 1.05f, 0.3f, 0.0f, 0.4f ), 0.08f, 0.02f, 0.08f, 0.01f );
            cyl( enamel, Color{ 214, 176, 92, 255 }, s * 0.32f, 1.06f, 0.3f, 0.02f, 0.11f, 8 );
            box( enamel, Color{ 214, 176, 92, 255 }, place( s * 0.32f, 1.19f, 0.3f, 0.5f ), 0.05f, 0.035f, 0.008f );
        }
        // The dome: its ribs, its rim.
        for ( int i = 0; i < 4; ++i )
        {
            std::vector<Vector3> rib;
            for ( int k = 0; k <= 8; ++k )
            {
                const float b = k * PI / 8.0f, a = i * PI * 0.25f;
                rib.push_back(
                    { 0.56f * cosf( b ) * cosf( a ), 1.02f + 0.86f * sinf( b ), 0.56f * cosf( b ) * sinf( a ) } );
            }
            pipe( metal, Steel, rib, 0.013f );
        }
        arc( metal, Steel, 0.0f, 1.02f, 0.0f, 0.56f, 0.0f, 2.0f * PI, 0.03f );
        light( 0.0f, 1.7f, 0.5f, "red", 4.2f, 5.0f );
        light( 0.0f, 2.9f, 0.0f, "violet", 2.4f, 5.0f );
        block( 0.0f, 0.0f, 0.6f );
    }
    else if ( name == "dialcouch" )
    {
        // Three couches round the pillar that leads into the net: one lies down, the crown comes over one's head.
        const float zc = -1.1f;
        cyl( enamel, Slate, 0.0f, 0.0f, zc, 0.62f, 0.16f, 32 );
        cyl( metal, Dark, 0.0f, 0.16f, zc, 0.32f, 2.7f, 24 );
        for ( float y : { 0.5f, 1.2f, 1.9f } )
        {
            arc( enamel, Violet, 0.0f, y, zc, 0.38f, 0.0f, 2.0f * PI, 0.05f );
            column( 0.0f, y + 0.32f, zc, 0.335f, 0.1f, Lilac );
        }
        lathe( enamel, Slate, 0.0f, 2.62f, zc, { { 0.4f, 0.0f }, { 0.75f, 0.2f }, { 0.75f, 0.3f }, { 0.0f, 0.3f } },
               30 );
        for ( int i = 0; i < 3; ++i )
        {
            const float  turn = ( i - 1 ) * 0.62f, dx = sinf( turn ), dz = cosf( turn );
            const float  x = 2.0f * dx + ( i - 1 ) * 0.55f, z = zc + 1.55f * dz;
            const Matrix m = place( x, 0.0f, z, turn );
            soft( enamel, Slate, by( m, 0.0f, 0.2f, 0.0f ), 0.26f, 0.2f, 0.55f, 0.05f );
            soft( enamel, Pale, by( m, 0.0f, 0.46f, 0.1f ), 0.38f, 0.05f, 0.92f, 0.04f );
            soft( cloth, Color{ 72, 66, 92, 255 }, by( m, 0.0f, 0.55f, 0.32f ), 0.32f, 0.06f, 0.62f, 0.05f );
            soft( cloth, Color{ 72, 66, 92, 255 },
                  MatrixMultiply( MatrixRotateX( -0.5f ), by( m, 0.0f, 0.74f, -0.5f ) ), 0.32f, 0.06f, 0.4f, 0.05f );
            soft( cloth, Pale, MatrixMultiply( MatrixRotateX( -0.5f ), by( m, 0.0f, 0.96f, -0.74f ) ), 0.17f, 0.06f,
                  0.12f, 0.05f );
            // The crown, its cable.
            const Vector3 head = { x - 0.86f * dx, 1.32f, z - 0.86f * dz };
            arc( metal, Steel, head.x, head.y, head.z, 0.24f, 0.0f, 2.0f * PI, 0.025f );
            for ( int k = 0; k < 8; ++k )
                glow( head.x + 0.24f * cosf( k * PI / 4.0f ), head.y - 0.03f, head.z + 0.24f * sinf( k * PI / 4.0f ),
                      { 0.022f, 0.022f, 0.022f }, Lilac );
            pipe( metal, Black,
                  { { head.x - 0.24f * dx, head.y, head.z - 0.24f * dz },
                    { head.x * 0.7f, 2.2f, zc + 0.35f },
                    { 0.3f * dx, 2.3f, zc + 0.2f } },
                  0.028f );
            if ( i != 1 )
            {
                const Matrix s = place( x + ( i - 1 ) * 0.62f, 1.05f, z - 0.35f, -( i - 1 ) * 0.5f, -0.15f );
                pipe( metal, Iron,
                      { { x + ( i - 1 ) * 0.62f, 0.0f, z - 0.4f }, { x + ( i - 1 ) * 0.62f, 1.0f, z - 0.4f } }, 0.03f );
                box( metal, Dark, s, 0.27f, 0.2f, 0.03f );
                show( "med", s, 0.0f, 0.24f, 0.17f, 0.036f, false );
            }
            light( x, 1.9f, z, "violet", 2.8f, 3.4f );
            block( x - 0.4f * dx, z - 0.4f * dz, 0.48f );
            block( x + 0.4f * dx, z + 0.4f * dz, 0.46f );
        }
        light( 0.0f, 2.4f, zc + 0.8f, "violet", 3.6f, 5.0f );
        block( 0.0f, zc, 0.6f );
    }
    else if ( name == "forwardpost" )
    {
        // Where the Collegium waits: its folding table with the plan in violet light, two lamps on stands, cases, arms.
        for ( float sx : { -1.0f, 1.0f } )
            for ( float sz : { -1.0f, 1.0f } )
                pipe( metal, Dark, { { sx * 1.0f, 0.0f, sz * 0.62f }, { sx * 0.75f, 0.78f, sz * -0.4f } }, 0.025f );
        soft( enamel, Night, place( 0.0f, 0.82f, 0.0f ), 1.25f, 0.04f, 0.75f, 0.03f );
        // The plan: the way through the racks, the hall at its end.
        const float room[][4] = { { -0.85f, 0.35f, 0.16f, 0.12f },  { -0.42f, 0.35f, 0.18f, 0.18f },
                                  { -0.42f, -0.12f, 0.12f, 0.14f }, { 0.0f, -0.12f, 0.16f, 0.1f },
                                  { 0.0f, 0.3f, 0.1f, 0.14f },      { 0.46f, -0.12f, 0.14f, 0.14f },
                                  { 0.9f, -0.2f, 0.2f, 0.28f } };
        for ( const auto &r : room )
            for ( float s : { -1.0f, 1.0f } )
            {
                glow( r[0] + s * r[2], 1.0f, r[1], { 0.008f, 0.07f, r[3] }, Lilac );
                glow( r[0], 1.0f, r[1] + s * r[3], { r[2], 0.07f, 0.008f }, Lilac );
            }
        glow( 0.9f, 1.0f, -0.2f, { 0.05f, 0.05f, 0.05f }, Red );
        for ( int i = 0; i < 5; ++i )
            glow( -0.85f + 0.32f * i, 0.96f, 0.33f - 0.09f * i, { 0.02f, 0.02f, 0.02f }, White );
        for ( float s : { -1.0f, 1.0f } )
        {
            for ( int k = 0; k < 3; ++k )
                pipe( metal, Dark,
                      { { s * 1.65f + 0.28f * cosf( k * 2.1f ), 0.0f, -1.2f + 0.28f * sinf( k * 2.1f ) },
                        { s * 1.65f, 0.9f, -1.2f } },
                      0.02f );
            cyl( metal, Dark, s * 1.65f, 0.9f, -1.2f, 0.025f, 1.0f, 8 );
            soft( metal, Black, place( s * 1.65f, 2.0f, -1.16f ), 0.07f, 0.42f, 0.05f, 0.02f );
            glow( s * 1.65f, 2.0f, -1.1f, { 0.035f, 0.37f, 0.012f }, Lilac );
            light( s * 1.5f, 1.9f, -0.6f, "violet", 3.4f, 4.6f );
            block( s * 1.65f, -1.2f, 0.25f );
        }
        for ( int i = 0; i < 3; ++i )
        {
            const Matrix m = place( -1.2f + 0.9f * i, 0.2f, 1.45f - 0.1f * ( i % 2 ), 0.25f * ( rnd( i ) - 0.5f ) );
            soft( enamel, Slate, m, 0.4f, 0.2f, 0.22f, 0.04f );
            box( enamel, Violet, by( m, 0.0f, 0.06f, 0.222f ), 0.36f, 0.025f, 0.004f );
            for ( float e : { -0.24f, 0.24f } ) box( metal, Steel, by( m, e, 0.1f, 0.226f ), 0.03f, 0.05f, 0.01f );
            block( -1.2f + 0.9f * i, 1.4f, 0.36f );
        }
        for ( int i = 0; i < 3; ++i )
        {
            const Matrix r = place( 1.45f + 0.12f * i, 0.62f, 0.9f - 0.1f * i, 0.2f, -0.2f );
            box( metal, Black, r, 0.03f, 0.55f, 0.05f );
            box( metal, Iron, by( r, 0.0f, 0.1f, 0.08f ), 0.02f, 0.14f, 0.04f );
        }
        light( 0.0f, 1.7f, 0.4f, "violet", 3.0f, 3.8f );
        for ( float x : { -0.8f, 0.0f, 0.8f } ) block( x, 0.0f, 0.68f );
        block( 1.6f, 0.8f, 0.3f );
    }
    else if ( name == "corestack" )
    {
        // The Mill's core: a column as thick as a room with galleries round it, trunks of cable to both sides into the
        // racks; before it the place one goes in from.
        const float zc = 1.25f;
        cyl( enamel, Slate, 0.0f, 0.0f, zc, 2.15f, 0.2f, 56 );
        cyl( metal, Dark, 0.0f, 0.2f, zc, 1.3f, 3.0f, 48 );
        for ( int r = 0; r < 4; ++r )
        {
            const float y = 0.42f + r * 0.76f;
            lathe( enamel, r % 2 ? Violet : Slate, 0.0f, y, zc,
                   { { 1.25f, 0.0f }, { 1.62f, 0.02f }, { 1.66f, 0.07f }, { 1.62f, 0.12f }, { 1.25f, 0.14f } }, 48 );
            if ( r == 3 ) break;
            for ( int i = 0; i < 22; ++i )
            {
                const float a = -PI * 0.55f + i * PI * 1.1f / 21.0f, x = 1.32f * sinf( a ), z = zc + 1.32f * cosf( a );
                const float q = rnd( r * 30 + i );
                glow( x, y + 0.45f, z, { 0.045f, 0.24f, 0.045f }, q > 0.9f ? Ochre : ( q > 0.45f ? Core : Lilac ) );
            }
            arc( metal, Steel, 0.0f, y + 0.3f, zc, 1.62f, -0.1f, PI + 0.1f, 0.018f );
        }
        for ( float s : { -1.0f, 1.0f } )
        {
            for ( int i = 0; i < 5; ++i )
                pipe( metal, i % 2 ? Iron : Dark,
                      { { s * 1.2f, 2.9f - i * 0.12f, zc - 0.3f },
                        { s * 2.4f, 2.95f - i * 0.1f, 0.9f - i * 0.1f },
                        { s * 3.4f, 2.8f - i * 0.08f, 0.6f - i * 0.05f },
                        { s * 5.9f, 2.72f - i * 0.05f, 0.5f - i * 0.05f } },
                      0.075f );
            for ( int i = 0; i < 4; ++i )
                rack( s * ( 2.75f + i * 0.98f ), 0.45f, 0.46f, 0.0f, ( s < 0.0f ? 20 : 30 ) + i );
            for ( int i = 0; i < 4; ++i ) block( s * ( 2.75f + i * 0.98f ), 0.42f, 0.52f );
            desk( s * 3.4f, 1.75f, 0.0f, 0.9f, s < 0.0f ? 1u : 3u, 2 );
            block( s * 3.0f, 1.65f, 0.55f );
            block( s * 3.8f, 1.65f, 0.55f );
            light( s * 3.6f, 1.8f, 2.6f, "cold", 3.4f, 5.6f );
        }
        // The plate one's name goes on, a couch on each side.
        soft( enamel, Night, place( 0.0f, 0.95f, zc + 1.78f, 0.0f, 0.5f ), 0.5f, 0.06f, 0.3f, 0.04f );
        glow( 0.0f, 1.03f, zc + 1.78f, { 0.36f, 0.012f, 0.16f }, Lilac );
        light( 0.0f, 2.0f, zc + 2.2f, "violet", 5.0f, 7.0f );
        light( 0.0f, 2.8f, zc + 1.6f, "cold", 3.6f, 6.0f );
        block( 0.0f, zc, 1.75f );
    }
    else
        return false;
    return true;
}

}   // namespace spaceopera
