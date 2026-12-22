/**
 * @file LevelOpen.cpp
 * @brief   What stands by the edges of platforms out in the open, whatever they belong to (sets/open.txt): guard rails,
 *          lashed crates, racks of bottles, winches, davits, floodlight masts, lockers; and what the pieces of the
 *          outdoor places share: lattice girders, instruments, handwheels.
 * @details The sets' anchor "edge": the piece's z = 0 is the platform's edge, open space lies at negative z.
 * @author  Rene Weller
 */
#include "LevelPieces.h"

namespace spaceopera
{

void Level::PieceFrame::truss( MeshBuilder &b, Color k, Vector3 a, Vector3 c, float half, float thick )
{
    const Vector3 along = Vector3Subtract( c, a ), d = Vector3Normalize( along );
    const Vector3 side = Vector3Normalize(
        Vector3CrossProduct( d, fabsf( d.y ) > 0.9f ? Vector3{ 1.0f, 0.0f, 0.0f } : Vector3{ 0.0f, 1.0f, 0.0f } ) );
    const Vector3 up = Vector3CrossProduct( side, d );
    const int     n = std::max( 1, (int)lroundf( Vector3Length( along ) / ( half * 2.4f ) ) );
    auto          corner = [&]( int i, float t )
    {
        const float s = i == 0 || i == 3 ? -half : half, u = i < 2 ? -half : half;
        return Vector3Add( Vector3Add( a, Vector3Scale( along, t ) ),
                           Vector3Add( Vector3Scale( side, s ), Vector3Scale( up, u ) ) );
    };
    for ( int i = 0; i < 4; ++i ) pipe( b, k, { corner( i, 0.0f ), corner( i, 1.0f ) }, thick );
    for ( int s = 0; s < n; ++s )
        for ( int i = 0; i < 4; ++i )
        {
            const float t0 = (float)s / n, t1 = (float)( s + 1 ) / n;
            pipe( b, k, { corner( i, s % 2 ? t1 : t0 ), corner( ( i + 1 ) % 4, s % 2 ? t0 : t1 ) }, thick * 0.55f );
            if ( s > 0 ) pipe( b, k, { corner( i, t0 ), corner( ( i + 1 ) % 4, t0 ) }, thick * 0.55f );
        }
}

void Level::PieceFrame::gauge( float x, float y, float z, float r, float at, bool hot )
{
    drum( m_kit.m_metal, Dark, x, y, z, r * 1.16f, 0.05f, 0.0f, 24 );
    drum( m_kit.m_enamel, { 214, 212, 200, 255 }, x, y, z + 0.035f, r, 0.025f, 0.0f, 24 );
    for ( int i = -3; i <= 3; ++i )
        box( m_kit.m_enamel, hot && i > 1 ? Color{ 214, 52, 36, 255 } : Color{ 60, 58, 56, 255 },
             by( by( place( x, y, z + 0.062f ), 0.0f, 0.0f, 0.0f, -i * 0.68f ), 0.0f, r * 0.84f, 0.0f ), r * 0.045f,
             r * 0.1f, 0.003f );
    box( m_kit.m_enamel, { 206, 60, 40, 255 },
         by( by( place( x, y, z + 0.066f ), 0.0f, 0.0f, 0.0f, -at * 2.1f ), 0.0f, r * 0.34f, 0.0f ), r * 0.05f,
         r * 0.4f, 0.004f );
    drum( m_kit.m_metal, Dark, x, y, z + 0.06f, r * 0.12f, 0.014f, 0.0f, 10 );
}

void Level::PieceFrame::wheel( Color k, float x, float y, float z, float r )
{
    drum( m_kit.m_metal, Steel, x, y, z - 0.16f, r * 0.12f, 0.18f, 0.0f, 10 );
    hoop( m_kit.m_enamel, k, x, y, z, r, 0.0f, 2.0f * PI, r * 0.1f );
    for ( int i = 0; i < 3; ++i )
        box( m_kit.m_enamel, k, by( place( x, y, z ), 0.0f, 0.0f, 0.0f, i * PI / 3.0f ), r * 0.98f, r * 0.055f,
             r * 0.05f );
}

bool Level::PieceFrame::outside( const std::string &name, unsigned v )
{
    const Color  Pale = { 206, 206, 198, 255 }, Slate = { 66, 72, 80, 255 }, Signal = { 224, 96, 36, 255 },
                 Oxide = { 160, 76, 44, 255 }, Blue = { 62, 96, 134, 255 }, Leaf = { 84, 128, 86, 255 };
    MeshBuilder &metal = m_kit.m_metal, &enamel = m_kit.m_enamel, &cloth = m_kit.m_cloth;
    m_painted = true;
    if ( name == "openrail" )
    {
        // A guard rail with a line locker and its small lamp.
        for ( float x : { -1.92f, 0.0f, 1.92f } )
        {
            box( metal, Iron, place( x, 0.03f, 0.16f ), 0.13f, 0.03f, 0.11f );
            box( enamel, Yellow, place( x, 0.55f, 0.16f ), 0.035f, 0.55f, 0.035f );
        }
        rod( enamel, Yellow, 0.0f, 1.09f, 0.16f, 0.035f, 3.95f, 10 );
        rod( enamel, Yellow, 0.0f, 0.62f, 0.16f, 0.024f, 3.95f, 8 );
        box( metal, Dark, place( 0.0f, 0.09f, 0.1f ), 1.94f, 0.07f, 0.012f );
        if ( v % 2 )
        {
            soft( enamel, Signal, place( 0.72f, 0.72f, 0.3f ), 0.24f, 0.3f, 0.11f, 0.03f );
            hoop( cloth, Pale, 0.72f, 0.74f, 0.44f, 0.15f, 0.0f, 2.0f * PI, 0.028f );
        }
        else
            for ( int i = 0; i < 3; ++i )
                hoop( cloth, i == 1 ? Signal : Pale, -0.8f + i * 0.09f, 0.72f, 0.24f + i * 0.02f, 0.2f, 0.0f, 2.0f * PI,
                      0.022f );
        glow( 1.92f, 1.16f, 0.16f, { 0.05f, 0.05f, 0.05f }, Amber );
        for ( float x : { -1.4f, 0.0f, 1.4f } ) block( x, 0.2f, 0.35f );
    }
    else if ( name == "openlash" )
    {
        // Crates on a skid under straps, hooked to the deck.
        box( metal, Iron, place( 0.0f, 0.07f, 0.95f ), 1.55f, 0.05f, 0.62f );
        for ( float x : { -1.2f, 0.0f, 1.2f } ) box( metal, Dark, place( x, 0.02f, 0.95f ), 0.1f, 0.03f, 0.66f );
        const Color a[3] = { Blue, Oxide, Leaf };
        soft( enamel, a[v % 3], place( -0.72f, 0.62f, 0.95f ), 0.74f, 0.5f, 0.54f, 0.04f );
        soft( enamel, Slate, place( 0.72f, 0.45f, 0.95f, 0.06f ), 0.62f, 0.33f, 0.5f, 0.04f );
        soft( enamel, Pale, place( 0.66f, 0.98f, 0.93f, -0.1f ), 0.44f, 0.2f, 0.38f, 0.03f );
        for ( float x : { -1.12f, -0.34f } )
        {
            box( cloth, Signal, place( x, 1.135f, 0.95f ), 0.045f, 0.012f, 0.58f );
            for ( float s : { -1.0f, 1.0f } )
                box( cloth, Signal, place( x, 0.6f, 0.95f + s * 0.56f, 0.0f, s * 0.06f ), 0.045f, 0.55f, 0.012f );
        }
        for ( float s : { -1.0f, 1.0f } )
            box( cloth, Signal, place( 0.9f, 0.66f, 0.95f + s * 0.51f ), 0.04f, 0.55f, 0.012f );
        box( cloth, Signal, place( 0.9f, 1.2f, 0.93f ), 0.04f, 0.012f, 0.5f );
        for ( float x : { -1.12f, -0.34f, 0.9f } )
            for ( float s : { -1.0f, 1.0f } )
                hoop( metal, Steel, x, 0.05f, 0.95f + s * 0.68f, 0.06f, 0.0f, PI, 0.016f );
        block( -0.75f, 0.95f, 0.8f );
        block( 0.72f, 0.95f, 0.72f );
    }
    else if ( name == "openbottles" )
    {
        // Six bottles in their rack, a chain across.
        const Color k = v % 3 == 0 ? Leaf : v % 3 == 1 ? Oxide : Blue;
        box( metal, Iron, place( 0.0f, 0.05f, 0.72f ), 0.86f, 0.05f, 0.46f );
        for ( float x : { -0.86f, 0.86f } )
            for ( float z : { 0.28f, 1.16f } ) box( metal, Dark, place( x, 0.75f, z ), 0.035f, 0.75f, 0.035f );
        for ( int i = 0; i < 6; ++i )
        {
            const float x = -0.54f + ( i % 3 ) * 0.54f, z = i < 3 ? 0.5f : 0.94f;
            lathe( enamel, k, x, 0.1f, z,
                   { { 0.2f, 0.0f },
                     { 0.21f, 0.05f },
                     { 0.21f, 1.12f },
                     { 0.15f, 1.26f },
                     { 0.07f, 1.32f },
                     { 0.0f, 1.33f } },
                   18 );
            cyl( metal, Steel, x, 1.42f, z, 0.05f, 0.12f, 8 );
            cyl( enamel, Pale, x, 1.02f, z, 0.214f, 0.07f, 18 );
        }
        for ( float y : { 0.55f, 1.2f } ) box( metal, Steel, place( 0.0f, y, 1.18f ), 0.86f, 0.025f, 0.018f );
        block( -0.4f, 0.7f, 0.62f );
        block( 0.4f, 0.7f, 0.62f );
    }
    else if ( name == "openwinch" )
    {
        // Its drum of cable, the motor, the cable over the edge's roller and down.
        box( metal, Dark, place( 0.0f, 0.07f, 1.0f ), 1.5f, 0.07f, 0.62f );
        for ( float x : { -0.84f, 0.84f } )
        {
            soft( enamel, Yellow, place( x, 0.55f, 1.0f ), 0.09f, 0.5f, 0.42f, 0.03f );
            rod( metal, Iron, x * 0.86f, 0.72f, 1.0f, 0.5f, 0.06f, 28 );
        }
        rod( metal, Steel, 0.0f, 0.72f, 1.0f, 0.3f, 1.44f, 24 );
        for ( int i = 0; i < 13; ++i )
            rod( metal, i % 2 ? Dark : Iron, -0.6f + i * 0.1f, 0.72f, 1.0f, 0.385f, 0.085f, 20 );
        soft( enamel, Slate, place( 1.24f, 0.56f, 1.0f ), 0.28f, 0.34f, 0.34f, 0.06f );
        for ( int i = 0; i < 4; ++i )
            box( metal, Dark, place( 1.53f, 0.36f + i * 0.13f, 1.0f ), 0.012f, 0.025f, 0.26f );
        rod( metal, Steel, 0.0f, 0.3f, 0.06f, 0.1f, 0.6f, 14 );
        for ( float x : { -0.34f, 0.34f } ) box( metal, Iron, place( x, 0.2f, 0.08f ), 0.035f, 0.2f, 0.14f );
        pipe( metal, Iron,
              { { 0.05f, 1.08f, 0.94f }, { 0.02f, 0.42f, 0.06f }, { 0.0f, 0.3f, -0.08f }, { 0.0f, -5.5f, -0.14f } },
              0.035f );
        soft( enamel, Slate, place( -1.3f, 0.62f, 1.2f, 0.0f, -0.3f ), 0.16f, 0.2f, 0.08f, 0.03f );
        box( metal, Dark, place( -1.3f, 0.25f, 1.16f ), 0.05f, 0.25f, 0.05f );
        glow( -1.36f, 0.72f, 1.27f, { 0.025f, 0.025f, 0.02f }, Green );
        glow( -1.24f, 0.72f, 1.27f, { 0.025f, 0.025f, 0.02f }, Red );
        block( -0.7f, 0.95f, 0.72f );
        block( 0.7f, 0.95f, 0.72f );
        block( 0.0f, 0.95f, 0.72f );
    }
    else if ( name == "opendavit" )
    {
        // A crane's post, its arm out over the edge, something hanging from it.
        cyl( metal, Iron, 0.0f, 0.0f, 0.75f, 0.46f, 0.1f, 20 );
        cyl( enamel, Yellow, 0.0f, 0.1f, 0.75f, 0.2f, 2.5f, 18 );
        cyl( metal, Steel, 0.0f, 2.56f, 0.75f, 0.27f, 0.22f, 18 );
        truss( enamel, Yellow, { 0.0f, 2.86f, 1.15f }, { 0.0f, 3.25f, -2.5f }, 0.13f, 0.03f );
        soft( metal, Dark, place( 0.0f, 2.8f, 1.32f ), 0.24f, 0.26f, 0.2f, 0.03f );
        pipe( metal, Dark, { { 0.0f, 3.2f, -2.35f }, { 0.0f, 1.2f, -2.35f } }, 0.02f );
        box( metal, Iron, place( 0.0f, 1.16f, -2.35f ), 0.08f, 0.1f, 0.06f );
        for ( float s : { -1.0f, 1.0f } )
            pipe( metal, Dark, { { 0.0f, 1.08f, -2.35f }, { s * 0.42f, 0.62f, -2.35f } }, 0.014f );
        soft( enamel, v % 2 ? Oxide : Blue, place( 0.0f, 0.3f, -2.35f, 0.4f ), 0.44f, 0.32f, 0.36f, 0.04f );
        glow( 0.0f, 3.45f, -2.45f, { 0.05f, 0.05f, 0.05f }, Red );
        block( 0.0f, 0.75f, 0.5f );
    }
    else if ( name == "openbeacon" )
    {
        // A floodlight mast: two heads looking in over the platform.
        box( metal, Iron, place( 0.0f, 0.06f, 0.55f ), 0.42f, 0.06f, 0.42f );
        truss( metal, Steel, { 0.0f, 0.1f, 0.55f }, { 0.0f, 4.3f, 0.55f }, 0.15f, 0.03f );
        box( metal, Dark, place( 0.0f, 4.35f, 0.55f ), 0.95f, 0.05f, 0.07f );
        for ( float x : { -0.62f, 0.62f } )
        {
            soft( metal, Dark, place( x, 4.18f, 0.72f, 0.0f, 0.75f ), 0.3f, 0.2f, 0.12f, 0.03f );
            for ( int i = 0; i < 3; ++i )
                glow( x - 0.18f + i * 0.18f, 4.05f, 0.85f, { 0.07f, 0.05f, 0.05f }, { 7.0f, 6.6f, 5.6f, 0.0f } );
        }
        glow( 0.0f, 4.52f, 0.55f, { 0.05f, 0.08f, 0.05f }, Red );
        light( 0.0f, 4.0f, 2.2f, "cold", 7.0f, 9.5f );
        soft( enamel, Slate, place( 0.0f, 0.8f, 0.78f ), 0.18f, 0.24f, 0.08f, 0.02f );
        block( 0.0f, 0.55f, 0.42f );
    }
    else if ( name == "openlocker" )
    {
        // A cabinet of gear by the way: air, lines, a lamp that says it is full.
        soft( enamel, v % 2 ? Signal : Pale, place( 0.0f, 0.92f, 0.5f ), 0.74f, 0.88f, 0.32f, 0.05f );
        box( metal, Dark, place( 0.0f, 0.05f, 0.5f ), 0.72f, 0.05f, 0.3f );
        for ( float x : { -0.36f, 0.36f } )
        {
            box( enamel, v % 2 ? Pale : Signal, place( x, 1.42f, 0.826f ), 0.3f, 0.05f, 0.006f );
            box( metal, Steel, place( x * 0.22f, 0.95f, 0.85f ), 0.02f, 0.16f, 0.03f );
            for ( int i = 0; i < 4; ++i )
                box( metal, Dark, place( x, 0.34f + i * 0.07f, 0.824f ), 0.2f, 0.012f, 0.006f );
        }
        box( metal, Dark, place( 0.0f, 0.95f, 0.822f ), 0.008f, 0.8f, 0.006f );
        glow( 0.0f, 1.7f, 0.83f, { 0.16f, 0.02f, 0.012f }, v % 2 ? Amber : Green );
        block( -0.35f, 0.5f, 0.46f );
        block( 0.35f, 0.5f, 0.46f );
    }
    else if ( name == "openvent" )
    {
        // A fan in the deck under its cage.
        cyl( metal, Dark, 0.0f, 0.0f, 0.0f, 0.95f, 0.18f, 28 );
        cyl( enamel, Yellow, 0.0f, 0.18f, 0.0f, 0.9f, 0.05f, 28 );
        cyl( metal, Black, 0.0f, 0.2f, 0.0f, 0.78f, 0.04f, 28 );
        for ( int i = 0; i < 5; ++i )
            box( metal, Steel,
                 MatrixMultiply( MatrixRotateX( 0.4f ),
                                 by( place( 0.0f, 0.27f, 0.0f, i * 1.2566f + 0.3f ), 0.38f, 0.0f, 0.0f ) ),
                 0.34f, 0.012f, 0.14f );
        cyl( metal, Iron, 0.0f, 0.22f, 0.0f, 0.14f, 0.1f, 14 );
        for ( float r : { 0.32f, 0.56f, 0.8f } ) arc( metal, Iron, 0.0f, 0.36f, 0.0f, r, 0.0f, 2.0f * PI, 0.014f );
        for ( int i = 0; i < 4; ++i )
            pipe( metal, Iron,
                  { { 0.86f * cosf( i * PI / 4.0f ), 0.34f, 0.86f * sinf( i * PI / 4.0f ) },
                    { -0.86f * cosf( i * PI / 4.0f ), 0.34f, -0.86f * sinf( i * PI / 4.0f ) } },
                  0.016f );
        block( 0.0f, 0.0f, 0.92f );
    }
    else if ( name == "openpipes" )
    {
        // Three lines on saddles, bending down over the edge; a valve on each.
        const Color k[3] = { Oxide, Pale, Blue };
        for ( float x : { -1.5f, 1.4f } ) box( metal, Dark, place( x, 0.16f, 0.9f ), 0.09f, 0.16f, 0.62f );
        for ( int i = 0; i < 3; ++i )
        {
            const float z = 0.5f + i * 0.4f, end = -1.92f + 0.0f * i;
            pipe( enamel, k[( i + v ) % 3],
                  { { end, 0.44f, z },
                    { 1.0f + i * 0.28f, 0.44f, z },
                    { 1.2f + i * 0.28f, 0.44f, z - 0.2f },
                    { 1.2f + i * 0.28f, 0.42f, 0.02f },
                    { 1.2f + i * 0.28f, 0.2f, -0.18f },
                    { 1.2f + i * 0.28f, -4.0f, -0.2f } },
                  0.13f );
            for ( float x : { -1.9f, -0.62f + i * 0.35f, 0.02f + i * 0.35f } )
                rod( metal, Steel, x, 0.44f, z, 0.19f, 0.07f, 16 );
            cyl( metal, Steel, -0.3f + i * 0.35f, 0.5f, z, 0.04f, 0.34f, 8 );
            arc( enamel, Signal, -0.3f + i * 0.35f, 0.86f, z, 0.17f, 0.0f, 2.0f * PI, 0.022f );
        }
        for ( float x : { -1.4f, -0.5f, 0.4f, 1.3f } ) block( x, 0.85f, 0.62f );
    }
    else
        return false;
    return true;
}

}   // namespace spaceopera
