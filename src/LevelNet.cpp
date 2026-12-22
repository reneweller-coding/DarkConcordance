/**
 * @file LevelNet.cpp
 * @brief   What the rooms of the net are known by (sets/net.txt): memories of places, drawn in light, each a little
 *          wrong. A table set for one a hundred times, the counter whose trays never end, desks that face away, the
 *          board, the fridges with one note, the family table, the doors into the same room, the platform whose train
 *          never comes, the departure board, the clock without hands, the punch clock, the wall of names, the strokes,
 *          the knot.
 * @details Built with a piece's frame (LevelPieces.h). Matter is pale and thin here; what one knows a thing by is its
 *          edges, drawn in blue light, and what is wrong with it in magenta. Glows are level with the axes only.
 * @author  Rene Weller
 */
#include "LevelPieces.h"

namespace spaceopera
{

bool Level::PieceFrame::net( const std::string &name, unsigned v )
{
    // Each memory has its own light, so that no two parts of the net look alike: the canteen amber, the school chalk
    // green, the kitchen evening orange, the platform pale cyan-grey, the clocks bone white, the names white with red.
    // Blue and magenta are left to the knot in the middle.
    enum class Memory
    {
        CANTEEN,
        SCHOOL,
        KITCHEN,
        PLATFORM,
        CLOCKS,
        NAMES,
        KNOT
    };
    Memory memory = Memory::KNOT;
    if ( name == "nettable" || name == "netcounter" || ( name == "netfill" && v <= 1 ) ) memory = Memory::CANTEEN;
    if ( name == "netdesks" || name == "netboard" || ( name == "netfill" && ( v == 3 || v == 4 ) ) )
        memory = Memory::SCHOOL;
    if ( name == "netfamily" || name == "netfridges" || name == "netdoors" || name == "netchairs" ||
         name == "netlamp" || ( name == "netfill" && ( v == 2 || v == 5 ) ) )
        memory = Memory::KITCHEN;
    if ( name == "netplatform" || name == "netdepart" || ( name == "netfill" && ( v == 6 || v == 7 ) ) )
        memory = Memory::PLATFORM;
    if ( name == "netclock" || name == "netpunch" || ( name == "netfill" && v == 8 ) ) memory = Memory::CLOCKS;
    if ( name == "netnames" || name == "nettally" || ( name == "netfill" && v == 9 ) ) memory = Memory::NAMES;
    Color         Pale = { 176, 204, 236, 255 }, Night = { 30, 40, 82, 255 }, Deep = { 46, 58, 112, 255 },
                  Violet = { 116, 82, 168, 255 }, Rose = { 232, 118, 196, 255 }, Cyan = { 92, 190, 226, 255 };
    const Color   Chalk = { 236, 242, 255, 255 };
    Vector4       Blue = { 0.5f, 2.0f, 4.0f, 0.0f }, Magenta = { 4.2f, 0.7f, 2.9f, 0.0f };
    const Vector4 White = { 3.2f, 3.2f, 3.2f, 0.0f };
    switch ( memory )
    {
    case Memory::CANTEEN:
        Pale = { 236, 214, 176, 255 }, Night = { 66, 46, 30, 255 }, Deep = { 108, 78, 48, 255 };
        Violet = { 168, 112, 62, 255 }, Rose = { 214, 86, 60, 255 }, Cyan = { 232, 170, 74, 255 };
        Blue = { 4.2f, 2.2f, 0.4f, 0.0f }, Magenta = { 4.6f, 0.7f, 0.3f, 0.0f };
        break;
    case Memory::SCHOOL:
        Pale = { 214, 232, 214, 255 }, Night = { 30, 62, 48, 255 }, Deep = { 52, 96, 74, 255 };
        Violet = { 96, 134, 104, 255 }, Rose = { 236, 236, 224, 255 }, Cyan = { 150, 206, 168, 255 };
        Blue = { 1.1f, 3.4f, 1.8f, 0.0f }, Magenta = { 3.8f, 3.8f, 3.6f, 0.0f };
        break;
    case Memory::KITCHEN:
        Pale = { 240, 206, 170, 255 }, Night = { 72, 40, 28, 255 }, Deep = { 128, 72, 42, 255 };
        Violet = { 176, 96, 58, 255 }, Rose = { 204, 70, 52, 255 }, Cyan = { 240, 150, 62, 255 };
        Blue = { 4.8f, 1.7f, 0.35f, 0.0f }, Magenta = { 4.4f, 0.4f, 0.3f, 0.0f };
        break;
    case Memory::PLATFORM:
        Pale = { 196, 214, 218, 255 }, Night = { 50, 62, 68, 255 }, Deep = { 86, 104, 110, 255 };
        Violet = { 120, 140, 148, 255 }, Rose = { 214, 190, 120, 255 }, Cyan = { 158, 204, 212, 255 };
        Blue = { 1.7f, 3.0f, 3.3f, 0.0f }, Magenta = { 4.6f, 3.2f, 0.6f, 0.0f };
        break;
    case Memory::CLOCKS:
        Pale = { 232, 226, 208, 255 }, Night = { 56, 52, 44, 255 }, Deep = { 104, 96, 80, 255 };
        Violet = { 150, 138, 112, 255 }, Rose = { 214, 168, 84, 255 }, Cyan = { 208, 200, 176, 255 };
        Blue = { 3.2f, 2.9f, 2.0f, 0.0f }, Magenta = { 4.4f, 2.2f, 0.4f, 0.0f };
        break;
    case Memory::NAMES:
        Pale = { 232, 232, 232, 255 }, Night = { 40, 38, 40, 255 }, Deep = { 82, 76, 78, 255 };
        Violet = { 134, 60, 60, 255 }, Rose = { 214, 56, 48, 255 }, Cyan = { 214, 214, 214, 255 };
        Blue = { 3.2f, 3.2f, 3.2f, 0.0f }, Magenta = { 5.0f, 0.35f, 0.25f, 0.0f };
        break;
    case Memory::KNOT: break;
    }
    const Vector4 Faint = Vector4Scale( Blue, 0.42f );
    MeshBuilder  &enamel = m_kit.m_enamel;
    m_painted = true;

    // The twelve edges of a box, in light: what is left of a thing when one forgets what it is made of.
    auto edges = [&]( float x, float y, float z, float hx, float hy, float hz, Vector4 c, float t )
    {
        for ( float sy : { -1.0f, 1.0f } )
            for ( float sz : { -1.0f, 1.0f } ) glow( x, y + sy * hy, z + sz * hz, { hx, t, t }, c );
        for ( float sx : { -1.0f, 1.0f } )
            for ( float sz : { -1.0f, 1.0f } ) glow( x + sx * hx, y, z + sz * hz, { t, hy, t }, c );
        for ( float sx : { -1.0f, 1.0f } )
            for ( float sy : { -1.0f, 1.0f } ) glow( x + sx * hx, y + sy * hy, z, { t, t, hz }, c );
    };
    // A table: a pale top with a lit rim, legs of light.
    auto table = [&]( float x, float z, float hx, float hz, float h, Vector4 c )
    {
        soft( enamel, Deep, place( x, h, z ), hx, 0.03f, hz, 0.012f );
        for ( float s : { -1.0f, 1.0f } )
        {
            glow( x, h + 0.02f, z + s * hz, { hx, 0.016f, 0.016f }, c );
            glow( x + s * hx, h + 0.02f, z, { 0.016f, 0.016f, hz }, c );
        }
        for ( float sx : { -1.0f, 1.0f } )
            for ( float sz : { -1.0f, 1.0f } )
                glow( x + sx * ( hx - 0.08f ), h * 0.5f, z + sz * ( hz - 0.08f ), { 0.018f, h * 0.5f, 0.018f }, Faint );
    };
    // A plate with a spoon, a glass: a place laid for one.
    auto setting = [&]( float x, float z, float h, Color k )
    {
        cyl( enamel, Chalk, x, h, z, 0.11f, 0.012f, 16 );
        cyl( enamel, k, x, h + 0.012f, z, 0.065f, 0.006f, 14 );
        box( enamel, Chalk, place( x + 0.16f, h + 0.008f, z ), 0.012f, 0.005f, 0.09f );
        cyl( enamel, Cyan, x - 0.15f, h, z - 0.07f, 0.035f, 0.09f, 8 );
    };
    // A chair of light and a pale seat; turned by `spin`, leaning, maybe off the ground.
    auto chair = [&]( float x, float y, float z, float spin, Color k )
    {
        const Matrix m = place( x, y, z, spin );
        soft( enamel, k, by( m, 0.0f, 0.46f, 0.0f ), 0.2f, 0.025f, 0.2f, 0.01f );
        soft( enamel, k, by( m, 0.0f, 0.78f, -0.19f ), 0.2f, 0.18f, 0.022f, 0.01f );
        for ( float sx : { -0.17f, 0.17f } )
            for ( float sz : { -0.17f, 0.17f } ) box( enamel, Night, by( m, sx, 0.23f, sz ), 0.02f, 0.23f, 0.02f );
    };
    // A round clock face with its ticks and no hands.
    auto face = [&]( float x, float y, float z, float r, Vector4 c )
    {
        drum( enamel, Night, x, y, z - 0.02f, r, 0.04f, 0.0f, 32 );
        hoop( enamel, Pale, x, y, z + 0.03f, r, 0.0f, 2.0f * PI, r * 0.07f );
        for ( int i = 0; i < 12; ++i )
        {
            const float a = i * PI / 6.0f, l = i % 3 ? 0.045f : 0.09f;
            glow( x + cosf( a ) * r * 0.8f, y + sinf( a ) * r * 0.8f, z + 0.05f,
                  { fabsf( cosf( a ) ) * r * l + 0.012f, fabsf( sinf( a ) ) * r * l + 0.012f, 0.008f }, c );
        }
        glow( x, y, z + 0.05f, { 0.03f, 0.03f, 0.01f }, Magenta );
    };

    if ( name == "nettable" )
    {
        // A canteen table set for one. Then again. And again: a hundred places for one person, one chair.
        for ( int row = 0; row < 4; ++row )
        {
            const float z = -1.5f + row * 1.0f;
            table( 0.0f, z, 3.6f, 0.3f, 0.78f, row == 2 ? Magenta : Blue );
            for ( int i = 0; i < 14; ++i )
                setting( -3.3f + i * 0.51f, z, 0.81f, row == 2 && i == (int)( v % 14 ) ? Rose : Cyan );
            block( -2.4f, z, 0.55f );
            block( -0.8f, z, 0.55f );
            block( 0.8f, z, 0.55f );
            block( 2.4f, z, 0.55f );
        }
        chair( -3.3f + ( v % 14 ) * 0.51f, 0.0f, 0.0f + 0.95f, PI, Rose );
        glow( -3.3f + ( v % 14 ) * 0.51f, 0.04f, 0.95f, { 0.45f, 0.008f, 0.45f }, Magenta );
        // A lamp over each row, hanging from nothing.
        for ( int i = 0; i < 4; ++i )
        {
            glow( -2.4f + i * 1.6f, 2.55f, 0.0f, { 0.3f, 0.025f, 1.9f }, Faint );
            glow( -2.4f + i * 1.6f, 2.62f, 0.0f, { 0.012f, 0.35f, 0.012f }, Faint );
        }
        light( -2.0f, 2.3f, 0.0f, "amber", 3.4f, 5.0f );
        light( 2.0f, 2.3f, 0.0f, "amber", 3.4f, 5.0f );
    }
    else if ( name == "netcounter" )
    {
        // The serving counter and a tray rail that runs on into nothing; the same tray, again, again.
        soft( enamel, Deep, place( 0.0f, 0.55f, 0.55f ), 4.3f, 0.55f, 0.42f, 0.05f );
        edges( 0.0f, 0.55f, 0.55f, 4.3f, 0.55f, 0.42f, Blue, 0.018f );
        for ( float z : { 1.1f, 1.3f } ) glow( 0.3f, 1.0f, z, { 5.4f, 0.016f, 0.016f }, Blue );
        for ( int i = 0; i < 16; ++i )
        {
            const float x = -4.6f + i * 0.66f, z = 1.2f;
            soft( enamel, Pale, place( x, 1.04f, z ), 0.27f, 0.02f, 0.2f, 0.01f );
            cyl( enamel, i == (int)( v % 16 ) ? Rose : Cyan, x - 0.08f, 1.06f, z, 0.09f, 0.05f, 12 );
            box( enamel, Chalk, place( x + 0.13f, 1.07f, z ), 0.07f, 0.02f, 0.11f );
        }
        // The pots behind, the steam of light, the menu with Wednesday twice.
        for ( float x : { -3.4f, -1.7f, 0.0f, 1.7f, 3.4f } )
        {
            cyl( enamel, Pale, x, 1.12f, 0.45f, 0.38f, 0.4f, 22 );
            hoop( enamel, Cyan, x, 1.53f, 0.45f, 0.38f, 0.0f, PI, 0.025f );
            for ( int k = 0; k < 4; ++k )
                glow( x + 0.1f * sinf( k * 2.0f + x ), 1.72f + k * 0.2f, 0.45f, { 0.07f - k * 0.012f, 0.012f, 0.05f },
                      White );
        }
        soft( enamel, Night, place( 0.0f, 2.45f, 0.1f ), 3.2f, 0.62f, 0.05f, 0.02f );
        edges( 0.0f, 2.45f, 0.1f, 3.2f, 0.62f, 0.05f, Magenta, 0.014f );
        show( "netmenu", place( 0.0f, 2.45f, 0.1f ), 0.0f, 3.0f, 0.52f, 0.056f, false );
        // The birthday cake, waiting at the end.
        table( 5.1f, 0.4f, 0.42f, 0.42f, 0.86f, Magenta );
        cyl( enamel, Rose, 5.1f, 0.9f, 0.4f, 0.28f, 0.18f, 20 );
        for ( int i = 0; i < 6; ++i )
        {
            const float a = i * PI / 3.0f;
            cyl( enamel, Chalk, 5.1f + 0.18f * cosf( a ), 1.08f, 0.4f + 0.18f * sinf( a ), 0.014f, 0.14f, 6 );
            glow( 5.1f + 0.18f * cosf( a ), 1.26f, 0.4f + 0.18f * sinf( a ), { 0.018f, 0.035f, 0.018f },
                  Vector4{ 5.0f, 3.0f, 1.4f, 0.0f } );
        }
        light( 0.0f, 2.2f, 1.8f, "amber", 4.2f, 7.0f );
        light( 3.4f, 1.8f, 1.2f, "amber", 3.0f, 4.0f );
        for ( float x : { -3.7f, -2.5f, -1.3f, 0.0f, 1.3f, 2.5f, 3.7f, 5.1f } ) block( x, 0.6f, 0.62f );
    }
    else if ( name == "netdesks" )
    {
        // A class of desks, every one turned away from the board; one, in the middle, turned the right way and empty.
        for ( int row = 0; row < 3; ++row )
            for ( int i = 0; i < 4; ++i )
            {
                const float x = -2.4f + i * 1.6f, z = -1.2f + row * 1.2f;
                const bool  wrong = row == 1 && i == (int)( v % 4 );
                const float back = wrong ? -0.55f : 0.55f;
                table( x, z, 0.48f, 0.3f, 0.66f, wrong ? Magenta : Blue );
                box( enamel, Chalk, place( x - 0.1f, 0.705f, z ), 0.16f, 0.006f, 0.12f );
                box( enamel, Cyan, place( x + 0.22f, 0.71f, z ), 0.016f, 0.012f, 0.1f );
                chair( x, 0.0f, z + back, wrong ? PI : 0.0f, wrong ? Rose : Pale );
                block( x, z, 0.55f );
            }
        light( 0.0f, 2.6f, 0.0f, "white", 4.4f, 6.5f );
        light( 0.0f, 1.6f, 1.8f, "green", 2.6f, 4.5f );
    }
    else if ( name == "netboard" )
    {
        // The blackboard wall: the moons of the Rim, and writing that does not stop at its edge but runs on into the
        // air; before it rows of small desks, all with the same open book.
        soft( enamel, Night, place( 0.0f, 1.75f, 0.1f ), 4.0f, 1.3f, 0.08f, 0.03f );
        edges( 0.0f, 1.75f, 0.12f, 4.05f, 1.35f, 0.08f, Blue, 0.028f );
        show( "netmonde", place( -1.2f, 1.8f, 0.1f ), 0.0f, 2.5f, 1.0f, 0.09f, false );
        for ( int k = 0; k < 9; ++k )
            for ( int i = 0; i < 5; ++i )
            {
                const float w = 0.1f + 0.14f * rnd( k * 11 + i );
                glow( 1.6f + i * 0.48f, 2.7f - k * 0.21f, 0.2f, { w, 0.022f, 0.008f }, White );
            }
        // The last lines lift off and drift away.
        for ( int i = 0; i < 28; ++i )
        {
            const float t = i / 28.0f;
            glow( 3.8f + 1.9f * t + 0.3f * sinf( i * 1.7f ), 1.6f + 1.9f * t + 0.2f * cosf( i * 2.3f ),
                  0.25f + 1.6f * t, { 0.16f - 0.1f * t, 0.02f, 0.01f }, i % 5 ? Blue : White );
        }
        glow( 0.0f, 0.42f, 0.24f, { 3.9f, 0.02f, 0.1f }, White );
        for ( int row = 0; row < 3; ++row )
            for ( int i = 0; i < 5; ++i )
            {
                const float x = -3.4f + i * 1.7f, z = 1.35f + row * 1.0f;
                table( x, z, 0.45f, 0.26f, 0.56f, Blue );
                for ( float s : { -0.11f, 0.11f } ) box( enamel, Chalk, place( x + s, 0.6f, z ), 0.1f, 0.008f, 0.13f );
                chair( x, 0.0f, z + 0.45f, PI, ( row * 5 + i + v ) % 15 ? Pale : Rose );
                block( x, z, 0.45f );
            }
        light( 0.0f, 2.8f, 1.4f, "green", 4.6f, 7.0f );
        light( 0.0f, 2.2f, 2.8f, "white", 2.8f, 6.0f );
        for ( float x : { -3.4f, -1.7f, 0.0f, 1.7f, 3.4f } ) block( x, 0.2f, 0.62f );
    }
    else if ( name == "netfridges" )
    {
        // A row of open cold cabinets, glowing, and in every one the same goods in the same places; the note on each.
        for ( int i = 0; i < 6; ++i )
        {
            const float x = -3.55f + i * 1.42f;
            soft( enamel, Deep, place( x, 1.2f, 0.1f ), 0.68f, 1.2f, 0.08f, 0.03f );
            for ( float s : { -0.66f, 0.66f } )
                soft( enamel, Pale, place( x + s, 1.2f, 0.45f ), 0.045f, 1.2f, 0.42f, 0.02f );
            soft( enamel, Pale, place( x, 2.45f, 0.45f ), 0.7f, 0.08f, 0.45f, 0.03f );
            soft( enamel, Pale, place( x, 0.1f, 0.45f ), 0.7f, 0.1f, 0.45f, 0.03f );
            glow( x, 2.34f, 0.8f, { 0.6f, 0.03f, 0.03f }, White );
            glow( x, 1.2f, 0.2f, { 0.6f, 1.1f, 0.008f }, Faint );
            for ( int k = 0; k < 4; ++k )
            {
                const float y = 0.24f + k * 0.52f;
                box( enamel, Pale, place( x, y, 0.55f ), 0.62f, 0.015f, 0.34f );
                for ( int j = 0; j < 4; ++j )
                {
                    const float gx = x - 0.45f + j * 0.3f;
                    if ( k == 0 ) soft( enamel, Cyan, place( gx, y + 0.11f, 0.62f ), 0.11f, 0.09f, 0.14f, 0.03f );
                    if ( k == 1 ) cyl( enamel, Chalk, gx, y + 0.02f, 0.62f, 0.09f, 0.34f, 12 );
                    if ( k == 2 ) cyl( enamel, Rose, gx, y + 0.02f, 0.62f, 0.11f, 0.2f, 14 );
                    if ( k == 3 ) ball( enamel, Cyan, gx, y + 0.12f, 0.62f, { 0.11f, 0.1f, 0.11f } );
                }
            }
            // One door hangs open into the room.
            if ( i == (int)( v % 6 ) || i == (int)( ( v + 3 ) % 6 ) )
            {
                const Matrix d = place( x - 0.62f, 1.25f, 1.45f, 1.4f );
                soft( enamel, Pale, d, 0.6f, 1.1f, 0.025f, 0.015f );
            }
            show( "netmilch", place( x, 2.75f, 0.45f ), 0.0f, 0.3f, 0.22f, 0.05f, false );
            block( x, 0.45f, 0.7f );
        }
        light( -2.0f, 2.2f, 1.6f, "amber", 4.0f, 6.0f );
        light( 2.0f, 2.2f, 1.6f, "amber", 4.0f, 6.0f );
    }
    else if ( name == "netfamily" )
    {
        // A kitchen table under its lamp, four chairs; one of them hangs in the air, and the cups never fill.
        table( 0.0f, 0.0f, 1.25f, 0.82f, 0.76f, Magenta );
        soft( enamel, Rose, place( 0.0f, 0.8f, 0.0f ), 0.55f, 0.008f, 0.36f, 0.004f );
        for ( float sx : { -0.72f, 0.72f } )
            for ( float sz : { -0.4f, 0.4f } )
            {
                setting( sx, sz, 0.8f, Cyan );
                chair( sx, 0.0f, sz + ( sz < 0 ? -0.6f : 0.6f ), sz < 0 ? 0.0f : PI, Pale );
            }
        lathe( enamel, Cyan, 0.0f, 0.81f, 0.0f, { { 0.0f, 0.0f }, { 0.14f, 0.01f }, { 0.17f, 0.2f }, { 0.08f, 0.3f } },
               18 );
        chair( 1.9f, 1.1f, -0.2f, 0.9f, Rose );
        for ( int i = 0; i < 4; ++i ) glow( 1.9f, 1.1f - i * 0.24f, -0.2f, { 0.02f, 0.05f, 0.02f }, Magenta );
        lathe( enamel, Violet, 0.0f, 2.1f, 0.0f,
               { { 0.6f, 0.0f }, { 0.5f, 0.14f }, { 0.12f, 0.34f }, { 0.04f, 0.4f } } );
        glow( 0.0f, 2.1f, 0.0f, { 0.3f, 0.02f, 0.3f }, White );
        glow( 0.0f, 2.8f, 0.0f, { 0.012f, 0.3f, 0.012f }, Faint );
        glow( 0.0f, 0.04f, 0.0f, { 1.7f, 0.008f, 0.012f }, Blue );
        glow( 0.0f, 0.04f, 0.0f, { 0.012f, 0.008f, 1.7f }, Blue );
        light( 0.0f, 1.9f, 0.0f, "amber", 4.6f, 4.5f );
        // The kitchen round it: a sideboard with the same cup over and over, a shelf, pictures that hang in the air.
        soft( enamel, Deep, place( -2.6f, 0.5f, -0.5f ), 0.55f, 0.5f, 0.9f, 0.05f );
        edges( -2.6f, 0.5f, -0.5f, 0.55f, 0.5f, 0.9f, Blue, 0.012f );
        for ( int i = 0; i < 5; ++i ) cyl( enamel, Rose, -2.6f, 1.02f, -1.2f + i * 0.35f, 0.09f, 0.15f, 10 );
        for ( int i = 0; i < 3; ++i )
        {
            edges( 2.5f, 1.0f + i * 0.45f, -0.9f + i * 0.5f, 0.32f, 0.26f, 0.02f, i == 1 ? Magenta : Blue, 0.012f );
            box( enamel, Violet, place( 2.5f, 1.0f + i * 0.45f, -0.9f + i * 0.5f ), 0.27f, 0.21f, 0.01f );
        }
        block( -2.6f, -0.5f, 0.75f );
        block( 0.0f, 0.0f, 1.1f );
    }
    else if ( name == "netdoors" )
    {
        // Two rows of doors facing each other in the middle of nothing, every one open on the same room.
        for ( int row = 0; row < 2; ++row )
            for ( int i = 0; i < 4; ++i )
            {
                const float   x = -2.85f + i * 1.9f, z = row ? 1.5f : -1.5f, f = row ? -1.0f : 1.0f;
                const bool    wrong = row * 4 + i == (int)( v % 8 );
                const Vector4 c = wrong ? Magenta : Blue;
                for ( float s : { -1.0f, 1.0f } )
                {
                    soft( enamel, Deep, place( x + s * 0.66f, 1.3f, z ), 0.11f, 1.3f, 0.12f, 0.03f );
                    glow( x + s * 0.54f, 1.28f, z + f * 0.13f, { 0.035f, 1.26f, 0.02f }, c );
                }
                soft( enamel, Deep, place( x, 2.68f, z ), 0.77f, 0.13f, 0.12f, 0.03f );
                glow( x, 2.53f, z + f * 0.13f, { 0.55f, 0.035f, 0.02f }, c );
                // The door itself, standing open.
                soft( enamel, wrong ? Rose : Pale, place( x + 0.8f, 1.2f, z + f * 0.55f, f * -1.05f ), 0.52f, 1.18f,
                      0.035f, 0.02f );
                glow( x, 0.035f, z + f * 0.75f, { 0.5f, 0.012f, 0.6f }, wrong ? Magenta : Faint );
                glow( x, 1.75f, z, { 0.16f, 0.05f, 0.05f }, White );
                table( x, z - f * 0.05f, 0.34f, 0.1f, 0.6f, c );
                block( x, z, 0.62f );
            }
        light( -1.9f, 2.6f, 0.0f, "amber", 3.8f, 5.0f );
        light( 1.9f, 2.6f, 0.0f, "amber", 3.8f, 5.0f );
    }
    else if ( name == "netplatform" )
    {
        // A platform and its rails that begin in the floor and end in nothing; the yellow line; no train, ever.
        for ( float z : { -1.2f, -0.4f } )
        {
            glow( 0.0f, 0.08f, z, { 5.0f, 0.02f, 0.045f }, Blue );
            box( enamel, Deep, place( 0.0f, 0.03f, z ), 5.0f, 0.03f, 0.1f );
        }
        for ( int i = 0; i < 16; ++i )
        {
            const float x = -4.6f + i * 0.61f;
            box( enamel, Violet, place( x, 0.02f, -0.8f ), 0.12f, 0.02f, 0.66f );
        }
        soft( enamel, Deep, place( 0.0f, 0.16f, 0.85f ), 4.8f, 0.16f, 0.75f, 0.05f );
        glow( 0.0f, 0.34f, 0.18f, { 4.7f, 0.012f, 0.06f }, Vector4{ 4.6f, 3.2f, 0.6f, 0.0f } );
        // Where the train would stop: a sign, a clock at zero, the buffer beam at the dead end.
        for ( float x : { -3.6f, 3.6f } )
        {
            box( enamel, Pale, place( x, 1.4f, 1.35f ), 0.05f, 1.2f, 0.05f );
            soft( enamel, Night, place( x, 2.7f, 1.35f ), 0.62f, 0.3f, 0.06f, 0.02f );
            edges( x, 2.7f, 1.35f, 0.64f, 0.31f, 0.06f, Magenta, 0.014f );
            show( "netgleis", place( x, 2.7f, 1.35f ), 0.0f, 0.56f, 0.24f, 0.066f, false );
            block( x, 1.35f, 0.25f );
        }
        box( enamel, Rose, place( 4.95f, 0.55f, -0.8f ), 0.14f, 0.45f, 0.75f );
        edges( 4.95f, 0.55f, -0.8f, 0.14f, 0.45f, 0.75f, Magenta, 0.016f );
        // Suitcases waiting, one of them the same as the next.
        for ( int i = 0; i < 6; ++i )
        {
            const float x = -2.6f + i * 0.9f;
            soft( enamel, i % 2 ? Violet : Cyan, place( x, 0.58f, 1.05f ), 0.22f, 0.24f, 0.1f, 0.04f );
            hoop( enamel, Chalk, x, 0.82f, 1.05f, 0.09f, 0.0f, PI, 0.016f );
        }
        for ( float x : { -4.0f, -2.6f, -1.2f, 0.2f, 1.6f, 3.0f, 4.4f } ) block( x, 0.9f, 0.6f );
        light( -2.0f, 2.6f, 1.2f, "white", 4.6f, 6.5f );
        light( 2.4f, 2.6f, 0.0f, "cold", 4.0f, 6.5f );
    }
    else if ( name == "netdepart" )
    {
        // The departure board: every line the same train, every time the same; benches facing it, all of them.
        for ( float x : { -2.3f, 2.3f } ) box( enamel, Deep, place( x, 1.4f, -1.2f ), 0.08f, 1.4f, 0.08f );
        soft( enamel, Night, place( 0.0f, 2.2f, -1.2f ), 2.5f, 0.82f, 0.1f, 0.03f );
        edges( 0.0f, 2.2f, -1.2f, 2.55f, 0.86f, 0.1f, Blue, 0.02f );
        show( "netabfahrt", place( 0.0f, 2.2f, -1.2f ), 0.0f, 2.35f, 0.72f, 0.11f, false );
        for ( int row = 0; row < 2; ++row )
            for ( int i = -1; i <= 1; ++i )
            {
                const float x = i * 1.8f, z = 0.2f + row * 0.95f;
                soft( enamel, Pale, place( x, 0.44f, z ), 0.72f, 0.03f, 0.22f, 0.012f );
                soft( enamel, Pale, place( x, 0.72f, z + 0.22f ), 0.72f, 0.16f, 0.025f, 0.012f );
                glow( x, 0.48f, z - 0.22f, { 0.72f, 0.012f, 0.012f }, row ? Faint : Blue );
                for ( float s : { -0.62f, 0.62f } ) box( enamel, Night, place( x + s, 0.21f, z ), 0.03f, 0.21f, 0.18f );
                block( x, z, 0.65f );
            }
        // One bench is turned the other way, and lifted.
        chair( 3.1f, 0.9f, 0.4f, 1.6f, Rose );
        light( 0.0f, 2.2f, 0.9f, "white", 4.4f, 6.0f );
        block( -2.3f, -1.2f, 0.25f );
        block( 2.3f, -1.2f, 0.25f );
    }
    else if ( name == "netclock" )
    {
        // The clock of the square: no hands, but faces on every side and more of them circling.
        cyl( enamel, Deep, 0.0f, 0.0f, 0.0f, 0.95f, 0.16f, 32 );
        arc( enamel, Cyan, 0.0f, 0.17f, 0.0f, 1.05f, 0.0f, 2.0f * PI, 0.022f );
        cyl( enamel, Night, 0.0f, 0.16f, 0.0f, 0.24f, 1.7f, 20 );
        for ( float y : { 0.6f, 1.2f } ) arc( enamel, Pale, 0.0f, y, 0.0f, 0.28f, 0.0f, 2.0f * PI, 0.03f );
        face( 0.0f, 2.7f, 0.32f, 1.15f, White );
        for ( float s : { -1.0f, 1.0f } ) face( s * 1.5f, 2.0f, 0.45f, 0.62f, Blue );
        for ( int i = 0; i < 9; ++i )
        {
            const float a = i * 2.0f * PI / 9.0f + 0.2f, r = 3.2f + 0.6f * ( i % 2 );
            const float x = r * cosf( a ), z = r * 0.7f * sinf( a ), y = 1.0f + 1.3f * rnd( i + 4 );
            face( x, y, z, 0.42f + 0.2f * rnd( i + 14 ), i % 3 ? Blue : Magenta );
            glow( x, y * 0.5f - 0.15f, z, { 0.006f, y * 0.45f, 0.006f }, Faint );
        }
        arc( enamel, Rose, 0.0f, 0.04f, 0.0f, 3.5f, 0.0f, 2.0f * PI, 0.02f );
        light( 0.0f, 3.0f, 1.2f, "white", 5.0f, 7.0f );
        light( 0.0f, 1.0f, 2.2f, "amber", 3.0f, 5.0f );
        block( 0.0f, 0.0f, 1.1f );
    }
    else if ( name == "netpunch" )
    {
        // The punch clock as tall as a man and a half in the middle, the card racks fanned out on both sides of it, the
        // lines the queue stood in: hundreds of names, no card stamped out again.
        soft( enamel, Violet, place( 0.0f, 1.3f, -0.6f ), 0.85f, 1.3f, 0.45f, 0.14f );
        soft( enamel, Deep, place( 0.0f, 0.12f, -0.6f ), 1.1f, 0.12f, 0.65f, 0.04f );
        face( 0.0f, 2.1f, -0.08f, 0.66f, White );
        glow( 0.0f, 1.2f, -0.1f, { 0.45f, 0.05f, 0.02f }, Magenta );
        glow( 0.0f, 2.72f, -0.6f, { 0.8f, 0.04f, 0.4f }, Blue );
        show( "netschicht", place( 0.0f, 0.65f, -0.16f ), 0.0f, 0.6f, 0.2f, 0.02f, false );
        for ( float side : { -1.0f, 1.0f } )
        {
            const Matrix rack = place( side * 2.75f, 1.25f, -0.15f, -side * 0.3f );
            soft( enamel, Night, rack, 1.65f, 1.2f, 0.09f, 0.03f );
            for ( int row = 0; row < 5; ++row )
                for ( int i = 0; i < 9; ++i )
                {
                    const float x = -1.42f + i * 0.355f, y = -0.9f + row * 0.45f;
                    box( enamel, ( row * 9 + i + v ) % 17 ? Pale : Rose, by( rack, x, y + 0.06f, 0.13f ), 0.12f, 0.15f,
                         0.012f );
                    box( enamel, Deep, by( rack, x, y - 0.11f, 0.14f ), 0.15f, 0.025f, 0.03f );
                }
            glow( side * 2.75f, 2.55f, -0.15f, { 1.4f, 0.03f, 0.04f }, Blue );
            for ( float x : { 1.7f, 2.7f, 3.7f } ) block( side * x, -0.15f, 0.55f );
        }
        for ( float x : { -0.7f, 0.7f } ) glow( x, 0.02f, 1.3f, { 0.045f, 0.01f, 1.3f }, Blue );
        for ( int i = 0; i < 4; ++i ) glow( 0.0f, 0.02f, 0.4f + i * 0.7f, { 0.5f, 0.01f, 0.035f }, Faint );
        light( 0.0f, 3.0f, 1.0f, "white", 4.4f, 6.0f );
        light( -2.8f, 2.2f, 1.4f, "amber", 2.6f, 4.5f );
        light( 2.8f, 2.2f, 1.4f, "amber", 2.6f, 4.5f );
        block( 0.0f, -0.6f, 1.0f );
    }
    else if ( name == "netnames" )
    {
        // The wall of names: panes of lines of writing, one above the other, and one line added by hand.
        for ( int i = -2; i <= 2; ++i )
        {
            const float x = i * 1.5f, z = 0.2f + ( i % 2 ? 0.18f : 0.0f );
            soft( enamel, Night, place( x, 1.65f, z ), 0.66f, 1.55f, 0.03f, 0.01f );
            edges( x, 1.65f, z, 0.68f, 1.57f, 0.03f, i == 0 ? Magenta : Blue, 0.016f );
            for ( int k = 0; k < 19; ++k )
            {
                const float w = 0.2f + 0.36f * rnd( k * 9 + i + 20 );
                glow( x - 0.56f + w * 0.5f, 0.28f + k * 0.14f, z + 0.045f, { w * 0.5f, 0.018f, 0.008f },
                      k % 5 ? Faint : Blue );
            }
            block( x, z, 0.7f );
        }
        show( "netzaehlen", place( 0.0f, 3.35f, 0.3f ), 0.0f, 1.1f, 0.28f, 0.04f, false );
        // A stack of pages adrift before it.
        for ( int i = 0; i < 9; ++i )
        {
            const float x = -2.6f + i * 0.65f, y = 0.25f + 1.0f * rnd( i + 70 ), z = 0.9f + 0.7f * rnd( i + 80 );
            soft( enamel, Chalk, place( x, y, z, rnd( i ) * 3.0f, rnd( i + 3 ) - 0.5f ), 0.14f, 0.006f, 0.2f, 0.004f );
        }
        light( 0.0f, 2.4f, 1.7f, "white", 4.4f, 6.5f );
    }
    else if ( name == "nettally" )
    {
        // The strokes: fives of light, crossed, row on row, on three panes standing free: someone is counting.
        for ( float x : { -2.3f, 0.0f, 2.3f } )
        {
            const float z = x == 0.0f ? -0.7f : 0.1f;
            soft( enamel, Night, place( x, 1.4f, z ), 0.98f, 1.3f, 0.04f, 0.02f );
            edges( x, 1.4f, z, 1.0f, 1.32f, 0.04f, x == 0.0f ? Magenta : Blue, 0.018f );
            for ( int row = 0; row < 7; ++row )
                for ( int g = 0; g < 3; ++g )
                {
                    const float gx = x - 0.62f + g * 0.6f, y = 0.35f + row * 0.34f;
                    const int   n = ( row == 6 && g == 2 ) ? 2 + (int)( v % 3 ) : 5;
                    for ( int i = 0; i < std::min( n, 4 ); ++i )
                        glow( gx + i * 0.085f, y, z + 0.06f, { 0.014f, 0.11f, 0.008f }, White );
                    if ( n == 5 ) glow( gx + 0.128f, y, z + 0.07f, { 0.2f, 0.016f, 0.008f }, Magenta );
                }
            box( enamel, Deep, place( x, 0.05f, z ), 1.1f, 0.05f, 0.3f );
            block( x, z, 0.95f );
        }
        light( 0.0f, 2.4f, 1.6f, "white", 4.2f, 6.0f );
        light( -2.3f, 2.0f, 1.2f, "red", 2.4f, 4.5f );
    }
    else if ( name == "netknot" )
    {
        // The knot where the net holds itself: rings within rings of light round a heart, threads out to the walls.
        cyl( enamel, Deep, 0.0f, 0.0f, 0.0f, 1.3f, 0.22f, 36 );
        for ( float r : { 1.0f, 1.5f, 2.1f } )
            arc( enamel, r > 1.6f ? Rose : Cyan, 0.0f, 0.05f, 0.0f, r, 0.0f, 2.0f * PI, 0.026f );
        ball( enamel, Pale, 0.0f, 2.1f, 0.0f, { 0.62f, 0.62f, 0.62f }, 0.3f, 16 );
        glow( 0.0f, 2.1f, 0.64f, { 0.24f, 0.24f, 0.02f }, Magenta );
        for ( int i = 0; i < 3; ++i )
        {
            const float          a = i * PI / 3.0f;
            std::vector<Vector3> ring;
            for ( int k = 0; k <= 28; ++k )
            {
                const float t = 2.0f * PI * k / 28.0f;
                ring.push_back(
                    { 1.15f * cosf( t ) * cosf( a ), 2.1f + 1.15f * sinf( t ), 1.15f * cosf( t ) * sinf( a ) } );
            }
            pipe( enamel, i == 1 ? Rose : Pale, ring, 0.035f );
        }
        hoop( enamel, Cyan, 0.0f, 2.1f, 0.0f, 1.55f, 0.0f, 2.0f * PI, 0.03f );
        for ( int i = 0; i < 24; ++i )
        {
            const float a = i * 2.0f * PI / 24.0f;
            pipe( enamel, i % 3 ? Violet : Cyan,
                  { { 0.0f, 2.1f, 0.0f },
                    { 2.6f * cosf( a ), 0.8f + 0.5f * rnd( i ), 1.8f * sinf( a ) },
                    { 3.4f * cosf( a ), 0.05f, 2.3f * sinf( a ) } },
                  0.016f );
            glow( 3.4f * cosf( a ), 0.08f, 2.3f * sinf( a ), { 0.07f, 0.04f, 0.07f }, i % 3 ? Blue : Magenta );
        }
        for ( int i = 0; i < 16; ++i )
            glow( ( rnd( i + 30 ) - 0.5f ) * 3.0f, 0.6f + 2.6f * rnd( i + 50 ), ( rnd( i + 70 ) - 0.5f ) * 2.0f,
                  { 0.035f, 0.035f, 0.035f }, White );
        light( 0.0f, 3.2f, 1.4f, "violet", 7.0f, 9.0f );
        light( 0.0f, 0.8f, 2.6f, "cold", 4.0f, 7.0f );
        block( 0.0f, 0.0f, 1.45f );
    }
    else if ( name == "netfill" )
    {
        const Color k[5] = { Cyan, Rose, Pale, Violet, Chalk };
        glow( 0.0f, 0.02f, 0.0f, { 0.8f, 0.006f, 0.012f }, v % 2 ? Magenta : Blue );
        if ( v == 0 )
        {
            // Stacks of plates and cups that nobody took back.
            for ( int i = 0; i < 3; ++i )
            {
                const float x = -0.55f + i * 0.55f, z = ( i % 2 ) * 0.4f - 0.2f;
                for ( int j = 0; j < 4 + i * 2; ++j )
                    cyl( enamel, j % 3 ? Chalk : Cyan, x, j * 0.07f, z, 0.24f, 0.045f, 16 );
                cyl( enamel, Rose, x, ( 4 + i * 2 ) * 0.07f, z, 0.1f, 0.16f, 10 );
            }
        }
        else if ( v == 1 )
        {
            // Coats on a stand of light, hung for people who are not here.
            cyl( enamel, Deep, 0.0f, 0.0f, 0.0f, 0.06f, 2.0f, 8 );
            glow( 0.0f, 2.02f, 0.0f, { 0.8f, 0.016f, 0.016f }, Blue );
            for ( int i = 0; i < 3; ++i )
            {
                const float x = -0.65f + i * 0.65f;
                soft( enamel, k[( i + 1 ) % 4], place( x, 1.4f, 0.04f ), 0.24f, 0.5f, 0.1f, 0.07f );
                ball( enamel, Night, x, 1.98f, 0.06f, { 0.14f, 0.08f, 0.1f } );
            }
        }
        else if ( v == 2 )
        {
            // A crate of milk, every bottle the same.
            soft( enamel, Deep, place( 0.0f, 0.18f, 0.0f ), 0.66f, 0.18f, 0.42f, 0.03f );
            for ( int i = 0; i < 4; ++i )
                for ( int j = 0; j < 3; ++j )
                {
                    const float x = -0.45f + i * 0.3f, z = -0.26f + j * 0.26f;
                    cyl( enamel, Chalk, x, 0.36f, z, 0.1f, 0.3f, 12 );
                    cyl( enamel, ( i + j ) % 5 ? Cyan : Rose, x, 0.66f, z, 0.045f, 0.1f, 8 );
                }
        }
        else if ( v == 3 )
        {
            // School bags put down in a row, one open.
            for ( int i = 0; i < 3; ++i )
            {
                const float x = -0.66f + i * 0.66f;
                soft( enamel, k[i], place( x, 0.3f, 0.0f, ( rnd( i ) - 0.5f ) * 0.6f ), 0.26f, 0.3f, 0.16f, 0.1f );
                soft( enamel, Night, place( x, 0.24f, 0.18f ), 0.16f, 0.13f, 0.03f, 0.03f );
                hoop( enamel, Chalk, x, 0.62f, 0.0f, 0.1f, 0.0f, PI, 0.022f );
            }
            box( enamel, Chalk, place( 0.1f, 0.03f, 0.6f, 0.4f ), 0.2f, 0.01f, 0.28f );
        }
        else if ( v == 4 )
        {
            // Pages that did not land.
            for ( int i = 0; i < 14; ++i )
                soft( enamel, i % 4 ? Chalk : Rose,
                      place( ( rnd( i ) - 0.5f ) * 1.6f, 0.1f + 1.4f * rnd( i + 20 ), ( rnd( i + 40 ) - 0.5f ) * 1.3f,
                             rnd( i + 60 ) * 3.0f, rnd( i + 80 ) - 0.5f ),
                      0.17f, 0.006f, 0.23f, 0.004f );
        }
        else if ( v == 5 )
        {
            // Toys: blocks, a ball, a small horse.
            for ( int i = 0; i < 5; ++i )
                soft( enamel, k[i % 4],
                      place( -0.6f + ( i % 3 ) * 0.3f, 0.13f + ( i / 3 ) * 0.26f, -0.2f, rnd( i ) * 0.5f ), 0.13f,
                      0.13f, 0.13f, 0.03f );
            ball( enamel, Rose, 0.55f, 0.28f, 0.35f, { 0.28f, 0.28f, 0.28f } );
            soft( enamel, Pale, place( 0.55f, 0.55f, -0.4f ), 0.3f, 0.14f, 0.1f, 0.07f );
            soft( enamel, Pale, place( 0.85f, 0.82f, -0.4f ), 0.1f, 0.17f, 0.08f, 0.05f );
            for ( float x : { 0.36f, 0.74f } ) box( enamel, Night, place( x, 0.24f, -0.4f ), 0.035f, 0.2f, 0.07f );
        }
        else if ( v == 6 )
        {
            // Suitcases, packed for the train.
            for ( int i = 0; i < 4; ++i )
            {
                const float x = -0.55f + ( i % 2 ) * 0.9f, y = 0.24f + ( i / 2 ) * 0.42f;
                soft( enamel, k[( i + 3 ) % 4], place( x, y, ( i / 2 ) * 0.1f, i * 0.12f ), 0.4f, 0.2f, 0.26f, 0.06f );
                for ( float s : { -0.22f, 0.22f } )
                    box( enamel, Night, place( x + s, y, ( i / 2 ) * 0.1f, i * 0.12f ), 0.025f, 0.21f, 0.27f );
                if ( i > 1 ) hoop( enamel, Chalk, x, y + 0.22f, 0.1f, 0.1f, 0.0f, PI, 0.02f );
            }
        }
        else if ( v == 7 )
        {
            // Umbrellas in their stand, forgotten.
            lathe( enamel, Deep, 0.0f, 0.0f, 0.0f,
                   { { 0.0f, 0.0f }, { 0.34f, 0.02f }, { 0.3f, 0.55f }, { 0.34f, 0.58f } }, 18 );
            for ( int i = 0; i < 5; ++i )
            {
                const float a = i * 1.3f, x = 0.16f * cosf( a ), z = 0.16f * sinf( a );
                pipe( enamel, Chalk, { { x, 0.1f, z }, { x * 3.0f, 1.4f, z * 3.0f } }, 0.018f );
                lathe( enamel, k[i % 4], x * 2.4f, 0.75f, z * 2.4f,
                       { { 0.02f, 0.0f }, { 0.11f, 0.4f }, { 0.02f, 0.62f } }, 10 );
                hoop( enamel, Chalk, x * 3.0f + 0.07f, 1.4f, z * 3.0f, 0.07f, 0.0f, PI, 0.018f );
            }
        }
        else if ( v == 8 )
        {
            // Leaves of a calendar, all the same day, standing in their own rows.
            for ( int i = 0; i < 9; ++i )
            {
                const float x = -0.6f + ( i % 3 ) * 0.6f, y = 0.4f + ( i / 3 ) * 0.55f, z = -0.2f + ( i / 3 ) * 0.1f;
                soft( enamel, Chalk, place( x, y, z, 0.0f, ( rnd( i ) - 0.5f ) * 0.4f ), 0.22f, 0.24f, 0.008f, 0.004f );
                box( enamel, Rose, place( x, y + 0.19f, z + 0.012f ), 0.22f, 0.05f, 0.004f );
                for ( int j = 0; j < 2; ++j )
                    box( enamel, Night, place( x - 0.06f + j * 0.12f, y - 0.06f, z + 0.012f ), 0.02f, 0.11f, 0.003f );
            }
        }
        else
        {
            // Small stones with a light on each, one for a name.
            for ( int i = 0; i < 7; ++i )
            {
                const float a = i * 0.9f, r = i ? 0.62f : 0.0f, x = r * cosf( a ), z = r * sinf( a );
                soft( enamel, i % 2 ? Deep : Violet, place( x, 0.14f, z, a ), 0.17f, 0.14f, 0.1f, 0.06f );
                glow( x, 0.42f + 0.1f * rnd( i ), z, { 0.025f, 0.06f, 0.025f }, White );
            }
        }
        block( 0.0f, 0.0f, 0.75f );
    }
    else if ( name == "netpane" )
    {
        // A pane of somebody's room that did not quite hold: a window frame standing by itself, a piece of wall adrift.
        edges( 0.0f, 1.2f, 0.0f, 0.85f, 0.9f, 0.03f, White, 0.016f );
        glow( 0.0f, 1.2f, 0.0f, { 0.012f, 0.9f, 0.012f }, Faint );
        glow( 0.0f, 1.2f, 0.0f, { 0.85f, 0.012f, 0.012f }, Faint );
        box( enamel, Deep, place( 0.0f, 0.1f, 0.0f ), 0.95f, 0.1f, 0.22f );
        for ( int i = 0; i < 4; ++i )
            soft(
                enamel, i % 2 ? Violet : Pale,
                place( -0.9f + i * 0.6f, 0.4f + 1.9f * rnd( i ), 0.25f * ( i % 2 ? 1.0f : -1.0f ), rnd( i + 4 ), 0.3f ),
                0.11f, 0.11f, 0.015f, 0.005f );
        block( 0.0f, 0.0f, 0.75f );
    }
    else if ( name == "netchairs" )
    {
        // Chairs of a memory, piled: none of them on all four feet.
        chair( -0.45f, 0.0f, 0.1f, 0.6f, Pale );
        chair( 0.45f, 0.0f, -0.1f, 2.4f, Cyan );
        chair( 0.0f, 0.62f, 0.0f, 4.0f, Rose );
        chair( -0.2f, 1.35f, 0.05f, 1.2f, Pale );
        glow( 0.0f, 0.02f, 0.0f, { 0.85f, 0.006f, 0.012f }, Faint );
        glow( 0.0f, 0.02f, 0.0f, { 0.012f, 0.006f, 0.65f }, Faint );
        block( 0.0f, 0.0f, 0.75f );
    }
    else if ( name == "netlamp" )
    {
        // A kitchen lamp that hangs from nothing and lights a circle nobody sits in.
        for ( float r : { 0.55f, 0.8f } )
            arc( enamel, r > 0.6f ? Rose : Cyan, 0.0f, 0.04f, 0.0f, r, 0.0f, 2.0f * PI, 0.016f );
        lathe( enamel, Violet, 0.0f, 1.8f, 0.0f,
               { { 0.44f, 0.0f }, { 0.36f, 0.1f }, { 0.1f, 0.26f }, { 0.03f, 0.3f } } );
        glow( 0.0f, 1.8f, 0.0f, { 0.22f, 0.016f, 0.22f }, White );
        glow( 0.0f, 2.45f, 0.0f, { 0.01f, 0.35f, 0.01f }, Faint );
        light( 0.0f, 1.7f, 0.0f, "amber", 2.6f, 3.0f );
    }
    else
        return false;
    return true;
}

}   // namespace spaceopera
