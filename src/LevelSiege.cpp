/**
 * @file LevelSiege.cpp
 * @brief   Velm in its last week (sets/siege.txt): what people pile up, carry off and leave behind. Barricades across the
 *          lanes, the caretaker's gun nests, pressure shelters in the holds, camp beds; the Concession's desk where one
 *          signs, its posters; the board on which one bulkhead after the other goes red.
 * @details Built with a piece's frame (LevelPieces.h). The lanes, shops and stores themselves are the market's
 *          (LevelMarket.cpp).
 * @author  Rene Weller
 */
#include "LevelPieces.h"

namespace spaceopera
{

bool Level::PieceFrame::siege( const std::string &name, unsigned v )
{
    const Color   Foil = { 196, 200, 204, 255 }, Foam = { 214, 122, 50, 255 }, Char = { 30, 27, 26, 255 },
                  Red_ = { 176, 58, 44, 255 }, Teal = { 66, 122, 126, 255 }, Linen = { 222, 220, 210, 255 },
                  Olive = { 112, 118, 78, 255 }, Skin = { 192, 150, 120, 255 }, White = { 226, 230, 230, 255 },
                  Slate = { 70, 80, 92, 255 }, Mustard = { 206, 160, 74, 255 };
    const Vector4 Ember = { 6.0f, 1.8f, 0.35f, 0.0f }, Warm = { 5.0f, 3.2f, 1.4f, 0.0f },
                  Bright = { 5.6f, 6.0f, 6.2f, 0.0f };
    MeshBuilder  &metal = m_kit.m_metal, &enamel = m_kit.m_enamel, &cloth = m_kit.m_cloth;

    // A bale of hull insulation, strapped: what a station has in plenty and what stops a slug.
    auto bale = [&]( float x, float y, float z, float turn, unsigned i )
    {
        const float  q = rnd( i + 300 );
        const Matrix m = place( x, y + 0.2f, z, turn + 0.14f * ( q - 0.5f ) );
        soft( cloth, q > 0.66f ? Foam : Foil, m, 0.42f, 0.19f, 0.27f, 0.08f );
        for ( float e : { -0.2f, 0.2f } )
            box( metal, Black, MatrixMultiply( MatrixTranslate( e, 0.0f, 0.0f ), m ), 0.022f, 0.195f, 0.276f );
    };
    // A plate cut out of a deck, its edge raw, its paint half gone.
    auto plate = [&]( const Matrix &m, float w, float h, Color k )
    {
        box( metal, Iron, m, w, h, 0.03f );
        box( enamel, k, MatrixMultiply( MatrixTranslate( 0.0f, 0.0f, 0.032f ), m ), w * 0.93f, h * 0.9f, 0.004f );
        for ( float s : { -1.0f, 1.0f } )
            for ( float u : { -1.0f, 1.0f } )
                box( metal, Steel, MatrixMultiply( MatrixTranslate( s * w * 0.84f, u * h * 0.78f, 0.04f ), m ), 0.025f,
                     0.025f, 0.01f );
    };
    // What one may take along: a kit box with a grip, or a kit bag.
    auto kit = [&]( float x, float y, float z, float turn, Color k, float s )
    {
        const Matrix m = place( x, y + 0.2f * s, z, turn );
        soft( enamel, k, m, 0.34f * s, 0.2f * s, 0.22f * s, 0.04f );
        for ( float e : { -0.18f, 0.18f } )
            box( metal, Iron, MatrixMultiply( MatrixTranslate( e * s, 0.0f, 0.0f ), m ), 0.018f, 0.206f * s,
                 0.226f * s );
        box( metal, Dark, MatrixMultiply( MatrixTranslate( 0.0f, 0.0f, 0.23f * s ), m ), 0.09f * s, 0.03f, 0.02f );
        box( enamel, White, MatrixMultiply( MatrixTranslate( 0.0f, 0.1f * s, 0.222f * s ), m ), 0.1f * s, 0.035f * s,
             0.004f );
    };
    auto bag = [&]( float x, float y, float z, float turn, Color k, float s )
    {
        const Matrix m =
            MatrixMultiply( MatrixMultiply( MatrixRotateZ( -PI * 0.5f ), MatrixTranslate( -0.36f * s, 0.0f, 0.0f ) ),
                            place( x, y + 0.17f * s, z, turn ) );
        cloth.m_color = tone( cloth, k );
        cloth.cylinder( m, 0.17f * s, 0.72f * s, 14 );
        cloth.m_color = Black;
        for ( float e : { 0.16f, 0.52f } )
            cloth.cylinder( MatrixMultiply( MatrixTranslate( 0.0f, e * s, 0.0f ), m ), 0.176f * s, 0.045f, 14 );
    };

    m_painted = true;
    if ( name == "barricade" )
    {
        // Across the lane: plates cut out of the deck, a container's door, bales of insulation in front, a cargo net
        // over it all; a warning lamp somebody hung on it.
        for ( int j = 0; j < 2; ++j )
            for ( int i = 0; i < 6 - j; ++i )
                bale( -2.3f + i * 0.9f + j * 0.45f, j * 0.38f, 0.62f - j * 0.06f, 0.0f, i + j * 11 );
        plate( place( -1.75f, 0.85f, 0.02f, 0.06f, -0.24f ), 0.98f, 0.82f, Teal );
        plate( place( 0.35f, 1.0f, -0.05f, -0.1f, -0.3f ), 0.92f, 0.98f, Mustard );
        plate( place( 2.05f, 0.78f, 0.05f, 0.12f, -0.18f ), 0.82f, 0.74f, Red_ );
        box( m_kit.m_hazard, WHITE, place( 0.35f, 1.35f, 0.18f, -0.1f, -0.3f ), 0.84f, 0.1f, 0.008f );
        soft( metal, Dark, place( -0.7f, 0.42f, -0.5f, 0.3f ), 0.42f, 0.42f, 0.32f, 0.04f );
        // A drum of cable.
        for ( float s : { -1.0f, 1.0f } ) drum( metal, Iron, 1.35f, 0.5f, -0.5f + s * 0.2f, 0.5f, 0.05f, 0.0f, 24 );
        drum( enamel, Foam, 1.35f, 0.5f, -0.5f, 0.38f, 0.32f, 0.0f, 24 );
        for ( int i = 0; i < 6; ++i )
            pipe( metal, Steel,
                  { { -2.6f + 1.02f * i, 0.08f, 0.34f }, { -2.35f + 1.0f * i, 1.7f + 0.4f * rnd( i + 60 ), -0.38f } },
                  0.035f );
        // The net.
        for ( int i = 0; i < 9; ++i )
            pipe( cloth, Foam,
                  { { -1.3f + 0.3f * i, 1.72f, -0.2f },
                    { -1.35f + 0.31f * i, 1.1f, 0.26f },
                    { -1.4f + 0.32f * i, 0.45f, 0.92f } },
                  0.012f );
        for ( int j = 0; j < 4; ++j )
            pipe( cloth, Foam,
                  { { -1.36f, 1.5f - 0.32f * j, -0.03f + 0.27f * j },
                    { 0.0f, 1.44f - 0.32f * j, 0.03f + 0.27f * j },
                    { 1.15f, 1.5f - 0.32f * j, -0.03f + 0.27f * j } },
                  0.012f );
        glow( -0.45f, 1.98f, 0.0f, { 0.07f, 0.09f, 0.07f }, Amber );
        light( -0.45f, 1.95f, 0.8f, "amber", 2.8f, 4.6f, 0.15f );
        for ( float x : { -2.5f, -1.5f, -0.5f, 0.5f, 1.5f, 2.5f } ) block( x, 0.15f, 0.72f );
    }
    else if ( name == "gunnest" )
    {
        // The caretaker's nest: a horseshoe of plates cut out of the deck, propped from behind, bales at its foot;
        // crates of shells, its green lamp on a mast with a horn.
        for ( int i = 0; i < 7; ++i )
        {
            const float a = -0.12f + i * 0.565f, r = 1.62f;
            plate( place( r * cosf( a ), 0.52f, r * sinf( a ) * 0.92f, PI * 0.5f - a, -0.26f ), 0.44f, 0.54f,
                   i % 3 == 1 ? Mustard : ( i % 3 ? Slate : Teal ) );
            pipe( metal, Steel,
                  { { 1.5f * cosf( a ), 0.85f, 1.38f * sinf( a ) }, { 1.02f * cosf( a ), 0.02f, 0.94f * sinf( a ) } },
                  0.028f );
            if ( i % 2 ) bale( 1.98f * cosf( a ) * 0.95f, 0.0f, 1.8f * sinf( a ) * 0.95f, PI * 0.5f - a, (unsigned)i );
        }
        for ( int i = 0; i < 3; ++i )
        {
            soft( enamel, Olive, place( -0.5f + 0.5f * i, 0.18f, -0.55f, 0.1f * i ), 0.22f, 0.18f, 0.34f, 0.02f );
            box( enamel, Mustard, place( -0.5f + 0.5f * i, 0.365f, -0.55f, 0.1f * i ), 0.18f, 0.006f, 0.05f );
        }
        soft( enamel, Olive, place( -0.25f, 0.54f, -0.55f, 0.2f ), 0.22f, 0.17f, 0.34f, 0.02f );
        for ( int i = 0; i < 6; ++i )
            cyl( enamel, Mustard, 0.12f + 0.11f * i, 0.0f, 0.35f + 0.06f * ( i % 2 ), 0.04f, 0.3f, 10 );
        pipe( metal, Iron, { { -1.1f, 0.0f, -0.6f }, { -1.1f, 2.5f, -0.6f } }, 0.04f );
        soft( enamel, Slate, place( -1.1f, 2.0f, -0.48f ), 0.18f, 0.24f, 0.1f, 0.03f );
        glow( -1.1f, 2.6f, -0.6f, { 0.09f, 0.1f, 0.09f }, Green );
        for ( int i = 0; i < 3; ++i )
            glow( -1.17f + 0.07f * i, 2.06f, -0.375f, { 0.018f, 0.018f, 0.004f }, i < 2 ? Green : Red );
        for ( int i = 0; i < 4; ++i )
            drum( enamel, Slate, -0.86f + 0.07f * i, 2.4f, -0.5f, 0.06f + 0.035f * i, 0.07f, 1.57f, 16 );
        pipe( metal, Black, { { -1.1f, 1.8f, -0.55f }, { -1.35f, 0.1f, -0.9f }, { -1.9f, 0.03f, -1.5f } }, 0.03f );
        light( -0.9f, 2.4f, 0.2f, "green", 3.4f, 5.0f );
        light( 0.3f, 1.6f, 0.0f, "soft", 1.6f, 3.4f );
        for ( int i = 0; i < 7; ++i ) block( 1.6f * cosf( i * PI / 6.0f ), 1.5f * sinf( i * PI / 6.0f ), 0.36f );
        block( -0.3f, -0.55f, 0.55f );
        block( 0.5f, -0.55f, 0.35f );
    }
    else if ( name == "tent" )
    {
        // A pressure shelter blown up on the deck: whoever has no cabin any more sleeps in one; if the drum goes, it
        // holds. Its ribs, its window, the zip with the light over it; a heater, what they could carry.
        const Color skin = v % 3 == 0 ? Foam : ( v % 3 == 1 ? Mustard : Color{ 206, 96, 62, 255 } );
        cyl( metal, Dark, -0.15f, 0.0f, -0.45f, 1.42f, 0.07f, 36 );
        ball( cloth, skin, -0.15f, 0.05f, -0.45f, { 1.36f, 1.42f, 1.2f }, 0.015f, 16 );
        for ( int k = 0; k < 3; ++k )
        {
            const float          a = k * PI / 3.0f + 0.52f;
            std::vector<Vector3> rib;
            for ( int i = 0; i <= 12; ++i )
            {
                const float b = i * PI / 12.0f;
                rib.push_back( { -0.15f + 1.38f * cosf( b ) * cosf( a ), 0.05f + 1.44f * sinf( b ),
                                 -0.45f + 1.22f * cosf( b ) * sinf( a ) } );
            }
            pipe( cloth, Linen, rib, 0.05f );
        }
        arc( cloth, Linen, -0.15f, 0.12f, -0.45f, 1.36f, 0.0f, 2.0f * PI, 0.07f );
        // Its door: a tunnel's collar, the zip half open, light within.
        drum( cloth, Linen, -0.15f, 0.55f, 0.66f, 0.5f, 0.22f, 0.0f, 28 );
        drum( cloth, { 60, 40, 30, 255 }, -0.15f, 0.55f, 0.775f, 0.42f, 0.02f, 0.0f, 28 );
        glow( -0.15f, 0.5f, 0.79f, { 0.06f, 0.3f, 0.004f }, Warm );
        glow( -0.15f, 1.12f, 0.74f, { 0.12f, 0.02f, 0.02f }, Green );
        // The heater, a pot on it; a bottle of air.
        soft( metal, Dark, place( 1.35f, 0.16f, 1.0f, -0.3f ), 0.24f, 0.16f, 0.17f, 0.03f );
        for ( int i = 0; i < 3; ++i ) glow( 1.32f, 0.1f + 0.06f * i, 1.19f, { 0.15f, 0.01f, 0.01f }, Ember );
        cyl( metal, Steel, 1.35f, 0.32f, 1.0f, 0.13f, 0.14f, 18 );
        cyl( enamel, Teal, 1.55f, 0.0f, 0.2f, 0.13f, 0.72f, 16 );
        ball( enamel, Teal, 1.55f, 0.72f, 0.2f, { 0.13f, 0.1f, 0.13f } );
        pipe( metal, Black, { { 1.55f, 0.82f, 0.2f }, { 1.35f, 0.4f, 0.0f }, { 1.12f, 0.2f, -0.2f } }, 0.02f );
        kit( -1.35f, 0.0f, 1.0f, 0.4f, Slate, 0.9f );
        bag( -0.7f, 0.0f, 1.5f, -0.2f, Olive, 0.85f );
        if ( v % 2 ) kit( -1.38f, 0.36f, 1.0f, 0.1f, Red_, 0.7f );
        light( 0.5f, 1.3f, 1.2f, "fire", 3.0f, 4.0f );
        light( -0.15f, 2.2f, 0.4f, "soft", 1.8f, 4.0f );
        block( -0.15f, -0.45f, 1.3f );
        block( -0.15f, 0.65f, 0.45f );
        block( 1.4f, 0.95f, 0.3f );
        block( 1.55f, 0.2f, 0.2f );
        block( -1.3f, 1.05f, 0.38f );
    }
    else if ( name == "cots" )
    {
        // Two camp beds and a drip on a length of pipe: the clinic, since the clinic burns.
        for ( int k = 0; k < 2; ++k )
        {
            const float x = -0.95f + 1.9f * k;
            for ( float s : { -1.0f, 1.0f } )
            {
                pipe( metal, Iron, { { x + s * 0.4f, 0.42f, 0.1f }, { x + s * 0.4f, 0.42f, 1.9f } }, 0.022f );
                for ( float z : { 0.35f, 1.65f } )
                    pipe( metal, Iron, { { x + s * 0.4f, 0.42f, z }, { x - s * 0.36f, 0.0f, z } }, 0.018f );
            }
            soft( cloth, Olive, place( x, 0.43f, 1.0f ), 0.39f, 0.03f, 0.9f, 0.02f );
            soft( cloth, Linen, place( x, 0.52f, 0.32f ), 0.27f, 0.06f, 0.16f, 0.05f );
            if ( ( v + k ) % 3u != 0u )
            {
                ball( cloth, Skin, x, 0.62f, 0.34f, { 0.1f, 0.1f, 0.12f } );
                box( cloth, White, place( x, 0.66f, 0.3f ), 0.105f, 0.05f, 0.06f );
                soft( cloth, k ? Red_ : Slate, place( x, 0.58f, 1.12f ), 0.33f, 0.12f, 0.66f, 0.1f );
            }
            else
                soft( cloth, Slate, place( x, 0.49f, 1.62f ), 0.34f, 0.06f, 0.2f, 0.04f );
        }
        pipe( metal, Steel, { { 0.0f, 0.0f, 0.4f }, { 0.02f, 1.95f, 0.35f } }, 0.02f );
        soft( enamel, { 206, 96, 84, 255 }, place( 0.0f, 1.76f, 0.42f ), 0.085f, 0.13f, 0.035f, 0.03f );
        pipe( cloth, Red_, { { 0.0f, 1.62f, 0.42f }, { -0.25f, 1.0f, 0.6f }, { -0.55f, 0.66f, 0.85f } }, 0.009f );
        soft( enamel, White, place( 0.0f, 0.3f, 1.0f ), 0.2f, 0.3f, 0.2f, 0.03f );
        box( enamel, Red_, place( 0.0f, 0.42f, 1.205f ), 0.09f, 0.026f, 0.004f );
        box( enamel, Red_, place( 0.0f, 0.42f, 1.205f ), 0.026f, 0.09f, 0.004f );
        light( 0.0f, 2.0f, 1.1f, "white", 2.8f, 4.4f );
        for ( float x : { -0.95f, 0.95f } )
            for ( float z : { 0.55f, 1.4f } ) block( x, z, 0.5f );
        block( 0.0f, 0.9f, 0.32f );
    }
    else if ( name == "posters" )
    {
        // "Free transcription. Resettlement guaranteed." The Concession's bills, lit; one torn, one chalked over.
        for ( int i = 0; i < 3; ++i )
        {
            const float  x = -1.28f + i * 1.28f;
            const Matrix m = place( x, 1.5f, 0.09f );
            box( metal, Dark, m, 0.58f, 0.82f, 0.05f );
            show( i == 1 ? "offerno" : "offer", m, 0.0f, 0.53f, 0.77f, 0.056f, false );
            if ( i == 2 )
            {
                soft( enamel, Linen, MatrixMultiply( MatrixRotateZ( 0.5f ), place( x + 0.3f, 1.1f, 0.17f ) ), 0.24f,
                      0.2f, 0.006f, 0.005f );
                box( metal, Black, place( x + 0.24f, 0.86f, 0.155f ), 0.3f, 0.14f, 0.004f );
            }
            glow( x, 2.4f, 0.24f, { 0.4f, 0.015f, 0.03f }, Bright );
            box( metal, Dark, place( x, 2.44f, 0.18f ), 0.46f, 0.03f, 0.12f );
        }
        for ( int i = 0; i < 7; ++i )
            box( enamel, i % 2 ? Linen : White,
                 place( -1.7f + 0.55f * i, 0.012f, 0.6f + 0.7f * rnd( i ), 6.0f * rnd( i + 9 ) ), 0.12f, 0.004f,
                 0.17f );
        light( 0.0f, 1.9f, 1.1f, "white", 3.0f, 4.6f );
        for ( float x : { -1.4f, -0.4f, 0.4f, 1.4f } ) block( x, 0.0f, 0.25f );
    }
    else if ( name == "offerdesk" )
    {
        // Where one signs: a folding table with forms, the ring they copy one in, chairs, and what people left behind
        // when they were called up.
        box( enamel, White, place( -0.4f, 0.76f, -0.1f ), 1.25f, 0.025f, 0.42f );
        for ( float s : { -1.0f, 1.0f } )
            for ( float t : { -1.0f, 1.0f } )
                pipe( metal, Iron,
                      { { -0.4f + s * 1.05f, 0.74f, -0.1f + t * 0.3f }, { -0.4f + s * 0.8f, 0.0f, -0.1f - t * 0.3f } },
                      0.018f );
        box( cloth, { 34, 62, 104, 255 }, place( -0.4f, 0.46f, 0.33f ), 1.22f, 0.28f, 0.012f );
        box( enamel, Mustard, place( -0.4f, 0.46f, 0.346f ), 0.18f, 0.18f, 0.004f );
        box( cloth, { 34, 62, 104, 255 }, MatrixMultiply( MatrixRotateZ( PI * 0.25f ), place( -0.4f, 0.46f, 0.352f ) ),
             0.08f, 0.08f, 0.004f );
        for ( int k = 0; k < 3; ++k )
            for ( int i = 0; i < 6 - 2 * k; ++i )
                box( enamel, i % 2 ? Linen : White,
                     place( -1.25f + 0.5f * k, 0.795f + 0.016f * i, -0.1f, 0.2f * ( rnd( k * 7 + i ) - 0.5f ) ), 0.14f,
                     0.007f, 0.19f );
        for ( int i = 0; i < 3; ++i )
            pipe( enamel, Red_, { { 0.15f + 0.09f * i, 0.8f, -0.02f }, { 0.2f + 0.09f * i, 0.8f, 0.12f } }, 0.008f );
        show( "b2", place( 0.6f, 0.98f, -0.2f, PI - 0.3f, -0.3f ), 0.0f, 0.22f, 0.14f, 0.012f, false );
        box( metal, Dark, place( 0.6f, 0.98f, -0.2f, PI - 0.3f, -0.3f ), 0.24f, 0.16f, 0.01f );
        seat( -0.6f, 0.0f, -0.75f, PI, 0.92f );
        // The ring.
        cyl( enamel, Slate, 1.45f, 0.0f, 0.1f, 0.48f, 0.1f, 28 );
        for ( float s : { -1.0f, 1.0f } )
            pipe( enamel, White, { { 1.45f + s * 0.5f, 0.05f, 0.1f }, { 1.45f + s * 0.5f, 2.05f, 0.1f } }, 0.045f );
        arc( enamel, White, 1.45f, 1.55f, 0.1f, 0.5f, 0.0f, 2.0f * PI, 0.06f );
        for ( int i = 0; i < 8; ++i )
            glow( 1.45f + 0.5f * cosf( i * 0.785f ), 1.5f, 0.1f + 0.5f * sinf( i * 0.785f ), { 0.06f, 0.012f, 0.06f },
                  Bright );
        kit( 0.8f, 0.0f, 0.75f, 0.3f, Slate, 1.0f );
        bag( 0.1f, 0.0f, 0.85f, -0.3f, Olive, 0.8f );
        light( 1.45f, 1.7f, 0.5f, "white", 3.0f, 3.8f );
        light( -0.5f, 2.0f, 0.4f, "white", 2.4f, 4.2f );
        for ( float x : { -1.2f, -0.4f, 0.4f } ) block( x, -0.1f, 0.5f );
        block( -0.6f, -0.75f, 0.35f );
        block( 1.45f, 0.1f, 0.55f );
        block( 0.5f, 0.8f, 0.4f );
    }
    else if ( name == "bulkheads" )
    {
        // The caretaker's board: thirty-one bulkheads, fourteen of them still answer. His desk, his one green eye.
        const Matrix m = place( 0.0f, 1.9f, 0.24f, 0.0f, -0.26f );
        box( metal, Dark, m, 1.86f, 0.92f, 0.06f );
        show( "bulkheads", m, 0.0f, 1.76f, 0.84f, 0.066f, false );
        desk( -0.65f, 0.85f, 0.0f, 1.05f, 2u, 2 );
        soft( enamel, Slate, place( 1.25f, 0.62f, 0.62f, -0.15f ), 0.42f, 0.62f, 0.36f, 0.04f );
        soft( enamel, { 176, 168, 142, 255 }, place( 1.25f, 1.2f, 0.72f, -0.15f, -0.1f ), 0.36f, 0.28f, 0.3f, 0.08f );
        soft( enamel, { 14, 44, 24, 255 }, place( 1.2f, 1.2f, 1.03f, -0.15f, -0.1f ), 0.28f, 0.2f, 0.02f, 0.05f );
        glow( 1.18f, 1.26f, 1.07f, { 0.16f, 0.015f, 0.01f }, Green );
        glow( 1.12f, 1.18f, 1.07f, { 0.1f, 0.015f, 0.01f }, Green );
        for ( int i = 0; i < 7; ++i )
            pipe( metal, i % 2 ? Black : Red_,
                  { { -1.7f + 0.5f * i, 2.8f, 0.12f },
                    { -1.6f + 0.46f * i, 2.95f, 0.5f },
                    { -1.3f + 0.4f * i, 3.12f, 0.9f } },
                  0.03f );
        light( 1.1f, 1.5f, 1.5f, "green", 2.4f, 3.8f );
        light( -0.4f, 2.0f, 1.5f, "cold", 2.2f, 4.2f );
        for ( float x : { -1.4f, -0.5f, 0.3f, 1.25f } ) block( x, 0.7f, 0.55f );
    }
    else if ( name == "burntstall" )
    {
        // What was a stall: its frame, scorched panels, embers that still go.
        cyl( cloth, Char, 0.0f, 0.0f, 0.0f, 1.45f, 0.012f, 28 );
        for ( float s : { -1.0f, 1.0f } )
        {
            pipe( enamel, Char,
                  { { s * 1.5f, 0.0f, -0.55f }, { s * 1.44f, 1.5f + 0.4f * rnd( s > 0 ? 1 : 2 ), -0.5f } }, 0.045f );
            pipe( enamel, Char, { { s * 1.5f, 0.0f, 0.55f }, { s * 1.35f, 0.85f + 0.5f * rnd( s > 0 ? 3 : 4 ), 0.5f } },
                  0.045f );
        }
        pipe( enamel, Char, { { -1.44f, 1.55f, -0.5f }, { 0.4f, 1.1f, -0.35f }, { 0.9f, 0.4f, -0.1f } }, 0.04f );
        box( enamel, Char, place( -0.4f, 0.55f, 0.1f, 0.1f, 0.3f ), 0.95f, 0.035f, 0.42f );
        box( enamel, Char, place( 0.7f, 0.3f, 0.15f, 0.4f, -0.6f ), 0.5f, 0.035f, 0.4f );
        for ( int i = 0; i < 22; ++i )
        {
            const float x = 2.6f * ( rnd( i ) - 0.5f ), z = 1.3f * ( rnd( i + 40 ) - 0.5f );
            soft( enamel, i % 4 ? Char : Slate,
                  place( x, 0.05f + 0.1f * rnd( i + 80 ), z, 6.0f * rnd( i + 120 ), 0.6f * rnd( i + 160 ) ), 0.14f,
                  0.04f, 0.09f, 0.02f );
            if ( i % 3 == 0 ) glow( x, 0.1f + 0.1f * rnd( i + 80 ), z, { 0.05f, 0.02f, 0.05f }, Ember );
        }
        box( cloth, { 92, 40, 32, 255 }, place( 0.95f, 0.85f, 0.35f, 0.3f, 0.2f ), 0.3f, 0.3f, 0.012f );
        light( 0.0f, 0.7f, 0.2f, "fire", 3.6f, 4.4f, 0.45f );
        for ( float x : { -1.1f, 0.0f, 1.1f } ) block( x, 0.0f, 0.7f );
    }
    else if ( name == "luggage" )
    {
        // What could not come along: kit boxes, bags, somebody's bean in its lit jar.
        kit( -0.62f, 0.0f, 0.4f, 0.1f, Slate, 1.1f );
        kit( -0.55f, 0.44f, 0.4f, -0.12f, Teal, 0.85f );
        kit( 0.16f, 0.0f, 0.5f, 0.3f, Red_, 0.9f );
        bag( 0.72f, 0.0f, 0.62f, 1.2f, Olive, 1.0f );
        cyl( metal, Dark, 0.16f, 0.36f, 0.5f, 0.12f, 0.08f, 16 );
        ball( cloth, Olive, 0.16f, 0.5f, 0.5f, { 0.07f, 0.08f, 0.07f }, 0.2f );
        pipe( enamel, Color{ 96, 170, 74, 255 },
              { { 0.16f, 0.45f, 0.5f }, { 0.19f, 0.62f, 0.51f }, { 0.13f, 0.74f, 0.5f } }, 0.012f );
        for ( float s : { -0.06f, 0.06f } )
            ball( enamel, { 96, 170, 74, 255 }, 0.14f + s, 0.7f + s, 0.5f, { 0.06f, 0.015f, 0.04f } );
        glow( 0.16f, 0.86f, 0.5f, { 0.09f, 0.01f, 0.09f }, Bright );
        for ( float s : { -0.1f, 0.1f } )
            pipe( metal, Steel, { { 0.16f + s, 0.42f, 0.5f }, { 0.16f + s, 0.86f, 0.5f } }, 0.008f );
        light( 0.0f, 1.7f, 1.0f, "soft", 1.4f, 3.0f );
        for ( float x : { -0.6f, 0.1f, 0.65f } ) block( x, 0.4f, 0.36f );
    }
    else
        return false;
    return true;
}

}   // namespace spaceopera
