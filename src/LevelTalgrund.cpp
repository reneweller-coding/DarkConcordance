/**
 * @file LevelTalgrund.cpp
 * @brief   What the rooms of Talgrund are known by (sets/talgrund.txt), the settlement Unzu surveyed: the painted
 *          welcome sign, the one pump, the cow byre, the tea table laid for the drone, the barn with the child's
 *          drawing of the counter, the container where sixty-one wait, the desk of census sheets, the examiner's bank.
 * @details Built with a piece's frame (LevelPieces.h). A farming settlement of minds: warm earth and timber outdoors;
 *          the examiner's end is cold white light on glass.
 * @author  Rene Weller
 */
#include "LevelPieces.h"

namespace spaceopera
{

bool Level::PieceFrame::talgrund( const std::string &name, unsigned v )
{
    const Color   Timber = { 142, 108, 72, 255 }, Plank = { 116, 86, 58, 255 }, Red2 = { 150, 70, 52, 255 },
                  Roof = { 96, 104, 112, 255 }, Cream = { 224, 212, 184, 255 }, Leaf = { 86, 134, 66, 255 },
                  Hay = { 206, 170, 86, 255 }, Teal = { 76, 122, 120, 255 }, Night = { 34, 36, 40, 255 },
                  Hide = { 216, 208, 196, 255 }, Patch = { 92, 66, 52, 255 }, Pink = { 214, 140, 128, 255 },
                  Stone = { 148, 140, 126, 255 }, Water = { 70, 116, 138, 255 }, White2 = { 214, 220, 228, 255 };
    const Vector4 Lamp = { 5.0f, 3.2f, 1.1f, 0.0f }, Scan = { 1.4f, 3.2f, 4.4f, 0.0f },
                  Erase = { 4.2f, 4.4f, 4.8f, 0.0f }, Eye = { 5.0f, 3.6f, 0.4f, 0.0f };
    MeshBuilder  &metal = m_kit.m_metal, &enamel = m_kit.m_enamel, &cloth = m_kit.m_cloth, &rock = m_kit.m_rock;
    m_painted = true;

    // A post of timber with a lantern on its arm.
    auto lantern = [&]( float x, float z, float h )
    {
        box( enamel, Plank, place( x, h * 0.5f, z ), 0.07f, h * 0.5f, 0.07f );
        box( enamel, Plank, place( x + 0.22f, h, z ), 0.26f, 0.05f, 0.05f );
        soft( metal, Night, place( x + 0.42f, h - 0.14f, z ), 0.1f, 0.02f, 0.1f, 0.01f );
        glow( x + 0.42f, h - 0.3f, z, { 0.08f, 0.12f, 0.08f }, Lamp );
    };
    // A fence run of posts and two rails.
    auto fence = [&]( float x0, float x1, float z )
    {
        for ( float x = x0; x <= x1 + 0.01f; x += 1.0f )
            box( enamel, Plank, place( x, 0.45f, z ), 0.05f, 0.45f, 0.05f );
        for ( float y : { 0.38f, 0.72f } )
            box( enamel, Timber, place( ( x0 + x1 ) * 0.5f, y, z ), ( x1 - x0 ) * 0.5f, 0.045f, 0.03f );
    };

    if ( name == "tgwelcome" )
    {
        // The welcome sign, painted by hand, on two trunks: 412 souls, 3 cows, 1 pump; flower beds under it.
        for ( float x : { -2.7f, 2.7f } )
        {
            cyl( enamel, Plank, x, 0.0f, 0.0f, 0.18f, 3.1f, 12 );
            block( x, 0.0f, 0.35f );
            lantern( x + ( x < 0 ? -0.9f : 0.5f ), 0.5f, 2.0f );
        }
        for ( int k = 0; k < 5; ++k )
            soft( enamel, k % 2 ? Timber : Color{ 156, 120, 80, 255 }, place( 0.0f, 1.35f + k * 0.36f, 0.0f ), 2.9f,
                  0.17f, 0.09f, 0.03f );
        show( "talgrund_schild", place( 0.0f, 2.07f, 0.0f ), 0.0f, 2.6f, 0.82f, 0.11f, false );
        for ( float s : { -1.0f, 1.0f } ) box( enamel, Red2, place( s * 1.5f, 3.38f, 0.0f, 0.0f ), 1.6f, 0.06f, 0.3f );
        soft( rock, Stone, place( 0.0f, 0.12f, 0.45f ), 2.4f, 0.12f, 0.4f, 0.06f );
        for ( int i = 0; i < 34; ++i )
        {
            const float x = -2.2f + i * 0.135f, z = 0.45f + ( rnd( i ) - 0.5f ) * 0.5f;
            ball( enamel, Leaf, x, 0.3f, z, { 0.14f, 0.11f, 0.14f }, 0.6f, 6 );
            ball( enamel, i % 3 ? Color{ 232, 190, 60, 255 } : Color{ 206, 70, 80, 255 }, x, 0.45f, z,
                  { 0.05f, 0.05f, 0.05f } );
        }
        light( 0.0f, 3.2f, 1.6f, "amber", 5.0f, 7.0f );
        block( -1.3f, 0.3f, 0.7f );
        block( 0.0f, 0.3f, 0.7f );
        block( 1.3f, 0.3f, 0.7f );
    }
    else if ( name == "tgpump" )
    {
        // The one pump under its little roof, the trough the cows drink from, the pipe run, the buckets.
        lathe( rock, Stone, 0.0f, 0.0f, 0.0f, { { 2.0f, 0.0f }, { 2.0f, 0.22f }, { 1.6f, 0.26f }, { 0.0f, 0.26f } },
               32 );
        soft( metal, Red2, place( 0.0f, 0.75f, 0.0f ), 0.5f, 0.5f, 0.4f, 0.14f );
        cyl( metal, Red2, 0.0f, 1.25f, 0.0f, 0.24f, 0.7f, 18 );
        ball( metal, Night, 0.0f, 2.0f, 0.0f, { 0.26f, 0.16f, 0.26f } );
        wheel( Color{ 232, 190, 60, 255 }, 0.0f, 0.85f, 0.46f, 0.3f );
        pipe( metal, Roof, { { 0.2f, 1.6f, 0.0f }, { 1.0f, 1.7f, 0.0f }, { 1.6f, 1.3f, 0.0f } }, 0.1f );
        for ( int k = 0; k < 5; ++k ) glow( 1.68f, 1.15f - k * 0.2f, 0.0f, { 0.015f, 0.07f, 0.015f }, Scan );
        soft( enamel, Timber, place( 2.55f, 0.3f, 0.0f ), 1.15f, 0.28f, 0.5f, 0.05f );
        box( enamel, Water, place( 2.55f, 0.59f, 0.0f ), 1.02f, 0.012f, 0.38f );
        for ( float x : { -1.6f, 1.6f } )
            for ( float z : { -1.0f, 1.0f } ) box( enamel, Plank, place( x, 1.45f, z ), 0.07f, 1.45f, 0.07f );
        for ( float s : { -1.0f, 1.0f } )
            box( enamel, Roof, place( 0.0f, 3.05f, s * 0.6f, 0.0f, s * -0.35f ), 2.0f, 0.04f, 0.68f );
        for ( int i = 0; i < 3; ++i )
            cyl( metal, Roof, -1.5f - ( i % 2 ) * 0.4f, 0.26f, -0.5f + i * 0.5f, 0.2f, 0.36f, 14 );
        show( "talgrund_pumpe", place( 0.0f, 2.6f, 1.02f ), 0.0f, 0.7f, 0.2f, 0.02f, false );
        lantern( -3.1f, 0.8f, 2.2f );
        light( 0.0f, 2.4f, 0.9f, "amber", 4.6f, 6.0f );
        light( 2.6f, 1.6f, 1.2f, "cold", 2.6f, 4.0f );
        block( 0.0f, 0.0f, 1.7f );
        block( 2.6f, 0.0f, 1.0f );
    }
    else if ( name == "tgbyre" )
    {
        // Three cows in their open byre, each with her number tag, straw, the fence, the hay rack.
        for ( int i = 0; i < 3; ++i )
        {
            const float  x = -2.8f + i * 2.8f, z = ( i == 1 ? 0.3f : -0.1f ), turn = ( i - 1 ) * 0.3f + 0.1f;
            const Matrix m = place( x, 0.95f, z, turn );
            soft( cloth, Hide, m, 0.45f, 0.42f, 0.86f, 0.3f );
            for ( int k = 0; k < 3; ++k )
                soft( cloth, Patch, by( m, ( rnd( i * 5 + k ) - 0.5f ) * 0.5f, 0.3f, -0.5f + k * 0.45f ), 0.22f, 0.16f,
                      0.2f, 0.14f );
            for ( float sx : { -0.28f, 0.28f } )
                for ( float sz : { -0.6f, 0.6f } )
                    soft( cloth, Hide, by( m, sx, -0.64f, sz ), 0.09f, 0.32f, 0.1f, 0.06f );
            const Matrix head = by( m, 0.0f, 0.22f, 1.05f, 0.35f );
            soft( cloth, Hide, head, 0.22f, 0.24f, 0.28f, 0.14f );
            soft( cloth, Pink, by( head, 0.0f, -0.12f, 0.24f ), 0.16f, 0.1f, 0.09f, 0.07f );
            for ( float s : { -1.0f, 1.0f } )
            {
                soft( cloth, Patch, by( head, s * 0.27f, 0.14f, -0.08f ), 0.09f, 0.05f, 0.06f, 0.03f );
                soft( enamel, Cream, by( head, s * 0.13f, 0.3f, -0.05f ), 0.035f, 0.09f, 0.035f, 0.025f );
            }
            box( enamel, Color{ 232, 190, 60, 255 }, by( head, 0.26f, 0.02f, -0.02f ), 0.012f, 0.07f, 0.06f );
            block( x, z, 0.95f );
        }
        soft( enamel, Hay, place( 0.0f, 0.04f, 0.3f ), 4.2f, 0.04f, 1.6f, 0.03f );
        for ( int i = 0; i < 40; ++i )
            box(
                enamel, i % 2 ? Hay : Color{ 224, 194, 108, 255 },
                place( ( rnd( i ) - 0.5f ) * 8.0f, 0.11f, 0.3f + ( rnd( i + 50 ) - 0.5f ) * 3.0f, rnd( i + 9 ) * 3.0f ),
                0.22f, 0.012f, 0.025f );
        fence( -4.4f, 4.4f, -1.5f );
        for ( float x : { -4.4f, 4.4f } ) block( x, -1.5f, 0.3f );
        for ( float x : { -3.0f, -1.5f, 0.0f, 1.5f, 3.0f } ) block( x, -1.5f, 0.5f );
        for ( float x : { -3.6f, 3.6f } )
        {
            soft( enamel, Hay, place( x, 0.45f, -0.9f ), 0.55f, 0.45f, 0.4f, 0.2f );
            box( enamel, Red2, place( x, 0.45f, -0.9f ), 0.57f, 0.03f, 0.42f );
        }
        lantern( -4.6f, 1.2f, 2.2f );
        lantern( 4.3f, 1.2f, 2.2f );
        light( 0.0f, 2.8f, 0.8f, "amber", 5.0f, 7.5f );
    }
    else if ( name == "tgtea" )
    {
        // The tea table under a string of lamps: five cups for the family, a sixth for the survey drone, on a saucer.
        soft( enamel, Timber, place( 0.0f, 0.74f, 0.0f ), 3.1f, 0.05f, 0.75f, 0.025f );
        soft( cloth, Teal, place( 0.0f, 0.8f, 0.0f ), 2.9f, 0.008f, 0.32f, 0.004f );
        for ( float x : { -2.9f, 0.0f, 2.9f } )
            for ( float z : { -0.6f, 0.6f } ) box( enamel, Plank, place( x, 0.36f, z ), 0.07f, 0.36f, 0.07f );
        lathe( enamel, Color{ 176, 72, 56, 255 }, 0.0f, 0.8f, 0.0f,
               { { 0.0f, 0.0f }, { 0.2f, 0.02f }, { 0.26f, 0.18f }, { 0.14f, 0.34f }, { 0.06f, 0.4f } }, 18 );
        pipe( enamel, Color{ 176, 72, 56, 255 }, { { 0.2f, 0.94f, 0.0f }, { 0.4f, 1.14f, 0.0f } }, 0.035f );
        const float cx[6] = { -1.5f, -0.75f, 0.7f, 1.45f, -0.55f, 1.0f };
        const float cz[6] = { 0.45f, -0.45f, 0.45f, -0.45f, 0.48f, -0.1f };
        for ( int i = 0; i < 6; ++i )
        {
            cyl( enamel, Cream, cx[i], 0.8f, cz[i], 0.14f, 0.015f, 16 );
            cyl( enamel, i == 5 ? Color{ 232, 190, 60, 255 } : White2, cx[i], 0.815f, cz[i], 0.075f, 0.11f, 12 );
        }
        // Ten chairs, five to a side, their backs away from the table.
        for ( int i = 0; i < 10; ++i )
        {
            const float x = -2.6f + ( i % 5 ) * 1.3f, z = i < 5 ? 1.3f : -1.3f, back = i < 5 ? 0.27f : -0.27f;
            soft( enamel, Plank, place( x, 0.44f, z ), 0.3f, 0.04f, 0.27f, 0.02f );
            soft( enamel, i % 3 ? Plank : Teal, place( x, 0.9f, z + back ), 0.3f, 0.24f, 0.035f, 0.015f );
            for ( float sx : { -0.24f, 0.24f } )
            {
                box( enamel, Plank, place( x + sx, 0.22f, z - back * 0.8f ), 0.035f, 0.22f, 0.035f );
                box( enamel, Plank, place( x + sx, 0.57f, z + back ), 0.035f, 0.57f, 0.035f );
            }
        }
        for ( float x : { -3.8f, 3.8f } )
        {
            box( enamel, Plank, place( x, 1.5f, -1.0f ), 0.07f, 1.5f, 0.07f );
            block( x, -1.0f, 0.3f );
        }
        pipe( cloth, Night, { { -3.8f, 2.95f, -1.0f }, { 0.0f, 2.45f, 0.0f }, { 3.8f, 2.95f, -1.0f } }, 0.012f );
        for ( int i = 1; i < 12; ++i )
        {
            const float t = i / 12.0f, x = -3.8f + 7.6f * t, sag = 4.0f * t * ( 1.0f - t );
            glow( x, 2.88f - 0.5f * sag, -1.0f + sag, { 0.06f, 0.08f, 0.06f }, Lamp );
        }
        // The drone, hovering at its place, its eye on the cup.
        ball( metal, White2, 1.9f, 1.55f, -0.2f, { 0.34f, 0.28f, 0.34f } );
        arc( metal, Roof, 1.9f, 1.55f, -0.2f, 0.45f, 0.0f, 2.0f * PI, 0.035f );
        glow( 1.62f, 1.52f, -0.03f, { 0.07f, 0.07f, 0.07f }, Eye );
        light( 0.0f, 2.3f, 0.3f, "amber", 5.0f, 6.0f );
        light( 1.9f, 1.6f, 0.4f, "cold", 1.8f, 2.6f );
        block( 0.0f, 0.0f, 1.2f );
        block( -2.0f, 0.0f, 1.2f );
        block( 2.0f, 0.0f, 1.2f );
    }
    else if ( name == "tgbarn" )
    {
        // The barn wall with the child's drawing across its doors: a round machine with one yellow eye, THE COUNTER.
        soft( enamel, Red2, place( 0.0f, 1.7f, 0.1f ), 3.9f, 1.7f, 0.1f, 0.03f );
        for ( int i = 0; i < 26; ++i )
            box( enamel, Color{ 128, 58, 44, 255 }, place( -3.75f + i * 0.3f, 1.7f, 0.215f ), 0.012f, 1.68f, 0.008f );
        for ( float s : { -1.0f, 1.0f } ) box( enamel, Roof, place( s * 2.0f, 3.75f, 0.2f, 0.0f ), 2.1f, 0.09f, 0.35f );
        for ( float x : { -1.95f, 1.95f } )
        {
            box( enamel, Cream, place( x, 2.62f, 0.24f ), 0.04f, 0.04f, 0.02f );
            box( enamel, Cream, place( x, 1.3f, 0.23f ), 0.05f, 1.3f, 0.015f );
        }
        box( enamel, Cream, place( 0.0f, 2.64f, 0.23f ), 2.0f, 0.06f, 0.015f );
        show( "talgrund_zaehler", place( 0.0f, 1.4f, 0.12f ), 0.0f, 1.8f, 1.18f, 0.13f, false );
        for ( float s : { -1.0f, 1.0f } )
        {
            for ( int k = 0; k < 2; ++k )
                soft( enamel, Hay, place( s * 3.0f, 0.3f + k * 0.55f, 0.75f - k * 0.1f ), 0.6f - k * 0.1f, 0.28f, 0.42f,
                      0.1f );
            block( s * 3.0f, 0.75f, 0.7f );
            lantern( s * 4.3f, 0.6f, 2.1f );
        }
        cyl( metal, Teal, -1.4f, 0.0f, 0.7f, 0.14f, 0.22f, 12 );
        for ( int i = 0; i < 5; ++i )
            pipe( enamel, i % 2 ? Color{ 232, 190, 60, 255 } : Water,
                  { { -1.1f + i * 0.13f, 0.03f, 0.7f }, { -1.0f + i * 0.13f, 0.03f, 0.95f } }, 0.022f );
        light( 0.0f, 2.8f, 1.8f, "amber", 5.0f, 6.5f );
        for ( float x : { -2.0f, -0.7f, 0.7f, 2.0f } ) block( x, 0.2f, 0.62f );
    }
    else if ( name == "tgcontainer" )
    {
        // The transport container, its doors open: sixty-one numbers painted on it, rows of small lights inside.
        soft( metal, Teal, place( 0.0f, 1.45f, -0.95f ), 3.3f, 1.45f, 0.08f, 0.03f );
        soft( metal, Teal, place( 0.0f, 2.92f, -0.1f ), 3.3f, 0.07f, 0.95f, 0.03f );
        for ( float x : { -3.25f, 3.25f } ) soft( metal, Teal, place( x, 1.45f, -0.1f ), 0.08f, 1.45f, 0.93f, 0.03f );
        for ( int i = 0; i < 17; ++i )
            box( metal, Color{ 58, 96, 96, 255 }, place( -3.0f + i * 0.375f, 1.45f, -0.85f ), 0.05f, 1.38f, 0.03f );
        for ( float s : { -1.0f, 1.0f } )
        {
            const Matrix d = place( s * 3.9f, 1.42f, 1.25f, -s * 1.05f );
            soft( metal, Teal, d, 0.85f, 1.42f, 0.05f, 0.02f );
            for ( float x : { -0.3f, 0.3f } ) box( metal, Steel, by( d, x, 0.0f, 0.07f ), 0.025f, 1.3f, 0.015f );
            block( s * 3.9f, 1.25f, 0.6f );
        }
        for ( int i = 0; i < 61; ++i )
        {
            const int   row = i / 16, col = i % 16;
            const float x = -2.8f + col * 0.37f, y = 0.45f + row * 0.55f, z = -0.55f + ( row % 2 ) * 0.1f;
            glow( x, y, z, { 0.06f, 0.07f, 0.06f }, i == (int)( v % 61 ) ? Eye : Scan );
            box( metal, Night, place( x, y - 0.12f, z ), 0.11f, 0.025f, 0.11f );
        }
        for ( float y : { 0.3f, 0.85f, 1.4f, 1.95f } ) box( metal, Roof, place( 0.0f, y, -0.6f ), 3.1f, 0.02f, 0.22f );
        show( "talgrund_61", place( 0.0f, 2.62f, 0.82f ), 0.0f, 1.0f, 0.24f, 0.05f, false );
        box( m_kit.m_hazard, WHITE, place( 0.0f, 0.03f, 1.15f ), 2.9f, 0.015f, 0.14f );
        light( 0.0f, 2.2f, 0.4f, "cold", 4.6f, 5.0f );
        light( 0.0f, 3.2f, 2.2f, "white", 3.2f, 6.0f );
        for ( float x : { -2.6f, -1.3f, 0.0f, 1.3f, 2.6f } ) block( x, -0.3f, 0.9f );
    }
    else if ( name == "tgdesk" )
    {
        // The survey post: a long table of forms in stacks, the board of households with one field left empty.
        soft( metal, Night, place( 0.0f, 2.0f, 0.1f ), 2.6f, 0.95f, 0.07f, 0.03f );
        show( "talgrund_bogen", place( 0.0f, 2.0f, 0.1f ), 0.0f, 2.45f, 0.86f, 0.08f, false );
        for ( float x : { -2.4f, 2.4f } ) box( enamel, Plank, place( x, 0.55f, 0.12f ), 0.07f, 0.55f, 0.07f );
        soft( enamel, Timber, place( 0.0f, 0.76f, 1.0f ), 2.9f, 0.05f, 0.55f, 0.025f );
        for ( float x : { -2.7f, -0.9f, 0.9f, 2.7f } )
            box( enamel, Plank, place( x, 0.37f, 1.0f ), 0.06f, 0.37f, 0.45f );
        for ( int i = 0; i < 9; ++i )
        {
            const float x = -2.55f + i * 0.64f;
            const int   n = 2 + (int)( rnd( i ) * 7.0f );
            for ( int k = 0; k < n; ++k )
                box( cloth, k % 5 ? Cream : White2,
                     place( x, 0.825f + k * 0.022f, 1.0f + ( rnd( i * 9 + k ) - 0.5f ) * 0.08f ), 0.21f, 0.01f, 0.29f );
        }
        for ( int i = 0; i < 4; ++i )
        {
            const float x = -2.25f + i * 1.5f;
            soft( enamel, Plank, place( x, 0.45f, 2.0f ), 0.25f, 0.035f, 0.25f, 0.015f );
            box( enamel, Plank, place( x, 0.22f, 2.0f ), 0.05f, 0.22f, 0.05f );
        }
        ball( metal, White2, 2.0f, 1.4f, 1.4f, { 0.26f, 0.22f, 0.26f } );
        glow( 1.8f, 1.38f, 1.55f, { 0.05f, 0.05f, 0.05f }, Eye );
        for ( int k = 0; k < 6; ++k )
            glow( 1.7f - k * 0.06f, 1.3f - k * 0.08f, 1.45f - k * 0.08f, { 0.012f, 0.012f, 0.012f }, Scan );
        light( 0.0f, 2.6f, 1.8f, "soft", 4.6f, 6.0f );
        for ( float x : { -2.2f, -0.8f, 0.8f, 2.2f } ) block( x, 1.0f, 0.75f );
    }
    else if ( name == "tgexamine" )
    {
        // The Thorough Examination: the correcting bank, panes of the record hanging in the air, one line struck out and
        // written over, the white bars that erase.
        soft( metal, White2, place( 0.0f, 0.5f, 0.0f ), 2.2f, 0.5f, 0.9f, 0.14f );
        for ( float z : { -0.92f, 0.92f } ) glow( 0.0f, 0.75f, z, { 2.0f, 0.03f, 0.012f }, Erase );
        for ( int i = -2; i <= 2; ++i )
        {
            const float x = i * 1.7f, y = 2.5f - fabsf( (float)i ) * 0.18f, z = -0.5f + fabsf( (float)i ) * 0.35f;
            soft( metal, Night, place( x, y, z, -i * 0.2f ), 0.72f, 0.92f, 0.03f, 0.012f );
            show( i == 0 ? "talgrund_korrektur" : "talgrund_protokoll", place( x, y, z, -i * 0.2f ), 0.0f, 0.66f, 0.84f,
                  0.04f, false );
            glow( x, y - 0.98f, z, { 0.7f, 0.016f, 0.016f }, i == 0 ? Vector4{ 5.0f, 0.5f, 0.3f, 0.0f } : Erase );
        }
        for ( float x : { -4.2f, 4.2f } )
        {
            for ( int k = 0; k < 6; ++k )
                box( metal, k % 2 ? White2 : Roof, place( x, 0.25f + k * 0.5f, 0.0f ), 0.3f, 0.24f, 0.3f );
            glow( x, 1.6f, 0.34f, { 0.05f, 1.35f, 0.012f }, Erase );
            block( x, 0.0f, 0.5f );
        }
        for ( int i = 0; i < 26; ++i )
            glow( ( rnd( i ) - 0.5f ) * 9.0f, 0.3f + 3.4f * rnd( i + 30 ), ( rnd( i + 60 ) - 0.5f ) * 3.0f,
                  { 0.05f, 0.05f, 0.05f }, Erase );
        light( 0.0f, 3.6f, 2.0f, "white", 6.0f, 9.0f );
        light( -4.0f, 1.6f, 1.2f, "cold", 3.0f, 5.0f );
        light( 4.0f, 1.6f, 1.2f, "cold", 3.0f, 5.0f );
        for ( float x : { -1.5f, 0.0f, 1.5f } ) block( x, 0.0f, 1.1f );
    }
    else if ( name == "tgfill" )
    {
        if ( v == 0 )
        {
            // Milk churns.
            for ( int i = 0; i < 3; ++i )
            {
                const float x = -0.55f + i * 0.55f;
                lathe( metal, Roof, x, 0.0f, 0.3f,
                       { { 0.0f, 0.0f }, { 0.22f, 0.02f }, { 0.22f, 0.55f }, { 0.11f, 0.72f }, { 0.13f, 0.8f } }, 16 );
                cyl( metal, Cream, x, 0.8f, 0.3f, 0.14f, 0.05f, 16 );
            }
        }
        else if ( v == 1 )
        {
            // Crates of turnips and onions.
            glow( 0.0f, 1.95f, 0.3f, { 0.12f, 0.08f, 0.12f }, Vector4{ 5.0f, 3.2f, 1.1f, 0.0f } );
            light( 0.0f, 1.8f, 0.9f, "amber", 3.0f, 4.5f );
            for ( int i = 0; i < 2; ++i )
            {
                const float x = -0.42f + i * 0.84f;
                soft( enamel, Timber, place( x, 0.2f, 0.35f, i * 0.2f ), 0.38f, 0.2f, 0.3f, 0.03f );
                for ( int k = 0; k < 8; ++k )
                    ball( enamel, i ? Color{ 190, 140, 80, 255 } : Color{ 192, 130, 160, 255 },
                          x - 0.24f + ( k % 4 ) * 0.16f, 0.45f, 0.26f + ( k / 4 ) * 0.17f, { 0.09f, 0.085f, 0.09f } );
            }
        }
        else if ( v == 2 )
        {
            // Rakes, a fork and a scythe stood against a rail.
            box( enamel, Plank, place( 0.0f, 1.05f, 0.16f ), 0.85f, 0.04f, 0.04f );
            for ( float x : { -0.8f, 0.8f } ) box( enamel, Plank, place( x, 0.52f, 0.16f ), 0.04f, 0.52f, 0.04f );
            for ( int i = 0; i < 4; ++i )
            {
                const float x = -0.55f + i * 0.37f;
                pipe( enamel, Timber, { { x, 0.0f, 0.55f }, { x + 0.04f, 1.6f, 0.18f } }, 0.028f );
                box( metal, Roof, place( x + 0.04f, 1.62f, 0.18f ), i % 2 ? 0.16f : 0.1f, 0.03f, 0.03f );
                for ( int k = -1; k <= 1; ++k )
                    box( metal, Roof, place( x + 0.04f + k * 0.08f, 1.72f, 0.18f ), 0.012f, 0.09f, 0.012f );
            }
        }
        else if ( v == 3 )
        {
            // Washing on a line.
            for ( float x : { -0.9f, 0.9f } ) box( enamel, Plank, place( x, 0.9f, 0.3f ), 0.045f, 0.9f, 0.045f );
            pipe( cloth, Night, { { -0.9f, 1.72f, 0.3f }, { 0.0f, 1.58f, 0.3f }, { 0.9f, 1.72f, 0.3f } }, 0.012f );
            const Color k[3] = { Cream, Teal, Red2 };
            for ( int i = 0; i < 3; ++i )
                soft( cloth, k[i], place( -0.55f + i * 0.55f, 1.24f, 0.3f ), 0.22f, 0.34f, 0.018f, 0.01f );
        }
        else if ( v == 4 )
        {
            // A child's things: a hoop, a stool, chalk on the ground.
            hoop( metal, Color{ 232, 190, 60, 255 }, -0.35f, 0.42f, 0.2f, 0.4f, 0.0f, 2.0f * PI, 0.03f );
            soft( enamel, Water, place( 0.45f, 0.3f, 0.35f ), 0.22f, 0.04f, 0.22f, 0.02f );
            box( enamel, Water, place( 0.45f, 0.14f, 0.35f ), 0.04f, 0.14f, 0.04f );
            for ( int i = 0; i < 9; ++i )
                box( enamel, Cream, place( -0.7f + i * 0.17f, 0.02f, 0.85f ), 0.018f, 0.008f, 0.14f );
        }
        else
        {
            // Numbered tags on stakes, where the drone has been.
            for ( int i = 0; i < 5; ++i )
            {
                const float x = -0.7f + i * 0.35f, z = 0.2f + ( i % 2 ) * 0.35f;
                box( metal, Roof, place( x, 0.3f, z ), 0.018f, 0.3f, 0.018f );
                box( enamel, White2, place( x, 0.66f, z ), 0.13f, 0.1f, 0.012f );
                glow( x, 0.66f, z + 0.02f, { 0.07f, 0.018f, 0.004f }, Scan );
            }
        }
        block( 0.0f, 0.3f, 0.6f );
    }
    else
        return false;
    return true;
}

}   // namespace spaceopera
