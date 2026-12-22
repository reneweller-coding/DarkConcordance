/**
 * @file LevelBank.cpp
 * @brief   What the rooms of the core bank are known by (sets/bank.txt): a bank like any other, but for what lies in it.
 *          The tellers behind their bars, the open vault, the sorting carousel, the index drawers with the register;
 *          and what comes before and after: the chair they are taken out in, the emptied bodies on their rail; Mother
 *          Sevenfold's seven couches. All of it a station's: pressed metal, moulded shells, screens, amber paint.
 * @details Built with a piece's frame (LevelPieces.h).
 * @author  Rene Weller
 */
#include "LevelPieces.h"

namespace spaceopera
{

bool Level::PieceFrame::bank( const std::string &name, unsigned v )
{
    const Color   Brass = { 206, 160, 78, 255 }, Night = { 44, 42, 50, 255 }, Panel = { 128, 74, 44, 255 },
                  Slate = { 78, 48, 34, 255 }, Film = { 232, 222, 196, 255 }, White = { 226, 230, 230, 255 },
                  Crimson = { 148, 36, 40, 255 }, Slab = { 92, 98, 106, 255 }, Teal = { 70, 134, 134, 255 },
                  Shroud = { 176, 172, 160, 255 }, Pale = { 186, 168, 154, 255 };
    const Vector4 Core = { 0.6f, 2.2f, 3.6f, 0.0f }, Gold = { 5.0f, 3.2f, 1.1f, 0.0f },
                  Bright = { 5.6f, 6.0f, 6.2f, 0.0f };
    MeshBuilder  &metal = m_kit.m_metal, &enamel = m_kit.m_enamel, &cloth = m_kit.m_cloth;

    // A core: a stub of a cylinder, its light on top.
    auto core = [&]( float x, float y, float z, bool lit )
    {
        cyl( metal, Dark, x, y, z, 0.075f, 0.15f, 10 );
        if ( lit ) glow( x, y + 0.16f, z, { 0.045f, 0.015f, 0.045f }, Core );
    };
    // A working light: a bent arm, a strip.
    auto lamp = [&]( float x, float y, float z )
    {
        cyl( metal, Dark, x, y, z, 0.06f, 0.025f, 12 );
        pipe( metal, Steel, { { x, y, z }, { x, y + 0.36f, z - 0.04f }, { x, y + 0.42f, z + 0.1f } }, 0.014f );
        soft( metal, Dark, place( x, y + 0.42f, z + 0.12f ), 0.17f, 0.018f, 0.04f, 0.012f );
        glow( x, y + 0.397f, z + 0.12f, { 0.15f, 0.006f, 0.025f }, Bright );
    };

    m_painted = true;
    if ( name == "tellers" )
    {
        // The counter: three windows behind bars, a number over each.
        soft( enamel, Slate, place( 0.0f, 0.52f, 1.05f ), 2.9f, 0.52f, 0.3f, 0.03f );
        for ( int i = 0; i < 9; ++i )
            soft( enamel, Panel, place( -2.56f + i * 0.64f, 0.52f, 1.36f ), 0.25f, 0.36f, 0.02f, 0.02f );
        soft( enamel, White, place( 0.0f, 1.08f, 1.1f ), 2.98f, 0.045f, 0.44f, 0.03f );
        box( enamel, Brass, place( 0.0f, 0.06f, 1.37f ), 2.9f, 0.05f, 0.03f );
        box( enamel, Slate, place( 0.0f, 2.42f, 0.98f ), 2.96f, 0.12f, 0.1f );
        box( enamel, Brass, place( 0.0f, 2.3f, 1.0f ), 2.96f, 0.02f, 0.1f );
        for ( float x : { -2.9f, -0.97f, 0.97f, 2.9f } )
            box( enamel, Slate, place( x, 1.72f, 0.98f ), 0.08f, 0.62f, 0.08f );
        for ( int k = 0; k < 3; ++k )
        {
            const float x = -1.93f + k * 1.93f;
            for ( int i = 0; i < 9; ++i )
            {
                const float bx = x - 0.72f + i * 0.18f;
                cyl( metal, Steel, bx, i > 2 && i < 6 ? 1.46f : 1.12f, 0.98f, 0.016f, i > 2 && i < 6 ? 0.86f : 1.2f,
                     6 );
            }
            arc( enamel, Brass, x, 1.46f, 0.98f, 0.27f, 0.0f, PI, 0.02f );
            box( enamel, Brass, place( x, 1.46f, 0.98f ), 0.3f, 0.018f, 0.02f );
            soft( enamel, Night, place( x, 2.44f, 1.1f ), 0.24f, 0.1f, 0.03f, 0.02f );
            glow( x, 2.44f, 1.14f, { 0.13f, 0.035f, 0.006f }, k == (int)( v % 3u ) ? Green : Amber );
            if ( k != 1 ) lamp( x + 0.5f, 1.12f, 0.86f );
            for ( int i = 0; i < 3; ++i ) core( x - 0.4f + 0.18f * i, 1.12f, 1.28f, rnd( k * 5 + i ) > 0.3f );
            light( x, 1.7f, 1.9f, "soft", 1.9f, 3.4f );
        }
        someone( cloth, { 58, 62, 76, 255 }, Pale, -1.93f, 0.0f, 0.42f );
        for ( float x : { -2.4f, -1.45f, -0.5f, 0.5f, 1.45f, 2.4f } ) block( x, 1.05f, 0.55f );
    }
    else if ( name == "ropes" )
    {
        // Where one queues: posts with belts between them, the lanes and their arrows stencilled on the deck, the
        // machine with the numbers.
        for ( float s : { -1.0f, 1.0f } )
        {
            box( enamel, Brass, place( s * 0.62f, 0.005f, 0.0f ), 0.03f, 0.004f, 1.95f );
            for ( int i = 0; i < 4; ++i )
            {
                const float z = -1.68f + i * 1.12f;
                cyl( metal, Dark, s * 0.86f, 0.0f, z, 0.15f, 0.03f, 20 );
                cyl( metal, Steel, s * 0.86f, 0.0f, z, 0.032f, 0.98f, 10 );
                cyl( enamel, Brass, s * 0.86f, 0.88f, z, 0.045f, 0.12f, 12 );
                if ( i < 3 ) box( m_kit.m_hazard, WHITE, place( s * 0.86f, 0.93f, z + 0.56f ), 0.006f, 0.035f, 0.54f );
                block( s * 0.86f, z, 0.14f );
            }
        }
        for ( int i = 0; i < 3; ++i )
            for ( float s : { -1.0f, 1.0f } )
                box( enamel, Brass, place( s * 0.1f, 0.005f, 1.2f - 1.2f * i, s * 0.75f ), 0.028f, 0.004f, 0.17f );
        soft( enamel, Slate, place( 1.5f, 0.56f, 1.2f, -0.3f ), 0.2f, 0.56f, 0.16f, 0.05f );
        glow( 1.46f, 0.98f, 1.38f, { 0.1f, 0.06f, 0.02f }, Gold );
        box( enamel, Film, place( 1.47f, 0.76f, 1.37f, -0.3f, 0.3f ), 0.05f, 0.06f, 0.004f );
        block( 1.5f, 1.2f, 0.28f );
        light( 0.0f, 2.2f, 0.0f, "soft", 3.0f, 5.0f );
    }
    else if ( name == "waiting" )
    {
        // Moulded seats on a beam, the number that is being served: most who sat here had something to sell.
        box( metal, Iron, place( 0.0f, 0.34f, 0.4f ), 1.85f, 0.04f, 0.06f );
        for ( float x : { -1.4f, 0.0f, 1.4f } ) box( metal, Iron, place( x, 0.16f, 0.4f ), 0.04f, 0.17f, 0.2f );
        for ( int i = 0; i < 5; ++i )
        {
            const Color k = i == (int)( v % 5u ) ? Crimson : Teal;
            soft( enamel, k, place( -1.48f + i * 0.74f, 0.43f, 0.44f ), 0.3f, 0.045f, 0.27f, 0.04f );
            soft( enamel, k, place( -1.48f + i * 0.74f, 0.74f, 0.17f, 0.0f, -0.16f ), 0.3f, 0.29f, 0.04f, 0.04f );
        }
        soft( metal, Dark, place( 0.0f, 2.05f, 0.1f ), 0.66f, 0.3f, 0.06f, 0.04f );
        for ( int i = 0; i < 3; ++i )
            glow( -0.34f + i * 0.34f, 2.05f, 0.17f, { i == 1 ? 0.11f : 0.03f, 0.16f, 0.006f }, Amber );
        for ( float s : { -1.0f, 1.0f } )
            box( m_kit.m_hazard, WHITE, place( s * 0.6f, 2.05f, 0.165f ), 0.02f, 0.26f, 0.006f );
        // Somebody's kit bag.
        cloth.m_color = tone( cloth, Color{ 96, 104, 78, 255 } );
        cloth.cylinder( lieX( -1.8f, 0.17f, 1.0f ), 0.16f, 0.6f, 14 );
        for ( float x : { -1.65f, -1.35f } )
        {
            cloth.m_color = Black;
            cloth.cylinder( lieX( x - 0.02f, 0.17f, 1.0f ), 0.165f, 0.04f, 14 );
        }
        light( 0.0f, 2.0f, 1.2f, "soft", 2.4f, 4.0f );
        for ( float x : { -1.4f, -0.5f, 0.5f, 1.4f } ) block( x, 0.35f, 0.5f );
    }
    else if ( name == "husks" )
    {
        // What is left when a core is taken out, hung on its rail like coats: grey shifts, a number, a cheap core's
        // light behind the neck.
        for ( float s : { -1.0f, 1.0f } )
        {
            box( metal, Dark, place( s * 2.8f, 0.06f, 0.0f ), 0.1f, 0.06f, 0.6f );
            box( metal, Iron, place( s * 2.8f, 1.25f, 0.0f ), 0.05f, 1.2f, 0.05f );
        }
        box( metal, Iron, place( 0.0f, 2.45f, 0.0f ), 2.86f, 0.05f, 0.07f );
        const int gone = 1 + (int)( v % 4u );
        for ( int i = 0; i < 6; ++i )
        {
            const float x = -2.3f + i * 0.92f;
            pipe( metal, Steel, { { x, 2.42f, -0.06f }, { x, 1.72f, -0.16f } }, 0.02f );
            arc( metal, Steel, x, 1.5f, -0.02f, 0.29f, PI, 2.0f * PI, 0.022f );
            if ( i == gone ) continue;
            someone( cloth, Shroud, Pale, x, 0.05f, 0.0f, 0.12f * ( rnd( i ) - 0.5f ) );
            soft( cloth, Shroud, place( x, 0.72f, 0.0f ), 0.23f, 0.34f, 0.14f, 0.09f );
            glow( x, 1.78f, -0.16f, { 0.09f, 0.045f, 0.02f }, i % 3 == 2 ? Amber : Core );
            box( enamel, Film, place( x + 0.1f, 1.18f, 0.135f, 0.0f, 0.0f ), 0.05f, 0.035f, 0.004f );
        }
        light( -1.4f, 2.1f, 1.0f, "cold", 2.2f, 4.2f );
        light( 1.4f, 2.1f, 1.0f, "cold", 2.2f, 4.2f );
        for ( float x : { -2.5f, -1.5f, -0.5f, 0.5f, 1.5f, 2.5f } ) block( x, 0.0f, 0.45f );
    }
    else if ( name == "extractor" )
    {
        // The chair: straps, a crown of needles that comes down from its arm, a tray with what comes out.
        cyl( enamel, Slab, 0.0f, 0.0f, 0.0f, 1.3f, 0.08f, 36 );
        cyl( metal, Iron, 0.0f, 0.08f, 0.0f, 0.3f, 0.36f, 20 );
        soft( enamel, White, place( 0.0f, 0.55f, 0.1f ), 0.36f, 0.09f, 0.42f, 0.06f );
        soft( enamel, White, place( 0.0f, 1.0f, -0.42f, 0.0f, -0.42f ), 0.36f, 0.5f, 0.08f, 0.06f );
        soft( cloth, Teal, place( 0.0f, 0.66f, 0.1f ), 0.3f, 0.05f, 0.38f, 0.04f );
        soft( cloth, Teal, place( 0.0f, 1.03f, -0.34f, 0.0f, -0.42f ), 0.3f, 0.44f, 0.05f, 0.04f );
        soft( cloth, Teal, place( 0.0f, 0.4f, 0.72f, 0.0f, 0.75f ), 0.28f, 0.06f, 0.32f, 0.04f );
        for ( float s : { -1.0f, 1.0f } )
        {
            soft( enamel, Slab, place( s * 0.45f, 0.82f, 0.12f ), 0.07f, 0.04f, 0.32f, 0.03f );
            box( cloth, Slate, place( s * 0.45f, 0.87f, 0.3f ), 0.085f, 0.02f, 0.05f );
        }
        box( cloth, Slate, place( 0.0f, 1.02f, -0.27f, 0.0f, -0.42f ), 0.38f, 0.04f, 0.02f );
        // Its crown.
        pipe( metal, Steel,
              { { 1.05f, 0.08f, -0.85f }, { 1.05f, 2.2f, -0.85f }, { 0.55f, 2.5f, -0.75f }, { 0.0f, 2.38f, -0.68f } },
              0.06f );
        cyl( enamel, White, 0.0f, 2.12f, -0.68f, 0.2f, 0.26f, 24 );
        arc( enamel, Brass, 0.0f, 1.94f, -0.66f, 0.3f, 0.0f, 2.0f * PI, 0.035f );
        for ( int i = 0; i < 10; ++i )
        {
            const float c = cosf( i * PI / 5.0f ), s = sinf( i * PI / 5.0f );
            pipe( metal, Steel, { { 0.3f * c, 1.94f, -0.66f + 0.3f * s }, { 0.12f * c, 1.68f, -0.64f + 0.12f * s } },
                  0.01f );
        }
        glow( 0.0f, 2.08f, -0.45f, { 0.12f, 0.03f, 0.012f }, Red );
        // The tray, the screen.
        cyl( metal, Iron, -1.05f, 0.0f, 0.3f, 0.05f, 0.82f, 10 );
        soft( metal, Steel, place( -1.05f, 0.84f, 0.3f, 0.2f ), 0.34f, 0.02f, 0.25f, 0.02f );
        for ( int i = 0; i < 5; ++i ) core( -1.24f + 0.19f * ( i % 3 ), 0.86f, 0.2f + 0.2f * ( i / 3 ), i != 1 );
        for ( int i = 0; i < 3; ++i )
            pipe( metal, Steel, { { -0.9f + 0.06f * i, 0.87f, 0.32f }, { -0.88f + 0.06f * i, 0.87f, 0.48f } }, 0.008f );
        cyl( metal, Iron, 1.15f, 0.0f, 0.35f, 0.05f, 1.2f, 10 );
        show( "med", place( 1.15f, 1.42f, 0.36f, -0.35f, -0.3f ), 0.0f, 0.4f, 0.27f, 0.02f, false );
        box( metal, Dark, place( 1.15f, 1.42f, 0.34f, -0.35f, -0.3f ), 0.43f, 0.3f, 0.02f );
        light( 0.0f, 2.7f, 0.0f, "white", 4.0f, 4.6f );
        light( -0.9f, 1.4f, 0.9f, "cold", 1.6f, 3.0f );
        block( 0.0f, -0.2f, 0.75f );
        block( 0.0f, 0.5f, 0.55f );
        block( -1.05f, 0.3f, 0.32f );
        block( 1.15f, 0.35f, 0.3f );
    }
    else if ( name == "vaultdoor" )
    {
        // The strongroom, open: its door swung aside, a hand's breadth of steel after another, bolts all round; the
        // shelves within shine.
        box( metal, Slab, place( 0.0f, 1.5f, 0.1f ), 1.98f, 1.5f, 0.1f );
        drum( enamel, Slab, -0.45f, 1.42f, 0.2f, 1.36f, 0.12f, 0.0f, 40 );
        drum( enamel, Brass, -0.45f, 1.42f, 0.31f, 1.24f, 0.03f, 0.0f, 40 );
        drum( enamel, { 18, 22, 32, 255 }, -0.45f, 1.42f, 0.33f, 1.16f, 0.02f, 0.0f, 40 );
        for ( int j = 0; j < 5; ++j )
        {
            const float y = 0.66f + j * 0.38f,
                        half = sqrtf( fmaxf( 0.0f, 1.12f * 1.12f - ( y - 1.42f ) * ( y - 1.42f ) ) );
            box( metal, Iron, place( -0.45f, y - 0.09f, 0.36f ), half, 0.018f, 0.02f );
            for ( int i = 0; i < 11; ++i )
            {
                const float x = -1.0f + i * 0.2f;
                if ( fabsf( x ) < half - 0.08f )
                    glow( -0.45f + x, y, 0.37f, { 0.045f, 0.06f, 0.006f }, rnd( j * 13 + i ) > 0.2f ? Core : Gold );
            }
        }
        // The door.
        const float X = 1.32f, Z = 1.08f, Turn = -1.12f;
        drum( enamel, Slab, X, 1.42f, Z, 1.2f, 0.16f, Turn, 40 );
        drum( enamel, Night, X - 0.13f * sinf( -Turn ), 1.42f, Z + 0.13f * cosf( Turn ), 1.06f, 0.12f, Turn, 40 );
        drum( enamel, Slab, X - 0.24f * sinf( -Turn ), 1.42f, Z + 0.24f * cosf( Turn ), 0.8f, 0.06f, Turn, 40 );
        const Matrix face = place( X - 0.33f * sinf( -Turn ), 1.42f, Z + 0.33f * cosf( Turn ), Turn );
        for ( int i = 0; i < 12; ++i )
        {
            const Matrix out = MatrixMultiply( MatrixRotateZ( i * PI / 6.0f ), face );
            box( enamel, Brass, MatrixMultiply( MatrixTranslate( 0.0f, 0.93f, -0.08f ), out ), 0.05f, 0.17f, 0.05f );
        }
        for ( int i = 0; i < 5; ++i )
        {
            const Matrix out = MatrixMultiply( MatrixRotateZ( i * PI * 0.4f ), face );
            box( enamel, Brass, MatrixMultiply( MatrixTranslate( 0.0f, 0.2f, 0.05f ), out ), 0.028f, 0.24f, 0.025f );
        }
        enamel.m_color = tone( enamel, Brass );
        enamel.cylinder( MatrixMultiply( MatrixRotateX( PI * 0.5f ), face ), 0.12f, 0.12f, 18 );
        light( -0.45f, 1.5f, 1.3f, "cold", 4.4f, 5.0f );
        light( 0.6f, 2.4f, 1.8f, "soft", 2.6f, 4.4f );
        for ( float x : { -1.6f, -0.8f, 0.0f, 0.8f, 1.6f } ) block( x, 0.1f, 0.5f );
        block( X, Z, 0.55f );
        block( X + 0.3f, Z + 0.55f, 0.4f );
    }
    else if ( name == "coresorter" )
    {
        // The counting carousel: the cores go round on it and drop, class by class, into three bins.
        for ( float s : { -1.0f, 1.0f } )
        {
            box( metal, Dark, place( 0.0f, 0.78f, s * 0.78f ), 1.7f, 0.05f, 0.24f );
            box( enamel, Teal, place( 0.0f, 0.82f, s * 1.04f ), 1.7f, 0.09f, 0.025f );
            box( enamel, Teal, place( 0.0f, 0.82f, s * 0.52f ), 1.7f, 0.09f, 0.025f );
            arc( enamel, Teal, s * 1.7f, 0.82f, 0.0f, 1.04f, s > 0.0f ? -PI * 0.5f : PI * 0.5f,
                 s > 0.0f ? PI * 0.5f : PI * 1.5f, 0.06f );
            arc( metal, Dark, s * 1.7f, 0.76f, 0.0f, 0.78f, s > 0.0f ? -PI * 0.5f : PI * 0.5f,
                 s > 0.0f ? PI * 0.5f : PI * 1.5f, 0.2f );
            for ( float x : { -1.4f, 0.0f, 1.4f } )
                box( metal, Iron, place( x, 0.36f, s * 0.78f ), 0.05f, 0.36f, 0.05f );
            for ( int i = 0; i < 8; ++i )
                core( -1.6f + i * 0.45f, 0.83f, s * 0.78f, rnd( i + ( s > 0 ? 9 : 0 ) ) > 0.12f );
        }
        for ( int i = 0; i < 3; ++i )
        {
            core( 1.7f + 0.78f * cosf( -0.9f + 0.9f * i ), 0.94f, 0.78f * sinf( -0.9f + 0.9f * i ), true );
            core( -1.7f - 0.78f * cosf( -0.9f + 0.9f * i ), 0.94f, 0.78f * sinf( -0.9f + 0.9f * i ), i != 1 );
        }
        // In its middle the head that reads them, the counter.
        soft( enamel, Slate, place( 0.0f, 0.95f, 0.0f ), 0.95f, 0.95f, 0.36f, 0.08f );
        box( enamel, Brass, place( 0.0f, 1.92f, 0.0f ), 1.0f, 0.03f, 0.4f );
        show( "lots", place( 0.0f, 1.42f, 0.375f, 0.0f, -0.08f ), 0.0f, 0.56f, 0.37f, 0.02f, false );
        pipe( metal, Steel, { { -0.95f, 1.6f, 0.2f }, { -1.25f, 1.6f, 0.6f }, { -1.25f, 1.16f, 0.78f } }, 0.045f );
        glow( -1.25f, 1.12f, 0.78f, { 0.09f, 0.03f, 0.09f }, Red );
        const Color   bin[3] = { { 60, 128, 92, 255 }, { 206, 160, 78, 255 }, { 168, 60, 48, 255 } };
        const Vector4 mark[3] = { Green, Amber, Red };
        for ( int i = 0; i < 3; ++i )
        {
            const float x = -0.9f + i * 0.9f;
            soft( enamel, bin[i], place( x, 0.27f, 1.52f ), 0.34f, 0.27f, 0.28f, 0.04f );
            for ( int k = 0; k < 4 - i; ++k )
                core( x - 0.16f + 0.2f * ( k % 2 ), 0.5f, 1.42f + 0.2f * ( k / 2 ), k != i );
            glow( x, 0.3f, 1.815f, { 0.12f, 0.03f, 0.006f }, mark[i] );
        }
        light( 0.0f, 2.3f, 1.4f, "soft", 3.2f, 5.0f );
        light( -1.6f, 1.6f, 0.9f, "cold", 1.8f, 3.6f );
        for ( float x : { -2.2f, -1.2f, 0.0f, 1.2f, 2.2f } )
            for ( float z : { -0.6f, 0.6f } ) block( x, z, 0.62f );
        for ( float x : { -0.9f, 0.0f, 0.9f } ) block( x, 1.5f, 0.4f );
    }
    else if ( name == "cardwall" )
    {
        // The index, drawer over drawer up to the ceiling, a light on each that is taken; a ladder on its rail.
        soft( enamel, Slate, place( 0.0f, 1.38f, 0.26f ), 1.96f, 1.38f, 0.26f, 0.03f );
        const int open = 12 + (int)( v % 9u );
        for ( int j = 0; j < 9; ++j )
            for ( int i = 0; i < 9; ++i )
            {
                const float x = -1.68f + i * 0.42f, y = 0.24f + j * 0.285f;
                const bool  out = j * 9 + i == open + 9;
                const float z = out ? 0.86f : 0.53f;
                box( enamel, Panel, place( x, y, z ), 0.185f, 0.12f, 0.014f );
                box( enamel, Brass, place( x, y + 0.03f, z + 0.02f ), 0.075f, 0.03f, 0.006f );
                box( metal, Steel, place( x, y - 0.06f, z + 0.025f ), 0.07f, 0.01f, 0.012f );
                if ( rnd( (unsigned)( j * 9 + i ) + v ) > 0.55f )
                    glow( x + 0.14f, y + 0.07f, z + 0.016f, { 0.014f, 0.014f, 0.004f },
                          rnd( (unsigned)( j * 9 + i ) ) > 0.25f ? Green : Red );
                if ( out )
                {
                    for ( float s : { -0.17f, 0.17f } )
                        box( enamel, Slate, place( x + s, y, 0.7f ), 0.01f, 0.1f, 0.16f );
                    box( enamel, Film, place( x, y + 0.03f, 0.7f ), 0.15f, 0.1f, 0.13f );
                }
            }
        box( enamel, Brass, place( 0.0f, 2.62f, 0.6f ), 1.96f, 0.02f, 0.02f );
        for ( float s : { -0.2f, 0.2f } )
            pipe( metal, Steel, { { 1.05f + s, 0.02f, 1.35f }, { 1.05f + s, 2.66f, 0.62f } }, 0.03f );
        for ( int i = 1; i < 9; ++i )
            box( metal, Steel, place( 1.05f, i * 0.29f, 1.35f - 0.081f * i ), 0.2f, 0.014f, 0.035f );
        light( -0.7f, 2.0f, 1.5f, "soft", 2.8f, 4.4f );
        light( 1.0f, 1.2f, 1.6f, "green", 1.0f, 2.6f );
        for ( float x : { -1.5f, -0.5f, 0.5f, 1.5f } ) block( x, 0.25f, 0.55f );
        block( 1.05f, 1.15f, 0.3f );
    }
    else if ( name == "ledger" )
    {
        // The register itself: a slanted table of glass one stands before, a line for each, what is sold in red.
        cyl( metal, Dark, 0.0f, 0.0f, 0.0f, 0.62f, 0.08f, 28 );
        for ( float s : { -1.0f, 1.0f } )
            soft( enamel, Slate, place( s * 0.5f, 0.5f, -0.05f ), 0.09f, 0.46f, 0.26f, 0.04f );
        box( metal, Iron, place( 0.0f, 0.4f, -0.05f ), 0.5f, 0.03f, 0.05f );
        const Matrix top = place( 0.0f, 1.12f, 0.0f, 0.0f, -0.98f );
        soft( metal, Dark, top, 0.98f, 0.62f, 0.05f, 0.04f );
        show( "register", top, 0.0f, 0.9f, 0.54f, 0.058f, false );
        for ( float s : { -1.0f, 1.0f } )
        {
            box( enamel, Brass, MatrixMultiply( MatrixTranslate( s * 0.94f, 0.0f, 0.055f ), top ), 0.018f, 0.56f,
                 0.006f );
            lamp( s * 0.8f, 1.28f, -0.42f );
        }
        pipe( metal, Black, { { 0.0f, 0.5f, -0.3f }, { 0.1f, 0.06f, -0.62f }, { 0.1f, 0.03f, -0.98f } }, 0.045f );
        light( 0.0f, 1.9f, 0.5f, "soft", 3.0f, 4.2f );
        block( 0.0f, 0.0f, 0.8f );
    }
    else if ( name == "portraits" )
    {
        // Mother Sevenfold on seven screens: seven faces, the same red scarf, the same look.
        const Color skin[7] = { { 222, 184, 156, 255 }, { 128, 88, 64, 255 },   { 202, 162, 120, 255 },
                                { 176, 128, 96, 255 },  { 232, 200, 178, 255 }, { 96, 66, 52, 255 },
                                { 190, 150, 118, 255 } };
        const Color hair[7] = { { 200, 200, 200, 255 }, { 30, 26, 26, 255 }, { 122, 62, 34, 255 }, { 52, 38, 34, 255 },
                                { 206, 168, 96, 255 },  { 24, 22, 24, 255 }, { 96, 92, 92, 255 } };
        for ( int i = 0; i < 7; ++i )
        {
            const float x = -2.52f + i * 0.84f, y = 1.75f + ( i == 3 ? 0.14f : 0.0f ), k = i == 3 ? 1.18f : 1.0f;
            soft( metal, Dark, place( x, y, 0.05f ), 0.33f * k, 0.46f * k, 0.05f, 0.04f );
            box( enamel, { 40, 58, 54, 255 }, place( x, y, 0.095f ), 0.27f * k, 0.4f * k, 0.006f );
            soft( enamel, Night, place( x, y - 0.27f * k, 0.1f ), 0.21f * k, 0.13f * k, 0.02f, 0.02f );
            soft( enamel, Crimson, place( x, y - 0.13f * k, 0.11f ), 0.12f * k, 0.045f * k, 0.025f, 0.02f );
            ball( enamel, hair[i], x, y + 0.1f * k, 0.1f, { 0.13f * k, 0.17f * k, 0.025f }, 0.0f, 9 );
            ball( enamel, skin[i], x, y + 0.05f * k, 0.12f, { 0.095f * k, 0.13f * k, 0.025f }, 0.0f, 9 );
            for ( float s : { -1.0f, 1.0f } )
                glow( x + s * 0.035f * k, y + 0.075f * k, 0.147f, { 0.012f, 0.009f, 0.004f }, Bright );
            glow( x, y + 0.53f * k, 0.13f, { 0.16f, 0.008f, 0.012f }, i == 3 ? Gold : Core );
            for ( int j = 0; j < 7; ++j )
                box( enamel, { 26, 40, 40, 255 }, place( x, y - 0.36f * k + 0.12f * k * j, 0.103f ), 0.27f * k, 0.004f,
                     0.002f );
        }
        soft( enamel, Slate, place( 0.0f, 0.78f, 0.26f ), 2.7f, 0.04f, 0.24f, 0.02f );
        for ( float x : { -2.5f, -0.85f, 0.85f, 2.5f } )
            box( enamel, Slate, place( x, 0.38f, 0.26f ), 0.05f, 0.38f, 0.18f );
        for ( int i = 0; i < 7; ++i )
        {
            const float x = -2.52f + i * 0.84f;
            soft( enamel, Night, place( x, 0.87f, 0.28f ), 0.13f, 0.05f, 0.11f, 0.03f );
            pipe( enamel, Crimson, { { x - 0.15f, 0.98f, 0.28f }, { x, 0.95f, 0.28f }, { x + 0.15f, 0.98f, 0.28f } },
                  0.03f );
        }
        light( -1.5f, 2.0f, 1.1f, "soft", 2.2f, 4.0f );
        light( 1.5f, 2.0f, 1.1f, "soft", 2.2f, 4.0f );
        for ( float x : { -2.4f, -1.4f, -0.5f, 0.5f, 1.4f, 2.4f } ) block( x, 0.2f, 0.48f );
    }
    else if ( name == "sevenseats" )
    {
        // Her place: seven couches in a bow on two steps, no two the same height, one cable from each up into the knot;
        // behind them the wall of cores like a sky at night.
        box( enamel, { 20, 22, 34, 255 }, place( 0.0f, 1.55f, 0.1f ), 5.8f, 1.5f, 0.08f );
        for ( int i = 0; i < 190; ++i )
        {
            const float q = rnd( i * 3 + 2 );
            glow( -5.6f + 11.2f * rnd( i * 3 ), 0.4f + 2.5f * rnd( i * 3 + 1 ), 0.2f,
                  { 0.018f + 0.02f * q, 0.018f + 0.02f * q, 0.006f }, q > 0.86f ? Gold : ( q < 0.07f ? Red : Core ) );
        }
        for ( int i = 0; i < 9; ++i ) box( enamel, Brass, place( -5.6f + i * 1.4f, 1.55f, 0.2f ), 0.03f, 1.5f, 0.03f );
        box( enamel, Night, place( 0.0f, 0.08f, 1.75f ), 5.4f, 0.08f, 1.6f );
        box( enamel, Slab, place( 0.0f, 0.23f, 1.5f ), 4.7f, 0.07f, 1.2f );
        box( enamel, Brass, place( 0.0f, 0.165f, 3.32f ), 5.4f, 0.008f, 0.05f );
        glow( 0.0f, 0.08f, 3.36f, { 5.3f, 0.014f, 0.01f }, Gold );
        for ( int i = 0; i < 7; ++i )
        {
            const float  a = ( i - 3 ) * 0.36f, x = 4.05f * sinf( a ) * 1.05f,
                         z = 0.55f + 1.7f * ( cosf( a * 1.2f ) ) * 0.62f;
            const float  h = 0.92f + 0.36f * ( i == 3 ? 1.0f : rnd( i + 50 ) * 0.8f );
            const Matrix m = place( x, 0.3f, z, -a * 0.75f );
            auto         on = [&]( float px, float py, float pz )
            { return MatrixMultiply( MatrixTranslate( px, py, pz ), m ); };
            cyl( metal, Iron, x, 0.3f, z, 0.13f, 0.34f, 14 );
            soft( enamel, Shroud, on( 0.0f, 0.4f, 0.05f ), 0.37f, 0.09f, 0.38f, 0.08f );
            soft( enamel, Shroud, on( 0.0f, h + 0.06f, -0.3f ), 0.38f, h - 0.1f, 0.1f, 0.09f );
            soft( cloth, Crimson, on( 0.0f, 0.51f, 0.05f ), 0.29f, 0.06f, 0.32f, 0.05f );
            soft( cloth, Crimson, on( 0.0f, h * 0.9f, -0.2f ), 0.28f, h * 0.62f, 0.06f, 0.05f );
            soft( cloth, Night, on( 0.0f, 2.0f * h - 0.22f, -0.19f ), 0.2f, 0.12f, 0.07f, 0.05f );
            for ( float s : { -1.0f, 1.0f } )
            {
                soft( metal, Dark, on( s * 0.4f, 0.72f, 0.02f ), 0.05f, 0.035f, 0.3f, 0.03f );
                box( cloth, Black, on( s * 0.13f, h * 0.9f, -0.135f ), 0.022f, h * 0.55f, 0.006f );
            }
            const Vector3 top = Vector3Transform( { 0.0f, 2.0f * h + 0.05f, -0.3f }, m );
            m_kit.m_glows.push_back( { top, { 0.06f, 0.06f, 0.06f }, Core } );
            pipe( metal, Black,
                  { { x, 0.35f + 2.0f * h, z - 0.3f }, { x * 0.7f, 2.95f, 1.0f }, { x * 0.2f, 3.1f, 1.9f } }, 0.03f );
            block( x, z, 0.5f );
        }
        light( 0.0f, 2.4f, 2.8f, "soft", 4.2f, 7.0f );
        for ( float s : { -1.0f, 1.0f } ) light( s * 3.6f, 1.9f, 2.4f, "cold", 3.0f, 5.5f );
        for ( float x : { -5.2f, 5.2f } ) block( x, 0.3f, 0.6f );
    }
    else if ( name == "knot" )
    {
        // Where the seven become one: a sheaf of cables from floor to ceiling, a ring of seven lights round it.
        cyl( metal, Dark, 0.0f, 0.0f, 0.0f, 1.1f, 0.1f, 32 );
        for ( int i = 0; i < 14; ++i )
        {
            const float a = i * PI / 7.0f, b = a + 1.1f;
            pipe( metal, i % 3 ? Black : Iron,
                  { { 0.85f * cosf( a ), 0.08f, 0.85f * sinf( a ) },
                    { 0.3f * cosf( b ), 0.75f, 0.3f * sinf( b ) },
                    { 0.2f * cosf( b + 0.6f ), 1.6f, 0.2f * sinf( b + 0.6f ) },
                    { 0.42f * cosf( b + 1.4f ), 3.1f, 0.42f * sinf( b + 1.4f ) } },
                  0.055f );
        }
        arc( enamel, Brass, 0.0f, 1.62f, 0.0f, 0.5f, 0.0f, 2.0f * PI, 0.05f );
        for ( int i = 0; i < 7; ++i )
        {
            const float a = i * 2.0f * PI / 7.0f;
            ball( enamel, Brass, 0.5f * cosf( a ), 1.62f, 0.5f * sinf( a ), { 0.09f, 0.09f, 0.09f }, 0.0f, 7 );
            glow( 0.58f * cosf( a ), 1.62f, 0.58f * sinf( a ), { 0.045f, 0.045f, 0.045f }, Core );
        }
        light( 0.0f, 1.8f, 0.0f, "cold", 4.0f, 5.5f );
        block( 0.0f, 0.0f, 0.75f );
    }
    else if ( name == "scrapcage" )
    {
        // Rack nought: what no one buys, thrown on a heap behind wire. Here and there one is still on.
        for ( float x : { -1.85f, -0.62f, 0.62f, 1.85f } )
            box( metal, Iron, place( x, 0.75f, 1.62f ), 0.035f, 0.75f, 0.035f );
        for ( float s : { -1.85f, 1.85f } )
            for ( float z : { 0.1f, 0.85f } ) box( metal, Iron, place( s, 0.75f, z ), 0.035f, 0.75f, 0.035f );
        for ( int i = 0; i < 8; ++i )
        {
            const float y = 0.12f + i * 0.19f;
            pipe( metal, Steel, { { -1.85f, y, 0.1f }, { -1.85f, y, 1.62f }, { 1.85f, y, 1.62f }, { 1.85f, y, 0.1f } },
                  0.011f );
        }
        for ( int i = 0; i < 24; ++i )
            pipe( metal, Steel, { { -1.85f + i * 0.16f, 0.05f, 1.62f }, { -1.85f + i * 0.16f, 1.48f, 1.62f } },
                  0.008f );
        for ( int i = 0; i < 90; ++i )
        {
            const float x = 3.3f * ( rnd( i ) - 0.5f ), z = 0.2f + 1.2f * rnd( i + 200 );
            const float y = ( 0.62f - 0.3f * fabsf( x ) - 0.3f * fabsf( z - 0.6f ) ) * rnd( i + 400 );
            metal.m_color = i % 4 ? Dark : Iron;
            metal.cylinder( MatrixMultiply( MatrixRotateZ( 3.0f * rnd( i + 600 ) ),
                                            place( x, fmaxf( 0.07f, y ), z, 6.0f * rnd( i + 800 ) ) ),
                            0.07f, 0.16f, 8 );
            if ( i % 11 == 0 ) glow( x, fmaxf( 0.1f, y ) + 0.09f, z, { 0.03f, 0.03f, 0.03f }, i % 2 ? Amber : Core );
        }
        soft( enamel, Night, place( 0.0f, 2.05f, 0.1f ), 0.34f, 0.34f, 0.04f, 0.04f );
        arc( enamel, Brass, 0.0f, 2.05f, 0.16f, 0.0f, 0.0f, 1.0f, 0.01f );
        for ( float s : { -1.0f, 1.0f } ) glow( s * 0.14f, 2.05f, 0.15f, { 0.02f, 0.18f, 0.006f }, Amber );
        for ( float s : { -1.0f, 1.0f } ) glow( 0.0f, 2.05f + s * 0.18f, 0.15f, { 0.14f, 0.02f, 0.006f }, Amber );
        light( 0.0f, 1.7f, 1.2f, "amber", 2.0f, 4.0f );
        for ( float x : { -1.5f, -0.5f, 0.5f, 1.5f } ) block( x, 0.85f, 0.85f );
    }
    else
        return false;
    return true;
}

}   // namespace spaceopera
