/**
 * @file Game.cpp
 * @brief Level 1 played: Corvin, the lice, the press, effects, story, HUD, camera, autopilot.
 * @author Rene Weller
 */
#include "Game.h"
#include "Ledger.h"

#include "Crash.h"
#include "Glyphs.h"
#include "GameShared.h"
#include "Journal.h"
#include "PlayLog.h"

#include "MeshBuilder.h"
#include "Rig.h"
#include "Text.h"

#include <raymath.h>
#include <rlgl.h>

#include <algorithm>
#include <cctype>
#include <cmath>
#include <functional>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <queue>
#include <sstream>

namespace spaceopera
{

/** @brief Runs a function when it goes out of scope (the co-op's swap back, whichever way a loop's turn ends). */
template <class F>
struct Finally
{
    F m_f;
    explicit Finally( F f ) : m_f( f ) {}
    ~Finally() { m_f(); }
    Finally( const Finally & ) = delete;
    Finally &operator=( const Finally & ) = delete;
};

using namespace play;

float Game::rnd()
{
    m_seed = m_seed * 1664525u + 1013904223u;
    return ( m_seed >> 8 ) * ( 1.0f / 16777216.0f );
}

void Game::themeSurfaces( LevelSurfaces &ls )
{
    // Each place its walls and floors (made by tools/make_textures.py; a texture not there: the common ones).
    struct Own
    {
        const char *m_theme, *m_wall, *m_floor;
    };
    static const Own own[] = {
        { "street", "plaster", "streetfloor" },   // (the plaster a little darker, below: Velm's fronts blew out)
        { "hull", "hullplate", "hullplate" },
        { "vault", "vaultwall", "vaultfloor" },
        { "coldstore", "frost", nullptr },
        { "ice", "iceblock", "snowfield" },
        { "deck", nullptr, "deckrust" },
        { "dusk", "dustrock", "dust" },
        { "pods", "podwall", "tiles" },
        { "station", nullptr, "scorched" },
        { "snow", nullptr, "snowfield" },
        { "alien", "obsidian", "obsidian" },
        { "park", "hedge", "lawn" },
        { "clinic", "tiles", "tiles" },
        { "arena", "sandstone", "sand" },
        { "yard", "yellowplate", nullptr },
        { "hall", nullptr, "marble" },
        { "cryo", "frost", "frost" },
        { "prison", "scorched", "scorched" },
        { "moon", nullptr, "regolith" },
        { "furnace", "slag", "scorched" },
        { "server", "serverwall", "serverfloor" },
        { "net", "netwall", "netgrid" },
    };
    std::string dir = m_assets + "/textures/";
    auto        surface = [&]( const std::string &name ) -> int
    {
        auto known = m_ownSurfaces.find( name );
        if ( known != m_ownSurfaces.end() ) return known->second;
        if ( !textureExists( dir + name + "_albedo.png" ) || !m_gfx ) return -1;
        Surface surf =
            m_gfx->surface( sharedTexture( dir + name + "_albedo.png" ), sharedTexture( dir + name + "_orm.png" ),
                            sharedTexture( dir + name + "_normal.png" ), Texture2D{} );
        surf.m_uvScale = 0.3f;
        surf.m_params = { 1.0f, 1.0f, 1.2f, 0.0f };
        surf.m_variation = 0.4f;
        surf.m_tint = WHITE;
        m_surfaces.push_back( surf );
        return m_ownSurfaces[name] = (int)m_surfaces.size() - 1;
    };
    // Only the places this level has.
    std::vector<bool> used( 64, false );
    for ( int r = 0; r < m_level.rows(); ++r )
        for ( int c = 0; c < m_level.cols(); ++c ) used[(int)m_level.theme( r, c )] = true;
    auto set = [&]( const std::string &theme, const char *wall, const char *floor )
    {
        int t = (int)themeNamed( theme );
        if ( t < 0 || !used[t] ) return;
        int w = wall ? surface( wall ) : -1, f = floor ? surface( floor ) : -1;
        if ( w >= 0 ) ls.m_themeWall[t] = w + 1;
        if ( f >= 0 ) ls.m_themeFloor[t] = f + 1;
    };
    for ( const Own &o : own ) set( o.m_theme, o.m_wall, o.m_floor );
    // The pale own floors a little darker (phase F5: under their lamps they read washed out to white): the alleys'
    // street floor (0.195), the vaults' pale stone (0.39), the ark's and the clinic's white tiles (0.79, walls too);
    // and the streets' plaster fronts (0.33, by Velm's clinic blown out to white).
    static const std::pair<const char *, unsigned char> pale[] = {
        { "streetfloor", 165 }, { "vaultfloor", 150 }, { "tiles", 120 }, { "plaster", 185 }
    };
    for ( const auto &[name, k] : pale )
        if ( m_ownSurfaces.count( name ) ) m_surfaces[m_ownSurfaces[name]].m_tint = { k, k, k, 255 };
    // (In a world without a sun the only light is one's own lamp, straight down on the snow: it burned out to white.)
    if ( m_level.m_dark && m_ownSurfaces.count( "snowfield" ) )
        m_surfaces[m_ownSurfaces["snowfield"]].m_tint = { 105, 110, 120, 255 };
    for ( const auto &wt : m_level.m_wallTex ) set( wt.first, wt.second.c_str(), nullptr );
    for ( const auto &ft : m_level.m_floorTex ) set( ft.first, nullptr, ft.second.c_str() );
    // A planned station's panelled decks: grey polymer, not white (they outshone what stands on them).
    if ( m_level.m_sets && m_ownSurfaces.count( "composite" ) )
        m_surfaces[m_ownSurfaces["composite"]].m_tint = { 96, 98, 102, 255 };
    // The floors per kind of room (Level::planRooms): a hall's, a corridor's and a side room's (nullptr: the place's
    // own, or the common one), the band along a hall's walls and the plates in its doorways and where floors change.
    // Not where a level chose the place's floor itself (the drowned quarter's wet floors, a tale's cobbles).
    struct Kinds
    {
        const char *m_theme, *m_hall, *m_corridor, *m_side, *m_border, *m_sill;
    };
    static const Kinds kinds[] = {
        { "service", "concretebay", "treadplate", "rubbermat", "kerbsteel", "metal" },
        { "exchanger", "concretebay", "treadplate", "catwalk", "kerbsteel", "metal" },
        { "shaft", "concretebay", "treadplate", "catwalk", "kerbsteel", "metal" },
        { "works", "concretebay", "treadplate", "rubbermat", "kerbsteel", "metal" },
        { "cargo", "concretebay", "treadplate", "rubbermat", "kerbsteel", "metal" },
        { "gangway", nullptr, "treadplate", "rubbermat", "kerbsteel", "metal" },
        { "hold", "concretebay", "treadplate", "rubbermat", "kerbsteel", "metal" },
        { "bridge", nullptr, "composite", "carpet", "darkstone", "metal" },
        { "street", "pavers", nullptr, "terrazzo", "kerbstone", "kerbstone" },
        { "bar", "woodboards", "woodboards", "terrazzo", nullptr, "metal" },
        { "vault", nullptr, "composite", "carpet", "darkstone", "metal" },
        { "pods", nullptr, "composite", "carpet", "darkstone", "metal" },
        { "clinic", nullptr, "composite", "carpet", "darkstone", "metal" },
        { "server", nullptr, "composite", "carpet", "darkstone", "metal" },
        { "hall", nullptr, "composite", "carpet", "darkstone", "metal" },
        { "coldstore", "frostplate", "treadplate", "catwalk", "kerbsteel", "metal" },
        { "cryo", nullptr, "composite", "frostplate", "kerbsteel", "metal" },
        { "furnace", nullptr, "heavyplate", "catwalk", "kerbsteel", "metal" },
        { "station", nullptr, "heavyplate", "catwalk", "kerbsteel", "metal" },
        { "prison", nullptr, "heavyplate", "catwalk", "kerbsteel", "metal" },
        { "deck", nullptr, "heavyplate", "catwalk", "kerbsteel", "metal" },
        { "yard", "concretebay", "heavyplate", "catwalk", "kerbsteel", "metal" },
        { "container", nullptr, "heavyplate", "catwalk", nullptr, "metal" },
        { "hull", "hulldeck", "heavyplate", "catwalk", nullptr, "metal" },   // (its white plates grimed, phase F4)
        { "alien", nullptr, "alienslab", "alienslab", nullptr, nullptr },
    };
    // Their patterns' scale (texture repeats per metre; the places' own floors 0.3): a tread plate's diamonds, a
    // grating's bars, boards and carpet tiles finer.
    static const std::pair<const char *, float> scales[] = {
        { "treadplate", 0.45f },   { "catwalk", 0.5f },    { "rubbermat", 0.4f }, { "woodboards", 0.4f },
        { "carpet", 0.4f },        { "kerbsteel", 0.5f },  { "metal", 0.6f },     { "composite", 0.35f },
        { "foundryplate", 0.25f }, { "floodgrate", 0.5f }, { "mineplank", 0.4f }, { "farmboards", 0.4f },
        { "minebeam", 0.5f },      { "fieldstone", 0.5f }
    };
    // ... and the pale ones darker (their pictures' white concrete, terrazzo and panels shone like snow under the lamps;
    // the tint multiplies the linear colour: a hall's floor some two to three times as light as the dark plates it
    // replaces, the concrete's mean 0.26 down to 0.06: at 0.10 it still lit the Mill's and the Cooling Guts' halls up
    // like snow). Phase F2: the plates are metal (their light is mostly the mirrored kind, their diffuse a fifth of
    // their colour), the concrete, the pavers and the terrazzo are not: at 0.06 the concrete still took three times
    // the plates' light and stayed pale grey in the Cooling Guts, at Seren and on the Wanderer; now 0.033. Phase F3: the
    // concrete grimed (tools/make_grime.py: oil, burns, worn lanes, bold bay lines; its mean 0.15), at 46 a mean of
    // 0.027 with its yellow lines twice as light; the Mill's sooted plating as the common floor's plates. Phase F5: the
    // plazas' pavers (0.29 times 90: 0.10) read washed out under the streets' lamps, now 0.07; the terrazzo 0.09.
    static const std::pair<const char *, unsigned char> shades[] = { { "concretebay", 46 },   { "treadplate", 140 },
                                                                     { "foundryplate", 200 }, { "pavers", 62 },
                                                                     { "terrazzo", 48 },      { "composite", 105 },
                                                                     { "carpet", 180 },       { "frostplate", 80 } };
    auto                                                own2 = [&]( const char *name ) -> int
    {
        int f = name ? surface( name ) : -1;
        for ( const auto &sc : scales )
            if ( f >= 0 && name && std::string( sc.first ) == name ) m_surfaces[f].m_uvScale = sc.second;
        for ( const auto &sh : shades )
            if ( f >= 0 && name && std::string( sh.first ) == name )
                m_surfaces[f].m_tint = { sh.second, sh.second, sh.second, 255 };
        return f + 1;
    };
    // Phase F6 (as parts 2 and 3): a place that lays its own floor (`floortex`) keeps it in its halls, and the floor's
    // world gives its corridors, side rooms, the band along its halls' walls, its sills and its halls' motif (before,
    // such a place had one floor everywhere). Out in the open (the moon, the gardens) the ground stays as it is.
    struct OwnKinds
    {
        const char *m_floor, *m_corridor, *m_side, *m_border, *m_sill, *m_motif;
    };
    static const OwnKinds ownKinds[] = {
        // The drowned quarter: gratings over the flood water in its passages, boards in its rooms, granite by the walls.
        { "wetfloor", "floodgrate", "woodboards", "kerbstone", "metal", "flood" },
        // Corvin's town in the rain: its cobbles in the lanes too, boards in the houses, granite kerbs and sills.
        { "wetcobble", nullptr, "woodboards", "kerbstone", "kerbstone", "rain" },
        // Dorra's mine: plank galleries between the rails, rubber matting in the side rooms, tarred beams by the walls.
        { "minefloor", "mineplank", "rubbermat", "minebeam", "metal", "mine" },
        // Unzu's farm: a boardwalk in the passages, straw in the barns and sheds, field stones along the walls.
        { "farmsoil", "farmboards", "strawfloor", "fieldstone", "kerbstone", "farm" },
    };
    for ( const auto &ft : m_level.m_floorTex )
    {
        int t = (int)themeNamed( ft.first );
        if ( t < 0 || !used[t] || t == (int)ThemeE::MOON || t == (int)ThemeE::PARK || t == (int)ThemeE::DUSK ||
             t == (int)ThemeE::SNOW || t == (int)ThemeE::ICE || t == (int)ThemeE::ARENA )
            continue;
        for ( const OwnKinds &o : ownKinds )
            if ( ft.second == o.m_floor )
            {
                const char *names[3] = { nullptr, o.m_corridor, o.m_side };   // the halls keep the place's own
                for ( int i = 0; i < 3; ++i ) ls.m_kindFloor[t][i] = own2( names[i] );
                ls.m_border[t] = own2( o.m_border );
                ls.m_sill[t] = own2( o.m_sill );
                ls.m_motif[t] = o.m_motif;
            }
    }
    for ( const Kinds &k : kinds )
    {
        int t = (int)themeNamed( k.m_theme );
        if ( t < 0 || !used[t] ||
             std::any_of(
                 m_level.m_floorTex.begin(), m_level.m_floorTex.end(),
                 [&]( const auto &ft ) { return ft.first == k.m_theme; } ) )
            continue;
        const char *names[3] = { k.m_hall, k.m_corridor, k.m_side };
        // A place's own halls (`hallfloor <theme> <texture>`: the Mill's works keep its rusty, sooted plating).
        for ( const auto &ht : m_level.m_hallTex )
            if ( ht.first == k.m_theme ) names[0] = ht.second.c_str();
        // Where the rooms are small and furnished (LevelSets.cpp) most are of the side rooms' size: no gratings there
        // (their bars drown what stands on them), the halls' floor instead.
        if ( m_level.m_sets && names[2] && std::string( names[2] ) == "catwalk" ) names[2] = names[0];
        for ( int i = 0; i < 3; ++i ) ls.m_kindFloor[t][i] = own2( names[i] );
        ls.m_bays[t] = names[0] && std::string( names[0] ) == "concretebay";   // its halls' lines by the room
        ls.m_border[t] = own2( k.m_border );
        ls.m_sill[t] = own2( k.m_sill );
    }
    // (A pale stone a place lays itself, the ring's street and the clinic's: white in the daylight without its shade.)
    for ( const auto &ft : m_level.m_floorTex )
        if ( ft.second == "terrazzo" )
            if ( const int f = surface( "terrazzo" ); f >= 0 ) m_surfaces[f].m_tint = { 118, 116, 112, 255 };
    // A park with its hedges gets gardens (LevelGarden.cpp): leaves to tint, bark (finer than a wall's texture), gravel.
    bool hedges = used[(int)ThemeE::PARK] && std::none_of( m_level.m_wallTex.begin(), m_level.m_wallTex.end(),
                                                           []( const auto &wt ) { return wt.first == "park"; } );
    if ( hedges )
    {
        ls.m_foliage = surface( "foliage" );
        ls.m_bark = surface( "bark" );
        ls.m_gravel = surface( "dust" );
        ls.m_boulder = surface( "boulder" );
        if ( ls.m_bark >= 0 ) m_surfaces[ls.m_bark].m_uvScale = 1.1f;
        // The stones' grain finer and deeper (at 0.3 a boulder showed a third of the picture's layers: smooth blobs).
        if ( ls.m_boulder >= 0 ) m_surfaces[ls.m_boulder].m_uvScale = 0.75f, m_surfaces[ls.m_boulder].m_params.z = 1.9f;
        // Cut-outs (their picture's alpha): leaf clusters and tufts of grass on cards.
        for ( int *cut : { &ls.m_cards, &ls.m_blades, &ls.m_needles } )
        {
            *cut = surface( cut == &ls.m_cards ? "leafcard" : cut == &ls.m_blades ? "blades" : "needles" );
            if ( *cut < 0 ) continue;
            m_surfaces[*cut].m_uvScale = 1.0f;
            m_surfaces[*cut].m_params = { 1.0f, 0.0f, 0.0f, 6.0f };
            m_surfaces[*cut].m_variation = 0.3f;
            // In the wind: the grass's tops, the leaf cards, the fir branches (Gfx.h, Surface::m_sway).
            m_surfaces[*cut].m_sway = cut == &ls.m_cards ? 2.0f : cut == &ls.m_blades ? 1.0f : 3.0f;
        }
        // The crowns' and bushes' dark cores lit as softly as their leaves (they stay still: they cast the shadows),
        // their maps' bumps flatter: a crown reads as leaves round a shaded inside, not as a noisy lump.
        if ( ls.m_foliage >= 0 ) m_surfaces[ls.m_foliage].m_sway = 4.0f, m_surfaces[ls.m_foliage].m_params.z = 0.6f;
    }
    // Dry tufts of grass on the dust out in the open, where there is air (Level.cpp lays them).
    else if ( used[(int)ThemeE::DUSK] && !m_level.m_vacuum && m_level.m_outdoorThemes.count( (int)ThemeE::DUSK ) )
    {
        ls.m_blades = surface( "blades" );
        if ( ls.m_blades >= 0 )
        {
            m_surfaces[ls.m_blades].m_uvScale = 1.0f;
            m_surfaces[ls.m_blades].m_params = { 1.0f, 0.0f, 0.0f, 6.0f };
            m_surfaces[ls.m_blades].m_variation = 0.3f;
            m_surfaces[ls.m_blades].m_sway = 1.0f;
            // Dry: the blades' picture without its green, lighter (the tufts' own colour makes it straw: paler than the
            // dust, as dry grass is; darker, the tufts read as stains from above), made once.
            static Texture2D straw = {};
            if ( straw.id == 0 )
            {
                Image img = LoadImage( ( dir + "blades_albedo.png" ).c_str() );
                if ( img.data )
                {
                    ImageFormat( &img, PIXELFORMAT_UNCOMPRESSED_R8G8B8A8 );
                    Color *px = (Color *)img.data;
                    for ( int i = 0; i < img.width * img.height; ++i )
                    {
                        float l = std::min( ( 0.3f * px[i].r + 0.59f * px[i].g + 0.11f * px[i].b ) * 1.8f, 255.0f );
                        px[i].r = px[i].g = px[i].b = (unsigned char)l;
                    }
                    straw = LoadTextureFromImage( img );
                    GenTextureMipmaps( &straw );
                    SetTextureFilter( straw, TEXTURE_FILTER_TRILINEAR );
                    UnloadImage( img );
                }
            }
            if ( straw.id ) m_surfaces[ls.m_blades].m_material.maps[MATERIAL_MAP_ALBEDO].texture = straw;
        }
    }
    // Each wall's and floor's variants (tools/make_dress.py): the plain one's look with other maps.
    auto variants = [&]( int base, const std::string &name )
    {
        for ( int n = 1; n <= 4; ++n )
        {
            std::string v = dir + name + "_v" + std::to_string( n );
            if ( !textureExists( v + "_albedo.png" ) ) break;
            Surface surf = m_surfaces[base];
            surf.m_material = m_gfx
                                  ->surface( sharedTexture( v + "_albedo.png" ), sharedTexture( v + "_orm.png" ),
                                             sharedTexture( v + "_normal.png" ), Texture2D{} )
                                  .m_material;
            m_surfaces.push_back( surf );
            ls.m_variants[base].push_back( (int)m_surfaces.size() - 1 );
        }
    };
    variants( S_ROCK, "rock" );
    variants( S_FLOOR, "floor" );
    variants( S_HULL, "wall" );
    std::map<std::string, int> owned = m_ownSurfaces;
    for ( const auto &o : owned ) variants( o.second, o.first );
    // Out in the open the ground and the rock are laid as one surface with two of its variants blended in by the
    // shader (Gfx's splat): no patches with hard edges, no tiles repeating.
    m_splatOf.clear();
    for ( const auto &[base, list] : ls.m_variants )
    {
        if ( list.size() < 2 ) continue;
        Surface surf = m_surfaces[base];
        for ( int k = 0; k < 2; ++k )
        {
            const Material &v = m_surfaces[list[k]].m_material;
            surf.m_layers[k * 3 + 0] = v.maps[MATERIAL_MAP_ALBEDO].texture;
            surf.m_layers[k * 3 + 1] = v.maps[MATERIAL_MAP_METALNESS].texture;
            surf.m_layers[k * 3 + 2] = v.maps[MATERIAL_MAP_NORMAL].texture;
        }
        m_surfaces.push_back( surf );
        ls.m_splat[base] = m_splatOf[base] = (int)m_surfaces.size() - 1;
    }
    // Elsewhere a wall's or a floor's variants lie as a patchwork, but in the same draw as the plain one (Gfx's
    // patchwork: each triangle names its material; Level::patchPick): one draw a tile instead of three.
    for ( const auto &[base, list] : ls.m_variants )
    {
        if ( list.size() != 2 ) continue;
        Surface surf = m_surfaces[base];
        for ( int k = 0; k < 2; ++k )
        {
            const Material &v = m_surfaces[list[k]].m_material;
            surf.m_layers[k * 3 + 0] = v.maps[MATERIAL_MAP_ALBEDO].texture;
            surf.m_layers[k * 3 + 1] = v.maps[MATERIAL_MAP_METALNESS].texture;
            surf.m_layers[k * 3 + 2] = v.maps[MATERIAL_MAP_NORMAL].texture;
        }
        surf.m_layerMode = 2.0f;
        m_surfaces.push_back( surf );
        ls.m_patch[base] = (int)m_surfaces.size() - 1;
    }
    // Out in the open the dust, the regolith and the snow by the level's shape: trodden along the ways, scree at the
    // rock's foot (<ground>_trodden, <ground>_scree; Gfx's third way, Level::groundShape), a few patches of each.
    for ( const char *name : { "dust", "regolith", "snowfield" } )
    {
        auto known = m_ownSurfaces.find( name );
        if ( known == m_ownSurfaces.end() || !m_gfx ) continue;
        std::string trodden = dir + name + "_trodden", scree = dir + name + "_scree";
        if ( !textureExists( trodden + "_albedo.png" ) || !textureExists( scree + "_albedo.png" ) ) continue;
        Surface     surf = m_surfaces[known->second];
        std::string maps[2] = { trodden, scree };
        for ( int k = 0; k < 2; ++k )
        {
            surf.m_layers[k * 3 + 0] = sharedTexture( maps[k] + "_albedo.png" );
            surf.m_layers[k * 3 + 1] = sharedTexture( maps[k] + "_orm.png" );
            surf.m_layers[k * 3 + 2] = sharedTexture( maps[k] + "_normal.png" );
        }
        surf.m_layerMode = 3.0f;
        m_surfaces.push_back( surf );
        ls.m_shaped[known->second] = (int)m_surfaces.size() - 1;
    }
}

namespace
{

/** @brief A texture kept from level to level and the load that last asked for it. */
struct SharedTexture
{
    Texture2D m_tex;
    int       m_round;
};
std::map<std::string, SharedTexture> SharedTextures;   ///< by path (they outlive each Game: one per level)
int                                  LoadRound = 0;    ///< counts the loads

}   // namespace

Texture2D Game::sharedTexture( const std::string &path )
{
    auto it = SharedTextures.find( path );
    if ( it == SharedTextures.end() )
        it = SharedTextures.emplace( path, SharedTexture{ loadTexture( path ), 0 } ).first;
    it->second.m_round = LoadRound;
    return it->second.m_tex;
}

std::string Game::sharedPath( unsigned id )
{
    for ( const auto &[path, t] : SharedTextures )
        if ( t.m_tex.id == id ) return path;
    return "";
}

void Game::freeUnusedTextures()
{
    for ( auto it = SharedTextures.begin(); it != SharedTextures.end(); )
        if ( it->second.m_round != LoadRound )
        {
            UnloadTexture( it->second.m_tex );
            it = SharedTextures.erase( it );
        }
        else
            ++it;
}

void Game::loadLook( const std::string &assets, const std::string &level )
{
    // The rooms' sets, every family's (the roles name the themes they are for).
    Level::clearSets();
    FilePathList             files = LoadDirectoryFilesEx( ( assets + "/sets" ).c_str(), ".txt", false );
    std::vector<std::string> names( files.paths, files.paths + files.count );
    UnloadDirectoryFiles( files );
    std::sort( names.begin(), names.end() );
    for ( const std::string &name : names )
        if ( char *text = LoadFileText( name.c_str() ) )
        {
            Level::loadSets( text, GetFileNameWithoutExt( name.c_str() ) );
            UnloadFileText( text );
        }
    // The place's colours: <level> <ground> <second> <accent> <key light> <shadow>, as RRGGBB.
    std::string path = assets + "/palettes.txt", own = GetFileNameWithoutExt( level.c_str() );
    char       *text = FileExists( path.c_str() ) ? LoadFileText( path.c_str() ) : nullptr;
    if ( !text ) return;
    std::istringstream all( text );
    UnloadFileText( text );
    std::string line, name, hex;
    while ( std::getline( all, line ) )
    {
        std::istringstream in( line );
        if ( !( in >> name ) || name != own ) continue;
        int n = 0;
        while ( n < 5 && in >> hex )
        {
            unsigned v = (unsigned)strtoul( hex.c_str(), nullptr, 16 );
            auto     lin = []( unsigned b ) { return powf( ( b & 255u ) / 255.0f, 2.2f ); };
            m_level.m_palette[n++] = { lin( v >> 16 ), lin( v >> 8 ), lin( v ) };
        }
        m_level.m_hasPalette = n == 5;
    }
    if ( !m_level.m_hasPalette ) return;
    // The ambient light and the haze keep their strength and take the palette's hues: from above the ground's, a
    // little of the key light in it; from below and in the haze the shadow's.
    auto luma = []( Vector3 c ) { return 0.2126f * c.x + 0.7152f * c.y + 0.0722f * c.z; };
    auto to = [&]( Vector3 was, Vector3 hue, float share )
    { return Vector3Lerp( was, Vector3Scale( hue, luma( was ) / fmaxf( luma( hue ), 1e-4f ) ), share ); };
    const Vector3 *p = m_level.m_palette;
    m_level.m_ambUp = to( m_level.m_ambUp, Vector3Lerp( p[0], p[3], 0.15f ), 0.8f );
    m_level.m_ambDown = to( m_level.m_ambDown, p[4], 0.8f );
    m_level.m_fogColor = to( m_level.m_fogColor, p[4], 0.8f );
}

void Game::leanSurfaces()
{
    if ( !m_level.m_hasPalette ) return;
    auto lean = [&]( int s, int colour, float share, float light = 1.0f )
    {
        if ( s < 0 || s >= (int)m_surfaces.size() ) return;
        Vector3 c = m_level.m_palette[colour];
        float   y = fmaxf( 0.2126f * c.x + 0.7152f * c.y + 0.0722f * c.z, 1e-4f ) / light;
        m_surfaces[s].m_lean = { c.x / y, c.y / y, c.z / y, share };
    };
    // Floors and walls to the ground's colour, wood, rust and painted things to the second; what is cloth or a sign
    // keeps most of its own. The figures' surfaces (armour, cloth, skin) stay as they are.
    for ( int s : { S_ROCK, S_FLOOR, S_GRATE, S_METAL, S_HULL } ) lean( s, 0, 0.62f );
    lean( S_CRATE, 1, 0.85f );
    lean( S_RUST, 1, 0.85f, 0.55f );   // (the pipes along every wall: not the brightest thing in the room)
    lean( S_BOX, 0, 0.6f );
    for ( int s = S_COUNT; s < (int)m_surfaces.size(); ++s ) lean( s, 0, 0.62f );   // the places' own walls and floors
    static const char *const second[] = { "woodboards", "carpet", "plaster", "rubbermat" };
    for ( const char *name : second )
        if ( m_ownSurfaces.count( name ) ) lean( m_ownSurfaces[name], 1, 0.5f );
    // Inner rooms of a place in the open: their surfaces stay what they are.
    for ( const std::string &name : m_level.m_neutral )
        if ( m_ownSurfaces.count( name ) ) m_surfaces[m_ownSurfaces[name]].m_lean.w = 0.0f;
}

void Game::loadDecalDefs()
{
    // group <name> <themes...> / decal <name> <floor|wall> <width> <height> <y> <roughness> <glow> <r g b> <groups...>
    m_decalDefs.clear();
    std::string path = m_assets + "/textures/decals/decals.txt";
    if ( !FileExists( path.c_str() ) ) return;
    char *text = LoadFileText( path.c_str() );
    if ( !text ) return;
    std::istringstream all( text );
    UnloadFileText( text );
    std::map<std::string, uint64_t> groups;
    std::string                     line;
    while ( std::getline( all, line ) )
    {
        std::istringstream in( line );
        std::string        word;
        in >> word;
        if ( word == "group" )
        {
            std::string name, theme;
            in >> name;
            uint64_t bits = 0;
            while ( in >> theme )
            {
                int t = (int)themeNamed( theme );
                if ( t >= 0 ) bits |= 1ull << t;
            }
            groups[name] = bits;
        }
        else if ( word == "decal" )
        {
            DecalDef    d;
            std::string where, group;
            std::string blend;
            in >> d.m_name >> where >> d.m_width >> d.m_height >> d.m_y >> d.m_rough >> d.m_glow >> blend;
            d.m_multiply = blend == "m";
            if ( blend == "a" || blend == "m" )
                in >> d.m_color.x;
            else
                d.m_color.x = (float)atof( blend.c_str() );
            in >> d.m_color.y >> d.m_color.z;
            d.m_wall = where == "wall";
            while ( in >> group ) d.m_themes |= groups[group];
            // (The gardens' paths belong to no place: the level lays them along its way, LevelGarden.cpp; nor do the
            // halls' motifs and bay lines, LevelFloors.cpp; nor screens and door signs, LevelSets.cpp.)
            bool earth = d.m_name.rfind( "path_", 0 ) == 0 || d.m_name.rfind( "motif_", 0 ) == 0 ||
                         d.m_name.rfind( "bay_", 0 ) == 0 || d.m_name.rfind( "display_", 0 ) == 0 ||
                         d.m_name.rfind( "sign_", 0 ) == 0;
            if ( ( d.m_themes || earth ) &&
                 FileExists( ( m_assets + "/textures/decals/" + d.m_name + ".png" ).c_str() ) )
                m_decalDefs.push_back( d );
        }
    }
}

void Game::buildDecals()
{
    // A surface per kind laid (its roughness in a tiny ORM map, the glowing ones lit by their own picture), the quads
    // of one kind in one mesh; blended or multiplied (the stains), no shadows.
    std::map<int, MeshBuilder> byKind;   // kind * 2, + 1 on a wall (dissolves with it)
    // Each a grid of three by three, the occlusion baked into its corners as into the floor's under it (a decal over a
    // wall's darkened foot would shine); a stain darkens what is under it as it is and needs none.
    for ( const Decal &d : m_level.m_decals )
        byKind[d.m_def * 2 + ( d.m_cut ? 1 : 0 )].patch( d.m_corner[0], d.m_corner[1], d.m_corner[2], d.m_corner[3],
                                                         m_decalDefs[d.m_def].m_multiply ? 1 : 3 );
    for ( auto &kb : byKind )
        if ( !m_decalDefs[kb.first / 2].m_multiply ) m_level.shadeOcclusion( kb.second );
    std::map<int, int> surfaceOf;
    for ( auto &kb : byKind )
    {
        int             def = kb.first / 2;
        const DecalDef &dd = m_decalDefs[def];
        auto            known = surfaceOf.find( def );
        if ( known == surfaceOf.end() )
        {
            std::string key = TextFormat( "#orm%d", (int)( dd.m_rough * 20.0f + 0.5f ) );
            auto        orm = SharedTextures.find( key );
            if ( orm == SharedTextures.end() )
            {
                Image i = GenImageColor( 4, 4, { 255, (unsigned char)( dd.m_rough * 255.0f ), 0, 255 } );
                orm = SharedTextures.emplace( key, SharedTexture{ LoadTextureFromImage( i ), LoadRound } ).first;
                UnloadImage( i );
            }
            orm->second.m_round = LoadRound;
            Texture2D tex = sharedTexture( m_assets + "/textures/decals/" + dd.m_name + ".png" );
            Surface   surf = m_gfx->surface( tex, orm->second.m_tex,
                                             m_surfaces[S_METAL].m_material.maps[MATERIAL_MAP_NORMAL].texture,
                                             dd.m_glow > 0.0f ? tex : Texture2D{} );
            surf.m_uvScale = 1.0f;
            surf.m_params = { 1.0f, 0.0f, 0.0f, dd.m_multiply ? 4.0f : 3.0f };
            surf.m_emissive = dd.m_glow > 0.0f ? Vector4{ dd.m_glow, dd.m_glow, dd.m_glow, 2.0f } : Vector4{};
            surf.m_variation = 0.15f;
            surf.m_tint = WHITE;
            // A pale floor decal (frost, snow drifts, white paint, chalk) no lighter than some 0.25 (phase F5: at their
            // picture's white, 30 times the concrete, they lay on the floors as paper cut-outs, the Ark's frost blown out).
            if ( !dd.m_wall && !dd.m_multiply && dd.m_glow <= 0.0f && dd.m_name.rfind( "motif_", 0 ) != 0 &&
                 dd.m_name.rfind( "bay_", 0 ) != 0 && dd.m_name.rfind( "path_", 0 ) != 0 )
            {
                float lum = powf( 0.2126f * dd.m_color.x + 0.7152f * dd.m_color.y + 0.0722f * dd.m_color.z, 2.2f );
                if ( lum > 0.25f )
                {
                    unsigned char k = (unsigned char)( 255.0f * 0.25f / lum );
                    surf.m_tint = { k, k, k, 255 };
                }
            }
            if ( dd.m_name.rfind( "bay_", 0 ) == 0 )
            {
                // The bay lines' yellow some three times as light as the grimed concrete (0.027), not glowing.
                float lum = 0.2126f * dd.m_color.x + 0.7152f * dd.m_color.y + 0.0722f * dd.m_color.z;
                float k = Clamp( 0.08f / std::max( powf( lum, 2.2f ), 0.01f ), 0.08f, 1.0f );
                surf.m_tint = { (unsigned char)( 255.0f * k ), (unsigned char)( 255.0f * k ),
                                (unsigned char)( 255.0f * k ), 255 };
            }
            // A hall's motif is laid into the floor, not painted white over it (its pale disc read as a pool of light
            // in the Mill, at Seren, on Brannt): about as light as the place's floor (linear: the works' concrete and
            // the plates 0.033-0.05, the streets' pavers and the clean places' stone lighter).
            if ( dd.m_name.rfind( "motif_", 0 ) == 0 )
            {
                float lum = 0.2126f * dd.m_color.x + 0.7152f * dd.m_color.y + 0.0722f * dd.m_color.z;
                bool  light = dd.m_name.rfind( "motif_street", 0 ) == 0 || dd.m_name.rfind( "motif_clean", 0 ) == 0 ||
                              dd.m_name.rfind( "motif_cold", 0 ) == 0;
                float k = Clamp( ( light ? 0.13f : 0.055f ) / std::max( powf( lum, 2.2f ), 0.01f ), 0.08f, 1.0f );
                surf.m_tint = { (unsigned char)( 255.0f * k ), (unsigned char)( 255.0f * k ),
                                (unsigned char)( 255.0f * k ), 255 };
            }
            m_surfaces.push_back( surf );
            known = surfaceOf.emplace( def, (int)m_surfaces.size() - 1 ).first;
        }
        for ( Mesh mesh : kb.second.build() )
        {
            Drawable d;
            d.m_mesh = mesh;
            d.m_surface = known->second;
            d.m_transform = MatrixIdentity();
            d.m_cutaway = kb.first % 2 == 1;
            d.m_sunShadow = d.m_spotShadow = false;
            m_static.push_back( d );
        }
    }
}

void Game::loadSurfaces( Gfx &gfx, const std::string &assets )
{
    m_gfx = &gfx;
    m_ownSurfaces.clear();
    ++LoadRound;
    Ledger::book().open( true );
    std::string dir = assets + "/textures/";
    m_surfaces.resize( S_COUNT );
    auto tile = [&]( int s, const char *name, float uv, Vector4 params, float variation, Color tint = WHITE )
    {
        Texture2D a = sharedTexture( dir + name + "_albedo.png" );
        Texture2D o = sharedTexture( dir + name + "_orm.png" );
        Texture2D n = sharedTexture( dir + name + "_normal.png" );
        Surface   surf = gfx.surface( a, o, n, Texture2D{} );
        surf.m_uvScale = uv;
        surf.m_params = params;
        surf.m_variation = variation;
        surf.m_tint = tint;
        m_surfaces[s] = surf;
    };
    tile( S_ROCK, "rock", 0.22f, { 1.0f, 1.0f, 1.3f, 0.0f }, 0.6f );
    tile( S_FLOOR, "floor", 0.25f, { 1.0f, 1.0f, 1.0f, 0.0f }, 0.6f, { 200, 190, 185, 255 } );
    tile( S_GRATE, "grate", 0.5f, { 1.0f, 1.0f, 1.2f, 0.0f }, 0.4f );
    tile( S_METAL, "wall", 0.35f, { 1.0f, 1.0f, 1.1f, 0.0f }, 0.5f );
    tile( S_HAZARD, "hazard", 0.7f, { 1.0f, 1.0f, 1.0f, 0.0f }, 0.3f );
    tile( S_RUST, "rust", 0.6f, { 1.0f, 1.0f, 1.0f, 0.0f }, 0.4f );
    tile( S_FOIL, "metal", 1.2f, { 0.35f, 1.0f, 2.0f, 0.0f }, 0.2f, { 235, 215, 150, 255 } );
    tile( S_GLOW, "metal", 0.5f, { 0.5f, 0.0f, 0.0f, 0.0f }, 0.0f, { 25, 25, 25, 255 } );
    tile( S_ARMOR, "armor", 1.6f, { 1.0f, 1.0f, 1.5f, 0.0f }, 0.15f, { 132, 104, 78, 255 } );
    tile( S_DARK, "armor", 1.6f, { 0.9f, 1.0f, 1.5f, 0.0f }, 0.15f, { 46, 44, 48, 255 } );
    tile( S_CRATE, "crate", 0.6f, { 1.0f, 1.0f, 1.0f, 0.0f }, 0.4f );
    tile( S_BOX, "container", 0.45f, { 1.0f, 1.0f, 1.4f, 0.0f }, 0.3f );
    tile( S_HULL, "wall", 0.3f, { 0.9f, 1.0f, 1.1f, 0.0f }, 0.4f, { 160, 168, 178, 255 } );
    tile( S_DORRA, "armor", 1.6f, { 1.1f, 1.0f, 1.5f, 0.0f }, 0.15f, { 196, 150, 40, 255 } );
    tile( S_BOARDER, "armor", 1.6f, { 0.8f, 1.0f, 1.5f, 0.0f }, 0.15f, { 96, 30, 26, 255 } );
    tile( S_CLOTH, "fabric", 2.0f, { 1.0f, 0.0f, 1.0f, 0.0f }, 0.2f, { 84, 90, 100, 255 } );
    tile( S_CLOTH2, "fabric", 2.0f, { 1.0f, 0.0f, 1.0f, 0.0f }, 0.2f, { 96, 78, 60, 255 } );
    tile( S_CLOTH3, "fabric", 2.0f, { 1.0f, 0.0f, 1.0f, 0.0f }, 0.2f, { 64, 80, 68, 255 } );
    tile( S_ILKA, "fabric", 2.0f, { 1.0f, 0.0f, 1.0f, 0.0f }, 0.2f, { 175, 125, 40, 255 } );
    tile( S_YSOLDE, "fabric", 2.0f, { 0.8f, 0.0f, 1.0f, 0.0f }, 0.1f, { 44, 30, 62, 255 } );
    tile( S_KIRI, "fabric", 2.0f, { 1.0f, 0.0f, 1.0f, 0.0f }, 0.2f, { 160, 75, 25, 255 } );
    tile( S_CAVERN, "rock", 0.004f, { 1.0f, 0.0f, 1.0f, 0.0f }, 0.8f, { 12, 11, 10, 255 } );
    tile( S_CLOTH4, "fabric", 2.0f, { 1.0f, 0.0f, 1.0f, 0.0f }, 0.2f, { 118, 54, 48, 255 } );
    tile( S_CLOTH5, "fabric", 2.0f, { 1.0f, 0.0f, 1.0f, 0.0f }, 0.2f, { 58, 72, 104, 255 } );
    tile( S_SKIN, "fabric", 0.15f, { 0.75f, 0.0f, 0.2f, 0.0f }, 0.0f, { 196, 146, 118, 255 } );
    tile( S_HAIR, "fabric", 4.0f, { 0.9f, 0.0f, 1.0f, 0.0f }, 0.1f, { 48, 40, 34, 255 } );
    tile( S_HAIR2, "fabric", 4.0f, { 0.9f, 0.0f, 1.0f, 0.0f }, 0.1f, { 132, 56, 30, 255 } );
    tile( S_HAIR3, "fabric", 4.0f, { 0.9f, 0.0f, 1.0f, 0.0f }, 0.1f, { 150, 146, 140, 255 } );
    tile( S_GUARD, "armor", 1.6f, { 0.9f, 1.0f, 1.5f, 0.0f }, 0.15f, { 58, 76, 104, 255 } );
    tile( S_TAXATOR, "armor", 1.6f, { 1.2f, 1.0f, 1.5f, 0.0f }, 0.15f, { 182, 138, 58, 255 } );
    tile( S_CONCESSION, "armor", 1.6f, { 1.0f, 1.0f, 1.5f, 0.0f }, 0.15f, { 210, 200, 186, 255 } );
    tile( S_CLEARANCE, "armor", 1.6f, { 0.9f, 1.0f, 1.5f, 0.0f }, 0.15f, { 96, 100, 74, 255 } );
    tile( S_SECURITY, "armor", 1.6f, { 0.8f, 1.0f, 1.5f, 0.0f }, 0.15f, { 34, 36, 42, 255 } );
    tile( S_ICE, "rock", 0.25f, { 0.6f, 0.0f, 1.0f, 0.0f }, 0.6f, { 196, 222, 240, 255 } );
    tile( S_SNOW, "rock", 0.25f, { 0.9f, 0.0f, 1.0f, 0.0f }, 0.5f, { 232, 236, 244, 255 } );
    tile( S_COLLEGIUM, "armor", 1.6f, { 0.7f, 1.0f, 1.5f, 0.0f }, 0.15f, { 188, 192, 198, 255 } );
    tile( S_CITIZEN, "armor", 1.6f, { 0.6f, 1.0f, 1.5f, 0.0f }, 0.15f, { 40, 150, 140, 255 } );
    tile( S_LAMM, "armor", 1.6f, { 0.6f, 1.0f, 1.5f, 0.0f }, 0.15f, { 150, 30, 36, 255 } );
    tile( S_FOREMAN, "armor", 1.6f, { 1.1f, 1.0f, 1.5f, 0.0f }, 0.15f, { 176, 92, 40, 255 } );
    tile( S_VARN, "armor", 1.6f, { 0.6f, 1.0f, 1.5f, 0.0f }, 0.15f, { 70, 46, 96, 255 } );
    tile( S_MENDER, "armor", 1.6f, { 0.8f, 1.0f, 1.5f, 0.0f }, 0.15f, { 214, 220, 228, 255 } );
    tile( S_IONE, "armor", 1.6f, { 0.7f, 1.0f, 1.5f, 0.0f }, 0.15f, { 92, 118, 138, 255 } );
    tile( S_HIDE, "rock", 0.9f, { 0.9f, 0.0f, 1.0f, 0.0f }, 0.3f, { 226, 186, 150, 255 } );
    // Smooth paint has no picture: plain white (each thing its colour), half rough, no metal.
    auto plain = [&]( const char *key, Color c )
    {
        auto known = SharedTextures.find( key );
        if ( known == SharedTextures.end() )
        {
            Image i = GenImageColor( 4, 4, c );
            known = SharedTextures.emplace( key, SharedTexture{ LoadTextureFromImage( i ), LoadRound } ).first;
            UnloadImage( i );
        }
        known->second.m_round = LoadRound;
        return known->second.m_tex;
    };
    Surface enamel = gfx.surface( plain( "#white", WHITE ), plain( "#orm9", { 255, 115, 0, 255 } ),
                                  sharedTexture( dir + "wall_normal.png" ), Texture2D{} );
    enamel.m_uvScale = 0.35f;
    enamel.m_params = { 1.0f, 1.0f, 0.25f, 0.0f };
    enamel.m_variation = 0.25f;
    enamel.m_tint = { 225, 228, 230, 255 };
    m_surfaces[S_ENAMEL] = enamel;
}

bool Game::load( Gfx &gfx, const std::string &assets, const std::string &level, bool sound )
{
    m_assets = assets;
    m_levelFile = level;
    // How long each part takes, into the log (a level that loads slowly on a Steam Deck says where).
    double      start = GetTime(), mark = start;
    std::string laps;
    int         done = 0;
    auto        lap = [&]( const char *what )
    {
        double now = GetTime();
        laps += TextFormat( " %s %.0f", what, ( now - mark ) * 1000.0 );
        mark = now;
        // The loading screen: ten steps; the place's name as soon as the level is read.
        if ( m_loading ) m_loading( ++done / 10.0f, m_level.m_name.empty() ? "" : tr( m_level.m_name ) );
    };
    if ( m_loading ) m_loading( 0.0f, "" );
    crash::context( level + " hero " + heroKey( m_heroKind ) + " level " + std::to_string( m_progress.m_heroLevel ) +
                    " cycle " + std::to_string( m_progress.m_cycle ) );
    // A generated level: the same seed builds the same layout (by default from the progress, so it differs per game).
    unsigned seed = m_genSeed;
    if ( seed == 0 )
    {
        seed = 2166136261u ^ (unsigned)m_progress.m_seed * 2654435761u;
        for ( char ch : level ) seed = ( seed ^ (unsigned char)ch ) * 16777619u;
    }
    // The Depths' tier: from the fourth two anomalies at least, from the seventh three.
    m_level.m_anomalyMin = level == "tiefen.txt" ? 1 + ( std::clamp( m_progress.m_depthTier, 1, 10 ) - 1 ) / 3 : 0;
    if ( !m_level.load( assets + "/levels/" + level, seed ) ) return false;
    loadLook( assets, level );
    lap( "map" );
    loadTale();
    // "area 0": as deep as the hero is strong (the depths).
    if ( m_level.m_area <= 0 ) m_level.m_area = std::max( 2, ( m_progress.m_heroLevel + 4 ) / 2 );
    m_level.m_area += 12 * m_progress.m_cycle;   // a new game+: every place that much further on
    // The places keep up with the hero: a place is never more than a step or two below the hero's level (Leicht three,
    // Normal one, Schwer and Albtraum none; in the first act of a first run one more, while the game is learnt), so
    // whoever has grown strong meets foes that have too, and finds to match.
    const int behind[(int)DifficultyE::COUNT] = { 3, 1, 0, 0 };
    int       learning = m_progress.m_cycle == 0 && m_level.m_area < 10 ? 1 : 0;
    m_level.m_area = std::max( m_level.m_area, m_progress.m_heroLevel - behind[(int)m_difficulty] - learning );
    if ( depthTier() > 1 ) m_level.m_area += 2 * ( depthTier() - 1 );   // each tier of the Depths two areas deeper
    // What foes do more in a deeper place: an eighth each area, from the ninth a twentieth on top for each further one.
    m_areaHit = ( 1.0f + 0.12f * ( m_level.m_area - 1 ) ) * ( 1.0f + 0.05f * std::max( 0, m_level.m_area - 8 ) );
    applyAnomalies();
    loadSurfaces( gfx, assets );
    lap( "surfaces" );
    // The lift's cell is part of its well.
    for ( const Marker &m : m_level.m_markers )
        if ( m.m_kind == 'X' ) m_level.setVoid( m.m_row, m.m_col );
    LevelSurfaces ls = { S_ROCK, S_FLOOR, S_GRATE, S_METAL, S_HAZARD, S_RUST,  S_FOIL,
                         S_GLOW, S_CRATE, S_BOX,   S_HULL,  S_CLOTH2, S_ENAMEL };
    themeSurfaces( ls );
    leanSurfaces();
    loadDecalDefs();
    ls.m_decals = &m_decalDefs;
    gfx.newPlace();   // (the last place's meshes are gone; theirs and the new ones' memory can be the same)
    m_level.build( ls, m_static );
    buildDecals();
    freeUnusedTextures();
    lap( "build" );
    // The interiors (LevelInterior.cpp): each fixed light kept in its room by its mask, the wet and the polished floors,
    // the surroundings what reflects mirrors (made of the lamps' colours; none where the place lies out in the open).
    {
        LightMasks masks = m_level.lightMasks();
        int        count = 0;
        for ( const Vector4 &p : masks.m_place ) count += p.w > 0.5f ? 1 : 0;
        gfx.lightMasks( masks );
        gfx.wetMap( m_level.wetMap(), m_level.cols(), m_level.rows(), CellSize );
        std::vector<Vector3> lamps;
        if ( m_level.m_outdoorThemes.empty() )
            for ( const LevelLight &l : m_level.m_lights ) lamps.push_back( l.m_color );
        gfx.environment( m_level.m_ambUp, m_level.m_ambDown, m_level.m_fogColor, lamps, seed );
        TraceLog( LOG_WARNING,
                  "INTERIOR: %d of %d fixed lights masked (%d of them from in front of their wall; none: %d need none, "
                  "%d deep in a wall; atlas %dx%d), %d cones",
                  count, (int)m_level.m_lights.size(), masks.m_moved, masks.m_open, masks.m_inRock, masks.m_width,
                  masks.m_height, (int)m_level.m_cones.size() );
    }
    lap( "interior" );

    // Signs: each picture its own surface, lit a little from within so it reads in the dark.
    for ( const Sign &sign : m_level.m_signs )
    {
        Texture2D tex = ownTexture( signTexture( assets, sign.m_texture ) );
        Surface   surf = gfx.surface( tex, m_surfaces[S_METAL].m_material.maps[MATERIAL_MAP_METALNESS].texture,
                                      m_surfaces[S_METAL].m_material.maps[MATERIAL_MAP_NORMAL].texture, tex );
        surf.m_uvScale = 1.0f;
        surf.m_params = { 0.8f, 0.3f, 0.0f, 1.0f };
        surf.m_emissive = { 0.22f, 0.21f, 0.2f, 2.0f };
        surf.m_variation = 0.0f;
        m_surfaces.push_back( surf );
        m_signSurfaces.push_back( (int)m_surfaces.size() - 1 );
        MeshBuilder b;
        b.quad( sign.m_corner[0], sign.m_corner[1], sign.m_corner[2], sign.m_corner[3] );
        for ( Mesh mesh : b.build() )
        {
            Drawable d;
            d.m_mesh = mesh;
            d.m_surface = (int)m_surfaces.size() - 1;
            d.m_transform = MatrixIdentity();
            m_static.push_back( d );
        }
    }

    // A new hero starts with the weapon of their kind and the suit; skills all at rank 0.
    int hero = heroIndex();
    if ( !m_progress.m_worn[0] ) m_progress.m_gear[0] = startItem( hero, SlotE::WEAPON ), m_progress.m_worn[0] = true;
    if ( !m_progress.m_worn[1] ) m_progress.m_gear[1] = startItem( hero, SlotE::ARMOR ), m_progress.m_worn[1] = true;
    m_progress.m_ranks.resize( skillDefs().size(), 0 );
    refreshStats();
    dressHero();
    buildIone();
    buildUnzu();
    m_hp = hpMax();
    m_shield = m_stats.m_shield;
    buildCrew( assets );
    m_louse.build( S_RUST, S_METAL, S_GLOW, false );
    m_welder.build( S_RUST, S_METAL, S_GLOW, true );
    buildFoes();
    buildFoes2();
    lap( "figures" );

    MeshBuilder chunk;
    chunk.box( MatrixIdentity(), { 0.07f, 0.04f, 0.09f } );
    m_chunk = chunk.build().front();
    MeshBuilder scrap;
    scrap.box( place( { 0.0f, 0.06f, 0.0f }, { 0.0f, 0.4f, 0.0f } ), { 0.1f, 0.05f, 0.07f } );
    scrap.box( place( { 0.08f, 0.1f, 0.05f }, { 0.3f, 1.1f, 0.2f } ), { 0.06f, 0.03f, 0.09f } );
    scrap.box( place( { -0.07f, 0.12f, -0.04f }, { 0.0f, 2.0f, 0.5f } ), { 0.05f, 0.05f, 0.05f } );
    m_scrapMesh = scrap.build().front();
    MeshBuilder stim;
    stim.cylinder( place( { 0.0f, 0.05f, 0.0f } ), 0.07f, 0.22f, 12 );
    m_stimMesh = stim.build().front();
    MeshBuilder cap;
    cap.cylinder( place( { 0.0f, 0.0f, 0.0f } ), 0.08f, 0.05f, 12 );
    cap.cylinder( place( { 0.0f, 0.27f, 0.0f } ), 0.08f, 0.05f, 12 );
    m_stimCap = cap.build().front();

    // The rescue capsule: base, pod, a window that glows when it wakes.
    {
        MeshBuilder base;
        base.roundedBox( place( { 0.0f, 0.15f, 0.0f } ), { 0.75f, 0.15f, 0.75f }, 0.05f, 2 );
        base.lathe( place( { 0.0f, 0.3f, 0.0f } ),
                    { { 0.0f, 0.0f },
                      { 0.55f, 0.0f },
                      { 0.55f, 0.0f },
                      { 0.62f, 0.2f },
                      { 0.62f, 2.0f },
                      { 0.45f, 2.35f },
                      { 0.0f, 2.45f } },
                    28 );
        for ( Mesh m : base.build() ) m_capsuleMeshes.push_back( m ), m_capsuleSurfaces.push_back( S_METAL );
        MeshBuilder stripe;
        stripe.lathe( place( { 0.0f, 0.35f, 0.0f } ), { { 0.63f, 0.0f }, { 0.63f, 0.25f } }, 28 );
        for ( Mesh m : stripe.build() ) m_capsuleMeshes.push_back( m ), m_capsuleSurfaces.push_back( S_HAZARD );
        MeshBuilder window;
        window.lathe( place( { 0.0f, 0.3f, 0.0f } ), { { 0.635f, 0.6f }, { 0.635f, 1.9f } }, 12, PI * 0.5f - 0.7f,
                      PI * 0.5f + 0.7f );
        for ( Mesh m : window.build() )
            m_capsuleMeshes.push_back( m ), m_capsuleSurfaces.push_back( -1 );   // -1: the glow
    }

    Image dot = GenImageGradientRadial( 64, 64, 0.0f, WHITE, BLANK );
    m_dot = ownTexture( LoadTextureFromImage( dot ) );
    UnloadImage( dot );
    Image streak = GenImageColor( 8, 64, BLANK );
    for ( int y = 0; y < 64; ++y )
    {
        float d = ( y - 31.5f ) / 12.0f;
        for ( int x = 0; x < 8; ++x )
            ImageDrawPixel( &streak, x, y, { 255, 255, 255, (unsigned char)( 255 * expf( -d * d ) ) } );
    }
    m_streak = ownTexture( LoadTextureFromImage( streak ) );
    SetTextureFilter( m_streak, TEXTURE_FILTER_BILINEAR );
    UnloadImage( streak );

    // Markers: Corvin, enemies, capsules, pickups, the swarms, vents, the press, the door.
    const int DR[4] = { 1, 0, 0, -1 }, DC[4] = { 0, 1, -1, 0 };
    for ( const Marker &m : m_level.m_markers )
    {
        Vector3 p = m.m_pos;
        size_t  foes = m_foes.size();
        switch ( m.m_kind )
        {
        case '$': spawnFoe( FoeE::SHIELD, p, false ); break;
        case ':': m_pickups.push_back( { 2, 40, p, { 0, 0, 0 } } ); break;
        case ',': spawnFoe( FoeE::SHELL, p, false ); break;
        case '%': spawnFoe( FoeE::HEAVY, p, false ); break;
        case '^': spawnFoe( FoeE::DRONE, Vector3Add( p, { 0.0f, 1.75f, 0.0f } ), false ); break;
        case '*': spawnFoe( FoeE::SAW, p, false ); break;
        case '?': spawnFoe( FoeE::BOMBER, p, false ); break;
        case '@':
            spawnFoe( FoeE::TAXATOR, p, false );
            m_foes.back().m_variant = m_level.m_bossVariant;
            if ( m_level.m_bossVariant >= 2 ) m_foes.back().m_hp *= 1.3f, m_foes.back().m_hpMax = m_foes.back().m_hp;
            break;
        case '<':
            spawnFoe( FoeE::GUNNER, p, false );
            m_foes.back().m_variant = 1;
            break;
        case '>':
            spawnFoe( FoeE::TAXATOR, p, false );
            m_foes.back().m_variant = 1;
            m_foes.back().m_hp *= 1.45f, m_foes.back().m_hpMax = m_foes.back().m_hp;
            break;
        case 'P':
            m_pos = p;
            m_respawn = p;
            break;
        case 'L': spawnFoe( FoeE::LOUSE, p, false ); break;
        case 'W': spawnFoe( FoeE::WELDER, p, false ); break;
        case 'E':
        case 'T':
        case 'Y':
        case 'U':
        {
            // Boarders; the bridge's wake together, Y and U come aboard once the bridge is clear.
            spawnFoe( m.m_kind == 'E' || m.m_kind == 'Y' ? FoeE::BATON : FoeE::GUNNER, p, false );
            Foe &f = m_foes.back();
            if ( m.m_kind == 'Y' || m.m_kind == 'U' )
                f.m_group = 2, f.m_hidden = true;
            else if ( m_level.theme( m.m_row, m.m_col ) == ThemeE::BRIDGE )
                f.m_group = 1;
            break;
        }
        case 'H': m_pickups.push_back( { 1, 1, p, { 0, 0, 0 } } ); break;
        case '(':
        case '{':
        case '}':
        case '"':
        case '\'':
        case '`':
        case '-':
        case '0': spawnMarker( m.m_kind, p ); break;
        case 'S': m_pickups.push_back( { 0, 10, p, { 0, 0, 0 } } ); break;
        case 'C':
        {
            // The capsule faces where there is most room.
            int best = 0, bestRoom = -1;
            for ( int d = 0; d < 4; ++d )
            {
                int room = 0;
                for ( int k = 1; k <= 3 && m_level.walkable( m.m_row + DR[d] * k, m.m_col + DC[d] * k ); ++k ) ++room;
                if ( room > bestRoom ) bestRoom = room, best = d;
            }
            Vector3 dir = { (float)DC[best], 0.0f, (float)DR[best] };
            m_capsules.push_back( { p, Vector3Add( p, Vector3Scale( dir, 1.4f ) ), atan2f( dir.x, dir.z ) } );
            m_blocked.insert( m.m_row * m_level.cols() + m.m_col );
            break;
        }
        case 'D':
            for ( int i = 0; i < 900; ++i )
            {
                Vector3 o = { rnd() - 0.5f, rnd() - 0.5f, rnd() - 0.5f };
                o = Vector3Scale( Vector3Normalize( o ), 3.2f * powf( rnd(), 0.5f ) );
                o.y *= 0.45f;
                m_drops.push_back(
                    { { p.x, p.y + 2.0f, p.z }, o, 0.03f + rnd() * 0.08f, rnd() * 6.28f, 0.012f + rnd() * 0.02f } );
            }
            break;
        case 'V': m_vents.push_back( { p, 1.0f + rnd() * 4.0f, 0.0f } ); break;
        case 'K': m_blocked.insert( m.m_row * m_level.cols() + m.m_col ); break;
        case 'B':
        {
            Vector3 o = { p.x, 0.0f, m.m_row * CellSize };
            m_pressModel.build( o, S_METAL, S_HAZARD, S_RUST, S_GLOW );
            MeshBuilder anvil;
            anvil.box( place( { 0.0f, 0.25f, 2.2f } ), { 2.25f, 0.008f, 1.95f } );
            m_anvilGlow = anvil.build().front();
            // The cells the housing, the tanks and the gantry's legs stand on are no way through.
            for ( int r = 0; r < m_level.rows(); ++r )
                for ( int c = 0; c < m_level.cols(); ++c )
                {
                    Vector3 q = m_level.centre( r, c );
                    bool    taken = q.x > o.x - 8.8f && q.x < o.x + 8.8f && q.z > o.z - 5.0f && q.z < o.z + 0.9f;
                    for ( float side : { -1.0f, 1.0f } )
                    {
                        taken = taken || Vector2Distance( { q.x, q.z }, { o.x + side * 9.2f, o.z + 0.5f } ) < 1.9f;
                        taken = taken || Vector2Distance( { q.x, q.z }, { o.x + side * 2.6f, o.z + 4.3f } ) < 1.0f;
                    }
                    if ( taken ) m_blocked.insert( r * m_level.cols() + c );
                }
            break;
        }
        case 'X':
        {
            // The freight lift: a platform over its well (the X cell and the shaft cells beside and before it).
            int c0 = m.m_col, c1 = m.m_col;
            while ( m_level.cell( m.m_row, c0 - 1 ).m_kind == CellE::VOID ) --c0;
            while ( m_level.cell( m.m_row, c1 + 1 ).m_kind == CellE::VOID ) ++c1;
            int r0 = m.m_row;
            while ( m_level.cell( r0 - 1, m.m_col ).m_kind == CellE::VOID ) --r0;
            m_liftMin = { c0 * CellSize, 0.0f, r0 * CellSize };
            m_liftMax = { ( c1 + 1 ) * CellSize, 0.0f, ( m.m_row + 1 ) * CellSize };
            MeshBuilder deck;
            Vector3     mid = Vector3Scale( Vector3Add( m_liftMin, m_liftMax ), 0.5f );
            Vector3     half = Vector3Scale( Vector3Subtract( m_liftMax, m_liftMin ), 0.5f );
            deck.box( place( { 0.0f, -0.12f, 0.0f } ), { half.x - 0.05f, 0.12f, half.z - 0.05f } );
            for ( float sx : { -1.0f, 1.0f } )
                for ( float sz : { -1.0f, 1.0f } )
                    deck.box( place( { sx * ( half.x - 0.2f ), 1.6f, sz * ( half.z - 0.2f ) } ),
                              { 0.08f, 1.6f, 0.08f } );
            deck.box( place( { 0.0f, 3.2f, -( half.z - 0.2f ) } ), { half.x - 0.1f, 0.08f, 0.08f } );
            deck.box( place( { 0.0f, 3.2f, half.z - 0.2f } ), { half.x - 0.1f, 0.08f, 0.08f } );
            m_liftDeck = deck.build();
            MeshBuilder rim;
            for ( float sz : { -1.0f, 1.0f } )
                rim.box( place( { 0.0f, 0.01f, sz * ( half.z - 0.25f ) } ), { half.x - 0.1f, 0.012f, 0.2f } );
            for ( float sx : { -1.0f, 1.0f } )
                rim.box( place( { sx * ( half.x - 0.25f ), 0.01f, 0.0f } ), { 0.2f, 0.012f, half.z - 0.1f } );
            m_liftRim = rim.build();
            MeshBuilder beacons;
            for ( float sx : { -1.0f, 1.0f } )
                for ( float sz : { -1.0f, 1.0f } )
                    beacons.roundedBox( place( { sx * ( half.x - 0.2f ), 3.3f, sz * ( half.z - 0.2f ) } ),
                                        { 0.12f, 0.1f, 0.12f }, 0.05f, 2 );
            m_liftBeacons = beacons.build();
            m_lift = mid;
            break;
        }
        case 'G':
        {
            int c0 = m.m_col, c1 = m.m_col;
            while ( m_level.walkable( m.m_row, c0 - 1 ) ) --c0;
            while ( m_level.walkable( m.m_row, c1 + 1 ) ) ++c1;
            m_door = { ( c0 + c1 + 1 ) * 0.5f * CellSize, 0.0f, p.z };
            m_doorHalf = ( c1 - c0 + 1 ) * 0.5f * CellSize;
            MeshBuilder frame;
            for ( float side : { -1.0f, 1.0f } )
                frame.box( place( { m_door.x + side * ( m_doorHalf + 0.2f ), 2.0f, m_door.z } ),
                           { 0.25f, 2.0f, 0.35f } );
            frame.box( place( { m_door.x, 4.2f, m_door.z } ), { m_doorHalf + 0.45f, 0.25f, 0.35f } );
            m_doorFrame = frame.build();
            MeshBuilder panel;
            panel.box( place( { 0.0f, 1.9f, 0.0f } ), { m_doorHalf * 0.5f, 1.9f, 0.12f } );
            m_doorPanel = panel.build();
            break;
        }
        default: break;
        }
        // A champion (or the guardian of the level's end) where the level says so.
        auto elite = m_level.m_elites.find( m.m_row * 1000 + m.m_col );
        if ( m_foes.size() > foes && elite != m_level.m_elites.end() ) makeElite( m_foes.back(), elite->second );
    }
    // The places' own creatures (the generator's digits), the leaders' escorts.
    buildFamilies();
    spawnNatives();
    assignEscorts();
    lap( "foes" );
    loadSkins( gfx );
    bodyFigures();
    buildNewcomers();
    lap( "skins" );
    loadShip( gfx, assets );
    loadHub( gfx, assets );
    loadUsables();
    loadPanel();
    loadWorld();
    loadTug();
    loadElements();
    loadAct34();
    loadSwarm();
    loadVault();
    loadBreakables();
    lap( "places" );
    // Everyone a skinned figure, a whole person where one is made (Ilka too).
    for ( size_t i = 0; i < m_people.size(); ++i ) dressPerson( m_people[i], (unsigned)( i * 7919u + 13u ) );
    castExtras();
    lap( "people" );
    if ( !m_level.m_intro.empty() ) m_intro = IntroTime;
    // A spot no capsule of this layout stands at: the save is from before the place was rebuilt (2.0.0). The place starts
    // over then; what the hero carries and has done elsewhere stays.
    bool known = false;
    for ( const Capsule &c : m_capsules )
    {
        float   ground = groundAt( c.m_front );
        bool    front = ground > -100.0f && ground < 100.0f;
        Vector3 from = front ? c.m_front : c.m_pos;
        Vector3 spot = m_progress.m_spot;
        if ( Vector2Distance( { from.x, from.z }, { spot.x, spot.z } ) < ( front ? 0.1f : 6.0f ) ) known = true;
    }
    if ( m_progress.m_hasSpot && m_progress.m_level == m_levelFile && !known )
        TraceLog( LOG_WARNING, "SPOT: %s was rebuilt since the save, it starts over", m_levelFile.c_str() );
    if ( m_progress.m_hasSpot && m_progress.m_level == m_levelFile && known )
    {
        // Saved at a capsule: the hero in front of it, what had happened has happened (no opening card again).
        m_pos = m_respawn = m_progress.m_spot;
        for ( const std::string &f : m_progress.m_fired ) m_fired.insert( f );
        m_intro = 0.0f;
        Capsule *near = nullptr;
        for ( Capsule &c : m_capsules )
            if ( !near || Vector3Distance( c.m_pos, m_pos ) < Vector3Distance( near->m_pos, m_pos ) ) near = &c;
        if ( near ) near->m_active = true;
    }
    m_hero.animate( 0.0f, m_pos, { 0, 0 }, 0.0f, false, 0.0f, 0.0f );
    m_yaw = m_aimYaw = 0.0f;
    // What the hero brings along; what has happened (it opens doors and changes what people say, quietly).
    m_stims = std::min( m_progress.m_stims, maxStims() );   // a save from before the belt's limit held more
    m_scrap = m_progress.m_scrap;
    for ( const std::string &f : m_progress.m_flags ) m_fired.insert( f );
    loadStory();

    loadFont();
    lap( "font" );
    renderBoard();
    m_audio.init( sound, m_level.m_ambience, assets );
    loadFoeVoices();
    putHero( m_pos.x, m_pos.z, 0.0f );
    if ( s_gaitTest )
        for ( float speed : { 1.4f, 3.0f, 5.0f } )
        {
            std::string line;
            for ( int i = 0; i < 8; ++i ) line += TextFormat( " %4.1f", m_hero.slide( i * PI / 4.0f, speed ) );
            TraceLog( LOG_WARNING, "GAIT: %.1f m/s, cm a step ahead, slant, side, slant back, back ...:%s", speed,
                      line.c_str() );
        }
    lap( "rest" );
    m_loadMs = (float)( ( GetTime() - start ) * 1000.0 );
    // Who waits here, by name (for the tests; the later squads are not in it, a boss by its variant's number).
    std::map<std::string, int> who;
    for ( const Foe &f : m_foes )
        ++who[f.m_kind == FoeE::TAXATOR ? "boss." + std::to_string( f.m_variant ) : std::string( foeNoun( f ) )];
    std::string names;
    for ( const auto &w : who ) names += " " + w.first + "=" + std::to_string( w.second );
    TraceLog( LOG_WARNING, "FOES: %d%s", (int)m_foes.size(), names.c_str() );
    TraceLog( LOG_WARNING, "LOAD: %s in %.0f ms:%s", level.c_str(), m_loadMs, laps.c_str() );
    return true;
}

void Game::loadFont()
{
    if ( m_ownFont ) UnloadFont( m_font );
    m_ownFont = false;
    // Bahnschrift with every character the loaded texts use (umlauts, dashes, quotes); where Windows' fonts are not
    // there (Proton on the Steam Deck, Linux) Barlow, which comes with the game (SIL Open Font License).
    std::vector<int> cps = textCodepoints();
    std::string      own = m_assets + "/fonts/Barlow-Regular.ttf";
    const char      *fontPath = FileExists( "C:/Windows/Fonts/bahnschrift.ttf" ) && !getenv( "SPACEOPERA_BARLOW" )
                                    ? "C:/Windows/Fonts/bahnschrift.ttf"
                                    : own.c_str();
    if ( FileExists( fontPath ) )
    {
        m_font = glyphFont( fontPath, 48, cps );   // the buttons in the texts drawn for the device in hand
        m_ownFont = m_font.texture.id > 0;
    }
    if ( !m_ownFont ) m_font = GetFontDefault();
}

void Game::setLanguage()
{
    for ( size_t i = 0; i < m_signSurfaces.size() && i < m_level.m_signs.size(); ++i )
    {
        Material &m = m_surfaces[m_signSurfaces[i]].m_material;
        Ledger::book().free( m.maps[MATERIAL_MAP_ALBEDO].texture );
        Texture2D tex = ownTexture( signTexture( m_assets, m_level.m_signs[i].m_texture ) );
        m.maps[MATERIAL_MAP_ALBEDO].texture = tex;
        m.maps[MATERIAL_MAP_EMISSION].texture = tex;
    }
    loadFont();
    renderBoard();
}

Progress Game::checkpoint() const
{
    // What had happened is kept, but not that a boss fell or rose: the boss stands again when one comes back.
    Progress p = progress();
    p.m_level = m_levelFile;
    p.m_hasSpot = true;
    p.m_spot = m_respawn;
    p.m_fired.clear();
    for ( const std::string &f : m_fired )
        if ( f.compare( 0, 4, "boss" ) != 0 && f != "gamedone" ) p.m_fired.insert( f );
    return p;
}

Progress Game::progress() const
{
    Progress p = m_progress;
    p.m_hero = m_heroKind;
    p.m_scrap = m_scrap;
    p.m_stims = m_stims;
    p.m_level = m_levelFile;
    p.m_deaths = m_progress.m_deaths + m_deaths;
    if ( m_finished )
    {
        p.m_hasSpot = false;   // the next level from its start
        p.m_fired.clear();
        p.m_flags.insert( "done." + m_levelFile.substr( 0, m_levelFile.find( '.' ) ) );
        p.m_level = next();
    }
    return m_tale ? taleProgress( p ) : p;
}

std::string Game::title() const
{
    return std::string( tr( m_level.m_act ) ) + "  —  " + tr( m_level.m_name );
}

bool Game::bossFight() const
{
    if ( m_swarmAwake && !m_swarmDone ) return true;
    if ( tugFighting() || motherFighting() ) return true;
    if ( m_fired.count( "bossdead" ) ) return false;
    if ( m_fired.count( "bossstart" ) && ( m_pressActive || boss() >= 0 ) ) return true;
    // A guardian (the depths) has no opening scene: its fight begins when it comes for the hero.
    int b = boss();
    return b >= 0 && m_foes[b].m_awake && Vector3Distance( m_foes[b].m_pos, m_pos ) < 30.0f;
}

bool Game::bossRage() const
{
    if ( m_swarmAwake && !m_swarmDone )
    {
        int standing = 0;
        for ( int id : m_hives ) standing += m_foes[id].m_alive ? 1 : 0;
        return standing <= 1;
    }
    if ( m_pressActive && !m_pressDead ) return m_tank[0] <= 0.0f && m_tank[1] <= 0.0f;
    if ( tugFighting() ) return m_tugStage > 0;
    if ( motherFighting() ) return !motherLinked();
    int b = boss();
    return b >= 0 && m_foes[b].m_hp < 0.5f * m_foes[b].m_hpMax;
}

std::string Game::musicCue() const
{
    if ( m_film.playing() ) return m_film.m_music;
    if ( m_scene > 0 ) return "loss";   // Ilka found too late, the shot, the clinic
    if ( m_card >= 0 ) return m_card == 0 ? "end_" + m_ending : "epilogue";
    if ( m_whiteT > 0.0f ) return m_level.m_endMusic;
    if ( m_talk && !m_level.m_peaceful && !m_level.m_talkMusic.empty() ) return m_level.m_talkMusic;
    if ( ( m_progress.m_flags.count( "act2done" ) || m_fired.count( "act2done" ) ) && m_level.m_music == "ship" )
        return "act2end";
    if ( ( m_progress.m_flags.count( "act1done" ) || m_fired.count( "act1done" ) ) && m_level.m_music == "velm" )
        return "actend";
    if ( bossFight() ) return m_level.m_bossMusic.empty() ? "boss" : m_level.m_bossMusic;
    if ( m_fightMusic && !m_level.m_peaceful && !m_level.m_music.empty() ) return m_level.m_music + "_fight";
    return m_level.m_music;
}

float Game::danger() const
{
    float near = 0.0f;
    for ( const Foe &f : m_foes )
        if ( f.m_alive && !f.m_hidden && f.m_awake && Vector3Distance( f.m_pos, m_pos ) < 22.0f )
            near += f.m_elite ? 2.0f : 1.0f;
    return near;
}

void Game::updateMusic( float dt )
{
    float near = danger();
    m_quiet = near > 0.0f ? 0.0f : m_quiet + dt;
    if ( near >= 3.0f || ( near > 0.0f && m_hp < hpMax() * 0.3f ) ) m_fightMusic = true;
    if ( m_quiet > 5.0f || m_dead ) m_fightMusic = false;
}

float Game::musicHeat() const
{
    if ( bossFight() ) return bossRage() ? 1.0f : 0.0f;
    // The place's piece: calm alone, its tense layer with an enemy or two close (the fight has a piece of its own).
    return fminf( 1.0f, danger() / 2.0f );
}

std::vector<std::string> Game::musicPieces() const
{
    std::vector<std::string> ids = { m_level.m_music, "victory", "death" };
    if ( !m_level.m_peaceful ) ids.push_back( m_level.m_bossMusic.empty() ? "boss" : m_level.m_bossMusic );
    if ( !m_level.m_peaceful && !m_level.m_music.empty() ) ids.push_back( m_level.m_music + "_fight" );
    if ( !m_level.m_talkMusic.empty() ) ids.push_back( m_level.m_talkMusic );
    if ( !m_level.m_whiteout.empty() ) ids.push_back( m_level.m_endMusic );
    if ( !m_level.m_epilogue.empty() )
        for ( const char *id : { "end_a", "end_b", "end_c", "epilogue" } ) ids.push_back( id );
    if ( m_level.m_thrust ) ids.push_back( "loss" );   // the prologue ends in the clinic
    if ( m_level.m_peaceful ) ids.push_back( "actend" ), ids.push_back( "act2end" );
    return ids;
}

std::vector<std::string> Game::takeStings()
{
    std::vector<std::string> s;
    s.swap( m_stings );
    return s;
}

void Game::shutdown()
{
    // The figures' feet asked this game for the floor (render sets it): the next place's first updates must not.
    Figure::ground( nullptr );
    m_audio.shutdown();
    if ( m_ownFont ) UnloadFont( m_font );
    if ( m_heroShot.id ) UnloadRenderTexture( m_heroShot );
    // Its walls, pieces, figures and pictures (the shared textures and the models stay for the next place).
    Ledger::book().clear();
}

const char *difficultyName( DifficultyE d )
{
    switch ( d )
    {
    case DifficultyE::EASY: return tr( "difficulty.easy" );
    case DifficultyE::HARD: return tr( "difficulty.hard" );
    case DifficultyE::NIGHTMARE: return tr( "difficulty.nightmare" );
    default: return tr( "difficulty.normal" );
    }
}

void Game::dressHero()
{
    // The hero: Corvin with the rifle and an amber visor, Dorra short and broad with hammer and shield, or Ione in her
    // grey-blue maintenance suit, hands free for the drones; the gear shows (the weapon's family and tier, the suit's
    // weight, a line of light in the colour of the rarest thing worn).
    FigureSurfaces fs = { S_ARMOR, S_DARK, S_METAL, S_GLOW };
    fs.m_visor = { 3.2f, 1.6f, 0.3f, 0.0f };
    // Where there is air and nobody shoots, the helmet comes off.
    fs.m_helmet = !m_level.m_peaceful;
    fs.m_skin = S_SKIN;
    fs.m_hair = m_heroKind == HeroE::DORRA ? S_HAIR2 : S_HAIR;
    if ( m_heroKind == HeroE::DORRA )
    {
        fs.m_armor = S_DORRA;
        fs.m_visor = { 0.6f, 3.0f, 1.4f, 0.0f };
        fs.m_weapon = WeaponE::HAMMER;
        fs.m_scale = { 1.14f, 0.9f, 1.1f };
    }
    if ( m_heroKind == HeroE::IONE )
    {
        fs.m_armor = S_IONE;
        fs.m_visor = { 0.3f, 2.6f, 2.8f, 0.0f };
        fs.m_weapon = WeaponE::NONE;
        fs.m_scale = { 0.94f, 0.98f, 0.94f };
    }
    if ( m_progress.m_worn[0] )
    {
        fs.m_shape = itemLook( m_progress.m_gear[0] );
        fs.m_tier = itemTier( m_progress.m_gear[0] );
    }
    if ( m_progress.m_worn[1] ) fs.m_heft = itemLook( m_progress.m_gear[1] );
    RarityE best = RarityE::COMMON;
    for ( int i = 0; i < EquipSlots; ++i )
        if ( m_progress.m_worn[i] && (int)m_progress.m_gear[i].m_rarity > (int)best )
            best = m_progress.m_gear[i].m_rarity;
    if ( best != RarityE::COMMON )
    {
        Color c = rarityColor( best );
        fs.m_trim = { c.r / 255.0f * 2.6f, c.g / 255.0f * 2.6f, c.b / 255.0f * 2.6f, 0.0f };
    }
    m_hero.build( fs );
}

const char *heroKey( HeroE h )
{
    switch ( h )
    {
    case HeroE::DORRA: return "dorra";
    case HeroE::IONE: return "ione";
    case HeroE::UNZU: return "unzu";
    default: return "corvin";
    }
}

float Game::hpMax() const
{
    return m_stats.m_health;
}

float Game::runSpeed() const
{
    return ( m_heroKind == HeroE::DORRA ? DorraSpeed : ( m_heroKind == HeroE::UNZU ? RunSpeed * 1.15f : RunSpeed ) ) *
           ( m_haste > 0.0f ? 1.35f : 1.0f ) * Clamp( 1.0f + stat( StatE::SPEED ) / 100.0f, 0.7f, 1.5f ) *
           ( m_inWater ? 0.55f : 1.0f ) * ( m_chill > 0.0f ? 0.6f : 1.0f );
}

void Game::poseBlobs( std::vector<Drawable> &out )
{
    if ( !m_gfx ) return;
    if ( m_blobSurface < 0 )
    {
        // A dark shade, densest in the middle and gone at the rim (it multiplies the ground under it, as the stains do).
        const int S = 64;
        Image     img = GenImageColor( S, S, BLANK );
        Color    *px = (Color *)img.data;
        for ( int y = 0; y < S; ++y )
            for ( int x = 0; x < S; ++x )
            {
                float r = Vector2Length( { ( x + 0.5f ) / S * 2.0f - 1.0f, ( y + 0.5f ) / S * 2.0f - 1.0f } );
                float a = Clamp( ( 1.0f - r ) / 0.6f, 0.0f, 1.0f );
                px[y * S + x] = { 0, 0, 0, (unsigned char)( a * a * ( 3.0f - 2.0f * a ) * 255.0f ) };
            }
        Texture2D tex = ownTexture( LoadTextureFromImage( img ) );
        UnloadImage( img );
        SetTextureFilter( tex, TEXTURE_FILTER_BILINEAR );
        Image     o = GenImageColor( 4, 4, { 255, 230, 0, 255 } );
        Texture2D orm = ownTexture( LoadTextureFromImage( o ) );
        UnloadImage( o );
        Surface surf =
            m_gfx->surface( tex, orm, m_surfaces[S_METAL].m_material.maps[MATERIAL_MAP_NORMAL].texture, Texture2D{} );
        surf.m_uvScale = 1.0f;
        surf.m_params = { 1.0f, 0.0f, 0.0f, 4.0f };
        surf.m_variation = 0.0f;
        surf.m_tint = WHITE;
        m_surfaces.push_back( surf );
        m_blobSurface = (int)m_surfaces.size() - 1;
        MeshBuilder quad;
        quad.card( { -1.0f, 0.0f, -1.0f }, { 1.0f, 0.0f, -1.0f }, { 1.0f, 0.0f, 1.0f }, { -1.0f, 0.0f, 1.0f },
                   { 0.0f, 1.0f, 0.0f } );
        m_blobMesh = quad.build().front();
    }
    m_iceShades.clear();
    // Where the figures stand: each skinned body once (its parts share its place), the foes drawn whole.
    std::vector<Vector3> at;
    std::vector<float>   size;
    auto                 add = [&]( Vector3 p, float r )
    {
        for ( const Vector3 &q : at )
            if ( Vector2Distance( { p.x, p.z }, { q.x, q.z } ) < 0.35f ) return;
        at.push_back( p );
        size.push_back( r );
    };
    for ( const Drawable &d : out )
        if ( d.m_bones && d.m_visible ) add( { d.m_transform.m12, d.m_transform.m13, d.m_transform.m14 }, 0.8f );
    for ( const Foe &f : m_foes )
        if ( f.m_alive && !f.m_hidden && f.m_kind != FoeE::DRONE )
            add( f.m_pos, Clamp( foeRadius( f ) * 1.7f, 0.7f, 2.6f ) );
    for ( size_t i = 0; i < at.size(); ++i )
    {
        // On the ground beneath, smaller and fainter the higher the figure is above it (a leap, a flight).
        float ground = groundAt( at[i] ), above = at[i].y - ground;
        if ( above > 3.0f || above < -1.0f ) continue;
        float r = size[i] * ( 1.0f - 0.15f * fmaxf( 0.0f, above ) );
        // (Clear ice is drawn after the scene: a stain under it would only cut a hole into it.)
        int row = 0, col = 0;
        m_level.cellOf( at[i], row, col );
        if ( m_level.m_ice && m_level.cell( row, col ).m_kind == CellE::GLASS )
        {
            m_iceShades.push_back( { at[i].x, ground + 0.03f, at[i].z, r } );
            continue;
        }
        Drawable d;
        d.m_mesh = m_blobMesh;
        d.m_surface = m_blobSurface;
        d.m_transform =
            MatrixMultiply( MatrixScale( r, 1.0f, r ), MatrixTranslate( at[i].x, ground + 0.03f, at[i].z ) );
        d.m_sunShadow = d.m_spotShadow = false;
        out.push_back( d );
    }
}

float Game::foeRadius( const Foe &f ) const
{
    if ( newcomer( f ) ) return newRadius( f );
    switch ( f.m_kind )
    {
    case FoeE::WELDER: return 0.85f;
    case FoeE::HEAVY: return 0.55f;
    case FoeE::TAXATOR: return 0.95f;
    case FoeE::DRONE: return 0.6f;
    case FoeE::SAW: return 0.42f;
    case FoeE::BOMBER: return 0.55f;
    case FoeE::SHELL: return 0.42f;
    case FoeE::CREATURE: return creatureRadius( f );
    default: return human( f ) ? 0.42f : 0.5f;
    }
}

float Game::foeHeight( const Foe &f ) const
{
    if ( newcomer( f ) && !human( f ) ) return newHeight( f );
    if ( f.m_kind == FoeE::DRONE ) return 0.0f;   // its position is its body, in the air
    if ( human( f ) ) return foeTall( f ) * 0.62f;
    if ( f.m_kind == FoeE::SHELL ) return 1.05f;
    if ( f.m_kind == FoeE::CREATURE ) return creatureHeight( f );
    return f.m_kind == FoeE::WELDER ? 0.75f : ( f.m_kind == FoeE::SAW ? 0.35f : 0.45f );
}

void Game::setDifficulty( DifficultyE d )
{
    float scale = toughness( d ) / toughness( m_difficulty );
    for ( Foe &f : m_foes ) f.m_hp *= scale, f.m_hpMax *= scale;
    for ( BossPart &q : m_parts ) q.m_hp *= scale, q.m_max *= scale;
    m_tank[0] *= scale;
    m_tank[1] *= scale;
    m_core *= scale;
    m_difficulty = d;
}

void Game::spawnFoe( FoeE kind, Vector3 pos, bool awake )
{
    Foe f;
    f.m_kind = kind;
    f.m_pos = pos;
    const float hp[12] = { LouseHp, WelderHp, BatonHp,  GunnerHp,  ShieldHp, HeavyHp,
                           DroneHp, SawHp,    BomberHp, TaxatorHp, ShellHp,  60.0f };
    f.m_hp = hp[(int)kind] * toughness( m_difficulty ) * areaTough() * m_foeHp;
    if ( kind == FoeE::TAXATOR ) f.m_hp /= areaSteep();   // a boss keeps the straight line (its fight is long anyway)
    f.m_home = f.m_safe = pos;
    f.m_hpMax = f.m_hp;
    if ( kind == FoeE::DRONE ) f.m_rush.y = pos.y - 1.75f;
    f.m_awake = awake;
    f.m_yaw = rnd() * 6.28f;
    f.m_id = (int)m_foes.size();
    f.m_spit = 1.5f + rnd() * 1.5f;
    m_foes.push_back( f );
}

void Game::putHero( float x, float z, float yaw )
{
    m_pos = { x, m_level.floorAt( x, z ), z };
    if ( m_pos.y > 100.0f || m_pos.y < -100.0f ) m_pos.y = 0.0f;
    m_vel = { 0, 0, 0 };
    m_yaw = m_aimYaw = yaw * DEG2RAD;
    m_hero.animate( 0.0f, m_pos, { 0, 0 }, m_yaw, false, 0.0f, m_time );
    m_camTarget = Vector3Add( m_pos, { 0.0f, 1.0f, 0.0f } );
    m_cam.target = m_camTarget;
    m_cam.position =
        Vector3Add( m_camTarget, Vector3Scale( { 8.1f * sinf( m_camYaw ), m_camRise, 8.1f * cosf( m_camYaw ) },
                                               m_zoom * m_level.m_near ) );
    m_cam.up = { 0.0f, 1.0f, 0.0f };
    m_cam.fovy = 38.0f;
    m_cam.projection = CAMERA_PERSPECTIVE;
}

void Game::wakeAll()
{
    for ( Foe &f : m_foes ) f.m_awake = true;
}

float Game::groundAt( Vector3 p ) const
{
    // The lift's platform covers its well.
    if ( m_liftMax.x > m_liftMin.x && p.x > m_liftMin.x && p.x < m_liftMax.x && p.z > m_liftMin.z && p.z < m_liftMax.z )
        return m_liftY;
    return m_level.floorAt( p.x, p.z );
}

bool Game::los( Vector3 a, Vector3 b ) const
{
    Vector3 hit, n;
    return !m_level.raycast( a, b, hit, n );
}

bool Game::gapBetween( Vector3 a, Vector3 b ) const
{
    // A shaft anywhere on the straight line between the two (every half metre).
    float len = Vector2Distance( { a.x, a.z }, { b.x, b.z } );
    int   steps = (int)( len / 0.5f );
    for ( int i = 1; i < steps; ++i )
        if ( groundAt( Vector3Lerp( a, b, (float)i / steps ) ) < -100.0f ) return true;
    return false;
}

void Game::blockHero( Vector3 &p ) const
{
    for ( const Capsule &c : m_capsules ) pushOutCircle( p, HeroRadius, c.m_pos.x, c.m_pos.z, 0.75f );
    for ( const Marker &m : m_level.m_markers )
        if ( m.m_kind == 'K' ) pushOutCircle( p, HeroRadius, m.m_pos.x, m.m_pos.z - 0.2f, 1.0f );
    for ( const Person &q : m_people )
    {
        pushOutCircle( p, HeroRadius, q.m_pos.x, q.m_pos.z, q.m_fear == 2 ? 0.25f : 0.45f );
        if ( q.m_crate ) pushOutCircle( p, HeroRadius, q.m_cratePos.x, q.m_cratePos.z, 0.32f );
    }
    for ( const Cargo &q : m_cargo ) pushOutCircle( p, HeroRadius, q.m_pos.x, q.m_pos.z, 0.55f );
    if ( m_doorHalf > 0.0f && m_doorOpen < 0.8f && fabsf( p.x - m_door.x ) < m_doorHalf + 0.5f )
        pushOutRect( p, HeroRadius, m_door.x - m_doorHalf - 0.5f, m_door.x + m_doorHalf + 0.5f, m_door.z - 0.2f,
                     m_door.z + 0.2f );
    Vector3 o = m_pressModel.m_origin;
    if ( o.x != 0.0f )
    {
        pushOutRect( p, HeroRadius, o.x - 8.0f, o.x + 8.0f, o.z - 4.4f, o.z + 0.25f );
        for ( float side : { -1.0f, 1.0f } )
        {
            pushOutCircle( p, HeroRadius, o.x + side * 2.6f, o.z + 4.3f, 0.35f );
            pushOutCircle( p, HeroRadius, o.x + side * 9.2f, o.z + 0.5f, 1.2f );
        }
    }
}

void Game::fire( const std::string &trigger )
{
    if ( m_fired.count( trigger ) ) return;
    m_fired.insert( trigger );
    if ( trigger == "bossdead" ) m_stings.push_back( "victory" );
    // The journal's moments.
    if ( trigger == "bossdead" && !m_autoplay ) journal::count( "bosses" );
    if ( trigger == "bossstart" || trigger == "bossdead" )
        playlog::line( "%s %s t %.0f hp %.0f/%.0f deaths %d", trigger.c_str(), m_levelFile.c_str(), m_time, m_hp,
                       hpMax(), m_deaths );
    if ( trigger == "grabbed" ) journal::win( "grabbed" );
    if ( trigger == "burnt" ) journal::win( "molten" );
    if ( trigger == "cores.spared" ) journal::win( "cores_spared" );
    for ( int act = 1; act <= 3; ++act )
        if ( trigger == TextFormat( "act%ddone", act ) ) journal::win( TextFormat( "act%d", act ) );
    // The press's moments go before everything waiting: they matter now.
    bool urgent = trigger == "bossstart" || trigger == "ramwarn" || trigger == "coreopen" || trigger == "tank1" ||
                  trigger == "armour";
    if ( urgent )
    {
        m_hintQueue.clear();
        m_hint = nullptr;
        m_hintTimer = 0.0f;
    }
    // What one hero says or needs to know and the other does not: "-".
    const char *who = heroKey( m_heroKind );
    for ( const Line &l : m_level.m_lines )
        if ( l.m_trigger == trigger && strcmp( trAs( l.m_id, who ), "-" ) != 0 ) m_lineQueue.push_back( &l );
    for ( const Hint &h : m_level.m_hints )
        if ( h.m_trigger == trigger && strcmp( trAs( h.m_id, who ), "-" ) != 0 ) m_hintQueue.push_back( &h );
    // Entering the bridge wakes all who hold it.
    if ( trigger == "f" )
        for ( Foe &f : m_foes )
            if ( f.m_group == 1 ) f.m_awake = true;
}

bool Game::shielded( Vector3 from ) const
{
    // Dorra's shield holds from the front, Ione's screen from the front and the sides.
    if ( m_heroKind == HeroE::CORVIN || m_block < 0.5f ) return false;
    Vector3 d = { from.x - m_pos.x, 0.0f, from.z - m_pos.z };
    float   len = Vector3Length( d );
    return len > 1e-3f &&
           ( d.x * sinf( m_yaw ) + d.z * cosf( m_yaw ) ) / len > ( m_heroKind == HeroE::IONE ? -0.1f : 0.35f );
}

void Game::rumbleNow( float &low, float &high ) const
{
    low = m_finished || m_photo ? 0.0f : Clamp( m_shake * 1.4f, 0.0f, 1.0f );
    high = m_finished || m_photo ? 0.0f : Clamp( m_buzz, 0.0f, 1.0f );
}

void Game::hurtHero( float amount, Vector3 push, Vector3 from )
{
    if ( m_dead || m_invuln > 0.0f || m_finished || m_liftGoing || m_scene > 0 || m_untouchable ) return;
    if ( shielded( from ) )
    {
        // The shield takes it: a clang, sparks off the plates, a little of it comes through.
        Vector3 at = Vector3Add( Vector3Add( m_pos, { 0.0f, 1.2f, 0.0f } ),
                                 Vector3Scale( { sinf( m_yaw ), 0.0f, cosf( m_yaw ) }, 0.5f ) );
        bool    screen = m_heroKind == HeroE::IONE;
        sparks( at, { sinf( m_yaw ), 0.3f, cosf( m_yaw ) }, 10,
                screen ? Color{ 150, 220, 255, 255 } : Color{ 255, 220, 160, 255 }, 3.0f );
        m_audio.play( SfxE::BLOCK, at, m_camTarget, screen ? 0.5f : 0.8f );
        if ( screen && m_power[(int)PowerE::STORM_SHIELD] )
            for ( Foe &f : m_foes )
                if ( f.m_alive && !f.m_hidden && f.m_hacked <= 0.0f && Vector3Distance( f.m_pos, m_pos ) < 9.0f )
                {
                    Vector3 to = Vector3Add( f.m_pos, { 0.0f, foeHeight( f ), 0.0f } );
                    m_tracers.push_back( { at, to, 0.12f } );
                    hurtFoe( f, amount * 1.5f, Vector3Normalize( Vector3Subtract( to, at ) ) );
                    break;
                }
        amount *= screen ? screenCut() : 0.15f;
        push = Vector3Scale( push, 0.3f );
    }
    if ( m_level.m_vacuum && m_outside ) m_oxygen = fmaxf( 0.0f, m_oxygen - amount * 0.25f );
    amount *= harm( m_difficulty ) * ( 1.0f - armorCut() ) * m_areaHit * m_hitScale;
    if ( !onHurt( amount, from ) ) return;   // a hit through nothing; the shield takes what it can
    giftsOnHit( amount );
    // Thorns: whoever stands close takes some back.
    if ( stat( StatE::THORNS ) > 0.0f )
        for ( Foe &f : m_foes )
        {
            Vector3 d = Vector3Subtract( f.m_pos, m_pos );
            float   len = Vector3Length( d );
            if ( f.m_alive && !f.m_hidden && len < 2.6f )
                hurtFoe( f, stat( StatE::THORNS ), len > 1e-3f ? Vector3Scale( d, 1.0f / len ) : Vector3{ 0, 0, 1 } );
        }
    m_sinceHurt = 0.0f;
    m_buzz = fmaxf( m_buzz, Clamp( amount / 25.0f, 0.3f, 1.0f ) );
    m_hp -= amount;
    m_invuln = 0.45f;
    m_hurtFlash = 1.0f;
    if ( hypotf( push.x, push.z ) > 0.05f ) m_hero.m_hitFrom = angleTo( m_yaw, atan2f( -push.x, -push.z ) );
    if ( m_level.m_space ) push.y = 0.0f;   // the boots hold to the deck
    if ( !m_hurtBy[0] ) m_hurtBy = "hit";
    m_vel = Vector3Add( m_vel, push );
    if ( push.y > 0.5f ) m_ground = false;
    m_audio.play( SfxE::HURT, m_pos, m_camTarget, 0.8f );
    if ( m_hp < hpMax() * 0.5f ) fire( "hurt" );
    if ( m_hp <= 0.0f && secondLife() ) return;
    if ( m_hp <= 0.0f )
    {
        m_hp = 0.0f;
        m_dead = true;
        m_deadTimer = 0.0f;
        ++m_deaths;
        if ( !m_autoplay ) journal::count( "deaths" );
        logDeath();
        m_stings.push_back( "death" );
        if ( m_progress.m_flags.count( "hardcore" ) && !m_level.num( "gentle", 0.0f ) && !m_partnerTurn ) fall();
        if ( m_autoplay )
        {
            // Who stood near: what killed the autopilot.
            std::string near;
            const char *kinds[] = { "louse", "welder", "baton",  "gunner",  "shield", "heavy",
                                    "drone", "saw",    "bomber", "taxator", "shell",  "creature" };
            for ( const Foe &f : m_foes )
                if ( f.m_alive && !f.m_hidden && f.m_awake && Vector3Distance( f.m_pos, m_pos ) < 14.0f )
                    near += std::string( " " ) + kinds[(int)f.m_kind] + ( f.m_elite ? "*" : "" );
            TraceLog( LOG_WARNING, "DEATH: hit at %.1f,%.1f t=%.0f [%s] by%s", m_pos.x, m_pos.z, m_time, m_hurtBy,
                      near.c_str() );
        }
    }
}

void Game::sparks( Vector3 p, Vector3 n, int count, Color c, float speed )
{
    for ( int i = 0; i < count; ++i )
    {
        Vector3 r = Vector3Normalize( { rnd() - 0.5f, rnd() - 0.5f, rnd() - 0.5f } );
        Vector3 v =
            Vector3Scale( Vector3Normalize( Vector3Add( n, Vector3Scale( r, 0.95f ) ) ), speed * ( 0.3f + rnd() ) );
        float life = 0.3f + rnd() * 0.6f;
        m_particles.push_back( { p, v, life, life, 0.01f + rnd() * 0.012f, c, 0 } );
    }
}

void Game::explode( Vector3 p, float size )
{
    sparks( p, { 0, 1, 0 }, (int)( 40 * size ), { 255, 170, 80, 255 }, 5.0f * size );
    m_particles.push_back( { p, { 0, 0, 0 }, 0.18f, 0.18f, 0.9f * size, { 255, 190, 120, 255 }, 2 } );
    for ( int i = 0; i < (int)( 8 * size ); ++i )
    {
        Vector3 v = { ( rnd() - 0.5f ) * 5.0f, 1.5f + rnd() * 3.5f, ( rnd() - 0.5f ) * 5.0f };
        m_debris.push_back( { p,
                              Vector3Scale( v, size ),
                              { rnd() * 6, rnd() * 6, rnd() * 6 },
                              { rnd() * 8 - 4, rnd() * 8 - 4, rnd() * 8 - 4 },
                              5.0f } );
    }
    m_flashes.push_back( { Vector3Add( p, { 0, 0.5f, 0 } ), { 30.0f, 16.0f, 6.0f }, 7.0f * size, 0.25f, 0.25f } );
    m_audio.play( size > 1.5f ? SfxE::BOOM : SfxE::POP, p, m_camTarget, 1.0f );
    if ( size >= 1.0f ) crackIce( p, 1.4f * size, 1.0f );   // on an ice moon a blast breaks the panes under it
}

void Game::killFoe( Foe &f, bool drops )
{
    if ( f.m_kind == FoeE::TAXATOR && f.m_variant == 5 && !m_lammAgain )
    {
        m_lammAgain = true;
        f.m_hp = f.m_hpMax * 0.6f;
        f.m_stage = 0;
        f.m_stun = 2.0f;
        explode( Vector3Add( f.m_pos, { 0.0f, 1.5f, 0.0f } ), 1.2f );
        for ( int i = 0; i < 40; ++i )
            m_particles.push_back(
                { Vector3Add( f.m_pos, { ( rnd() - 0.5f ) * 2.0f, rnd() * 4.0f, ( rnd() - 0.5f ) * 2.0f } ),
                  { 0.0f, 1.0f, 0.0f },
                  1.2f,
                  1.2f,
                  0.04f,
                  { 255, 220, 140, 255 },
                  3 } );
        bleed( Vector3Add( f.m_pos, { 0.0f, foeTall( f ) * 0.66f, 0.0f } ), f.m_woundDir, 26, 1.6f );
        cry( f, true );
        fire( "lamm.again" );
        return;
    }
    f.m_alive = false;
    beast( f, BeastE::DEATH );
    ++m_kills;
    countKill( f );
    // Experience for every kill; now and then an item; a champion always leaves one, a better one.
    gainXp( xpFor( f ) );
    onKill( f );
    if ( drops && rnd() < 0.09f * ( 1.0f + stat( StatE::FIND ) / 100.0f ) )
        dropItem( Vector3Add( f.m_pos, { 0.0f, 0.8f, 0.0f } ), 1.0f );
    // Now and then a module; a champion more often.
    if ( drops && rnd() < ( f.m_elite ? 0.25f : 0.03f ) * ( 1.0f + stat( StatE::FIND ) / 100.0f ) )
        dropModule( Vector3Add( f.m_pos, { 0.0f, 0.8f, 0.0f } ) );
    if ( f.m_elite == 1 ) dropItem( Vector3Add( f.m_pos, { 0.0f, 0.8f, 0.0f } ), 2.5f );
    if ( f.m_elite == 3 )
    {
        // A leader: a better find, and a module.
        dropItem( Vector3Add( f.m_pos, { 0.0f, 0.8f, 0.0f } ), 3.5f );
        dropModule( Vector3Add( f.m_pos, { 0.0f, 0.8f, 0.0f } ) );
    }
    giftsOnDeath( f );
    if ( ( f.m_kind == FoeE::TAXATOR || f.m_elite == 2 ) && f.m_kind != FoeE::SHELL ) bossDown( f );
    if ( f.m_kind == FoeE::BOMBER ) detonate( f, 32.0f, 3.2f );
    if ( hasGift( f, 2 ) ) detonate( f, 26.0f, 3.5f );   // volatile
    if ( newcomer( f ) && newDown( f, drops ) ) return;
    if ( f.m_kind == FoeE::CREATURE )
    {
        creatureDown( f, drops );
        return;
    }
    float   r = rnd();
    Vector3 v = { ( rnd() - 0.5f ) * 2.0f, 2.5f, ( rnd() - 0.5f ) * 2.0f };
    if ( human( f ) )
    {
        // A person dies: a scream, blood, the body falls and stays a while; now and then a stim rolls out.
        fallDown( f );
        if ( drops && r < 0.3f ) m_pickups.push_back( { 1, 1, Vector3Add( f.m_pos, { 0, 0.6f, 0 } ), v } );
        return;
    }
    if ( f.m_kind == FoeE::SHELL )
    {
        // A shell falls; its core sputters out at the back of its head.
        Vector3 core = Vector3Add( f.m_pos, { 0.0f, 1.65f, 0.0f } );
        sparks( core, { 0.0f, 1.0f, 0.0f }, 24, { 170, 215, 255, 255 }, 3.0f );
        m_audio.play( SfxE::CRACKLE, core, m_camTarget, 0.7f );
        bleed( Vector3Add( f.m_pos, { 0.0f, 1.2f, 0.0f } ), f.m_woundDir, 12, 1.0f );
        f.m_down = 0.0f;
        if ( drops && r < 0.5f )
            m_pickups.push_back( { 0, 4 + (int)( rnd() * 8 ), Vector3Add( f.m_pos, { 0, 0.5f, 0 } ), v } );
        return;
    }
    float size = f.m_kind == FoeE::WELDER ? 1.4f : 0.8f;
    explode( Vector3Add( f.m_pos, { 0, f.m_kind == FoeE::DRONE ? 0.0f : 0.4f, 0 } ), size );
    if ( !drops || f.m_kind == FoeE::BOMBER ) return;
    if ( f.m_kind == FoeE::WELDER )
    {
        m_pickups.push_back( { 0, 15, Vector3Add( f.m_pos, { 0, 0.5f, 0 } ), v } );
        if ( r < 0.4f ) m_pickups.push_back( { 1, 1, Vector3Add( f.m_pos, { 0, 0.5f, 0 } ), Vector3Negate( v ) } );
    }
    else if ( r < 0.6f )
        m_pickups.push_back( { 0, 3 + (int)( rnd() * 6 ), Vector3Add( f.m_pos, { 0, 0.4f, 0 } ), v } );
    else if ( r < 0.72f )
        m_pickups.push_back( { 1, 1, Vector3Add( f.m_pos, { 0, 0.4f, 0 } ), v } );
}

void Game::hurtFoe( Foe &f, float amount, Vector3 dir, DamageE kind )
{
    m_bled = false;
    if ( !f.m_alive ) return;
    amount *= damageScale( f, kind, dir );
    if ( newcomer( f ) ) newHurt( f, amount, dir );
    bool    held = false;   // on its shield: no blood
    Vector3 face = { sinf( f.m_yaw ), 0.0f, cosf( f.m_yaw ) };
    if ( f.m_kind == FoeE::SHIELD && f.m_swingT < 0.0f && f.m_stun <= 0.0f &&
         -( face.x * dir.x + face.z * dir.z ) > 0.4f )
    {
        // On the shield: sparks, a clang, little gets through (the ram hammer gets more through than slugs).
        amount *= m_heroKind == HeroE::DORRA ? 0.5f : 0.25f;
        held = true;
        sparks( Vector3Add( f.m_pos, Vector3Add( Vector3Scale( face, 0.55f ), { 0.0f, 1.2f, 0.0f } ) ), face, 6,
                { 160, 200, 255, 255 }, 2.5f );
        if ( rnd() < 0.3f ) m_audio.play( SfxE::BLOCK, f.m_pos, m_camTarget, 0.5f );
        fire( "shieldguard" );
    }
    if ( hasGift( f, 1 ) ) amount *= 0.5f;                                                 // armoured
    if ( f.m_kind == FoeE::SHELL && f.m_variant == 2 && motherLinked() ) amount *= 0.3f;   // the link holds them
    // A leader's escort holds better while it stands.
    if ( f.m_leader >= 0 && f.m_leader < (int)m_foes.size() && m_foes[f.m_leader].m_alive &&
         m_foes[f.m_leader].m_elite == 3 )
        amount *= 0.85f;
    if ( wardTakes( f, amount ) )
    {
        f.m_flash = 0.5f;
        f.m_awake = true;
        return;
    }
    f.m_hp -= amount;
    f.m_flash = 1.0f;
    if ( !held ) wound( f, amount, dir );
    if ( amount > f.m_hpMax * 0.25f ) f.m_knock = 1.0f;   // a heavy blow throws a man back
    if ( f.m_hp > 0.0f ) beast( f, f.m_awake ? BeastE::PAIN : BeastE::WAKE, amount / fmaxf( 1.0f, f.m_hpMax ) );
    f.m_awake = true;
    // Low gravity: a hit lifts a louse off its feet.
    float push = f.m_kind == FoeE::LOUSE ? 1.8f : ( human( f ) ? 0.8f : 0.5f );
    if ( f.m_kind == FoeE::TAXATOR ) push = 0.0f;
    if ( f.m_kind == FoeE::HEAVY ) push = 0.2f;
    if ( f.m_kind == FoeE::CREATURE ) push = f.m_family == 5 || f.m_family == 8 ? 0.0f : 0.4f;   // a vine, a golem
    f.m_vel = Vector3Add( f.m_vel, { dir.x * push, push * 0.45f, dir.z * push } );
    if ( f.m_kind == FoeE::LOUSE ) f.m_ground = false;
    if ( f.m_hp <= 0.0f ) killFoe( f, true );
}

Vector3 Game::targetPoint( const Target &t ) const
{
    Vector3 o = m_pressModel.m_origin;
    switch ( t.m_kind )
    {
    case 0:
    {
        const Foe &f = m_foes[t.m_index];
        return Vector3Add( f.m_pos, { 0.0f, foeHeight( f ), 0.0f } );
    }
    case 1: return { o.x - 9.2f, 2.3f, o.z + 0.5f };
    case 2: return { o.x + 9.2f, 2.3f, o.z + 0.5f };
    case 3: return { o.x, 3.4f, o.z - 0.4f };
    case 5: return m_parts[t.m_index].m_pos;
    default: return { 0, 0, 0 };
    }
}

Game::Target Game::findTarget( Vector3 from, Vector3 dir, float cone ) const
{
    Target best;
    float  bestScore = 1e9f;
    auto   consider = [&]( Target t )
    {
        Vector3 p = targetPoint( t );
        Vector3 d = Vector3Subtract( p, from );
        float   dist = sqrtf( d.x * d.x + d.z * d.z );
        if ( dist > 24.0f || dist < 0.3f ) return;
        if ( t.m_kind == 0 && m_foes[t.m_index].m_hacked > 0.0f ) return;   // what Ione has taken over
        float a = acosf( Clamp(
            ( d.x * dir.x + d.z * dir.z ) / ( dist * sqrtf( dir.x * dir.x + dir.z * dir.z ) + 1e-6f ), -1.0f, 1.0f ) );
        if ( a > cone ) return;
        if ( !los( from, p ) || rackInWay( from, p ) ) return;
        float score = a * 2.0f + dist * 0.03f;
        if ( score < bestScore )
        {
            bestScore = score;
            best = t;
            best.m_point = p;
        }
    };
    for ( int i = 0; i < (int)m_foes.size(); ++i )
        if ( m_foes[i].m_alive && !m_foes[i].m_hidden ) consider( { 0, i, {} } );
    if ( m_pressActive && !m_pressDead && !m_pressDying )
    {
        if ( m_tank[0] > 0.0f ) consider( { 1, 0, {} } );
        if ( m_tank[1] > 0.0f ) consider( { 2, 0, {} } );
        if ( m_pressPose.m_shutter > 0.85f && m_core > 0.0f ) consider( { 3, 0, {} } );
    }
    if ( partsLive() )
        for ( int i = 0; i < (int)m_parts.size(); ++i )
            if ( m_parts[i].m_hp > 0.0f ) consider( { 5, i, {} } );
    return best;
}

void Game::hitTank( int side, float amount, Vector3 at, Vector3 n )
{
    if ( m_tank[side] <= 0.0f ) return;
    Vector3 o = m_pressModel.m_origin;
    m_tank[side] -= amount;
    m_pressPose.m_tankFlash[side] = 1.0f;
    sparks( at, n, 8, { 140, 200, 255, 255 }, 3.0f );
    if ( m_tank[side] <= 0.0f )
    {
        m_tank[side] = 0.0f;
        Vector3 tp = { o.x + ( side ? 9.2f : -9.2f ), 2.0f, o.z + 0.5f };
        explode( tp, 2.0f );
        m_audio.play( SfxE::BURST, tp, m_camTarget, 1.0f );
        m_shake = 0.8f;
        if ( m_tank[1 - side] > 0.0f ) fire( "tank1" );
    }
}

void Game::hitCore( float amount, Vector3 at, Vector3 n )
{
    if ( m_pressPose.m_shutter < 0.85f || m_core <= 0.0f ) return;
    m_core -= amount;
    m_pressPose.m_coreFlash = 1.0f;
    sparks( at, n, 12, { 255, 160, 60, 255 }, 4.0f );
}

void Game::shoot()
{
    // Every pellet of the weapon is its own shot; the first carries the sound and the recoil.
    for ( int p = 0; p < m_stats.m_pellets; ++p ) shootPellet( p == 0 );
}

void Game::shootPellet( bool first )
{
    Vector3 fwd = { sinf( m_yaw ), 0.0f, cosf( m_yaw ) };
    Vector3 right = { -fwd.z, 0.0f, fwd.x };
    Vector3 muzzle = Vector3Add( Vector3Add( m_pos, { 0.0f, 1.3f, 0.0f } ),
                                 Vector3Add( Vector3Scale( fwd, 0.75f ), Vector3Scale( right, 0.06f ) ) );
    // An enemy closer than the muzzle: the slug starts at the chest, or it began behind the enemy and never hit it.
    for ( const Foe &f : m_foes )
        if ( f.m_alive && !f.m_hidden && fabsf( f.m_pos.y - m_pos.y ) < 1.5f &&
             Vector2Distance( { f.m_pos.x, f.m_pos.z }, { m_pos.x, m_pos.z } ) < 0.75f )
            muzzle = Vector3Add( m_pos, { fwd.x * 0.1f, 1.3f, fwd.z * 0.1f } );
    Vector3 dir = m_target.m_kind >= 0 ? Vector3Normalize( Vector3Subtract( targetPoint( m_target ), muzzle ) ) : fwd;
    float   spread = m_stats.m_spread * 2.0f + 0.012f;
    dir = Vector3Normalize(
        Vector3Add( dir, { ( rnd() - 0.5f ) * spread, ( rnd() - 0.5f ) * spread * 0.6f, ( rnd() - 0.5f ) * spread } ) );
    if ( first ) ++m_shots;
    // In a drum the slug bends with the spin: the aim leads by half the turn it makes on the way, it flies in pieces,
    // each turned a little (the tracer shows the curve), until something is in the piece.
    Vector3 from = muzzle;
    float   reach = m_stats.m_range;
    if ( m_level.m_coriolis != 0.0f )
    {
        if ( m_target.m_kind >= 0 )
            dir = turnYaw( dir, m_level.m_coriolis * Vector3Distance( targetPoint( m_target ), muzzle ) / SlugSpeed );
        const int pieces = 5;
        float     len = reach / pieces;
        for ( int k = 0; k < pieces - 1; ++k )
        {
            Vector3 to = Vector3Add( from, Vector3Scale( dir, len ) ), hit, n;
            bool    stop = m_level.raycast( from, to, hit, n );
            for ( const Foe &f : m_foes )
            {
                if ( stop || !f.m_alive || f.m_hidden ) continue;
                float u = human( f ) ? rayCylinder( from, dir, f.m_pos, foeRadius( f ), foeTall( f ) )
                                     : raySphere( from, dir, Vector3Add( f.m_pos, { 0.0f, foeHeight( f ), 0.0f } ),
                                                  foeRadius( f ) );
                stop = u >= 0.0f && u < len;
            }
            // So does anything else a slug can hit (a tug's weak point, a rack, a crate, a balloon): else it flies
            // through it unless it is in the last piece.
            for ( const BossPart &p : m_parts )
            {
                if ( stop || p.m_hp <= 0.0f || !partsLive() ) continue;
                float u = raySphere( from, dir, p.m_pos, p.m_radius );
                stop = u >= 0.0f && u < len;
            }
            for ( const auto &rack : m_racks )
            {
                if ( stop || !rack.m_alive ) continue;
                float u = rayCylinder( from, dir, rack.m_pos, 0.5f, 2.3f );
                stop = u >= 0.0f && u < len;
            }
            float t = len;
            stop = stop || breakableOnRay( from, dir, t ) >= 0 || balloonOnRay( from, dir, t ) >= 0;
            if ( stop ) break;
            m_tracers.push_back( { from, to, 0.08f } );
            from = to;
            reach -= len;
            dir = turnYaw( dir, -2.0f * m_level.m_coriolis * len / SlugSpeed );
        }
    }

    Vector3 end = Vector3Add( from, Vector3Scale( dir, reach ) );
    Vector3 hit, normal;
    m_level.raycast( from, end, hit, normal );
    float tBest = Vector3Distance( from, hit );
    int   kind = -1, index = -1;   // -1 wall, 0 foe, 1/2 tank, 3 core, 4 armour of the press
    // The foes on the line, nearest first: a slug that pierces goes on through the next ones.
    std::vector<std::pair<float, int>> along;
    for ( int i = 0; i < (int)m_foes.size(); ++i )
    {
        const Foe &f = m_foes[i];
        if ( !f.m_alive || f.m_hidden || f.m_hacked > 0.0f ) continue;
        float t = human( f ) || f.m_kind == FoeE::SHELL
                      ? rayCylinder( from, dir, f.m_pos, foeRadius( f ), foeTall( f ) )
                      : raySphere( from, dir, Vector3Add( f.m_pos, { 0.0f, foeHeight( f ), 0.0f } ), foeRadius( f ) );
        if ( t >= 0.0f && t < tBest ) along.push_back( { t, i } );
    }
    std::sort( along.begin(), along.end() );
    if ( !along.empty() ) tBest = along[0].first, kind = 0, index = along[0].second;
    if ( kind == 0 )
        if ( const int by = magnetFor( index, from ); by >= 0 )
        {
            // A magnet near whom it would strike: a step before them the slug bends away, into the iron.
            Vector3 bend = Vector3Add( from, Vector3Scale( dir, fmaxf( 0.1f, tBest - 1.0f ) ) );
            Vector3 iron = Vector3Add( m_foes[by].m_pos, { 0.0f, 1.3f, 0.0f } );
            m_tracers.push_back( { from, bend, 0.08f } );
            from = bend;
            tBest = fmaxf( 0.05f, Vector3Distance( bend, iron ) - 0.3f );
            dir = Vector3Normalize( Vector3Subtract( iron, bend ) );
            index = by;
            along.assign( 1, { tBest, by } );
            ++m_laterStats[1];
        }
    Vector3 o = m_pressModel.m_origin;
    if ( o.x != 0.0f )
    {
        for ( int side = 0; side < 2; ++side )
        {
            float t = rayCylinder( from, dir, { o.x + ( side ? 9.2f : -9.2f ), 0.0f, o.z + 0.5f }, 1.15f,
                                   m_tank[side] > 0.0f ? 4.7f : 1.9f );
            if ( t >= 0.0f && t < tBest ) tBest = t, kind = m_tank[side] > 0.0f ? 1 + side : 4;
        }
        if ( m_pressPose.m_shutter > 0.85f && m_core > 0.0f )
        {
            float t = raySphere( from, dir, { o.x, 3.4f, o.z - 1.0f }, 0.95f );
            if ( t >= 0.0f && t < tBest ) tBest = t, kind = 3;
        }
        struct Box
        {
            Vector3 lo, hi;
        };
        float     shutter = m_pressPose.m_shutter;
        float     ram = m_pressPose.m_ram;
        const Box boxes[] = { { { o.x - 8.0f, 0.0f, o.z - 4.4f }, { o.x + 8.0f, 6.5f, o.z - 1.6f } },
                              { { o.x - 8.0f, 0.0f, o.z - 1.6f }, { o.x - 1.6f, 6.5f, o.z } },
                              { { o.x + 1.6f, 0.0f, o.z - 1.6f }, { o.x + 8.0f, 6.5f, o.z } },
                              { { o.x - 1.6f, 0.0f, o.z - 1.6f }, { o.x + 1.6f, 2.2f, o.z } },
                              { { o.x - 1.6f, 4.6f, o.z - 1.6f }, { o.x + 1.6f, 6.5f, o.z } },
                              { { o.x - 1.6f + shutter * 1.55f, 2.2f, o.z },
                                { o.x + 1.6f - shutter * 1.55f, 4.6f, o.z + 0.14f } },
                              { { o.x - 2.0f, ram - 0.8f, o.z + 0.35f }, { o.x + 2.0f, ram + 0.8f, o.z + 4.05f } } };
        for ( const Box &b : boxes )
        {
            if ( b.lo.x >= b.hi.x ) continue;
            float t = rayBox( from, dir, b.lo, b.hi );
            if ( t >= 0.0f && t < tBest ) tBest = t, kind = 4;
        }
    }
    if ( partsLive() )
        for ( int i = 0; i < (int)m_parts.size(); ++i )
        {
            if ( m_parts[i].m_hp <= 0.0f ) continue;
            float t = raySphere( from, dir, m_parts[i].m_pos, m_parts[i].m_radius );
            if ( t >= 0.0f && t < tBest ) tBest = t, kind = 5, index = i;
        }
    // A guard's balloon in the way: cut, and down it goes.
    {
        float t = tBest;
        int   b = balloonOnRay( from, dir, t );
        if ( b >= 0 ) tBest = t, kind = 7, index = b;
    }
    // A rack of cores in the way takes the slug.
    for ( int i = 0; i < (int)m_racks.size(); ++i )
    {
        if ( !m_racks[i].m_alive ) continue;
        float t = rayCylinder( from, dir, m_racks[i].m_pos, 0.5f, 2.3f );
        if ( t >= 0.0f && t < tBest ) tBest = t, kind = 6, index = i;
    }
    // So does a crate, a drum, a tank.
    {
        float t = tBest;
        int   b = breakableOnRay( from, dir, t );
        if ( b >= 0 ) tBest = t, kind = 8, index = b;
    }
    // Nothing gets into a dome.
    {
        float t = tBest;
        int   d = domeOnRay( from, dir, t );
        if ( d >= 0 ) tBest = t, kind = 9, index = d;
    }
    Vector3 at = Vector3Add( from, Vector3Scale( dir, tBest ) );
    float   damage = m_stats.m_damage * ( m_inWater ? 0.6f : 1.0f );
    bool    flesh = false;   // it drew blood: no clang of metal
    if ( kind == 0 )
    {
        // The first one hit and those the slug goes on through; an arc jumps on from the first.
        int count = std::min( (int)along.size(), 1 + m_stats.m_pierce );
        for ( int k = 0; k < count; ++k )
        {
            Vector3 p = Vector3Add( from, Vector3Scale( dir, along[k].first ) );
            dealHit( m_foes[along[k].second], damage * ( k == 0 ? 1.0f : 0.8f ), dir, p );
            sparks( p, Vector3Negate( dir ), m_bled ? 2 : 10, { 255, 200, 120, 255 }, 3.5f );
            flesh = flesh || m_bled;
            at = p;
        }
        std::set<int> struck = { index };
        Vector3       arc = Vector3Add( m_foes[index].m_pos, { 0.0f, 1.0f, 0.0f } );
        for ( int c = 0; c < m_stats.m_chain; ++c )
        {
            int   next = -1;
            float best = 7.0f;
            for ( int i = 0; i < (int)m_foes.size(); ++i )
            {
                const Foe &f = m_foes[i];
                if ( !f.m_alive || f.m_hidden || struck.count( i ) ) continue;
                float d = Vector3Distance( arc, f.m_pos );
                if ( d < best && los( arc, Vector3Add( f.m_pos, { 0.0f, 0.8f, 0.0f } ) ) ) best = d, next = i;
            }
            if ( next < 0 ) break;
            Vector3 to = Vector3Add( m_foes[next].m_pos, { 0.0f, 1.0f, 0.0f } );
            m_tracers.push_back( { arc, to, 0.12f } );
            sparks( to, { 0.0f, 1.0f, 0.0f }, 8, { 150, 200, 255, 255 }, 2.5f );
            dealHit( m_foes[next], damage * 0.7f, Vector3Normalize( Vector3Subtract( to, arc ) ), to );
            struck.insert( next );
            arc = to;
        }
    }
    if ( m_stats.m_splash > 0.0f && ( kind <= 0 || kind == 5 ) )
    {
        // A plasma ball bursts where it lands.
        explode( at, 0.5f );
        for ( Foe &f : m_foes )
        {
            if ( !f.m_alive || f.m_hidden ) continue;
            Vector3 d = Vector3Subtract( Vector3Add( f.m_pos, { 0.0f, foeHeight( f ), 0.0f } ), at );
            float   dist = Vector3Length( d );
            if ( dist > m_stats.m_splash + foeRadius( f ) ) continue;
            dealHit( f, damage * 0.5f * ( 1.0f - 0.5f * fminf( 1.0f, dist / m_stats.m_splash ) ),
                     dist > 1e-3f ? Vector3Scale( d, 1.0f / dist ) : dir, f.m_pos );
        }
    }
    if ( kind == 9 )
        hitDome( index, damage, at );
    else if ( kind == 8 )
        hitBreakable( index, damage, at, dir );
    else if ( kind == 7 )
        popBalloon( index );
    else if ( kind == 6 )
        breakRack( index );
    else if ( kind == 5 )
        hitPart( index, damage, at );
    else if ( kind == 1 || kind == 2 )
        hitTank( kind - 1, damage, at, Vector3Negate( dir ) );
    else if ( kind == 3 )
        hitCore( damage, at, Vector3Negate( dir ) );
    else if ( kind == 4 )
    {
        // The press's armour: grey sparks that bounce off, and a ring for "this does nothing".
        sparks( at, Vector3Negate( dir ), 6, { 150, 150, 150, 255 }, 2.0f );
        m_armourHint += 1.0f;
    }
    else if ( kind < 0 )
        sparks( at, normal, 9, { 200, 225, 255, 255 }, 3.0f );
    if ( m_heroKind == HeroE::IONE )
    {
        // The swarm, not a slug: it gathers where it cuts; a whirr now and then, a cold light, no kick.
        m_cloudAt = at;
        m_cloudT = 0.3f;
        if ( kind >= 0 ) sparks( at, Vector3Negate( dir ), 3, { 170, 235, 255, 255 }, 2.0f );
        if ( !first ) return;
        if ( ++m_swarmHits % 3 == 0 ) m_audio.play( SfxE::SWARM, at, m_camTarget, 0.45f );
        m_flashes.push_back( { at, { 3.0f, 9.0f, 12.0f }, 2.5f, 0.08f, 0.08f } );
        return;
    }
    m_tracers.push_back( { from, at, 0.08f } );
    if ( !first ) return;
    m_flashes.push_back( { muzzle, { 10.0f, 16.0f, 24.0f }, 5.0f, 0.06f, 0.06f } );
    m_flashes.push_back( { Vector3Add( at, Vector3Scale( dir, -0.3f ) ), { 6.0f, 9.0f, 14.0f }, 3.5f, 0.1f, 0.1f } );
    m_audio.play( SfxE::SHOT, muzzle, m_camTarget, 0.85f );
    if ( !flesh ) m_audio.play( SfxE::HIT, at, m_camTarget, 0.5f );

    // Recoil: on the ground a nudge, in the air a shove (heavy guns kick harder).
    float kick = ( m_ground ? 0.5f : 1.3f ) * Clamp( m_stats.m_heat / 7.5f, 0.6f, 2.5f );
    // A faster gun kicks less per shot (the push per second stays what the rifle's is), else it pins one to a wall.
    kick *= fminf( 1.0f, m_stats.m_interval * ( m_overcharge > 0.0f ? 0.5f : 1.0f ) / 0.16f );
    m_vel.x -= dir.x * kick;
    m_vel.z -= dir.z * kick;
    m_hero.recoil();
}

void Game::updateHero( float dt, const GameInput &in )
{
    if ( m_finished || m_scene >= 2 )
    {
        // Over, or shot down in the last scene.
        m_vel = { 0, 0, 0 };
        m_swing = -1;
        m_hero.m_swing = -1;
        m_hero.animate( dt, m_pos, { 0, 0 }, m_yaw, false, m_sceneDown, m_time );
        return;
    }
    if ( m_dead )
    {
        m_deadTimer += dt;
        m_vel.x *= 0.9f;
        m_vel.z *= 0.9f;
        m_swing = -1;
        m_hero.m_swing = -1;
        m_hero.animate( dt, m_pos, { 0, 0 }, m_yaw, false, fminf( 1.0f, m_deadTimer / 0.5f ), m_time );
        if ( m_deadTimer > 2.4f && !m_fallen )
        {
            // Back at the last capsule.
            m_dead = false;
            m_hp = hpMax();
            m_shield = m_stats.m_shield;
            m_heat = 0.0f;
            m_overheat = false;
            m_pos = m_respawn;
            closeCrust( m_pos, 3.2f );
            m_vel = { 0, 0, 0 };
            m_invuln = 1.5f;
            m_path.clear();   // the autopilot's way from where it fell no longer starts here
            m_planTimer = 0.0f;
            if ( m_fired.count( "act3done" ) ) m_markT = 1.6f;   // now one knows who prints the bodies
            for ( int i = 0; i < 30; ++i )
                m_particles.push_back(
                    { Vector3Add( m_pos, { ( rnd() - 0.5f ) * 0.8f, rnd() * 2.0f, ( rnd() - 0.5f ) * 0.8f } ),
                      { 0, 0.6f, 0 },
                      1.0f,
                      1.0f,
                      0.02f,
                      { 120, 255, 160, 255 },
                      3 } );
            m_audio.play( SfxE::CAPSULE, m_pos, m_camTarget, 0.8f );
        }
        return;
    }

    Vector2 move = m_liftGoing || m_scene > 1 ? Vector2{ 0.0f, 0.0f } : in.m_move;
    if ( Vector2Length( move ) > 1.0f ) move = Vector2Normalize( move );
    // Dorra slows while she swings or holds the shield up.
    float pace = 1.0f;
    if ( m_heroKind == HeroE::DORRA ) pace = ( m_swing >= 0 ? 0.4f : 1.0f ) * ( 1.0f - 0.45f * m_block );
    if ( m_heroKind == HeroE::IONE ) pace = 1.0f - 0.35f * m_block;
    Vector2 want = Vector2Scale( move, runSpeed() * pace );
    Vector2 v = { m_vel.x, m_vel.z };
    Vector2 dv = Vector2Subtract( want, v );
    // A dodge of the ship pulls the floor from under the feet: less grip, and the push itself.
    float grip = 1.0f - 0.75f * fminf( 1.0f, m_thrustAmt / ThrustPeak );
    float step = ( m_ground ? GroundAccel * grip : AirAccel ) * dt;
    if ( Vector2Length( dv ) > step ) dv = Vector2Scale( Vector2Normalize( dv ), step );
    m_vel.x += dv.x + thrust().x * dt;
    m_vel.z += dv.y + thrust().z * dt;
    if ( in.m_jump && m_ground && m_swing < 0 && m_scene == 0 )
    {
        m_vel.y = m_heroKind == HeroE::DORRA ? DorraJump : JumpSpeed;
        m_ground = false;
        m_audio.play( SfxE::JUMP, m_pos, m_camTarget, 0.6f );
        if ( m_autoplay )
            TraceLog( LOG_WARNING, "JUMP at %.1f,%.1f v=%.1f,%.1f t=%.1f", m_pos.x, m_pos.z, m_vel.x, m_vel.z, m_time );
    }
    if ( m_heroKind == HeroE::DORRA )
        updateMelee( dt, in, move );
    else
    {
        updateGunner( dt, in, move );
        if ( m_heroKind == HeroE::IONE ) updateIone( dt, in );
        if ( m_heroKind == HeroE::UNZU ) updateUnzu( dt, in );
    }

    // A roll or a charge carries the hero (stopping short of a shaft); the charge strikes what it runs through.
    if ( m_dash > 0.0f )
    {
        m_dash -= dt;
        float speed = m_dashKind == 1 ? 17.0f : 13.0f;
        if ( groundAt( Vector3Add( m_pos, Vector3Scale( m_dashDir, 0.9f ) ) ) < -100.0f ) m_dash = 0.0f;
        m_vel.x = m_dashDir.x * speed * ( m_dash > 0.0f ? 1.0f : 0.3f );
        m_vel.z = m_dashDir.z * speed * ( m_dash > 0.0f ? 1.0f : 0.3f );
        if ( m_dashKind == 1 )
            for ( int i = 0; i < (int)m_foes.size(); ++i )
            {
                Foe &f = m_foes[i];
                if ( !f.m_alive || f.m_hidden || m_dashHit.count( i ) || Vector3Distance( f.m_pos, m_pos ) > 1.8f )
                    continue;
                m_dashHit.insert( i );
                dealHit( f, m_dashDamage, m_dashDir, f.m_pos );
                f.m_vel = Vector3Add( f.m_vel, { m_dashDir.x * 6.0f, 2.5f, m_dashDir.z * 6.0f } );
                f.m_ground = false;
                f.m_stun = fmaxf( f.m_stun, 0.6f );
                m_audio.play( SfxE::SMASH, f.m_pos, m_camTarget, 0.8f );
            }
        if ( rnd() < dt * 40.0f )
            m_particles.push_back( { Vector3Add( m_pos, { 0.0f, 0.2f, 0.0f } ),
                                     { -m_dashDir.x, 0.4f, -m_dashDir.z },
                                     0.5f,
                                     0.5f,
                                     0.2f,
                                     { 180, 165, 150, 30 },
                                     5 } );
    }
    // Health that comes back by itself (gear, Nanoheilung).
    if ( stat( StatE::REGEN ) > 0.0f ) m_hp = fminf( hpMax(), m_hp + stat( StatE::REGEN ) * dt );

    if ( in.m_swap ) swapWeapon();
    if ( in.m_stim && m_stims > 0 && m_hp < hpMax() )
    {
        m_hp = fminf( hpMax(), m_hp + StimHeal * ( 1.0f + stat( StatE::STIMS ) / 100.0f ) * m_stimScale );
        --m_stims;
        journal::count( "stims" );
        ++m_logUses["stims"];
        m_audio.play( SfxE::STIM, m_pos, m_camTarget, 0.8f );
        for ( int i = 0; i < 16; ++i )
            m_particles.push_back(
                { Vector3Add( m_pos, { ( rnd() - 0.5f ) * 0.6f, 0.5f + rnd() * 1.2f, ( rnd() - 0.5f ) * 0.6f } ),
                  { 0, 0.8f, 0 },
                  0.8f,
                  0.8f,
                  0.015f,
                  { 120, 255, 140, 255 },
                  3 } );
    }
    moveHero( dt );
}

void Game::updateGunner( float dt, const GameInput &in, Vector2 move )
{
    // Aim: the mouse for a while after it moved (the autopilot names a direction), else where Corvin runs, or where he
    // faces while strafing; the rifle finds the targets.
    Vector3 chest = Vector3Add( m_pos, { 0.0f, 1.25f, 0.0f } );
    bool    manual = false;
    if ( in.m_mouseAim )
    {
        Ray   ray = GetScreenToWorldRay( in.m_mouse, m_cam );
        float plane = chest.y;
        if ( fabsf( ray.direction.y ) > 1e-3f )
        {
            float   t = ( plane - ray.position.y ) / ray.direction.y;
            Vector3 p = Vector3Add( ray.position, Vector3Scale( ray.direction, t ) );
            if ( t > 0.0f && Vector3Distance( p, chest ) > 0.4f )
            {
                m_aimYaw = atan2f( p.x - chest.x, p.z - chest.z );
                m_aimTimer = 2.0f;
            }
        }
    }
    if ( Vector2Length( in.m_stick ) > 0.3f )
    {
        m_aimYaw = atan2f( in.m_stick.x, in.m_stick.y );
        m_aimTimer = 2.0f;
    }
    if ( m_aimTimer > 0.0f )
    {
        m_aimTimer -= dt;
        manual = true;
    }
    else if ( in.m_strafe )
        m_aimYaw = m_yaw;   // holding the facing: Corvin backs off or sidesteps while he shoots
    else if ( Vector2Length( move ) > 0.2f )
        m_aimYaw = atan2f( move.x, move.y );
    Vector3 aimDir = { sinf( m_aimYaw ), 0.0f, cosf( m_aimYaw ) };
    m_target = findTarget( chest, aimDir, manual ? AssistCone : AutoCone );
    m_firing = in.m_fire && ( m_heroKind != HeroE::IONE || m_block < 0.5f );   // the screen holds the swarm
    float faceYaw = m_aimYaw;
    if ( m_firing && m_target.m_kind >= 0 )
    {
        Vector3 p = targetPoint( m_target );
        faceYaw = atan2f( p.x - m_pos.x, p.z - m_pos.z );
    }
    else if ( !manual && !m_firing && !in.m_strafe && Vector2Length( move ) > 0.2f )
        faceYaw = atan2f( move.x, move.y );
    float turn = ( m_firing || manual ? 16.0f : 11.0f ) * dt;
    m_yaw += Clamp( angleTo( m_yaw, faceYaw ), -turn, turn );
    m_aimDir = aimDir;

    m_fireTimer -= dt;
    if ( m_firing && !m_overheat && m_fireTimer <= 0.0f )
    {
        shoot();
        // Overcharged: twice as fast, and no heat.
        m_fireTimer = m_stats.m_interval * ( m_overcharge > 0.0f ? 0.5f : 1.0f );
        m_heat += m_overcharge > 0.0f ? 0.0f : m_stats.m_heat;
        m_coolDelay = 0.3f;
        if ( m_heat >= 100.0f )
        {
            m_heat = 100.0f;
            m_overheat = true;
            fire( "overheat" );
            overheated();
            m_audio.play( SfxE::OVERHEAT, m_pos, m_camTarget, 0.8f );
        }
    }
    if ( m_coolDelay > 0.0f )
        m_coolDelay -= dt;
    else
        m_heat = fmaxf( 0.0f, m_heat - ( m_overheat ? 55.0f : 45.0f ) * dt );
    if ( m_overheat && m_heat < 25.0f ) m_overheat = false;
}

void Game::moveHero( float dt )
{
    // Move, collide, land.
    bool wasAir = !m_ground;
    m_vel.y -= m_level.m_gravity * dt * ( m_inWater ? 0.3f : 1.0f );   // water carries
    // In open space the deck's edge holds (magnetic boots): walking or thrown, the hero stops at it; a jump carries.
    if ( m_level.m_space && m_ground )
    {
        auto  over = [&]( float x, float z ) { return groundAt( { x, m_pos.y, z } ) < -100.0f; };
        float nx = m_pos.x + m_vel.x * dt, nz = m_pos.z + m_vel.z * dt;
        if ( fabsf( m_vel.x ) > 1e-3f && over( nx + ( m_vel.x > 0.0f ? HeroRadius : -HeroRadius ), m_pos.z ) )
            m_vel.x = 0.0f;
        if ( fabsf( m_vel.z ) > 1e-3f && over( m_pos.x, nz + ( m_vel.z > 0.0f ? HeroRadius : -HeroRadius ) ) )
            m_vel.z = 0.0f;
    }
    m_pos = Vector3Add( m_pos, Vector3Scale( m_vel, dt ) );
    m_level.collide( m_pos, HeroRadius, StepUp );
    blockHero( m_pos );
    float floor = groundAt( m_pos );
    if ( m_pos.y <= floor && m_vel.y <= 0.0f && floor > -100.0f )
    {
        if ( wasAir && m_vel.y < -1.5f ) m_audio.play( SfxE::LAND, m_pos, m_camTarget, 0.6f );
        m_pos.y = floor;
        m_vel.y = 0.0f;
        m_ground = true;
    }
    else if ( m_pos.y > floor + 0.08f )
        m_ground = false;
    if ( m_pos.y < -10.0f && !m_liftGoing )
    {
        m_hp = 0.0f;
        m_dead = true;
        m_deadTimer = 1.0f;
        ++m_deaths;
        if ( !m_autoplay ) journal::count( "deaths" );
        logDeath();
        m_stings.push_back( "death" );
        if ( m_progress.m_flags.count( "hardcore" ) && !m_partnerTurn ) fall();
        if ( m_autoplay ) TraceLog( LOG_WARNING, "DEATH: fall at %.1f,%.1f t=%.0f", m_pos.x, m_pos.z, m_time );
        // The autopilot fell soon after a jump: no more jumps from where it took off.
        if ( m_autoplay && m_jumpFrom >= 0 && m_time - m_jumpTime < 8.0f ) m_noJump.insert( m_jumpFrom );
    }
    m_invuln -= dt;
    m_hurtFlash = fmaxf( 0.0f, m_hurtFlash - dt * 2.5f );
    // On the easiest level health comes back slowly once nothing has hit for a while.
    m_sinceHurt += dt;
    if ( m_difficulty == DifficultyE::EASY && m_sinceHurt > 4.0f ) m_hp = fminf( hpMax(), m_hp + 2.5f * dt );

    // The lift: once the press is dead, standing on it a moment takes it down; the level ends below.
    bool onLift = m_liftMax.x > m_liftMin.x && m_pos.x > m_liftMin.x && m_pos.x < m_liftMax.x &&
                  m_pos.z > m_liftMin.z && m_pos.z < m_liftMax.z && m_ground;
    if ( liftOpen() && onLift && !m_liftGoing )
    {
        m_liftWait += dt;
        if ( m_liftWait > 0.8f )
        {
            m_liftGoing = true;
            m_audio.play( SfxE::KLAXON, m_lift, m_camTarget, 0.6f );
        }
    }
    else if ( !onLift )
        m_liftWait = 0.0f;
    if ( m_liftGoing )
    {
        m_liftY -= dt * fminf( 2.2f, 0.4f + m_liftY * -0.4f + 0.6f );
        if ( onLift || m_pos.y > m_liftY - 0.5f )
        {
            m_pos.y = m_liftY;
            m_vel = { 0, 0, 0 };
            m_ground = true;
        }
        if ( m_liftY < -11.0f ) m_finished = true;
    }

    // Capsules, pickups, triggers, the exit.
    for ( Capsule &c : m_capsules )
        if ( !c.m_active && Vector3Distance( c.m_pos, m_pos ) < 6.0f &&
             los( Vector3Add( m_pos, { 0, 1.2f, 0 } ), Vector3Add( c.m_pos, { 0, 1.2f, 0 } ) ) )
        {
            bool front = groundAt( c.m_front ) > -100.0f && groundAt( c.m_front ) < 100.0f;
            if ( !front && !m_ground ) continue;
            for ( Capsule &o : m_capsules ) o.m_active = false;
            c.m_active = true;
            // One wakes before the capsule; where that is open space (a capsule by a deck's edge), beside the hero (who
            // stands: a capsule woken in a leap over a shaft would put the next life over it).
            m_respawn = front ? c.m_front : m_pos;
            fire( "capsule" );
            if ( !m_tale && !m_level.m_peaceful )
            {
                // The game is saved here: who comes back, comes back to this capsule.
                m_checkpoint = true;
                m_toast = tr( "hud.saved" );
                m_toastColor = { 140, 255, 170, 255 };
                m_toastTimer = 2.0f;
            }
            m_audio.play( SfxE::CAPSULE, c.m_pos, m_camTarget, 0.9f );
        }
    for ( Pickup &p : m_pickups )
    {
        if ( !p.m_alive ) continue;
        Vector3 d = Vector3Subtract( Vector3Add( m_pos, { 0, 0.6f, 0 } ), p.m_pos );
        float   dist = Vector3Length( d );
        if ( dist < 2.6f && ( p.m_kind != 1 || m_stims < maxStims() ) &&
             ( p.m_kind != 2 || m_oxygen < m_oxygenMax - 5.0f ) )
            p.m_pos = Vector3Add( p.m_pos, Vector3Scale( d, fminf( 1.0f, dt * 6.0f ) ) );
        // A stim only while there is room for it: with the belt full it stays on the floor (walking over it took it,
        // and heroes carried 30 to 90 of them by the last act).
        if ( dist < 0.8f && ( p.m_kind != 1 || m_stims < maxStims() ) )
        {
            p.m_alive = false;
            if ( p.m_kind == 0 )
                m_scrap += (int)roundf( p.m_amount * ( 1.0f + stat( StatE::FIND ) / 100.0f ) * m_scrapScale );
            else if ( p.m_kind == 2 )
                m_oxygen = fminf( m_oxygenMax, m_oxygen + p.m_amount );
            else if ( p.m_kind == 3 )
                ++m_cells, fire( "cell" );
            else
                ++m_stims;
            m_audio.play( SfxE::PICKUP, m_pos, m_camTarget, 0.7f );
        }
    }
    int r, c;
    m_level.cellOf( m_pos, r, c );
    char trig = m_level.cell( r, c ).m_trigger;
    // z is the level's last scene: it waits for the gate's event.
    if ( trig == 'z' && !m_fired.count( m_level.m_gate ) ) trig = 0;
    if ( trig ) fire( std::string( 1, trig ) );

    m_hero.m_swing = m_swing;
    m_hero.m_swingT = m_swingT;
    m_hero.m_block = m_block;
    m_hero.m_hit = m_hurtFlash;
    m_knockT = fmaxf( 0.0f, m_knockT - dt * 2.2f );
    m_hero.m_knock = m_knockT;
    m_hero.m_roll = m_dash > 0.0f && m_dashKind == 0 ? 1.0f - m_dash / fmaxf( m_dashLen, 0.05f ) : 0.0f;
    // The weapon is up while there is someone to fight and a moment longer; else at ease, and the eyes go about. In a
    // place without a fight they rest on whoever is near.
    if ( m_level.m_peaceful )
        m_alertT = 0.0f;
    else if ( m_firing || m_aimTimer > 0.0f || m_swing >= 0 || m_block > 0.01f || m_target.m_kind >= 0 )
        m_alertT = 2.5f;
    else
        m_alertT = fmaxf( 0.0f, m_alertT - dt );
    m_hero.m_alert = m_alertT > 0.0f ? 1.0f : 0.0f;
    m_hero.m_lookAt = 10.0f;
    Vector3 seen = m_pos;
    if ( !m_level.m_peaceful && m_target.m_kind >= 0 )
        seen = targetPoint( m_target );
    else if ( m_level.m_peaceful )
    {
        float near = 3.6f;
        for ( const NpcState &n : m_npcs )
            if ( !n.m_hidden && Vector3Distance( n.m_pos, m_pos ) < near )
                near = Vector3Distance( n.m_pos, m_pos ), seen = n.m_pos;
    }
    if ( hypotf( seen.x - m_pos.x, seen.z - m_pos.z ) > 0.3f )
        m_hero.m_lookAt = angleTo( m_yaw, atan2f( seen.x - m_pos.x, seen.z - m_pos.z ) );
    m_hero.animate( dt, m_pos, { m_vel.x, m_vel.z }, m_yaw, !m_ground, 0.0f, m_time );
}

void Game::flow( int r, int c )
{
    int rows = m_level.rows(), cols = m_level.cols();
    m_flowDist.assign( (size_t)rows * cols, -1 );
    if ( !m_level.walkable( r, c ) ) return;
    std::deque<int> q;
    m_flowDist[(size_t)r * cols + c] = 0;
    q.push_back( r * cols + c );
    const int DR[4] = { -1, 0, 1, 0 }, DC[4] = { 0, 1, 0, -1 };
    while ( !q.empty() )
    {
        int cur = q.front();
        q.pop_front();
        int   cr = cur / cols, cc = cur % cols;
        float h = m_level.centre( cr, cc ).y;
        for ( int d = 0; d < 4; ++d )
        {
            int nr = cr + DR[d], nc = cc + DC[d];
            if ( !m_level.walkable( nr, nc ) || m_blocked.count( nr * cols + nc ) ) continue;
            if ( fabsf( m_level.centre( nr, nc ).y - h ) > 1.1f ) continue;
            int n = nr * cols + nc;
            if ( m_flowDist[n] >= 0 ) continue;
            m_flowDist[n] = m_flowDist[cur] + 1;
            q.push_back( n );
        }
    }
}

Vector3 Game::flowDir( Vector3 from ) const
{
    int r, c;
    m_level.cellOf( from, r, c );
    int cols = m_level.cols();
    if ( m_flowDist.empty() || r < 0 || c < 0 || r >= m_level.rows() || c >= cols ) return { 0, 0, 0 };
    int here = m_flowDist[(size_t)r * cols + c];
    if ( here < 0 ) return { 0, 0, 0 };
    int bestR = r, bestC = c, best = here;
    for ( int dr = -1; dr <= 1; ++dr )
        for ( int dc = -1; dc <= 1; ++dc )
        {
            int nr = r + dr, nc = c + dc;
            if ( nr < 0 || nc < 0 || nr >= m_level.rows() || nc >= cols ) continue;
            int d = m_flowDist[(size_t)nr * cols + nc];
            if ( d < 0 || d >= best ) continue;
            if ( dr && dc && ( m_flowDist[(size_t)r * cols + nc] < 0 || m_flowDist[(size_t)nr * cols + c] < 0 ) )
                continue;
            best = d, bestR = nr, bestC = nc;
        }
    if ( best == here ) return { 0, 0, 0 };
    Vector3 to = m_level.centre( bestR, bestC );
    Vector3 d = { to.x - from.x, 0.0f, to.z - from.z };
    return Vector3Normalize( d );
}

void Game::updateFoes( float dt )
{
    int hr, hc;
    m_level.cellOf( m_pos, hr, hc );
    m_flowTimer -= dt;
    if ( hr != m_flowR || hc != m_flowC || m_flowTimer <= 0.0f )
    {
        flow( hr, hc );
        m_flowR = hr, m_flowC = hc;
        m_flowTimer = 1.0f;
    }
    float g = m_level.m_gravity;
    for ( Foe &f : m_foes )
    {
        if ( f.m_hidden ) continue;
        if ( !f.m_alive )
        {
            if ( human( f ) ) updateBody( f, dt );
            continue;
        }
        // Co-op: one that goes for the partner sees the partner as the hero (its state swapped in until the next).
        bool mate = foeOnPartner( f, dt );
        if ( mate ) swapPartner();
        Finally swapBack(
            [&]()
            {
                if ( mate ) swapPartner();
            } );
        Vector3 chest = Vector3Add( m_pos, { 0.0f, 1.2f, 0.0f } );
        // Burning eats away at it; stunned, it stands.
        if ( f.m_burnTime > 0.0f )
        {
            f.m_burnTime -= dt;
            f.m_hp -= f.m_burn * dt * fmaxf( 0.0f, 1.0f - resist( f, DamageE::HEAT ) / 100.0f );
            if ( rnd() < dt * 14.0f )
                m_particles.push_back(
                    { Vector3Add( f.m_pos, { ( rnd() - 0.5f ) * 0.5f, 0.3f + rnd(), ( rnd() - 0.5f ) * 0.5f } ),
                      { 0.0f, 1.2f, 0.0f },
                      0.6f,
                      0.6f,
                      0.02f,
                      { 255, 140, 50, 255 },
                      3 } );
            if ( f.m_hp <= 0.0f )
            {
                killFoe( f, true );
                continue;
            }
            cry( f, false );
        }
        if ( resist( f, DamageE::SHOCK ) >= 100 && f.m_kind != FoeE::TAXATOR && f.m_stun > 0.0f && f.m_stun < 1.25f )
            f.m_stun = 0.0f;   // nothing shocks it still
        bool stunned = f.m_stun > 0.0f;
        if ( stunned ) f.m_stun -= dt;
        bool    welder = f.m_kind == FoeE::WELDER;
        bool    man = human( f );
        Vector3 eye = Vector3Add( f.m_pos, { 0.0f, welder ? 0.9f : ( man ? 1.55f : 0.5f ), 0.0f } );
        Vector3 to = Vector3Subtract( m_pos, f.m_pos );
        float   dist = sqrtf( to.x * to.x + to.z * to.z );
        Vector3 dir = dist > 1e-3f ? Vector3{ to.x / dist, 0.0f, to.z / dist } : Vector3{ 0, 0, 1 };
        f.m_losTimer -= dt;
        if ( f.m_losTimer <= 0.0f && dist < 26.0f )
        {
            f.m_los = los( eye, chest );
            f.m_losTimer = 0.2f + rnd() * 0.1f;
        }
        if ( !f.m_awake && !m_dead && ( ( dist < sightRange() && f.m_los ) || dist < 4.0f ) )
        {
            f.m_awake = true;
            if ( f.m_elite == 1 ) fire( "champion" );
            beast( f, BeastE::WAKE );
            for ( Foe &o : m_foes )
                if ( o.m_alive && !o.m_hidden && Vector3Distance( o.m_pos, f.m_pos ) < 7.0f ) o.m_awake = true;
        }

        Vector3 want = { 0, 0, 0 };
        float   faceYaw = f.m_yaw;
        bool    chase = f.m_awake && !m_dead && !m_finished && m_scene == 0 && !stunned;
        bool    drone = f.m_kind == FoeE::DRONE || ( f.m_kind == FoeE::GUNNER && f.m_variant == 4 && f.m_stage == 0 );
        if ( f.m_hacked > 0.0f )
        {
            // Taken over by Ione's swarm: it goes for its own instead (updateHacked fires for it).
            chase = false;
            want = hackedWant( f, faceYaw );
        }
        f.m_timer -= dt;
        // A champion hits harder (berserk harder still); a swift one is quicker at everything; a leader's escort
        // hits harder while the leader stands.
        m_hitScale = f.m_elite ? ( hasGift( f, 3 ) ? 1.6f : 1.25f ) : 1.0f;
        if ( f.m_leader >= 0 && f.m_leader < (int)m_foes.size() && m_foes[f.m_leader].m_alive &&
             m_foes[f.m_leader].m_elite == 3 )
            m_hitScale *= 1.25f;
        if ( hasGift( f, 0 ) ) f.m_timer -= dt * 0.4f, f.m_spit -= dt * 0.4f;
        m_actor = (int)( &f - m_foes.data() );
        if ( !f.m_hidden && f.m_hacked <= 0.0f && !m_dead && m_scene == 0 ) updateGifts( f, m_actor, dt, dist, dir );
        if ( chase && f.m_kind == FoeE::TAXATOR && !m_fired.count( "bossstart" ) ) fire( "bossstart" );
        if ( chase )
        {
            Vector3 path = ( f.m_los && dist < 9.0f ) ? dir : flowDir( f.m_pos );
            if ( Vector3Length( path ) < 0.5f ) path = dir;
            tactics( f, dt, dir, dist, path );
            if ( newcomer( f ) )
                updateNew( f, dt, dir, dist, path, want, faceYaw );
            else if ( f.m_kind == FoeE::SHIELD )
                updateGuard( f, dt, dir, dist, path, want, faceYaw );
            else if ( f.m_kind == FoeE::HEAVY )
                updateHeavy( f, dt, dir, dist, path, want, faceYaw );
            else if ( f.m_kind == FoeE::TAXATOR )
                updateTaxator( f, dt, dir, dist, path, want, faceYaw );
            else if ( f.m_kind == FoeE::SHELL )
                updateShell( f, dt, dir, dist, path, want, faceYaw );
            else if ( f.m_kind == FoeE::GUNNER && f.m_variant == 1 )
                updateShocker( f, dt, dir, dist, path, want, faceYaw );
            else if ( f.m_kind == FoeE::CREATURE )
                updateCreature( f, dt, dir, dist, path, want, faceYaw );
            else if ( updateVariant( f, dt, dir, dist, path, want, faceYaw ) )
            {
            }
            else if ( man )
                updateBoarder( f, dt, dir, dist, path, want, faceYaw );
            else if ( f.m_kind == FoeE::SAW || f.m_kind == FoeE::BOMBER || drone )
                updateCritter( f, dt, dir, dist, path, want, faceYaw );
            else if ( !welder )
            {
                switch ( f.m_state )
                {
                case FoeStateE::CHASE:
                    want = Vector3Scale( path, 3.4f );
                    faceYaw = atan2f( path.x, path.z );
                    if ( dist < 3.8f && f.m_los && f.m_ground && fabsf( m_pos.y - f.m_pos.y ) < 1.5f &&
                         !gapBetween( f.m_pos, m_pos ) )
                    {
                        f.m_state = FoeStateE::WINDUP;
                        f.m_timer = 0.35f;
                    }
                    break;
                case FoeStateE::WINDUP:
                    faceYaw = atan2f( dir.x, dir.z );
                    f.m_crouch = fminf( 1.0f, f.m_crouch + dt * 4.0f );
                    if ( f.m_timer <= 0.0f )
                    {
                        f.m_state = FoeStateE::LEAP;
                        f.m_vel = { dir.x * 6.5f, 2.4f, dir.z * 6.5f };
                        f.m_ground = false;
                        f.m_timer = 3.0f;
                        m_audio.play( SfxE::LEAP, f.m_pos, m_camTarget, 0.7f );
                    }
                    break;
                case FoeStateE::LEAP:
                    faceYaw = atan2f( f.m_vel.x, f.m_vel.z );
                    if ( Vector3Distance( Vector3Add( f.m_pos, { 0, 0.4f, 0 } ), chest ) < 1.05f )
                    {
                        hurtHero( 10.0f, { dir.x * 2.5f, 1.0f, dir.z * 2.5f }, f.m_pos );
                        f.m_vel = { -dir.x * 2.0f, 1.0f, -dir.z * 2.0f };
                    }
                    if ( f.m_ground )
                    {
                        f.m_state = FoeStateE::RECOVER;
                        f.m_timer = 0.55f;
                    }
                    break;
                case FoeStateE::RECOVER:
                default:
                    f.m_crouch = fmaxf( 0.0f, f.m_crouch - dt * 3.0f );
                    if ( f.m_timer <= 0.0f ) f.m_state = FoeStateE::CHASE;
                    break;
                }
                if ( f.m_state != FoeStateE::WINDUP ) f.m_crouch = fmaxf( 0.0f, f.m_crouch - dt * 3.0f );
            }
            else
            {
                // The welder keeps its distance, circles, and spits molten metal in arcs.
                faceYaw = atan2f( dir.x, dir.z );
                if ( f.m_state == FoeStateE::WINDUP )
                {
                    f.m_torch = fminf( 1.0f, f.m_torch + dt * 2.0f );
                    f.m_crouch = fminf( 0.6f, f.m_crouch + dt * 2.0f );
                    if ( f.m_timer <= 0.0f )
                    {
                        Vector3 nozzle = Vector3Add( f.m_pos, { dir.x * 1.4f, 0.75f, dir.z * 1.4f } );
                        for ( int i = 0; i < 3; ++i )
                        {
                            Vector3 aim = Vector3Add( m_pos, { m_vel.x * 0.6f + ( rnd() - 0.5f ) * 1.5f, 1.0f,
                                                               m_vel.z * 0.6f + ( rnd() - 0.5f ) * 1.5f } );
                            Vector3 d = Vector3Subtract( aim, nozzle );
                            float   flat = sqrtf( d.x * d.x + d.z * d.z );
                            float   t = fmaxf( 0.6f, flat / 9.0f );
                            Vector3 vel = { d.x / t, ( d.y + 0.5f * g * t * t ) / t, d.z / t };
                            m_blobs.push_back( { nozzle, vel, 4.0f } );
                        }
                        m_audio.play( SfxE::SPIT, nozzle, m_camTarget, 0.8f );
                        f.m_state = FoeStateE::RECOVER;
                        f.m_timer = 0.6f;
                        f.m_spit = 2.4f + rnd();
                    }
                }
                else
                {
                    f.m_torch = fmaxf( 0.0f, f.m_torch - dt * 1.5f );
                    f.m_crouch = fmaxf( 0.0f, f.m_crouch - dt * 2.0f );
                    if ( f.m_state == FoeStateE::RECOVER && f.m_timer <= 0.0f ) f.m_state = FoeStateE::CHASE;
                    if ( !f.m_los || dist > 9.0f )
                        want = Vector3Scale( path, 1.7f );
                    else if ( dist < 5.0f )
                        want = Vector3Scale( dir, -1.6f );
                    else
                    {
                        float side = ( f.m_id % 2 ) ? 1.0f : -1.0f;
                        want = { -dir.z * side * 1.2f, 0.0f, dir.x * side * 1.2f };
                    }
                    f.m_spit -= dt;
                    if ( f.m_spit <= 0.0f && f.m_los && dist < 15.0f && f.m_state == FoeStateE::CHASE )
                    {
                        f.m_state = FoeStateE::WINDUP;
                        f.m_timer = 0.6f;
                    }
                }
            }
        }
        if ( !f.m_alive ) continue;   // a bomber went off
        if ( chase ) tacticsAfter( f, dir, want, faceYaw );
        // A boss keeps to its hall: led too far away, it walks back.
        float leash = f.m_kind == FoeE::SHELL ? 30.0f : 16.0f;   // Mother's bodies keep to their whole hall
        if ( ( f.m_kind == FoeE::TAXATOR || f.m_elite == 2 ) && Vector3Distance( f.m_pos, f.m_home ) > leash &&
             Vector3Distance( m_pos, f.m_home ) > leash - 2.0f )
        {
            Vector3 back = Vector3Subtract( f.m_home, f.m_pos );
            back.y = 0.0f;
            want = Vector3Scale( Vector3Normalize( back ), 2.4f );
            faceYaw = atan2f( back.x, back.z );
            f.m_state = FoeStateE::CHASE;
        }
        if ( hasGift( f, 0 ) || hasGift( f, 3 ) ) want = Vector3Scale( want, hasGift( f, 0 ) ? 1.45f : 1.15f );
        if ( !m_waters.empty() && f.m_kind != FoeE::DRONE && waterAt( Vector3Add( f.m_pos, { 0, 0.8f, 0 } ) ) >= 0 )
            want = Vector3Scale( want, 0.6f );
        if ( drone )
        {
            // A drone flies: no edges, no gravity, it eases towards what it wants (up and down too).
            f.m_vel = Vector3Lerp( f.m_vel, want, fminf( 1.0f, dt * 3.0f ) );
            f.m_pos = Vector3Add( f.m_pos, Vector3Scale( f.m_vel, dt ) );
            m_level.collide( f.m_pos, 0.45f, 3.0f );
            f.m_ground = true;
            f.m_yaw += Clamp( angleTo( f.m_yaw, faceYaw ), -6.0f * dt, 6.0f * dt );
            f.m_flash = fmaxf( 0.0f, f.m_flash - dt * 5.0f );
            f.m_knock = fmaxf( 0.0f, f.m_knock - dt * 2.2f );
            continue;
        }
        // Nobody walks off an edge: at a shaft the wish to go on stops, or slides along it (a hit or a fall from a
        // leap still carries them over).
        if ( f.m_ground && Vector3Length( want ) > 0.1f )
        {
            float speed = sqrtf( f.m_vel.x * f.m_vel.x + f.m_vel.z * f.m_vel.z );
            float look = foeRadius( f ) + 0.35f + speed * 0.25f;
            auto  edge = [&]( Vector3 w )
            {
                float len = Vector3Length( w );
                return len > 0.05f && groundAt( Vector3Add( f.m_pos, Vector3Scale( w, look / len ) ) ) < -100.0f;
            };
            if ( edge( want ) )
            {
                Vector3 alongX = { want.x, 0.0f, 0.0f }, alongZ = { 0.0f, 0.0f, want.z };
                want = !edge( alongX ) ? alongX : ( !edge( alongZ ) ? alongZ : Vector3{ 0.0f, 0.0f, 0.0f } );
                if ( Vector3Length( want ) < 0.1f ) f.m_vel.x = f.m_vel.z = 0.0f;
            }
        }
        // Physics: walk on the ground, fly in a leap or when hit; the ship's dodges push everyone.
        if ( f.m_ground )
        {
            Vector3 dv = { want.x - f.m_vel.x, 0.0f, want.z - f.m_vel.z };
            float   len = sqrtf( dv.x * dv.x + dv.z * dv.z );
            float   step = 14.0f * dt * ( 1.0f - 0.75f * fminf( 1.0f, m_thrustAmt / ThrustPeak ) );
            if ( len > step ) dv = Vector3Scale( dv, step / len );
            f.m_vel.x += dv.x;
            f.m_vel.z += dv.z;
        }
        f.m_vel = Vector3Add( f.m_vel, Vector3Scale( thrust(), dt ) );
        f.m_vel.y -= g * dt;
        f.m_pos = Vector3Add( f.m_pos, Vector3Scale( f.m_vel, dt ) );
        m_level.collide( f.m_pos, welder ? 0.7f : fminf( 0.9f, foeRadius( f ) ),
                         welder ? 0.6f : ( man ? StepUp : 1.1f ) );
        for ( const Person &q : m_people )
        {
            pushOutCircle( f.m_pos, 0.4f, q.m_pos.x, q.m_pos.z, 0.45f );
            if ( q.m_crate ) pushOutCircle( f.m_pos, 0.4f, q.m_cratePos.x, q.m_cratePos.z, 0.32f );
        }
        for ( const Cargo &q : m_cargo ) pushOutCircle( f.m_pos, 0.4f, q.m_pos.x, q.m_pos.z, 0.55f );
        if ( m_doorHalf > 0.0f && m_doorOpen < 0.8f && fabsf( f.m_pos.x - m_door.x ) < m_doorHalf + 0.5f &&
             fabsf( f.m_pos.z - m_door.z ) < 1.2f )
        {
            // The shut gate: thick enough that no blow carries anyone through it.
            pushOutRect( f.m_pos, 0.4f, m_door.x - m_doorHalf - 0.5f, m_door.x + m_doorHalf + 0.5f, m_door.z - 0.6f,
                         m_door.z + 0.6f );
            f.m_vel.z = 0.0f;
        }
        // Never left inside rock or a shut door (a hard blow, a fall): back to where it last stood.
        {
            int sr, sc;
            m_level.cellOf( f.m_pos, sr, sc );
            const Cell &k = m_level.cell( sr, sc );
            if ( k.m_kind == CellE::ROCK || ( k.m_kind == CellE::DOOR && !k.m_open ) )
            {
                f.m_pos.x = f.m_safe.x, f.m_pos.z = f.m_safe.z;
                f.m_vel.x = f.m_vel.z = 0.0f;
            }
            else
                f.m_safe = f.m_pos;
        }
        if ( man )
        {
            FigurePose p;
            p.m_vel = { f.m_vel.x, f.m_vel.z };
            p.m_yaw = f.m_yaw;
            p.m_phase = f.m_phase;
            p.m_lead = f.m_lead;
            p.m_back = f.m_back;
            p.m_air = !f.m_ground;
            // On its watch it stands at ease and looks about; awake the weapon is up and the eyes on whom it hunts.
            p.m_time = m_time + f.m_id;
            p.m_who = f.m_id;
            p.m_alert = ( f.m_awake || f.m_hacked > 0.0f ) && !f.m_freed ? 1.0f : 0.0f;
            if ( f.m_awake && f.m_hacked <= 0.0f ) p.m_lookAt = angleTo( f.m_yaw, atan2f( to.x, to.z ) );
            p.m_recoil = f.m_burst > 0 ? 1.0f : 0.0f;
            p.m_swing = f.m_swingT >= 0.0f ? 0 : -1;
            p.m_swingT = f.m_swingT;
            p.m_motion = f.m_motion;
            foeFigure( f ).step( p, dt );
            f.m_phase = p.m_phase;
            f.m_lead = p.m_lead;
            f.m_back = p.m_back;
            f.m_motion = p.m_motion;
        }
        else
        {
            f.m_motion.follow( dt, f.m_yaw, { f.m_vel.x, f.m_vel.z } );
            f.m_motion.m_dip = fmaxf( 0.0f, f.m_motion.m_dip - 3.5f * dt );
        }
        float floor = groundAt( f.m_pos );
        if ( f.m_pos.y <= floor && f.m_vel.y <= 0.0f && floor > -100.0f )
        {
            if ( !man && !f.m_ground && f.m_vel.y < -1.5f ) f.m_motion.m_dip = 1.0f;   // its legs give
            f.m_pos.y = floor;
            f.m_vel.y = 0.0f;
            f.m_ground = true;
        }
        else if ( f.m_pos.y > floor + 0.1f )
            f.m_ground = false;
        if ( man && floor < -100.0f && f.m_pos.y < -0.8f && f.m_cryAt < m_time + 50.0f )
        {
            cry( f, true );   // down a shaft: one long scream
            f.m_cryAt = m_time + 99.0f;
        }
        if ( f.m_pos.y < -12.0f &&
             ( f.m_kind == FoeE::TAXATOR || f.m_elite == 2 || ( f.m_kind == FoeE::DRONE && f.m_variant == 6 ) ) )
        {
            // A boss does not end in a shaft: it climbs back into its hall.
            f.m_pos = f.m_home;
            f.m_vel = { 0.0f, 0.0f, 0.0f };
            f.m_stun = fmaxf( f.m_stun, 1.0f );
            f.m_cryAt = m_time + 1.0f;
        }
        else if ( f.m_pos.y < -12.0f )
        {
            f.m_alive = false;   // fell into a shaft
            ++m_kills;
            journal::count( "kills" );
            continue;
        }
        Vector3 o = m_pressModel.m_origin;
        if ( o.x != 0.0f ) pushOutRect( f.m_pos, 0.4f, o.x - 8.0f, o.x + 8.0f, o.z - 4.4f, o.z + 0.25f );
        float turn = f.m_kind == FoeE::SHIELD ? 2.6f : ( f.m_kind == FoeE::TAXATOR ? 3.0f : 8.0f );
        if ( newcomer( f ) && ( f.m_kind == FoeE::HEAVY || f.m_kind == FoeE::SAW ) ) turn = 2.0f;   // a loader turns slowly: round it, to its back
        f.m_yaw += Clamp( angleTo( f.m_yaw, faceYaw ), -turn * dt, turn * dt );
        f.m_flash = fmaxf( 0.0f, f.m_flash - dt * 5.0f );
        f.m_knock = fmaxf( 0.0f, f.m_knock - dt * 2.2f );
    }
    m_hitScale = 1.0f;
    m_actor = -1;
    // Those the Taxator called come in now (the list must not grow while it is walked).
    for ( const auto &s : m_summons )
    {
        if ( s.family >= 0 )
            spawnNative( s.family, s.second, s.tier );
        else
            spawnFoe( s.first, s.second, true );
        m_foes.back().m_variant = s.variant;
        {
            Foe &n = m_foes.back();
            n.m_awake = true;
            n.m_stage = s.stage;
            n.m_leader = s.leader;
            if ( s.hp > 0.0f )
                n.m_hp = n.m_hpMax = s.hp;
            else
                n.m_hp = n.m_hpMax = n.m_hpMax * s.share;
            if ( Vector3Length( s.vel ) > 0.0f ) n.m_vel = s.vel, n.m_ground = false;
            if ( n.m_kind == FoeE::DRONE ) n.m_rush.y = s.second.y - 1.75f;
        }
        // The swarm's units are small: a few hits each.
        if ( ( s.first == FoeE::DRONE && s.variant == 5 ) || ( s.first == FoeE::SAW && s.variant == 3 ) )
            m_foes.back().m_hp *= 0.4f, m_foes.back().m_hpMax = m_foes.back().m_hp;
        explode( Vector3Add( s.second, { 0.0f, 0.3f, 0.0f } ), 0.4f );
    }
    m_summons.clear();
    // Keep apart.
    for ( size_t i = 0; i < m_foes.size(); ++i )
        for ( size_t j = i + 1; j < m_foes.size(); ++j )
        {
            Foe &a = m_foes[i], &b = m_foes[j];
            if ( !a.m_alive || !b.m_alive || a.m_hidden || b.m_hidden ) continue;
            if ( a.m_kind == FoeE::DRONE || b.m_kind == FoeE::DRONE ) continue;
            float   min = fminf( 0.9f, foeRadius( a ) ) + fminf( 0.9f, foeRadius( b ) ) - 0.05f;
            Vector3 d = Vector3Subtract( a.m_pos, b.m_pos );
            d.y = 0.0f;
            float len = Vector3Length( d );
            if ( len < min && len > 1e-4f )
            {
                Vector3 push = Vector3Scale( d, ( min - len ) * 0.5f / len );
                a.m_pos = Vector3Add( a.m_pos, push );
                b.m_pos = Vector3Subtract( b.m_pos, push );
            }
        }
    // Feet.
    for ( Foe &f : m_foes )
    {
        if ( f.m_alive && f.m_kind == FoeE::CREATURE ) stepCreatureLegs( f, dt );
        if ( !f.m_alive || human( f ) || newcomer( f ) || f.m_kind == FoeE::DRONE || f.m_kind == FoeE::SHELL ||
             f.m_kind == FoeE::CREATURE )
            continue;
        const LouseModel &model = f.m_kind == FoeE::WELDER
                                      ? m_welder
                                      : ( f.m_kind == FoeE::SAW ? ( f.m_variant == 3 ? m_mender
                                                                    : f.m_variant    ? m_hound
                                                                                     : m_saw )
                                                                : ( f.m_kind == FoeE::BOMBER ? m_bomber : m_louse ) );
        LousePose         pose;
        pose.m_pos = f.m_pos;
        pose.m_yaw = f.m_yaw;
        pose.m_air = !f.m_ground;
        pose.m_crouch = f.m_crouch;
        model.stepLegs( f.m_legs, pose, f.m_vel, f.m_ground ? f.m_pos.y : groundAt( f.m_pos ), dt );
    }
}

void Game::updatePress( float dt )
{
    Vector3 o = m_pressModel.m_origin;
    if ( o.x == 0.0f ) return;
    m_pressPose.m_time = m_time;
    for ( int i = 0; i < 2; ++i )
    {
        m_pressPose.m_tankFlash[i] = fmaxf( 0.0f, m_pressPose.m_tankFlash[i] - dt * 6.0f );
        m_pressPose.m_tank[i] = m_tank[i] > 0.0f;
        m_pressPose.m_hatch[i] = fmaxf( 0.0f, m_pressPose.m_hatch[i] - dt * 0.8f );
    }
    m_pressPose.m_coreFlash = fmaxf( 0.0f, m_pressPose.m_coreFlash - dt * 6.0f );
    if ( m_pressDead )
    {
        m_pressPose.m_dead = true;
        m_pressPose.m_ram = fmaxf( 1.05f, m_pressPose.m_ram - dt * 3.0f );
        m_pressPose.m_warn = 0.0f;
        return;
    }
    if ( !m_pressActive )
    {
        // It wakes when Corvin steps into the arena (south of the housing, within its walls).
        // (By a plan: into its hall; the way there runs along the wall outside.)
        int pr, pc, hr, hc;
        m_level.cellOf( { o.x, 0.0f, o.z + 1.0f }, pr, pc );
        m_level.cellOf( m_pos, hr, hc );
        const auto *hall = m_level.roomAt( pr, pc );
        if ( m_pos.z > o.z - 2.0f && m_pos.z < o.z + 30.0f && fabsf( m_pos.x - o.x ) < 22.0f &&
             ( !hall || hall == m_level.roomAt( hr, hc ) ) )
        {
            m_pressActive = true;
            m_audio.play( SfxE::KLAXON, o, m_camTarget, 1.0f );
            fire( "bossstart" );
        }
        return;
    }
    if ( m_armourHint > 6.0f && ( m_tank[0] > 0.0f || m_tank[1] > 0.0f ) ) fire( "armour" );
    if ( m_pressDying )
    {
        m_deathTimer += dt;
        if ( rnd() < dt * 7.0f )
            explode( { o.x + ( rnd() - 0.5f ) * 14.0f, 1.0f + rnd() * 5.0f, o.z + rnd() * 1.0f }, 0.8f + rnd() );
        m_pressPose.m_ram = fmaxf( 1.05f, m_pressPose.m_ram - dt * 4.0f );
        m_shake = fmaxf( m_shake, 0.3f );
        if ( m_deathTimer > 3.0f )
        {
            m_pressDead = true;
            explode( { o.x, 3.4f, o.z }, 2.5f );
            m_shake = 1.0f;
            fire( "bossdead" );
            // A boss: much experience, and its spoils thrown out of the wreck.
            gainXp( 250 );
            for ( int i = 0; i < 3; ++i ) dropItem( { o.x + ( i - 1 ) * 1.5f, 2.0f, o.z + 4.0f }, 4.0f );
            for ( Foe &f : m_foes )
                if ( f.m_alive && Vector3Distance( f.m_pos, o ) < 30.0f ) killFoe( f, false );
        }
        return;
    }
    bool open = m_tank[0] <= 0.0f && m_tank[1] <= 0.0f;
    m_pressPose.m_shutter = open ? fminf( 1.0f, m_pressPose.m_shutter + dt * 0.7f ) : 0.0f;
    if ( m_pressPose.m_shutter > 0.9f ) fire( "coreopen" );
    if ( m_core <= 0.0f )
    {
        m_core = 0.0f;
        m_pressDying = true;
        m_deathTimer = 0.0f;
        return;
    }

    // The ram's cycle: rest, rise with the klaxon, hold, slam.
    m_pressTimer -= dt;
    float rest = open ? 1.0f : 1.8f;
    switch ( m_pressState )
    {
    case 0:
        m_pressPose.m_ram = fmaxf( 1.05f, m_pressPose.m_ram - dt * 2.0f );
        m_pressPose.m_warn = fmaxf( 0.0f, m_pressPose.m_warn - dt * 2.0f );
        if ( m_pressTimer <= 0.0f )
        {
            m_pressState = 1;
            m_pressTimer = 1.4f;
            m_audio.play( SfxE::KLAXON, o, m_camTarget, 0.8f );
            if ( fabsf( m_pos.x - o.x ) < 6.0f && m_pos.z < o.z + 9.0f ) fire( "ramwarn" );
        }
        break;
    case 1:
        m_pressPose.m_ram = fminf( 5.0f, m_pressPose.m_ram + dt * 3.0f );
        m_pressPose.m_warn = 0.5f + 0.5f * sinf( m_time * 14.0f );
        if ( m_pressTimer <= 0.0f )
        {
            m_pressState = 2;
            m_pressTimer = 0.7f;
        }
        break;
    case 2:
        m_pressPose.m_warn = 1.0f;
        m_pressPose.m_ram = 5.0f + 0.05f * sinf( m_time * 40.0f );
        if ( m_pressTimer <= 0.0f )
        {
            m_pressState = 3;
            m_pressTimer = 0.12f;
        }
        break;
    case 3:
        m_pressPose.m_ram = fmaxf( 1.05f, m_pressPose.m_ram - dt * 40.0f );
        if ( m_pressTimer <= 0.0f )
        {
            m_pressPose.m_ram = 1.05f;
            m_pressState = 0;
            m_pressTimer = rest;
            m_shake = 0.7f;
            m_audio.play( SfxE::SLAM, { o.x, 0.0f, o.z + 2.2f }, m_camTarget, 1.0f );
            for ( int i = 0; i < 2; ++i )
                sparks( { o.x + ( i ? 2.0f : -2.0f ), 0.3f, o.z + 2.2f }, { i ? 1.0f : -1.0f, 0.3f, 0.0f }, 30,
                        { 255, 190, 110, 255 }, 6.0f );
            m_flashes.push_back( { { o.x, 0.6f, o.z + 2.5f }, { 30.0f, 18.0f, 8.0f }, 9.0f, 0.2f, 0.2f } );
            // Whatever stands on the anvil.
            auto onAnvil = [&]( Vector3 p )
            { return fabsf( p.x - o.x ) < 2.4f && p.z > o.z && p.z < o.z + 4.4f && p.y < 2.2f; };
            if ( onAnvil( m_pos ) ) hurtHero( 35.0f, { ( m_pos.x - o.x ) * 1.5f, 4.0f, 5.0f }, m_pos );
            for ( Foe &f : m_foes )
                if ( f.m_alive && onAnvil( f.m_pos ) ) killFoe( f, false );
        }
        break;
    default: break;
    }

    // New lice from the hatches.
    m_spawnTimer -= dt;
    int alive = 0;
    for ( const Foe &f : m_foes )
        if ( f.m_alive && Vector3Distance( f.m_pos, o ) < 32.0f ) ++alive;
    if ( m_spawnHatch < 0 && m_spawnTimer <= 0.8f && alive < 5 ) m_spawnHatch = (int)( rnd() * 2.0f ) & 1;
    if ( m_spawnHatch >= 0 ) m_pressPose.m_hatch[m_spawnHatch] = 1.0f;
    if ( m_spawnTimer <= 0.0f )
    {
        if ( m_spawnHatch >= 0 && alive < 5 )
        {
            ++m_spawns;
            FoeE kind = ( open && m_spawns % 3 == 0 ) ? FoeE::WELDER : FoeE::LOUSE;
            spawnFoe( kind, { o.x + ( m_spawnHatch ? 4.6f : -4.6f ), 0.0f, o.z + 1.3f }, true );
            m_foes.back().m_yaw = 0.0f;
            beast( m_foes.back(), BeastE::WAKE );
        }
        m_spawnHatch = -1;
        m_spawnTimer = open ? 5.0f : 6.5f;
    }
}

void Game::updateEffects( float dt )
{
    float g = m_level.m_gravity;
    for ( size_t i = 0; i < m_particles.size(); )
    {
        Particle &p = m_particles[i];
        p.m_life -= dt;
        if ( p.m_kind == 0 )
        {
            p.m_vel.y -= g * 1.5f * dt;
            p.m_pos = Vector3Add( p.m_pos, Vector3Scale( p.m_vel, dt ) );
            float floor = groundAt( p.m_pos );
            if ( p.m_pos.y < floor && floor > -100.0f )
            {
                p.m_pos.y = floor;
                p.m_vel = { p.m_vel.x * 0.5f, -p.m_vel.y * 0.35f, p.m_vel.z * 0.5f };
            }
        }
        else if ( p.m_kind == 1 || p.m_kind == 5 || p.m_kind == 6 )
        {
            float y = p.m_pos.y;
            p.m_pos = Vector3Add( p.m_pos, Vector3Scale( p.m_vel, dt ) );
            p.m_vel = Vector3Scale( p.m_vel, 1.0f - dt * 0.6f );
            p.m_size += dt * 0.5f;
            if ( p.m_kind == 5 ) p.m_pos.y = y;   // over the ground, where it was made
        }
        else if ( p.m_kind == 3 || p.m_kind == 4 )
            p.m_pos = Vector3Add( p.m_pos, Vector3Scale( p.m_vel, dt ) );
        else if ( p.m_kind == 7 )
        {
            // Blood: it falls and stains the floor (one in a wall is gone).
            p.m_vel.y -= g * dt;
            p.m_pos = Vector3Add( p.m_pos, Vector3Scale( p.m_vel, dt ) );
            float floor = groundAt( p.m_pos );
            if ( p.m_pos.y < floor )
            {
                Particle drop = p;
                p.m_life = 0.0f;
                dropLands( drop );
            }
        }
        else if ( p.m_kind == 8 )
        {
            p.m_pos = Vector3Add( p.m_pos, Vector3Scale( p.m_vel, dt ) );
            p.m_vel = Vector3Scale( p.m_vel, fmaxf( 0.0f, 1.0f - dt * 3.0f ) );
            p.m_size += dt * 0.35f;
        }
        if ( p.m_life <= 0.0f )
        {
            m_particles[i] = m_particles.back();
            m_particles.pop_back();
        }
        else
            ++i;
    }
    for ( size_t i = 0; i < m_debris.size(); )
    {
        Debris &d = m_debris[i];
        d.m_life -= dt;
        d.m_vel = Vector3Add( d.m_vel, Vector3Scale( thrust(), dt ) );
        d.m_vel.y -= g * dt;
        d.m_pos = Vector3Add( d.m_pos, Vector3Scale( d.m_vel, dt ) );
        d.m_rot = Vector3Add( d.m_rot, Vector3Scale( d.m_spin, dt ) );
        float floor = groundAt( d.m_pos );
        if ( d.m_pos.y < floor + 0.04f && floor > -100.0f )
        {
            d.m_pos.y = floor + 0.04f;
            d.m_vel = { d.m_vel.x * 0.6f, -d.m_vel.y * 0.3f, d.m_vel.z * 0.6f };
            d.m_spin = Vector3Scale( d.m_spin, 0.6f );
        }
        if ( d.m_life <= 0.0f || d.m_pos.y < -20.0f )
        {
            m_debris[i] = m_debris.back();
            m_debris.pop_back();
        }
        else
            ++i;
    }
    for ( size_t i = 0; i < m_blobs.size(); )
    {
        Blob   &b = m_blobs[i];
        Vector3 prev = b.m_pos;
        b.m_vel.y -= g * dt;
        b.m_vel = Vector3Add( b.m_vel, Vector3Scale( drift( b.m_pos, b.m_vel ), dt ) );
        b.m_pos = Vector3Add( b.m_pos, Vector3Scale( b.m_vel, dt ) );
        b.m_life -= dt;
        Vector3 hit, n;
        bool    done = b.m_life <= 0.0f;
        // The hero, and in co-op the partner too.
        auto strikes = [&]()
        {
            if ( Vector3Distance( b.m_pos, Vector3Add( m_pos, { 0, 1.0f, 0 } ) ) >= 0.75f || m_dead ) return false;
            hurtHero( 14.0f, { b.m_vel.x * 0.15f, 0.5f, b.m_vel.z * 0.15f }, Vector3Subtract( b.m_pos, b.m_vel ) );
            return true;
        };
        if ( !done ) done = strikes() || asPartner( strikes );
        if ( !done && m_level.raycast( prev, b.m_pos, hit, n ) )
        {
            sparks( hit, n, 14, { 255, 140, 50, 255 }, 2.0f );
            m_flashes.push_back(
                { Vector3Add( hit, Vector3Scale( n, 0.3f ) ), { 14.0f, 6.0f, 1.5f }, 4.0f, 0.4f, 0.4f } );
            m_audio.play( SfxE::SIZZLE, hit, m_camTarget, 0.5f );
            done = true;
        }
        if ( rnd() < dt * 30.0f )
            m_particles.push_back( { b.m_pos,
                                     { ( rnd() - 0.5f ) * 0.5f, 0.3f, ( rnd() - 0.5f ) * 0.5f },
                                     0.4f,
                                     0.4f,
                                     0.03f,
                                     { 255, 150, 60, 255 },
                                     3 } );
        if ( done )
        {
            m_blobs[i] = m_blobs.back();
            m_blobs.pop_back();
        }
        else
            ++i;
    }
    for ( size_t i = 0; i < m_tracers.size(); )
    {
        m_tracers[i].m_life -= dt;
        if ( m_tracers[i].m_life <= 0.0f )
        {
            m_tracers[i] = m_tracers.back();
            m_tracers.pop_back();
        }
        else
            ++i;
    }
    for ( size_t i = 0; i < m_flashes.size(); )
    {
        m_flashes[i].m_life -= dt;
        if ( m_flashes[i].m_life <= 0.0f )
        {
            m_flashes[i] = m_flashes.back();
            m_flashes.pop_back();
        }
        else
            ++i;
    }
    for ( Pickup &p : m_pickups )
    {
        if ( !p.m_alive ) continue;
        p.m_t += dt;
        float floor = groundAt( p.m_pos );
        if ( m_thrustAmt > 0.5f )
        {
            // A dodge rolls the pickups across the deck.
            Vector3 q = Vector3Add( p.m_pos, Vector3Scale( thrust(), dt * 0.25f ) );
            m_level.collide( q, 0.2f, 0.3f );
            p.m_pos.x = q.x, p.m_pos.z = q.z;
        }
        if ( p.m_pos.y > floor + 0.3f || p.m_vel.y > 0.0f )
        {
            p.m_vel.y -= g * dt;
            p.m_pos = Vector3Add( p.m_pos, Vector3Scale( p.m_vel, dt ) );
        }
        if ( floor > -100.0f && p.m_pos.y < floor + 0.3f )
        {
            p.m_pos.y = floor + 0.3f;
            p.m_vel = { 0, 0, 0 };
        }
        if ( p.m_pos.y < -20.0f ) p.m_alive = false;
    }
    // Steam from the vents.
    for ( Vent &v : m_vents )
    {
        v.m_timer -= dt;
        if ( v.m_timer <= 0.0f )
        {
            v.m_burst = 1.6f;
            v.m_timer = 4.0f + rnd() * 4.0f;
            m_audio.play( SfxE::BURST, v.m_pos, m_camTarget, 0.35f );
        }
        if ( v.m_burst > 0.0f )
        {
            v.m_burst -= dt;
            // Few, large and faint: many puffs on top of each other add up to a white blot.
            if ( rnd() < dt * 12.0f )
                m_particles.push_back(
                    { Vector3Add( v.m_pos, { ( rnd() - 0.5f ) * 0.6f, 0.45f, ( rnd() - 0.5f ) * 0.6f } ),
                      { ( rnd() - 0.5f ) * 0.6f, 1.4f + rnd() * 1.2f, ( rnd() - 0.5f ) * 0.6f },
                      2.2f,
                      2.2f,
                      0.4f,
                      { 200, 205, 215, 5 },
                      1 } );
        }
    }
    m_shake = fmaxf( 0.0f, m_shake - dt * 1.8f );
    m_buzz = fmaxf( 0.0f, m_buzz - dt * 3.0f );
}

void Game::plan()
{
    // Breadth first over walkable cells; across a shaft, a straight jump of up to three cells.
    int rows = m_level.rows(), cols = m_level.cols();
    int sr, sc;
    m_level.cellOf( m_pos, sr, sc );
    int     goal = -1;
    Vector3 o = m_pressModel.m_origin;
    if ( m_talkGoal >= 0 )
        goal = m_talkGoal;   // someone to speak to
    else if ( m_waypoint < m_level.m_route.size() )
    {
        // The level's route, one waypoint after the other.
        goal = m_level.m_route[m_waypoint].first * cols + m_level.m_route[m_waypoint].second;
    }
    else if ( m_pressActive && !m_pressDead )
    {
        int gr, gc;
        m_level.cellOf( { o.x, 0.0f, o.z + 13.0f }, gr, gc );
        goal = gr * cols + gc;
    }
    else if ( m_swarmAwake && !m_swarmDone )
    {
        // A swarm: to the nearest carrier still standing (the floor under it).
        float best = 1e9f;
        int   nearest = -1;
        for ( int id : m_hives )
        {
            const Foe &h = m_foes[id];
            float      d = Vector3Distance( h.m_pos, m_pos );
            if ( !h.m_alive || d >= best ) continue;
            int gr, gc;
            m_level.cellOf( h.m_pos, gr, gc );
            if ( !m_level.walkable( gr, gc ) ) continue;
            best = d, goal = gr * cols + gc, nearest = id;
        }
        // Corvin and Ione shoot from where they are, once the carrier is in sight and in reach of the weapon (Unzu's
        // drone reaches less far than the rifle).
        if ( goal >= 0 && m_heroKind != HeroE::DORRA && best < fminf( 16.0f, m_stats.m_range - 1.5f ) &&
             los( Vector3Add( m_pos, { 0, 1.25f, 0 } ), targetPoint( { 0, nearest, {} } ) ) )
            goal = -1;
    }
    else if ( tugFighting() )
    {
        // At the tug: Dorra from the deck's edge by it; Corvin and Ione from where they stand once it is in sight and a
        // part of it within their weapon's reach (Ione's swarm reaches less far than Corvin's rifle).
        bool reached = false;
        for ( const BossPart &q : m_parts )
            reached = reached ||
                      ( q.m_hp > 0.0f && Vector3Distance( q.m_pos, m_pos ) < fminf( 26.0f, m_stats.m_range - 1.5f ) &&
                        los( Vector3Add( m_pos, { 0, 1.3f, 0 } ), q.m_pos ) );
        if ( m_heroKind != HeroE::DORRA && reached )
        {
            m_path.clear();
            return;
        }
        // By the near engine while it lives (Dorra's hammer reaches it from the edge), else by the first part still
        // standing.
        Vector3 stand = m_tugStand;
        for ( const BossPart &q : m_parts )
            if ( q.m_hp > 0.0f )
            {
                stand.z = q.m_pos.z;
                break;
            }
        int gr, gc;
        m_level.cellOf( stand, gr, gc );
        if ( !m_level.walkable( gr, gc ) ) m_level.cellOf( m_tugStand, gr, gc );
        goal = gr * cols + gc;
    }
    else if ( m_tugOn && !m_tugAwake && !m_tugDead )
    {
        // A machine that wakes only when someone comes near (the catcher): to where one fights it.
        int gr, gc;
        m_level.cellOf( m_tugStand, gr, gc );
        if ( m_level.walkable( gr, gc ) ) goal = gr * cols + gc;
    }
    else if ( motherFighting() && motherLinked() )
    {
        // While the link holds: to the nearest relay that keeps it, the open cell beside it.
        Vector3 at = m_pos;
        float   best = 1e9f;
        for ( const BossPart &q : m_parts )
            if ( q.m_hp > 0.0f && Vector3Distance( q.m_pos, m_pos ) < best )
                best = Vector3Distance( q.m_pos, m_pos ), at = q.m_pos;
        int rr, rc;
        m_level.cellOf( at, rr, rc );
        goal = rr * cols + rc;
        const int dr4[4] = { -1, 0, 1, 0 }, dc4[4] = { 0, 1, 0, -1 };
        for ( int d = 0; d < 4; ++d )
            if ( m_level.walkable( rr + dr4[d], rc + dc4[d] ) &&
                 !m_blocked.count( ( rr + dr4[d] ) * cols + rc + dc4[d] ) )
            {
                goal = ( rr + dr4[d] ) * cols + rc + dc4[d];
                break;
            }
    }
    else if ( boss() >= 0 )
    {
        // Corvin fights the boss from where he stands once it is in sight and near; until then he goes to it.
        Vector3 b = m_foes[boss()].m_pos;
        Vector3 chest = Vector3Add( m_pos, { 0, 1.25f, 0 } ), aim = targetPoint( { 0, boss(), {} } );
        if ( m_heroKind != HeroE::DORRA && Vector3Distance( b, m_pos ) < 13.0f && m_foes[boss()].m_awake &&
             los( chest, aim ) && !rackInWay( chest, aim ) )
        {
            m_path.clear();
            return;
        }
        int gr, gc;
        m_level.cellOf( m_foes[boss()].m_pos, gr, gc );
        goal = gr * cols + gc;
    }
    else if ( m_liftMax.x > m_liftMin.x )
    {
        // The cell before the lift; the last steps onto its platform go straight.
        int gr, gc;
        m_level.cellOf( { m_lift.x, 0.0f, m_liftMin.z - 1.0f }, gr, gc );
        goal = gr * cols + gc;
    }
    // A goal someone stands on (one of a crowd, a capsule): the free cell nearest to it.
    const int wished = goal;
    if ( goal >= 0 && m_blocked.count( goal ) )
    {
        int gr = goal / cols, gc = goal % cols, near = -1;
        for ( int d = 1; d <= 3 && near < 0; ++d )
            for ( int dr = -d; dr <= d && near < 0; ++dr )
                for ( int dc = -d; dc <= d && near < 0; ++dc )
                    if ( std::max( abs( dr ), abs( dc ) ) == d && m_level.walkable( gr + dr, gc + dc ) &&
                         !m_blocked.count( ( gr + dr ) * cols + gc + dc ) )
                        near = ( gr + dr ) * cols + gc + dc;
        if ( near >= 0 ) goal = near;
    }
    // Cells with a crate or a stall in them (1), in a pull or on a track (2): round them if the way is not much longer.
    if ( m_propCells.empty() )
    {
        m_propCells.assign( (size_t)rows * cols, 0 );
        auto mark = [&]( int r, int c )
        {
            char &k = m_propCells[(size_t)r * cols + c];
            if ( !k ) k = 2;
        };
        for ( const Prop &p : m_level.m_props )
        {
            int pr, pc;
            m_level.cellOf( p.m_pos, pr, pc );
            if ( pr >= 0 && pc >= 0 && pr < rows && pc < cols && p.m_radius > 0.3f )
                m_propCells[(size_t)pr * cols + pc] = 1;
        }
        // A centrifuge's pull, too: round it where there is a way.
        for ( const Vector3 &sp : m_spinners )
            for ( int r = 0; r < rows; ++r )
                for ( int c = 0; c < cols; ++c )
                    if ( Vector3Distance( m_level.centre( r, c ), { sp.x, m_level.centre( r, c ).y, sp.z } ) < 5.0f )
                        mark( r, c );
        // A wandering component's track as well: behind one the hero only creeps at its pace.
        for ( const Mover &mv : m_movers )
        {
            int ar, ac, br, bc;
            m_level.cellOf( mv.m_a, ar, ac );
            m_level.cellOf( mv.m_b, br, bc );
            for ( int r = std::max( 0, std::min( ar, br ) ); r <= std::min( rows - 1, std::max( ar, br ) ); ++r )
                for ( int c = std::max( 0, std::min( ac, bc ) ); c <= std::min( cols - 1, std::max( ac, bc ) ); ++c )
                    mark( r, c );
        }
    }
    // Out of air: to the nearest hut or air post first (until the suit is full); in a storm into the lee of something.
    std::function<bool( int, int )> want;
    if ( m_level.m_vacuum || !m_waters.empty() || !m_level.m_meter.empty() )
    {
        if ( ( m_outside || m_metering ) && m_oxygen < m_oxygenMax * 0.3f && m_seekCool <= 0.0f ) m_seekAir = true;
        if ( m_oxygen > m_oxygenMax * 0.95f ) m_seekAir = false;
        if ( m_seekAir )
            want = [&]( int r, int c )
            {
                Vector3 p = m_level.centre( r, c );
                for ( const Vector3 &post : m_airPosts )
                    if ( Vector2Distance( { p.x, p.z }, { post.x, post.z } ) < 2.2f ) return true;
                if ( waterAt( Vector3Add( p, { 0.0f, 1.0f, 0.0f } ) ) >= 0 ) return false;
                // The suit's other needs: a hut out of the cold, shelter from the star, the twilight band.
                if ( m_level.m_meter == "warmth" ) return !m_level.m_meterIndoor && !m_level.outdoor( r, c );
                if ( m_level.m_meter == "dose" ) return !exposed( p );
                if ( m_level.m_meter == "climate" ) return c >= m_level.m_bandHot && c <= m_level.m_bandCold;
                if ( m_level.m_meter == "shadow" )   // under a roof, or in the shield's sweeping shadow
                    return !m_level.outdoor( r, c ) || ( c >= m_level.m_bandHot && c <= m_level.m_bandCold );
                return !m_level.m_vacuum || !m_level.outdoor( r, c );
            };
    }
    if ( m_flareState >= 1 && exposed( m_pos ) )
        want = [&]( int r, int c ) { return !exposed( m_level.centre( r, c ) ); };
    std::vector<int>                                                                                    prev;
    std::vector<float>                                                                                  cost;
    std::priority_queue<std::pair<float, int>, std::vector<std::pair<float, int>>, std::greater<>> q;
    // Close against a block its cell reaches past it: the way starts in the nearest open cell beside.
    bool aside = false;
    if ( !m_level.walkable( sr, sc ) )
    {
        float near = 3.0f;   // (from the middle of this cell the next one's is two metres off)
        int   nr = -1, nc = -1;
        for ( int r = sr - 1; r <= sr + 1; ++r )
            for ( int c = sc - 1; c <= sc + 1; ++c )
            {
                const Vector3 p = m_level.centre( r, c );
                const float   d = Vector2Distance( { p.x, p.z }, { m_pos.x, m_pos.z } );
                if ( m_level.walkable( r, c ) && d < near ) near = d, nr = r, nc = c;
            }
        m_planNote = TextFormat( "from %d,%d no floor beside", sr, sc );
        if ( nr < 0 ) return;
        sr = nr, sc = nc, aside = true;
    }
    if ( want ) goal = -1;   // what is wanted is found by the search, not where the route goes
    prev.assign( (size_t)rows * cols, -2 );
    cost.assign( (size_t)rows * cols, 1e9f );
    prev[(size_t)sr * cols + sc] = -1;
    cost[(size_t)sr * cols + sc] = 0.0f;
    q.push( { 0.0f, sr * cols + sc } );
    const int DR[4] = { -1, 0, 1, 0 }, DC[4] = { 0, 1, 0, -1 };
    // How many cells of shaft a running jump clears in this gravity (three at most).
    float jump = m_heroKind == HeroE::DORRA ? DorraJump : JumpSpeed;
    int   maxGap = std::clamp( (int)( ( runSpeed() * 2.0f * jump / m_level.m_gravity - 0.8f ) / CellSize ), 0, 3 );
    if ( m_level.m_space && m_level.m_below != "ocean" && m_level.m_below != "magma" )
        maxGap = 0;   // over open space the catwalks lead
                      // everywhere (a jump short of a floe
                      // only means cold water)
    // A shut door is a way through (the autopilot opens it), unless it is locked.
    auto passable = [&]( int r, int c )
    {
        if ( m_level.walkable( r, c ) ) return true;
        if ( m_level.cell( r, c ).m_kind != CellE::DOOR ) return false;
        // A door the ark's power runs to opens with E (a cell, or the sleepers' power).
        auto lock = m_level.m_locks.find( r * 1000 + c );
        return lock == m_level.m_locks.end() || m_fired.count( lock->second ) > 0 ||
               lock->second.compare( 0, 5, "power" ) == 0;
    };
    while ( !q.empty() )
    {
        const auto [spent, cur] = q.top();
        q.pop();
        if ( spent > cost[cur] ) continue;
        if ( want && want( cur / cols, cur % cols ) )
        {
            goal = cur;
            break;
        }
        if ( !want && cur == goal ) break;
        int   cr = cur / cols, cc = cur % cols;
        float h = m_level.centre( cr, cc ).y;
        for ( int d = 0; d < 4; ++d )
        {
            int  nr = cr + DR[d], nc = cc + DC[d];
            int  n = -1;
            auto stuck = m_stuckCells.find( nr * cols + nc );
            if ( passable( nr, nc ) && !m_blocked.count( nr * cols + nc ) &&
                 ( stuck == m_stuckCells.end() || stuck->second < m_time ) &&
                 m_level.centre( nr, nc ).y - h <= StepUp )
                n = nr * cols + nc;
            else if ( m_level.cell( nr, nc ).m_kind == CellE::VOID && !m_noJump.count( cur ) )
                for ( int k = 2; k <= 1 + maxGap; ++k )
                {
                    int jr = cr + DR[d] * k, jc = cc + DC[d] * k;
                    if ( m_level.cell( jr, jc ).m_kind == CellE::VOID ) continue;
                    if ( m_level.walkable( jr, jc ) && m_level.centre( jr, jc ).y - h <= 0.6f ) n = jr * cols + jc;
                    break;
                }
            if ( n < 0 ) continue;
            const char  what = m_propCells[n];
            const float total = spent + 1.0f + ( what == 1 ? 40.0f : ( what == 2 ? 15.0f : 0.0f ) );
            if ( total >= cost[n] ) continue;
            cost[n] = total;
            prev[n] = cur;
            q.push( { total, n } );
        }
    }
    m_path.clear();
    m_planNote = TextFormat( "from %d,%d to %d wished %d want %d reached %d of %d", sr, sc, goal, wished, (int)(bool)want,
                             (int)( prev.size() - std::count( prev.begin(), prev.end(), -2 ) ), rows * cols );
    // The suit's needs and nothing in reach to meet them: on along the way, and a look again in ten seconds.
    if ( goal < 0 && want && m_seekAir )
    {
        m_seekAir = false, m_seekCool = 10.0f, m_planTimer = 0.0f;
        return;
    }
    // No way to that cell (it is a tank's, or behind one): to the nearest one there is a way to.
    if ( goal >= 0 && prev[goal] == -2 )
        for ( int d = 1; d <= 3 && prev[goal] == -2; ++d )
            for ( int dr = -d; dr <= d; ++dr )
                for ( int dc = -d; dc <= d; ++dc )
                {
                    const int r = wished / cols + dr, c = wished % cols + dc;
                    if ( r < 0 || c < 0 || r >= rows || c >= cols || prev[r * cols + c] == -2 ) continue;
                    if ( prev[goal] == -2 ) goal = r * cols + c;
                }
    if ( goal < 0 || prev[goal] == -2 ) return;
    for ( int c = goal; c >= 0; c = prev[c] ) m_path.push_back( c );
    std::reverse( m_path.begin(), m_path.end() );
    if ( !m_path.empty() && !aside ) m_path.erase( m_path.begin() );
}

void Game::unstall( float dt )
{
    // Progress: the route, the kills, what the boss and the machines have left, what has happened.
    double mark = m_waypoint * 1e7 + m_kills * 1e3 + m_fired.size();
    for ( const BossPart &q : m_parts ) mark += fmaxf( 0.0f, q.m_hp ) * 1e-3;
    if ( boss() >= 0 ) mark += m_foes[boss()].m_hp * 1e-3;
    if ( mark != m_stallMark ) m_stallMark = mark, m_stallTime = 0.0f;
    m_stallTime += dt;
    if ( m_stallTime < 240.0f ) return;
    m_stallTime = 0.0f;
    ++m_stalls;
    TraceLog( LOG_WARNING, "STALL: %s waypoint=%d/%d at=%.1f,%.1f", m_levelFile.c_str(), (int)m_waypoint,
              (int)m_level.m_route.size(), m_pos.x, m_pos.z );
    Vector3 to = m_pos;
    if ( m_waypoint < m_level.m_route.size() )
        to = m_level.centre( m_level.m_route[m_waypoint].first, m_level.m_route[m_waypoint].second ), ++m_waypoint;
    else if ( liftOpen() )
        to = m_lift;
    else if ( boss() >= 0 )
        to = Vector3Add( m_foes[boss()].m_pos, { 6.0f, 0.0f, 0.0f } );
    else if ( m_tugOn && !m_tugDead )
        to = m_tugStand;
    putHero( to.x, to.z, m_yaw * RAD2DEG );
    m_path.clear(), m_planTimer = 0.0f;
}

void Game::autoSwap( int immune )
{
    m_swapCool = 4.0f;
    const Foe &f = m_foes[immune];
    int        lead = boss(), pick = -1, worth = -1;
    for ( int i = 0; i < (int)m_progress.m_bag.size(); ++i )
    {
        const Item     &it = m_progress.m_bag[i];
        const ItemBase &b = itemBases()[it.m_base];
        if ( gearIndex( it ) != 0 || ( b.m_hero >= 0 && b.m_hero != heroIndex() ) ) continue;
        DamageE kind = (DamageE)weaponDamage( it );
        if ( resist( f, kind ) >= 100 || ( lead >= 0 && resist( m_foes[lead], kind ) >= 100 ) ) continue;
        if ( itemValue( it ) > worth ) worth = itemValue( it ), pick = i;
    }
    if ( pick >= 0 ) equip( pick );
}

void Game::standReport()
{
    int r, c;
    m_level.cellOf( m_pos, r, c );
    std::string about, near;
    for ( int y = r - 2; y <= r + 2; ++y, about += "/" )
        for ( int x = c - 3; x <= c + 3; ++x )
        {
            const int k = y * m_level.cols() + x;
            about += !m_level.walkable( y, x ) ? '#' : m_blocked.count( k ) ? 'x' : '.';
        }
    for ( const Prop &q : m_level.m_props )
        if ( const float d = Vector2Distance( { q.m_pos.x, q.m_pos.z }, { m_pos.x, m_pos.z } ) - q.m_radius;
             d < 1.0f && q.m_pos.y > -100.0f )
            near += TextFormat( " %.1f,%.1f(%.1f)", q.m_pos.x, q.m_pos.z, q.m_radius );
    TraceLog( LOG_WARNING, "STANDS: %s at %.1f,%.1f cell %d,%d t=%.0f waypoint %d/%d talk %d menu %d use %d move %.1f,%.1f"
                           " plan[%s] path %d:%d cells %s blocks%s",
              m_levelFile.c_str(), m_pos.x, m_pos.z, r, c, m_time, (int)m_waypoint, (int)m_level.m_route.size(),
              (int)( m_talk != nullptr ), m_menu, m_talkGoal, m_vel.x, m_vel.z, m_planNote.c_str(),
              (int)m_path.size(), m_path.empty() ? -1 : m_path.front(), about.c_str(), near.c_str() );
}

void Game::autopilot( float dt, GameInput &in )
{
    in = GameInput();
    if ( m_dead || m_finished || m_scene > 0 ) return;
    if ( Vector3Distance( m_pos, m_standAt ) > 2.0f ) m_standAt = m_pos, m_standTime = 0.0f;
    m_standTime += dt;
    if ( m_standTime > 60.0f && m_standTime - dt <= 60.0f ) standReport();
    // In a hub: read every conversation through (the first answer each time), close the menus, talk to whom it names.
    if ( m_talk )
    {
        in.m_jump = true;
        return;
    }
    if ( m_menu )
    {
        if ( m_menu == 3 )
            in.m_jump = true;   // the lift: its first way
        else
            in.m_special = true;
        return;
    }
    if ( m_unstall ) unstall( dt );
    m_seekCool -= dt;
    std::stringstream talkTo( m_level.m_autotalk );
    std::string       who;
    m_talkGoal = -1;
    while ( talkTo >> who && m_talkGoal < 0 )
    {
        if ( m_fired.count( "talked." + who ) ) continue;
        bool waiting = false;
        for ( const NpcState &n : m_npcs )
        {
            if ( m_level.m_npcs[n.m_def].m_id != who || n.m_hidden ) continue;
            // Within sight: straight to them, then talk.
            Vector2 to = { n.m_pos.x - m_pos.x, n.m_pos.z - m_pos.z };
            float   dist = Vector2Length( to );
            // In a hub only who is in sight; in a fight's level whoever has stepped out (round the cover, too).
            if ( m_level.m_peaceful && ( dist > 10.0f || !los( Vector3Add( m_pos, { 0, 1.5f, 0 } ),
                                                               Vector3Add( n.m_pos, { 0, 1.5f, 0 } ) ) ) )
                break;
            if ( !m_level.m_peaceful && dist > 60.0f ) break;
            waiting = true;
            bool seen = los( Vector3Add( m_pos, { 0, 1.5f, 0 } ), Vector3Add( n.m_pos, { 0, 1.5f, 0 } ) );
            // (A channel of metal or a shaft between them: seen, but no way straight across.)
            seen = seen && !gapBetween( m_pos, n.m_pos );
            if ( dist > 1.8f && !m_level.m_peaceful && ( !seen || dist > 8.0f || ( dist > ( m_path.empty() ? 4.5f : 3.0f ) && m_standTime < 20.0f ) ) )
            {
                // Out of sight or far: the way there like any other (the planner goes to them, and round what stands
                // between); straight on only over the last steps, or where that way led nowhere.
                int nr, nc;
                m_level.cellOf( n.m_pos, nr, nc );
                if ( m_talkGoal != nr * m_level.cols() + nc ) m_planTimer = 0.0f;
                m_talkGoal = nr * m_level.cols() + nc;
                break;
            }
            if ( dist > 1.8f )
                in.m_move = Vector2Scale( to, 1.0f / dist );
            else if ( m_level.m_peaceful )
                in.m_use = true;
            else
                in.m_use = true, m_autoTalkTo = (int)( &n - m_npcs.data() );
            return;
        }
        if ( !waiting ) break;   // the next only once this one has been spoken to
    }
    int cols = m_level.cols();
    if ( m_waypoint < m_level.m_route.size() )
    {
        // A waypoint on the way counts from near by; the last one only when standing in it.
        // Close by for a quarter of a minute counts too (a foe, a prop or the suit's needs can keep it from the very
        // middle). One with a crate or a stall in its cell counts from beside it (the way goes round the
        // prop, so the hero only ever stands by it).
        auto   wp = m_level.m_route[m_waypoint];
        bool   last = m_waypoint + 1 >= m_level.m_route.size();
        size_t cell = (size_t)wp.first * m_level.cols() + wp.second;
        bool   prop = cell < m_propCells.size() && m_propCells[cell];
        float  near = prop ? 2.4f : ( last ? 0.6f : 1.6f );
        float  dist = Vector3Distance( m_pos, m_level.centre( wp.first, wp.second ) );
        m_wpClose = dist < ( last ? 3.0f : 3.4f ) ? m_wpClose + dt : 0.0f;
        if ( dist < near || m_wpClose > 15.0f ) ++m_waypoint, m_planTimer = 0.0f, m_wpClose = 0.0f;
    }
    m_planTimer -= dt;
    int r, c;
    m_level.cellOf( m_pos, r, c );
    // Over a shaft it keeps the way it jumped for (planned anew from up there it turned round in the air, for good).
    const bool flying = !m_ground && !m_path.empty() && m_level.cell( r, c ).m_kind == CellE::VOID;
    if ( m_planTimer <= 0.0f && !flying )
    {
        plan();
        m_planTimer = 0.5f;
    }
    while ( m_ground && !m_path.empty() && m_path.front() == r * cols + c ) m_path.erase( m_path.begin() );

    // Fight: aim at the nearest thing worth shooting, fire from the ground. One the weapon barely hurts (an eel and the
    // spark, a fiery guardian and the ember: a quarter gets through) comes last; is it the boss, close by or the only
    // one in sight, another weapon from the bag.
    Vector3 chest = Vector3Add( m_pos, { 0, 1.25f, 0 } );
    Target  best;
    float   bestDist = 1e9f, immuneDist = 1e9f;
    int     immune = -1;
    DamageE kind = heroDamage();
    for ( int i = 0; i < (int)m_foes.size(); ++i )
    {
        const Foe &f = m_foes[i];
        if ( !f.m_alive || !f.m_awake || f.m_hidden ) continue;
        float d = Vector3Distance( f.m_pos, m_pos );
        bool  barely = resist( f, kind ) >= 100;
        if ( d >= 18.0f || d >= ( barely ? immuneDist : bestDist ) ) continue;
        if ( !los( chest, targetPoint( { 0, i, {} } ) ) || rackInWay( chest, targetPoint( { 0, i, {} } ) ) ) continue;
        if ( barely )
            immuneDist = d, immune = i;
        else
            bestDist = d, best = { 0, i, {} };
    }
    m_swapCool -= dt;
    if ( immune >= 0 && m_swapCool <= 0.0f && ( immune == boss() || immuneDist < 8.0f || best.m_kind < 0 ) )
        autoSwap( immune );
    if ( best.m_kind < 0 && immune >= 0 ) best = { 0, immune, {} }, bestDist = immuneDist;
    // A swarm: its carriers first (they make the rest; the units only dive and pull away again).
    if ( m_swarmAwake && !m_swarmDone )
    {
        float hiveDist = 26.0f;
        for ( int id : m_hives )
        {
            const Foe &h = m_foes[id];
            float      d = Vector3Distance( h.m_pos, m_pos );
            if ( h.m_alive && d < hiveDist && los( chest, targetPoint( { 0, id, {} } ) ) )
                hiveDist = d, best = { 0, id, {} }, bestDist = d;
        }
    }
    // At the press the weak spots come first, unless a louse is close (for the hammer: in reach).
    float close = m_heroKind == HeroE::DORRA ? 2.5f : 6.0f;
    if ( ( best.m_kind < 0 || bestDist > close ) && m_pressActive && !m_pressDead && !m_pressDying )
        for ( int k = 1; k <= 3; ++k )
        {
            if ( k == 1 ) bestDist = 1e9f;
            if ( ( k == 1 && m_tank[0] <= 0.0f ) || ( k == 2 && m_tank[1] <= 0.0f ) ||
                 ( k == 3 && ( m_pressPose.m_shutter < 0.9f || m_core <= 0.0f ) ) )
                continue;
            Target t = { k, 0, {} };
            float  d = Vector3Distance( targetPoint( t ), m_pos );
            if ( d < bestDist && los( chest, targetPoint( t ) ) ) bestDist = d, best = t;
        }
    if ( ( best.m_kind < 0 || bestDist > close || motherLinked() ) && partsLive() )
        for ( int i = 0; i < (int)m_parts.size(); ++i )
        {
            if ( m_parts[i].m_hp <= 0.0f ) continue;
            Target t = { 5, i, {} };
            float  d = Vector3Distance( targetPoint( t ), m_pos );
            if ( ( best.m_kind != 5 || d < bestDist ) && d < 30.0f && los( chest, targetPoint( t ) ) )
                bestDist = d, best = t;
        }
    if ( m_hp < hpMax() * 0.4f && m_stims > 0 ) in.m_stim = true;
    autoSkills( in, best, bestDist );
    // Out of where a shell will land.
    for ( const Shell &sh : m_shells )
    {
        Vector2 away = { m_pos.x - sh.m_at.x, m_pos.z - sh.m_at.z };
        float   len = Vector2Length( away );
        if ( len > 4.0f || !m_ground ) continue;
        away = len > 0.1f ? Vector2Scale( away, 1.0f / len ) : Vector2{ 1.0f, 0.0f };
        if ( groundAt( { m_pos.x + away.x * 1.5f, 0.0f, m_pos.z + away.y * 1.5f } ) < -100.0f )
            away = { -away.y, away.x };
        in.m_move = away;
        if ( m_heroKind != HeroE::DORRA && best.m_kind >= 0 )
        {
            Vector3 p = targetPoint( best );
            in.m_stick = Vector2Normalize( { p.x - m_pos.x, p.z - m_pos.z } );
            in.m_fire = !m_overheat && m_heat < 92.0f;
        }
        return;
    }
    if ( m_heroKind != HeroE::DORRA && best.m_kind >= 0 )
    {
        Vector3 p = targetPoint( best );
        in.m_stick = Vector2Normalize( { p.x - m_pos.x, p.z - m_pos.z } );
        in.m_fire = m_ground && ( !m_overheat ) && m_heat < 92.0f;
    }

    // Move along the path; keep off the anvil while the ram is up; back off from a louse in the face.
    Vector3 o = m_pressModel.m_origin;
    bool    anvilDanger =
        m_pressActive && !m_pressDead && m_pressState >= 1 && fabsf( m_pos.x - o.x ) < 3.6f && m_pos.z < o.z + 6.0f;
    if ( anvilDanger )
    {
        in.m_move = { m_pos.x < o.x ? -1.0f : 1.0f, 1.0f };
        return;
    }
    // Stuck while wanting to go somewhere: half a second in some direction, then plan again.
    auto unstick = [&]()
    {
        m_stuckTimer += dt;
        if ( m_stuckTimer > 2.5f )
        {
            // Some way with floor under it (never off an edge). Stuck three times at one place on the way: that
            // cell is no way through for half a minute (a centrifuge, a prop in a narrow passage, a foe standing
            // there; for good, a few such cut a hero off in part 2), the planner looks for another.
            bool stuck = Vector3Distance( m_pos, m_lastPos ) < 0.4f && Vector2Length( in.m_move ) > 0.1f;
            if ( stuck )
            {
                m_stuckCount = Vector3Distance( m_pos, m_stuckAt ) < 1.5f ? m_stuckCount + 1 : 1;
                m_stuckAt = m_pos;
                if ( m_stuckCount >= 3 && !m_path.empty() )
                    m_stuckCells[m_path.front()] = m_time + 30.0f, m_stuckCount = 0;
            }
            if ( stuck )
                for ( int k = 0; k < 8; ++k )
                {
                    Vector2 dir = Vector2Normalize( { rnd() - 0.5f, rnd() - 0.5f } );
                    if ( groundAt( { m_pos.x + dir.x * 1.5f, 0.0f, m_pos.z + dir.y * 1.5f } ) < -100.0f ) continue;
                    m_unstick = 0.6f, m_unstickDir = dir, m_planTimer = 0.0f;
                    break;
                }
            m_lastPos = m_pos;
            m_stuckTimer = 0.0f;
        }
        if ( m_unstick > 0.0f )
        {
            m_unstick -= dt;
            in.m_move = m_unstickDir;
        }
    };
    // A frame's stomp about to come down within its reach: a roll out of it (the roll's moment untouchable takes it),
    // as a player who sees the leg go up does (part 2's autopilot stood in every one).
    for ( const Foe &f : m_foes )
        if ( f.m_alive && f.m_kind == FoeE::TAXATOR && f.m_state == FoeStateE::WINDUP && f.m_timer < 0.3f &&
             Vector3Distance( f.m_pos, m_pos ) < 5.5f && fabsf( m_pos.y - f.m_pos.y ) < 1.5f )
        {
            in.m_move = Vector2Normalize( { m_pos.x - f.m_pos.x + 1e-3f, m_pos.z - f.m_pos.z } );
            in.m_dodge = true;
            return;
        }
    bool flee = m_seekAir || ( m_flareState >= 1 && exposed( m_pos ) );   // air or cover first
    if ( m_heroKind == HeroE::DORRA && !flee && autopilotMelee( in, best, bestDist ) )
    {
        unstick();
        return;
    }
    if ( best.m_kind == 0 && bestDist < 2.5f && m_ground && m_heroKind != HeroE::DORRA && !motherLinked() )
    {
        // Back off, but never towards a shaft nor into a wall (in part 2 a shield bearer held a hero against a
        // sluice gate for good that way, its shield taking every shot): else aside, rolling past it.
        Vector3 f = m_foes[best.m_index].m_pos;
        Vector2 away = Vector2Normalize( { m_pos.x - f.x, m_pos.z - f.z } );
        Vector2 ways[3] = { away, { -away.y, away.x }, { away.y, -away.x } };
        Vector3 waist = Vector3Add( m_pos, { 0.0f, 1.0f, 0.0f } );
        for ( int k = 0; k < 3; ++k )
        {
            Vector3 to = { m_pos.x + ways[k].x * 1.2f, waist.y, m_pos.z + ways[k].y * 1.2f };
            if ( groundAt( to ) < -100.0f || !los( waist, to ) ) continue;
            in.m_move = ways[k];
            in.m_dodge = k > 0;
            return;
        }
    }
    if ( m_seekAir && m_path.empty() )
    {
        for ( const Vector3 &post : m_airPosts )
        {
            // At the air: the last steps right up to the post (its cell's middle can be just out of its reach).
            Vector2 to = { post.x - m_pos.x, post.z - m_pos.z };
            float   d = Vector2Length( to );
            if ( d > 5.0f ) continue;
            in.m_move = d > 1.2f ? Vector2Scale( to, 1.0f / d ) : Vector2{ 0.0f, 0.0f };
            return;
        }
        // In the lee already (out of the dose, the cold, the star): it waits there until the suit is full. On along
        // the way it went back into the open, and to the lee again, for minutes (part 2's Hedda in Lohe).
        if ( !m_metering )
        {
            in.m_move = { 0.0f, 0.0f };
            return;
        }
    }
    if ( m_path.empty() )
    {
        if ( liftOpen() && ( m_doorHalf <= 0.0f || m_doorOpen > 0.9f ) && Vector3Distance( m_pos, m_lift ) < 6.0f )
            in.m_move = Vector2Normalize( { m_lift.x - m_pos.x, m_lift.z - m_pos.z } );
        if ( m_waypoint < m_level.m_route.size() )
        {
            // In the waypoint's cell already: the last steps to its middle.
            Vector3 wp = m_level.centre( m_level.m_route[m_waypoint].first, m_level.m_route[m_waypoint].second );
            Vector2 to = { wp.x - m_pos.x, wp.z - m_pos.z };
            if ( Vector2Length( to ) > 0.2f ) in.m_move = Vector2Normalize( to );
        }
        if ( tugFighting() && m_waypoint >= m_level.m_route.size() )
        {
            Vector2 to = Vector2Normalize( { m_tugPos.x - m_pos.x, m_tugPos.z - m_pos.z } );
            float   side = fmodf( m_time, 6.0f ) < 3.0f ? 1.0f : -1.0f;
            Vector2 move = { -to.y * side, to.x * side };
            // Twelve metres off, or what the weapon reaches (Ione's swarm reaches less than the rifle).
            float keep = m_heroKind == HeroE::IONE ? fminf( 12.0f, m_stats.m_range * 0.55f ) : 12.0f;
            float dist = Vector3Distance( m_pos, m_tugPos );
            if ( dist < keep )
                move = Vector2Normalize( Vector2Subtract( move, to ) );
            else if ( m_heroKind == HeroE::IONE && dist > m_stats.m_range - 2.0f )   // only when out of reach
                move = Vector2Normalize( Vector2Add( move, Vector2Scale( to, 2.0f ) ) );
            if ( groundAt( { m_pos.x + move.x * 1.5f, 0.0f, m_pos.z + move.y * 1.5f } ) > -100.0f ) in.m_move = move;
        }
        int b = boss();
        if ( b >= 0 && m_waypoint >= m_level.m_route.size() )
        {
            // Round the boss at eight to twelve metres, the way changing now and then; never towards a shaft. A weak
            // point out of the weapon's reach (one on a catcher's far side, a short gun in the hand): closer in.
            Vector3 f = m_foes[b].m_pos;
            Vector2 to = { f.x - m_pos.x, f.z - m_pos.z };
            float   d = Vector2Length( to );
            if ( d > 1e-3f ) to = Vector2Scale( to, 1.0f / d );
            float   side = fmodf( m_time, 8.0f ) < 4.0f ? 1.0f : -1.0f;
            Vector2 move = { -to.y * side, to.x * side };
            bool    far = best.m_kind == 5 && Vector3Distance( chest, targetPoint( best ) ) > m_stats.m_range - 1.5f;
            if ( d > 12.0f || far ) move = Vector2Add( move, to );
            if ( d < 8.0f && !far ) move = Vector2Subtract( move, to );
            move = Vector2Normalize( move );
            if ( groundAt( { m_pos.x + move.x * 1.5f, 0.0f, m_pos.z + move.y * 1.5f } ) > -100.0f ) in.m_move = move;
        }
        unstick();
        return;
    }
    int     next = m_path.front();
    Vector3 to = m_level.centre( next / cols, next % cols );
    Vector2 d = { to.x - m_pos.x, to.z - m_pos.z };
    float   len = Vector2Length( d );
    if ( len > 1e-3f ) in.m_move = Vector2Scale( d, 1.0f / len );
    if ( !m_ground && m_vel.y < 0.0f && m_level.walkable( r, c ) && groundAt( m_pos ) > m_pos.y - 3.0f )
    {
        // Coming down over floor: land where one is (a plan made in the air would steer off a small island).
        Vector3 here = m_level.centre( r, c );
        Vector2 h = { here.x - m_pos.x, here.z - m_pos.z };
        in.m_move = Vector2Length( h ) > 0.3f ? Vector2Normalize( h ) : Vector2{ 0.0f, 0.0f };
    }
    // A shut door on the way: open it.
    const Cell &door = m_level.cell( next / cols, next % cols );
    if ( door.m_kind == CellE::DOOR && !door.m_open ) in.m_use = true;
    // A jump edge: take a run-up, jump at the brink, and do not shoot in the air.
    int nr = next / cols, nc = next % cols;
    if ( abs( nr - r ) + abs( nc - c ) > 1 && m_ground &&
         ( !m_level.m_space || m_level.m_below == "ocean" || m_level.m_below == "magma" ) )
    {
        in.m_fire = false;
        Vector3 ahead = Vector3Add( m_pos, { in.m_move.x * 0.6f, 0.0f, in.m_move.y * 0.6f } );
        float   speed = sqrtf( m_vel.x * m_vel.x + m_vel.z * m_vel.z );
        if ( m_runup > 0.0f )
        {
            m_runup -= dt;
            in.m_move = Vector2Negate( in.m_move );
        }
        else if ( groundAt( ahead ) < -100.0f )
        {
            if ( speed > 3.3f )
                in.m_jump = true, m_jumpFrom = r * cols + c, m_jumpTime = m_time;
            else
                m_runup = 0.45f;
        }
    }
    if ( !m_ground ) in.m_fire = false;
    {
        int hr, hc;
        m_level.cellOf( m_pos, hr, hc );
        for ( const Cut &k : m_cuts )
        {
            if ( k.m_fired ) continue;
            int  along = k.m_dr ? hr - k.m_r0 : hc - k.m_c0;
            bool on = along >= 0 && along < k.m_len && ( k.m_dr ? abs( hc - k.m_c0 ) <= 1 : abs( hr - k.m_r0 ) <= 1 );
            if ( !on ) continue;
            // Across the line, to the side with floor.
            Vector2 side = k.m_dr ? Vector2{ 1.0f, 0.0f } : Vector2{ 0.0f, 1.0f };
            int     off = k.m_dr ? hc - k.m_c0 : hr - k.m_r0;
            if ( off < 0 ||
                 ( off == 0 && groundAt( Vector3Add( m_pos, { side.x * 3.0f, 0.0f, side.y * 3.0f } ) ) < -100.0f ) )
                side = Vector2Negate( side );
            in.m_move = side;
            break;
        }
    }
    unstick();
}

void Game::update( float dt, const GameInput &inRaw )
{
    GameInput in = inRaw;
    m_rawMove = inRaw.m_move;
    m_rawNav = inRaw.m_navStep;
    m_hurtBy = "";
    // A level may open with a film, once per game; nothing moves while one plays.
    if ( !m_filmChecked )
    {
        m_filmChecked = true;
        std::string film = m_level.word( "film" );
        if ( !film.empty() && !m_progress.m_flags.count( "film." + film ) && startFilm( film ) )
            m_progress.m_flags.insert( "film." + film );
    }
    updateJournal( dt );
    if ( updateFilm( dt, inRaw ) ) return;
    // A level that opens with a card: nothing moves under it until it has been read (A, Enter or a click ends it).
    if ( m_intro > 0.0f )
    {
        if ( m_autoplay ) m_intro = 0.0f;
        m_intro -= dt;
        if ( ( in.m_confirm || in.m_jump || in.m_fire ) && m_intro > 1.0f && m_intro < IntroTime - 1.5f )
            m_intro = 1.0f;
        m_titleTimer = 0.0f;
        in = GameInput();
        dt = 0.0f;
    }
    if ( m_finished ) m_endTimer += dt;
    if ( updateEpilogue( dt, in ) ) in = GameInput(), dt = 0.0f;
    m_markT = fmaxf( 0.0f, m_markT - dt );
    m_time += dt;
    m_titleTimer = fmaxf( 0.0f, m_titleTimer - dt );
    updateSection( dt );
    mindPens( dt );
    // The camera turns about Corvin; the sticks and keys move him relative to it (the autopilot thinks in the world).
    m_camYaw += in.m_cameraTurn;
    if ( in.m_cameraReset ) m_camYaw = 0.0f;
    m_audio.m_yaw = m_camYaw;
    if ( m_autoplay )
        autopilot( dt, in );
    else
    {
        float   c = cosf( m_camYaw ), s = sinf( m_camYaw );
        Vector2 m = in.m_move;
        in.m_move = { m.x * c + m.y * s, -m.x * s + m.y * c };
    }
    if ( inRaw.m_map && !m_talk && !m_menu ) m_showMap = !m_showMap;   // in a talk the cross's up steps instead
    updateMap( dt );
    updateScene( dt, in );
    if ( updateUse( dt, in ) ) in = GameInput();
    if ( updateHub( dt, in ) ) in = GameInput();
    updateThrust( dt );
    updateAct34( dt, in );
    useSkills( dt, in );
    updateHero( dt, in );
    partnerTurn( dt );
    updateBoreHoles();
    updateFoes( dt * m_foeTempo );
    updateCalls( dt );
    updateAnomalies( dt );
    updateHazards( dt );
    updateAilments( dt );
    updateSwarm( dt );
    updateTale( dt );
    updateGear( dt );
    updateTug( dt );
    updateVault( dt );
    updateBreakables( dt );
    updateNewcomers( dt );
    updatePress( dt );
    updateEffects( dt );
    updateWorld( dt );
    updateElements( dt );
    for ( Stain &s : m_stains ) s.m_age += dt;
    updateLoot( dt );
    updateShots( dt );
    updateCargo( dt );
    updateIlka( dt );
    for ( auto &[i, speed] : m_parade )
    {
        Person &q = m_people[i];
        if ( fabsf( q.m_pos.x + speed * dt - m_pos.x ) > 8.0f ) speed = -speed;
        q.m_vel = { speed, 0.0f };
        q.m_pos.x += speed * dt;
        q.m_yaw = speed > 0.0f ? PI * 0.5f : -PI * 0.5f;
    }
    for ( auto &[k, speed] : m_paradeMen )
    {
        auto &[figure, p] = m_lined[k];
        if ( fabsf( p.m_pos.x + speed * dt - m_pos.x ) > 8.0f ) speed = -speed;
        p.m_pos.x += speed * dt;
        p.m_vel = { speed, 0.0f };
        p.m_yaw = speed > 0.0f ? PI * 0.5f : -PI * 0.5f;
        p.m_time += dt;
        figure->step( p, dt );
    }
    updateRefugees( dt );
    updateSkins( dt );
    updateExtras( dt );
    if ( m_partnerXp > 0 )
    {
        int xp = m_partnerXp;
        m_partnerXp = 0;
        gainXp( xp );
    }

    // The door opens with the level's event (the press dead, the bridge clear).
    // (Where the level ends otherwise - the white-out, the endings - the gate opens once the boss is down.)
    if ( m_doorHalf > 0.0f &&
         ( m_fired.count( m_level.m_gate ) || ( m_level.m_gate == "never" && m_fired.count( "bossdead" ) ) ) )
        m_doorOpen = fminf( 1.0f, m_doorOpen + dt * 0.5f );
    // The bridge is clear once all who held it are down; then the others come aboard, by the containers.
    if ( m_fired.count( "f" ) && !m_fired.count( "bridgeclear" ) )
    {
        bool held = false, any = false;
        for ( const Foe &f : m_foes )
            if ( f.m_group == 1 ) any = true, held = held || f.m_alive;
        if ( any && !held ) fire( "bridgeclear" );
    }
    if ( m_fired.count( "bridgeclear" ) )
        for ( Foe &f : m_foes )
            if ( f.m_hidden ) f.m_hidden = false, f.m_awake = true;
    // What a level says at its start; on a ship the alarm goes after it, or as soon as the hero leaves the start.
    if ( m_time > 0.8f ) fire( !m_level.m_back.empty() && m_fired.count( m_level.m_back ) ? "back" : "start" );
    if ( m_level.m_thrust && !m_fired.count( "alarm" ) && ( m_time > 13.0f || m_fired.count( "b" ) ) ) fire( "alarm" );

    // Lines and hints, one at a time.
    m_lineTimer -= dt;
    if ( m_lineTimer <= 0.0f )
    {
        m_line = nullptr;
        if ( !m_lineQueue.empty() )
        {
            m_line = m_lineQueue.front();
            m_lineQueue.erase( m_lineQueue.begin() );
            float spoken = speak( m_line->m_id );
            int   chars = GetCodepointCount( trAs( m_line->m_id, heroKey( m_heroKind ) ) );
            m_lineTimer = spoken > 0.0f ? spoken + 0.4f : 1.5f + 0.055f * (float)chars;
        }
    }
    m_hintTimer -= dt;
    if ( m_hintTimer <= 0.0f )
    {
        m_hint = nullptr;
        if ( !m_hintQueue.empty() )
        {
            m_hint = m_hintQueue.front();
            m_hintQueue.erase( m_hintQueue.begin() );
            m_hintTimer = fmaxf( 6.5f, 2.5f + 0.045f * (float)strlen( trAs( m_hint->m_id, heroKey( m_heroKind ) ) ) );
        }
    }

    // The camera follows a little ahead of where Corvin aims.
    // Ahead of where Corvin aims and runs. In the press's arena (only while he is inside it) it draws back and takes
    // the press into the picture -- but never so far that he would leave it.
    // Two at one screen: the middle between them, drawn back as they part.
    Vector3 focus = m_pos;
    float   apart = 0.0f;
    if ( m_partner && !m_dead )
    {
        Vector3 mate = partnerPos();
        apart = Vector3Distance( mate, m_pos );
        focus = Vector3Lerp( m_pos, mate, 0.5f );
    }
    Vector3 hero = Vector3Add( focus, { 0.0f, 1.0f, 0.0f } );
    Vector3 lead = { Clamp( m_vel.x * 0.35f, -1.5f, 1.5f ), 0.0f, Clamp( m_vel.z * 0.35f, -1.5f, 1.5f ) };
    Vector3 want = Vector3Add( Vector3Add( hero, Vector3Scale( m_aimDir, 1.2f ) ), lead );
    Vector3 o = m_pressModel.m_origin;
    bool    arena = o.x != 0.0f && m_pressActive && !m_pressDead && fabsf( m_pos.x - o.x ) < 21.0f && m_pos.z > o.z &&
                    m_pos.z < o.z + 30.0f;
    if ( arena ) want = Vector3Lerp( want, { o.x, 1.0f, o.z + 4.0f }, 0.5f );
    if ( m_scene == 1 || m_scene == 2 ) want = Vector3Lerp( hero, { m_scanner.x, 0.6f, m_scanner.z }, 0.5f );
    Vector3 off = Vector3Subtract( want, hero );
    float   reach = arena ? 7.0f : 3.0f;
    if ( Vector3Length( off ) > reach ) want = Vector3Add( hero, Vector3Scale( Vector3Normalize( off ), reach ) );
    m_camTarget = Vector3Lerp( m_camTarget, want, 1.0f - expf( -dt * 4.0f ) );
    // However the target lags, Corvin stays within the middle of the picture.
    Vector3 lag = Vector3Subtract( m_camTarget, hero );
    float   keep = arena ? 8.0f : 4.0f;
    if ( Vector3Length( lag ) > keep ) m_camTarget = Vector3Add( hero, Vector3Scale( Vector3Normalize( lag ), keep ) );
    float pull = arena ? 1.45f : ( m_scene == 1 || m_scene == 2 ? 0.7f : 1.0f );
    pull *= 1.0f + fmaxf( 0.0f, apart - 5.0f ) / 12.0f;
    // A large room that is one picture (a ship's bridge) is seen from farther off.
    int inRow, inCol;
    m_level.cellOf( m_pos, inRow, inCol );
    pull *= m_level.roomCamera( inRow, inCol );
    m_camPull += ( pull - m_camPull ) * fminf( 1.0f, dt * 1.5f );
    float   jolt = m_shake * m_shakeScale;
    Vector3 shake = { ( rnd() - 0.5f ) * jolt * 0.5f, ( rnd() - 0.5f ) * jolt * 0.3f, ( rnd() - 0.5f ) * jolt * 0.5f };
    m_cam.target = Vector3Add( m_camTarget, shake );
    // Kept clear of what stands in the way, as Dark Alliance's engine does: where the line from the hero to the camera
    // passes through a wall, a rock or a crown, the camera rises towards looking straight down -- quickly up, slowly
    // back -- and keeps its distance, until the hero is seen from the hips up. Where even that does not help (under a
    // crown, close behind the wall in front) or as long as it is not there yet, the cut-away round the hero opens,
    // softly; elsewhere nothing of the world is cut.
    const float zoom = m_zoom * m_level.m_near * m_camPull;
    float       horizontal = 8.1f * zoom, vertical = m_camRise * zoom;
    float       dist = sqrtf( horizontal * horizontal + vertical * vertical ), usual = atan2f( vertical, horizontal );
    auto        eye = [&]( Vector3 at, float pitch )
    {
        return Vector3Add( at, { sinf( m_camYaw ) * dist * cosf( pitch ), dist * sinf( pitch ),
                                 cosf( m_camYaw ) * dist * cosf( pitch ) } );
    };
    auto blocked = [&]( float pitch, float height )
    {
        // (A little nearer to the camera than the hero stands: pipes and ribs reach so far out of a wall.)
        Vector3 cam = eye( m_camTarget, pitch ), off = { sinf( m_camYaw ) * 0.4f, height, cosf( m_camYaw ) * 0.4f };
        bool    hidden = m_level.sightBlocked( Vector3Add( m_pos, off ), cam );
        if ( m_partner && !m_dead )
            hidden = hidden || m_level.sightBlocked( Vector3Add( partnerPos(), { 0.0f, 1.2f, 0.0f } ), cam );
        return hidden;
    };
    const float Steepest = 74.0f * DEG2RAD;
    float       lift = Steepest - usual;
    for ( int k = 0; k <= 4; ++k )
    {
        float pitch = usual + ( Steepest - usual ) * k / 4.0f;
        if ( !blocked( pitch, 0.55f ) )
        {
            lift = pitch - usual;
            break;
        }
    }
    m_camLift += ( lift - m_camLift ) * fminf( 1.0f, dt * ( lift > m_camLift ? 5.0f : 1.2f ) );
    const float cut = blocked( usual + m_camLift, 0.95f ) ? 1.0f : 0.0f;
    m_cutFade += ( cut - m_cutFade ) * fminf( 1.0f, dt * ( cut > m_cutFade ? 6.0f : 3.0f ) );
    m_cam.position = eye( m_cam.target, usual + m_camLift );
    // A dodge tilts the picture towards where it pushes.
    Vector3 look = Vector3Normalize( Vector3Subtract( m_cam.target, m_cam.position ) );
    Vector3 side = Vector3Normalize( Vector3CrossProduct( look, { 0.0f, 1.0f, 0.0f } ) );
    float   lean = Vector3DotProduct( thrust(), side ) / ThrustPeak * 0.06f;
    m_roll += ( lean - m_roll ) * fminf( 1.0f, dt * 3.0f );
    m_cam.up = Vector3Add( Vector3Scale( { 0.0f, 1.0f, 0.0f }, cosf( m_roll ) ), Vector3Scale( side, sinf( m_roll ) ) );
    m_cam.fovy = 38.0f;
    m_cam.projection = CAMERA_PERSPECTIVE;
    applyVista( dt );
    m_audio.update();
    updateMusic( dt );
}

Lighting Game::lighting() const
{
    Lighting L;
    L.m_sunDir = Vector3Normalize( { 0.3f, -1.0f, 0.2f } );
    L.m_sunColor = { 0, 0, 0 };
    L.m_spotPos = m_hero.lampPos();
    L.m_spotDir = m_hero.lampDir();
    // The helmet lamp; turned low where the place has its own light (it would burn out faces at arm's length).
    L.m_spotColor =
        m_dead ? Vector3{ 0, 0, 0 } : Vector3Scale( { 48.0f, 43.0f, 35.0f }, m_level.m_peaceful ? 0.2f : 1.0f );
    L.m_spotOuter = 30.0f;
    L.m_spotInner = 14.0f;
    L.m_spotRange = 26.0f;
    L.m_ambUp = m_level.m_ambUp;
    L.m_ambDown = m_level.m_ambDown;
    L.m_fog = m_level.m_fog;
    L.m_fogColor = m_level.m_fogColor;
    L.m_roomMin = { 0.0f, -PitDepth, 0.0f };
    L.m_roomMax = { m_level.cols() * CellSize, m_level.m_wallHeight, m_level.rows() * CellSize };
    if ( !m_level.m_view.empty() ) L.m_roomMin.y = 0.0f;   // no fog below a window in the floor
    if ( m_skyTex.id > 0 || m_ringMesh.vertexCount > 0 )
    {
        // Out there is vacuum. The red dwarf shines up through the window in the floor.
        L.m_roomMin.y = 0.0f;
        L.m_sunDir = Vector3Normalize( Vector3Subtract( m_ownPlume, starNow() ) );
        L.m_sunColor = { 2.6f, 0.75f, 0.3f };
        if ( Vector3Length( m_level.m_sunDir ) > 0.1f ) L.m_sunDir = Vector3Normalize( m_level.m_sunDir );
        if ( Vector3Length( m_level.m_sunColor ) > 0.01f ) L.m_sunColor = m_level.m_sunColor;
        float storm =
            m_flareState == 1 ? m_flareT / 8.0f : ( m_flareState == 2 ? 2.5f + 0.8f * sinf( m_time * 23.0f ) : 0.0f );
        L.m_sunColor = Vector3Scale( L.m_sunColor, 1.0f + storm );
        // (Where the station turns, the star is seen while it passes below the floor.)
        if ( m_level.m_turns > 0.0f ) L.m_sunColor = Vector3Scale( L.m_sunColor, Clamp( L.m_sunDir.y * 4.0f, 0.0f, 1.0f ) );
        // By day in a place out in the open the sun outshines the helmet lamp: three tenths of it (phase F4: its pool,
        // some two and a half times the sun's light three metres out, lit the Werft's shade as bright as its sunlit
        // yard, and the yard read flat).
        if ( !m_level.m_dark && !m_level.m_outdoorThemes.empty() && Vector3Length( m_level.m_sunColor ) > 1.0f )
            L.m_spotColor = Vector3Scale( L.m_spotColor, 0.3f );
        // Where the place lies out in the open under a sky with air, the shadows of clouds drift over it with the wind
        // (a vacuum has none).
        if ( !m_level.m_vacuum && !m_level.m_outdoorThemes.empty() )
        {
            Vector3 wind = Vector3Length( m_level.m_windDir ) > 0.1f ? m_level.m_windDir : Vector3{ 0.8f, 0.0f, 0.6f };
            L.m_clouds = { 0.42f, 1.0f / 30.0f, wind.x * 2.2f, wind.z * 2.2f };
        }
    }
    // The plants sway in the same wind (a level's own blows harder, its gusts bend them further); a vacuum has none.
    if ( !m_level.m_vacuum && !m_level.m_outdoorThemes.empty() )
    {
        bool    own = Vector3Length( m_level.m_windDir ) > 0.1f;
        Vector3 wind = own ? Vector3Normalize( m_level.m_windDir ) : Vector3{ 0.8f, 0.0f, 0.6f };
        L.m_wind = { wind.x, wind.z, own ? fmaxf( m_level.m_windStrength, 2.2f ) : 2.2f, Clamp( m_gust, 0.0f, 1.0f ) };
    }

    // A section on the night side of a world: little of the sun and the sky, and what there is cold.
    auto here = m_level.m_sections.find( m_section );
    if ( here != m_level.m_sections.end() && here->second.m_sun < 1.0f )
    {
        const float   k = here->second.m_sun;
        const Vector3 night = { 0.55f * k, 0.75f * k, 1.15f * k };
        L.m_sunColor = Vector3Multiply( L.m_sunColor, { k * k, k * k, k * k } );
        L.m_ambUp = Vector3Multiply( L.m_ambUp, night );
        L.m_ambDown = Vector3Multiply( L.m_ambDown, night );
        L.m_fogColor = Vector3Multiply( L.m_fogColor, night );
    }

    std::vector<PointLight> all;
    // (Half as strong in a place lit in pools, `lampgain`: round the hero it lit Velm's bar evenly, phase F3.)
    const float fill = m_level.m_lampReach < 1.0f ? 0.5f : 1.0f;
    all.push_back(
        { Vector3Add( m_pos, { 0.4f, 3.2f, 1.2f } ), 11.0f, Vector3Scale( { 13.0f, 11.5f, 10.0f }, fill ), 0.0f } );
    if ( m_partner )
        all.push_back( { Vector3Add( partnerPos(), { 0.4f, 3.2f, 1.2f } ), 9.0f, { 10.0f, 9.0f, 8.0f }, 0.0f } );
    // The ship's warning lights while it dodges; the scanner by Ilka, still warm.
    if ( m_thrustState > 0 && fmodf( m_time, 0.5f ) < 0.3f )
        all.push_back( { Vector3Add( m_pos, { 0.0f, 4.5f, 0.0f } ), 12.0f, { 16.0f, 7.0f, 1.0f }, 0.6f } );
    if ( m_ilka >= 0 && m_fired.count( "bridgeclear" ) )
        all.push_back( { Vector3Add( m_scanner, { 0.0f, 0.4f, 0.0f } ), 3.0f, { 6.0f, 0.6f, 0.3f }, 0.5f } );
    for ( const Shot &s : m_shotsInFlight )
        all.push_back( { s.m_pos, 3.0f,
                         s.m_kind == 1   ? Vector3{ 4.0f, 1.6f, 8.0f }
                         : s.m_kind == 2 ? Vector3{ 3.0f, 5.0f, 8.0f }
                         : s.m_kind == 3 ? Vector3{ 2.0f, 7.0f, 1.2f }
                                         : Vector3{ 8.0f, 2.0f, 0.6f },
                         1.0f } );
    for ( const Bolt &b : m_bolts ) all.push_back( { b.m_pos, 3.0f, { 9.0f, 4.0f, 1.0f }, 1.0f } );
    newLights( all );
    // The lift: red while the gate is shut, green when it waits.
    if ( m_liftMax.x > m_liftMin.x )
        all.push_back( { { m_lift.x, m_liftY + 3.0f, m_lift.z },
                         9.0f,
                         liftOpen() ? Vector3{ 4.0f, 22.0f, 9.0f } : Vector3{ 14.0f, 2.0f, 1.0f },
                         1.0f } );
    for ( size_t i = 0; i < m_level.m_lights.size(); ++i )
    {
        const LevelLight &l = m_level.m_lights[i];
        float             f = 1.0f;
        if ( l.m_flicker > 0.0f && hash1( (int)( m_time * 11.0f ) + (int)i * 31 ) > 0.72f ) f = 0.12f;
        // Warm lights (lamps with a flame's colour, fires) breathe a little, each in its own time, as Dark Alliance's
        // torches do; the cold ones (screens, strips) stay steady.
        float reach = l.m_radius;
        if ( l.m_color.x > l.m_color.z * 1.8f )
        {
            float t = m_time * 2.3f + i * 1.7f;
            float b = 0.5f * sinf( t ) + 0.3f * sinf( t * 2.7f + 1.3f ) + 0.2f * sinf( t * 6.1f + 0.4f );
            f *= 1.0f + 0.07f * b;
            reach *= 1.0f + 0.04f * b;
        }
        if ( i < m_lampDrain.size() ) f *= 1.0f - m_lampDrain[i];   // drunk by a lamp eater
        all.push_back( { l.m_pos, reach, Vector3Scale( l.m_color, f ), 1.0f, (int)i } );   // its mask: its index
    }
    for ( const Capsule &c : m_capsules )
        all.push_back( { Vector3Add( c.m_pos, { 0.0f, 1.6f, 0.0f } ), c.m_active ? 6.0f : 3.0f,
                         c.m_active ? Vector3{ 2.0f, 9.0f, 4.0f } : Vector3{ 0.3f, 1.5f, 0.6f }, 0.6f } );
    for ( const Flash &f : m_flashes )
        all.push_back( { f.m_pos, f.m_radius, Vector3Scale( f.m_color, f.m_life / f.m_max ), 1.0f } );
    for ( const Blob &b : m_blobs ) all.push_back( { b.m_pos, 4.0f, { 12.0f, 5.0f, 1.2f }, 1.0f } );
    for ( const Foe &f : m_foes )
        if ( f.m_alive && f.m_torch > 0.05f )
            all.push_back( { Vector3Add( f.m_pos, { sinf( f.m_yaw ) * 1.4f, 0.8f, cosf( f.m_yaw ) * 1.4f } ), 4.0f,
                             Vector3Scale( { 10.0f, 4.0f, 1.0f }, f.m_torch ), 1.0f } );
    Vector3 o = m_pressModel.m_origin;
    if ( o.x != 0.0f && !m_pressDead )
    {
        if ( m_pressPose.m_warn > 0.05f )
        {
            for ( float side : { -1.0f, 1.0f } )
                all.push_back( { { o.x + side * 7.5f, 7.0f, o.z + 0.4f },
                                 12.0f,
                                 Vector3Scale( { 20.0f, 1.5f, 0.6f }, m_pressPose.m_warn ),
                                 1.0f } );
            // The anvil itself glows red while the ram is up.
            all.push_back(
                { { o.x, 0.8f, o.z + 2.2f }, 6.0f, Vector3Scale( { 18.0f, 1.2f, 0.4f }, m_pressPose.m_warn ), 0.6f } );
        }
        for ( int s = 0; s < 2; ++s )
        {
            if ( m_tank[s] > 0.0f )
                all.push_back(
                    { { o.x + ( s ? 9.2f : -9.2f ), 2.4f, o.z + 2.0f }, 6.0f, { 1.5f, 5.0f, 10.0f }, 0.5f } );
            if ( m_pressPose.m_hatch[s] > 0.05f )
                all.push_back( { { o.x + ( s ? 4.6f : -4.6f ), 0.9f, o.z + 0.8f },
                                 5.0f,
                                 Vector3Scale( { 12.0f, 5.0f, 1.0f }, m_pressPose.m_hatch[s] ),
                                 0.8f } );
        }
        all.push_back( { { o.x, 3.4f, o.z + 0.8f },
                         8.0f,
                         Vector3Scale( { 16.0f, 6.0f, 1.2f }, 0.25f + m_pressPose.m_shutter ),
                         0.8f } );
    }
    Vector3 c = m_camTarget;
    std::sort( all.begin(), all.end(), [&]( const PointLight &a, const PointLight &b )
               { return Vector3DistanceSqr( a.m_pos, c ) < Vector3DistanceSqr( b.m_pos, c ); } );
    if ( all.size() > (size_t)MaxLights ) all.resize( MaxLights );
    L.m_points = all;
    // Caustics near the balls of water closest to the camera.
    std::vector<std::pair<float, Vector4>> balls;
    for ( const Water &wb : m_waters )
        balls.push_back( { Vector3DistanceSqr( wb.m_c, c ), { wb.m_c.x, wb.m_c.y, wb.m_c.z, wb.m_r * wb.m_grow } } );
    std::sort( balls.begin(), balls.end(), []( const auto &a, const auto &b ) { return a.first < b.first; } );
    for ( size_t i = 0; i < balls.size() && i < 8; ++i ) L.m_water.push_back( balls[i].second );
    return L;
}

void Game::drawParticles( Gfx &gfx )
{
    Vector3 fwd = Vector3Normalize( Vector3Subtract( m_cam.target, m_cam.position ) );
    Vector3 right = Vector3Normalize( Vector3CrossProduct( fwd, m_cam.up ) );
    Vector3 up = Vector3CrossProduct( right, fwd );
    auto    quad = [&]( Vector3 a, Vector3 b, Vector3 c, Vector3 d, Color col )
    {
        rlColor4ub( col.r, col.g, col.b, col.a );
        rlTexCoord2f( 0.0f, 0.0f );
        rlVertex3f( a.x, a.y, a.z );
        rlTexCoord2f( 0.0f, 1.0f );
        rlVertex3f( b.x, b.y, b.z );
        rlTexCoord2f( 1.0f, 1.0f );
        rlVertex3f( c.x, c.y, c.z );
        rlTexCoord2f( 1.0f, 0.0f );
        rlVertex3f( d.x, d.y, d.z );
    };
    auto billboard = [&]( Vector3 p, float s, Color col )
    {
        Vector3 r = Vector3Scale( right, s );
        Vector3 u = Vector3Scale( up, s );
        quad( Vector3Add( Vector3Subtract( p, r ), u ), Vector3Subtract( Vector3Subtract( p, r ), u ),
              Vector3Subtract( Vector3Add( p, r ), u ), Vector3Add( Vector3Add( p, r ), u ), col );
    };
    auto streak = [&]( Vector3 head, Vector3 tail, float w, Color col )
    {
        Vector3 axis = Vector3Subtract( head, tail );
        Vector3 side = Vector3CrossProduct( axis, fwd );
        if ( Vector3Length( side ) < 1e-5f ) side = right;
        side = Vector3Scale( Vector3Normalize( side ), w );
        Vector3 ext = Vector3Scale( Vector3Normalize( axis ), w );
        head = Vector3Add( head, ext );
        tail = Vector3Subtract( tail, ext );
        quad( Vector3Subtract( tail, side ), Vector3Add( tail, side ), Vector3Add( head, side ),
              Vector3Subtract( head, side ), col );
    };

    // Lit: the condensate swarms and the steam.
    gfx.beginParticles( 6.0f, true );
    rlSetTexture( m_dot.id );
    rlBegin( RL_QUADS );
    for ( const Drop &d : m_drops )
    {
        float   a = m_time * d.m_speed;
        Vector3 o = { d.m_off.x * cosf( a ) - d.m_off.z * sinf( a ),
                      d.m_off.y + 0.12f * sinf( m_time * 0.7f + d.m_phase ),
                      d.m_off.x * sinf( a ) + d.m_off.z * cosf( a ) };
        float   twinkle = 0.55f + 0.45f * sinf( m_time * 3.0f + d.m_phase * 7.0f );
        billboard( Vector3Add( d.m_centre, o ), d.m_size, { 220, 235, 255, (unsigned char)( 255 * twinkle ) } );
    }
    // Dust lying flat over the ground (kind 5; phase F5: as steam, kind 1, each stood up to the camera and the ground
    // cut it off in a straight line, the rings of a slam and the dust of a dash among them).
    auto flat = [&]( Vector3 p, float s, Color col )
    {
        quad( { p.x - s, p.y, p.z - s }, { p.x - s, p.y, p.z + s }, { p.x + s, p.y, p.z + s },
              { p.x + s, p.y, p.z - s }, col );
    };
    for ( const Particle &p : m_particles )
        if ( p.m_kind == 1 || p.m_kind == 5 )
        {
            Color c = p.m_color;
            c.a = (unsigned char)( c.a * sinf( PI * p.m_life / p.m_max ) );
            if ( p.m_kind == 1 )
                billboard( p.m_pos, p.m_size, c );
            else
                flat( Vector3Add( p.m_pos, { 0.0f, 0.03f, 0.0f } ), p.m_size, c );
        }
    rlEnd();
    rlSetTexture( 0 );
    gfx.endParticles();

    // Dark smoke (kind 6; phase F5: as steam, added and boosted six times, a power cell's smoke glowed as a white ball):
    // lit at its own strength and laid over the scene by its alpha.
    gfx.beginParticles( 1.0f, true, true );
    rlSetTexture( m_dot.id );
    rlBegin( RL_QUADS );
    for ( const Particle &p : m_particles )
        if ( p.m_kind == 6 )
        {
            Color c = p.m_color;
            c.a = (unsigned char)( c.a * sinf( PI * p.m_life / p.m_max ) );
            billboard( p.m_pos, p.m_size, c );
        }
        else if ( p.m_kind == 7 )
            streak( p.m_pos, Vector3Subtract( p.m_pos, Vector3Scale( p.m_vel, 0.022f ) ), p.m_size, p.m_color );
        else if ( p.m_kind == 8 )
        {
            Color c = p.m_color;
            c.a = (unsigned char)( c.a * p.m_life / p.m_max );
            billboard( p.m_pos, p.m_size, c );
        }
    rlEnd();
    rlSetTexture( 0 );
    gfx.endParticles();

    // Glowing: sparks, flashes, embers, tracers, molten blobs.
    gfx.beginParticles( 6.0f, false );
    rlSetTexture( m_dot.id );
    rlBegin( RL_QUADS );
    drawArcs( streak );
    for ( const Particle &p : m_particles )
    {
        float f = p.m_life / p.m_max;
        Color c = p.m_color;
        if ( p.m_kind == 0 )
        {
            c.a = (unsigned char)( 255 * fminf( 1.0f, f * 2.0f ) );
            streak( p.m_pos, Vector3Subtract( p.m_pos, Vector3Scale( p.m_vel, 0.035f ) ), p.m_size, c );
        }
        else if ( p.m_kind == 2 )
        {
            c.a = (unsigned char)( 255 * f );
            billboard( p.m_pos, p.m_size * ( 0.6f + 0.4f * f ), c );
        }
        else if ( p.m_kind == 3 )
        {
            c.a = (unsigned char)( 200 * f );
            billboard( p.m_pos, p.m_size, c );
        }
        else if ( p.m_kind == 4 )
        {
            c.a = (unsigned char)( c.a * sinf( PI * f ) );   // in and out again
            streak( p.m_pos, Vector3Subtract( p.m_pos, Vector3Scale( p.m_vel, 0.06f ) ), p.m_size, c );
        }
    }
    for ( const Tracer &t : m_tracers )
    {
        float f = t.m_life / 0.08f;
        streak( t.m_to, t.m_from, 0.025f, { 230, 245, 255, (unsigned char)( 255 * f ) } );
        streak( t.m_to, t.m_from, 0.09f, { 90, 160, 255, (unsigned char)( 120 * f ) } );
    }
    for ( const Blob &b : m_blobs )
    {
        billboard( b.m_pos, 0.12f, { 255, 220, 150, 255 } );
        billboard( b.m_pos, 0.35f, { 255, 120, 40, 120 } );
    }
    // Dorra's blast bolts, the carbines' bolts, and the laser of a carbine taking aim.
    for ( const Bolt &b : m_bolts )
    {
        billboard( b.m_pos, 0.1f, { 255, 230, 170, 255 } );
        billboard( b.m_pos, 0.3f, { 255, 140, 50, 140 } );
        streak( b.m_pos, Vector3Subtract( b.m_pos, Vector3Scale( b.m_vel, 0.05f ) ), 0.04f, { 255, 160, 60, 160 } );
    }
    for ( const Shot &s : m_shotsInFlight )
    {
        // A creature's shot in its own colour: shards violet, frost white-blue, acid green, a torpedo amber, webs
        // white, memories pale.
        const Color core[7] = { { 255, 235, 200, 255 }, { 230, 200, 255, 255 }, { 230, 245, 255, 255 },
                                { 210, 255, 170, 255 }, { 255, 230, 150, 255 }, { 245, 245, 250, 255 },
                                { 220, 235, 255, 255 } };
        const Color halo[7] = { { 255, 90, 40, 130 },  { 170, 90, 255, 140 }, { 120, 190, 255, 140 },
                                { 90, 220, 60, 140 },  { 255, 150, 40, 150 }, { 200, 220, 255, 110 },
                                { 120, 170, 255, 120 } };
        int         k = std::clamp( s.m_kind, 0, 6 );
        Vector3     tail = Vector3Subtract( s.m_pos, Vector3Scale( s.m_vel, k == 4 ? 0.12f : 0.045f ) );
        streak( s.m_pos, tail, k == 4 ? 0.07f : 0.03f, core[k] );
        streak( s.m_pos, tail, k == 4 ? 0.2f : 0.1f, halo[k] );
    }
    for ( const Foe &f : m_foes )
    {
        if ( !f.m_alive || f.m_hidden || f.m_kind != FoeE::GUNNER || f.m_aim <= 0.02f ) continue;
        Vector3 from = Vector3Add( f.m_pos, { sinf( f.m_yaw ) * 0.6f, 1.3f, cosf( f.m_yaw ) * 0.6f } );
        Vector3 to = Vector3Add( m_pos, { 0.0f, 1.2f, 0.0f } );
        Vector3 hit, n;
        if ( m_level.raycast( from, to, hit, n ) ) to = hit;
        unsigned char a = (unsigned char)( 200 * f.m_aim );
        streak( to, from, 0.012f, { 255, 40, 30, a } );
        billboard( to, 0.06f + 0.06f * f.m_aim, { 255, 60, 40, a } );
    }
    rlEnd();
    rlSetTexture( 0 );
    gfx.endParticles();
}

bool Game::posed( Vector3 at ) const
{
    // A figure's height and a shadow's length round it.
    Vector3 c = Vector3Add( at, { 0.0f, 1.0f, 0.0f } );
    for ( const Vector4 &p : m_poseView.m_planes )
        if ( p.x * c.x + p.y * c.y + p.z * c.z + p.w < -8.0f ) return false;
    return true;
}

void Game::render( Gfx &gfx, const RenderTexture2D *out )
{
    float  aspect = out ? (float)out->texture.width / out->texture.height : (float)GetScreenWidth() / GetScreenHeight();
    Matrix view = MatrixLookAt( m_cam.position, m_cam.target, m_cam.up );
    m_poseView =
        Gfx::frustum( MatrixMultiply( view, MatrixPerspective( m_cam.fovy * DEG2RAD, aspect, 0.5, 30000.0 ) ) );
    m_dynamic.clear();
    Figure::frame();
    Figure::ground( [this]( float x, float z ) { return groundAt( { x, 0.0f, z } ); } );
    if ( m_heroKind == HeroE::UNZU )
        poseUnzu( m_dynamic );
    else
        m_hero.pose( m_dynamic );
    posePartner( m_dynamic );
    for ( auto &[figure, pose] : m_lined ) figure->pose( pose, { -1.0f, 0.0f, 0.0f, 0.0f }, m_dynamic );
    poseCrew( m_dynamic );
    poseShip( m_dynamic );
    poseExtras( m_dynamic );
    poseHub( m_dynamic );
    poseUsables( m_dynamic );
    poseLoot( m_dynamic );
    poseIone( m_dynamic );
    poseGear( m_dynamic );
    poseFoes( m_dynamic );
    poseVariants( m_dynamic );
    poseNewcomers( m_dynamic );
    poseCreatures( m_dynamic );
    poseHazards( m_dynamic );
    poseWorld( m_dynamic );
    poseElements( m_dynamic );
    poseAct34( m_dynamic );
    poseTug( m_dynamic );
    poseVault( m_dynamic );
    poseBreakables( m_dynamic );
    poseBlood( m_dynamic );
    poseBlobs( m_dynamic );
    for ( const Foe &f : m_foes )
    {
        if ( !f.m_alive || human( f ) || newcomer( f ) || f.m_kind == FoeE::DRONE || f.m_kind == FoeE::SHELL ||
             f.m_kind == FoeE::CREATURE )
            continue;
        LousePose pose;
        pose.m_pos = f.m_pos;
        pose.m_yaw = f.m_yaw;
        pose.m_crouch = f.m_crouch;
        pose.m_air = !f.m_ground;
        pose.m_pitch = f.m_ground ? -0.15f * f.m_crouch : Clamp( f.m_vel.y * 0.15f, -0.5f, 0.5f );
        pose.m_crouch = fmaxf( pose.m_crouch, 0.8f * sinf( PI * f.m_motion.m_dip ) );
        pose.m_tip = tipped( f );
        pose.m_flash = f.m_flash;
        pose.m_torch = f.m_torch;
        pose.m_time = m_time + f.m_id;
        pose.m_flash = fmaxf( f.m_flash, f.m_fuse >= 0.0f && fmodf( f.m_fuse * 12.0f, 1.0f ) > 0.5f ? 0.6f : 0.0f );
        ( f.m_kind == FoeE::WELDER ? m_welder
                                   : ( f.m_kind == FoeE::SAW ? ( f.m_variant ? m_hound : m_saw )
                                                             : ( f.m_kind == FoeE::BOMBER ? m_bomber : m_louse ) ) )
            .draw( pose, f.m_legs, m_dynamic );
    }
    if ( m_pressModel.m_origin.x != 0.0f ) m_pressModel.draw( m_pressPose, m_dynamic );
    for ( const Capsule &c : m_capsules )
    {
        Matrix at = MatrixMultiply( MatrixRotateY( c.m_yaw ), MatrixTranslate( c.m_pos.x, c.m_pos.y, c.m_pos.z ) );
        for ( size_t i = 0; i < m_capsuleMeshes.size(); ++i )
        {
            Drawable d;
            d.m_mesh = m_capsuleMeshes[i];
            d.m_transform = at;
            d.m_surface = m_capsuleSurfaces[i] < 0 ? S_GLOW : m_capsuleSurfaces[i];
            if ( m_capsuleSurfaces[i] < 0 )
                d.m_emissive = c.m_active ? Vector4{ 0.4f, 3.0f, 1.0f, 0.0f } : Vector4{ 0.05f, 0.4f, 0.12f, 0.0f };
            m_dynamic.push_back( d );
        }
    }
    if ( m_doorHalf > 0.0f )
    {
        for ( Mesh m : m_doorFrame )
        {
            Drawable d;
            d.m_mesh = m;
            d.m_surface = S_HAZARD;
            d.m_transform = MatrixIdentity();
            m_dynamic.push_back( d );
        }
        for ( float side : { -1.0f, 1.0f } )
            for ( Mesh m : m_doorPanel )
            {
                Drawable d;
                d.m_mesh = m;
                d.m_surface = S_METAL;
                d.m_transform =
                    MatrixTranslate( m_door.x + side * m_doorHalf * ( 0.5f + m_doorOpen * 0.95f ), 0.0f, m_door.z );
                m_dynamic.push_back( d );
            }
    }
    for ( const Pickup &p : m_pickups )
    {
        if ( !p.m_alive ) continue;
        Matrix at = MatrixMultiply( MatrixRotateY( p.m_t * 1.5f ),
                                    MatrixTranslate( p.m_pos.x, p.m_pos.y + 0.08f * sinf( p.m_t * 3.0f ), p.m_pos.z ) );
        Drawable d;
        d.m_transform = at;
        if ( p.m_kind == 0 )
        {
            d.m_mesh = m_scrapMesh;
            d.m_surface = S_METAL;
            d.m_emissive = { 0.25f, 0.2f, 0.12f, 0.0f };
            m_dynamic.push_back( d );
        }
        else
        {
            d.m_mesh = m_stimMesh;
            d.m_surface = S_GLOW;
            d.m_emissive = p.m_kind == 2 ? Vector4{ 0.4f, 1.4f, 3.4f, 0.0f } : Vector4{ 0.4f, 3.0f, 0.8f, 0.0f };
            m_dynamic.push_back( d );
            d.m_mesh = m_stimCap;
            d.m_surface = S_METAL;
            d.m_emissive = { -1, 0, 0, 0 };
            m_dynamic.push_back( d );
        }
    }
    for ( const Debris &b : m_debris )
    {
        Drawable d;
        d.m_mesh = m_chunk;
        d.m_surface = S_RUST;
        d.m_transform =
            MatrixMultiply( MatrixRotateXYZ( b.m_rot ), MatrixTranslate( b.m_pos.x, b.m_pos.y, b.m_pos.z ) );
        d.m_spotShadow = false;
        m_dynamic.push_back( d );
    }
    // The lift: deck, posts and rails, its hazard rim, beacons red while the gate is shut, green when it waits.
    if ( m_liftMax.x > m_liftMin.x )
    {
        Matrix  at = MatrixTranslate( m_lift.x, m_liftY, m_lift.z );
        Vector4 beacon = liftOpen() ? Vector4{ 0.6f, 5.0f, 1.6f, 0.0f } : Vector4{ 5.0f, 0.4f, 0.2f, 0.0f };
        if ( liftOpen() && fmodf( m_time, 1.0f ) > 0.6f && !m_liftGoing ) beacon = { 0.1f, 1.0f, 0.3f, 0.0f };
        auto add = [&]( const std::vector<Mesh> &meshes, int surface, Vector4 glow )
        {
            for ( Mesh m : meshes )
            {
                Drawable d;
                d.m_mesh = m;
                d.m_surface = surface;
                d.m_transform = at;
                d.m_emissive = glow;
                m_dynamic.push_back( d );
            }
        };
        add( m_liftDeck, S_METAL, { -1, 0, 0, 0 } );
        add( m_liftRim, S_HAZARD, { -1, 0, 0, 0 } );
        add( m_liftBeacons, S_GLOW, beacon );
    }
    // The anvil glows red while the ram is up.
    Vector3 po = m_pressModel.m_origin;
    if ( po.x != 0.0f && m_pressPose.m_warn > 0.05f && !m_pressDead )
    {
        Drawable d;
        d.m_mesh = m_anvilGlow;
        d.m_surface = S_GLOW;
        d.m_transform = MatrixTranslate( po.x, 0.0f, po.z );
        float w = m_pressPose.m_warn;
        d.m_emissive = { 3.5f * w, 0.25f * w, 0.1f * w, 0.0f };
        m_dynamic.push_back( d );
    }

    Lighting L = lighting();
    gfx.m_sunShadows = m_skyTex.id > 0 || m_ringMesh.vertexCount > 0;
    gfx.m_cutCentre = Vector3Add( m_photo ? m_photoTarget : m_pos, { 0.0f, m_photo ? 0.2f : 1.2f, 0.0f } );
    // (Never quite shut: within some 0.9 m of the line to the hero what hangs over it, a corridor's pipes and the
    // lining over its wall, dissolves; phase F5: in the ship's corridors they hid the hero, whose sight line to the
    // camera, the walls' alone, was clear.)
    gfx.m_cutRadius = m_photo ? 2.6f : std::max( 2.6f * m_cutFade, 0.9f );
    gfx.m_exposure = 1.7f * m_brightness * m_viewLight;
    gradeFor( gfx );
    gfx.shadows( L, m_pos, { &m_static, &m_dynamic } );
    Texture2D  sky = m_skyTex.id > 0 ? m_skyTex : ( m_skyColorTex.id > 0 ? m_skyColorTex : m_dot );
    const bool storm = m_level.m_below == "clouds" && m_skyColorTex.id > 0;
    gfx.m_skyTurn = skyTurn();
    gfx.m_cloudSea = { m_level.m_windDir.x, m_level.m_windDir.z, m_lightning * 4.0f, storm ? 1.0f : 0.0f };
    gfx.m_cloudHaze = { powf( Clamp( m_level.m_skyColor.x, 0.0f, 1.0f ), 2.2f ) * 4.0f,
                        powf( Clamp( m_level.m_skyColor.y, 0.0f, 1.0f ), 2.2f ) * 4.0f,
                        powf( Clamp( m_level.m_skyColor.z, 0.0f, 1.0f ), 2.2f ) * 4.0f };
    if ( gfx.m_off & Gfx::OFF_VIEW ) sky = Texture2D{};   // (tests: nothing behind the scene)
    gfx.beginScene( m_cam, L, m_time, sky );
    gfx.prepass( { &m_static, &m_dynamic }, m_surfaces );
    gfx.draw( m_static, m_surfaces );
    gfx.draw( m_dynamic, m_surfaces );
    // The lamps' cones in the haze, as thick as the place's fog shows them (thinner where the air is thin), drawn by
    // the fog pass right after the fog; never quite gone (phase F2: in thin fog one hardly saw where the light came from).
    gfx.cones( m_level.m_cones, Clamp( m_level.m_fog.x * 40.0f + m_level.m_fog.y * 10.0f, 0.24f, 0.6f ) *
                                    ( m_level.m_vacuum ? 0.6f : 1.0f ) );
    gfx.fog();
    // The star, the ships' plumes and the ring glow by themselves: after the fog (it never lay over them), behind the
    // scene by its depth.
    const bool behind = !( gfx.m_off & Gfx::OFF_VIEW ), bits = !( gfx.m_off & Gfx::OFF_PARTICLES );   // (tests)
    if ( behind ) drawView( gfx ), drawAct34( gfx ), drawSea( gfx );
    if ( behind )
        for ( const Mesh &m : m_seaMeshes ) gfx.glass( m, MatrixIdentity(), 2.0f );
    if ( behind && m_glassMesh.vertexCount > 0 && !m_crust )
        gfx.glass( m_glassMesh, MatrixIdentity(), m_level.m_ice ? 1.0f : 0.0f );
    drawWater( gfx );
    drawIceShades( gfx );
    drawIceStains( gfx );
    if ( bits ) drawAir( gfx ), drawParticles( gfx );
    gfx.endScene();
    gfx.post( out );

    int w = out ? out->texture.width : GetScreenWidth();
    int h = out ? out->texture.height : GetScreenHeight();
    if ( out ) BeginTextureMode( *out );
    if ( !m_photo && !m_noHud ) drawHud( w, h );   // a photo or a film without it
    if ( out ) EndTextureMode();
}

void Game::drawHud( int w, int h )
{
    float s = textScale( h ) * m_hudScale;
    auto  text = [&]( const char *t, float x, float y, float size, Color c, bool centre = false )
    {
        Vector2 m = MeasureTextEx( m_font, t, size * s, 1.0f );
        Vector2 p = { centre ? x - m.x * 0.5f : x, y };
        DrawTextEx( m_font, t, { p.x + 2.0f * s, p.y + 2.0f * s }, size * s, 1.0f,
                    { 0, 0, 0, (unsigned char)( c.a * 0.8f ) } );
        DrawTextEx( m_font, t, p, size * s, 1.0f, c );
    };
    // Wraps to a width and draws centred lines; returns the height used.
    auto wrapped = [&]( const std::string &t, float x, float y, float size, float width, Color c )
    {
        std::vector<std::string> lines;
        std::string              line, word;
        auto                     flush = [&]()
        {
            std::string test = line.empty() ? word : line + " " + word;
            if ( MeasureTextEx( m_font, test.c_str(), size * s, 1.0f ).x > width && !line.empty() )
            {
                lines.push_back( line );
                line = word;
            }
            else
                line = test;
            word.clear();
        };
        for ( char ch : t )
        {
            if ( ch == ' ' )
                flush();
            else
                word += ch;
        }
        flush();
        if ( !line.empty() ) lines.push_back( line );
        for ( size_t i = 0; i < lines.size(); ++i )
            text( lines[i].c_str(), x, y + i * size * 1.25f * s, size, c, true );
        return lines.size() * size * 1.25f * s;
    };

    // Hurt: red at the edges.
    if ( m_hurtFlash > 0.0f )
    {
        unsigned char a = (unsigned char)( 100 * m_hurtFlash );
        DrawRectangleGradientV( 0, 0, w, h / 4, { 140, 0, 0, a }, { 140, 0, 0, 0 } );
        DrawRectangleGradientV( 0, h * 3 / 4, w, h / 4, { 140, 0, 0, 0 }, { 140, 0, 0, a } );
    }

    // The auto-aim's target: four corners.
    if ( m_target.m_kind >= 0 && !m_dead )
    {
        Vector2 p = GetWorldToScreenEx( targetPoint( m_target ), m_cam, w, h );
        float   r = 22.0f * s, l = 8.0f * s;
        Color   c = { 255, 190, 80, 200 };
        for ( int k = 0; k < 4; ++k )
        {
            float   sx = k & 1 ? 1.0f : -1.0f, sy = k & 2 ? 1.0f : -1.0f;
            Vector2 corner = { p.x + sx * r, p.y + sy * r };
            DrawLineEx( corner, { corner.x - sx * l, corner.y }, 2.0f * s, c );
            DrawLineEx( corner, { corner.x, corner.y - sy * l }, 2.0f * s, c );
        }
    }

    // The ship's dodges, the patrol out there, the last scene's dark and the clinic.
    drawShipHud( w, h, s );

    // The hero: health, the rifle's heat or the next blast bolt, stims, scrap.
    float x = 40.0f * s, y = h - 150.0f * s;
    float bw = 320.0f * s, bh = 14.0f * s;
    if ( m_scene < 2 )
    {
        DrawRectangle( (int)( x - 14 * s ), (int)( y - 14 * s ), (int)( 360 * s ), (int)( 124 * s ), { 0, 0, 0, 120 } );
        text( tr( std::string( "hero." ) + heroKey( m_heroKind ) ), x, y, 22, { 255, 200, 120, 230 } );
        DrawRectangle( (int)x, (int)( y + 32 * s ), (int)bw, (int)bh, { 40, 10, 10, 200 } );
        DrawRectangleGradientH( (int)x, (int)( y + 32 * s ), (int)( bw * m_hp / hpMax() ), (int)bh,
                                { 150, 20, 20, 255 }, { 230, 60, 40, 255 } );
        drawShieldHud( x, y, bw, s );
        DrawRectangle( (int)x, (int)( y + 54 * s ), (int)bw, (int)( 8 * s ), { 10, 20, 30, 200 } );
        if ( m_heroKind == HeroE::DORRA )
        {
            float ready = 1.0f - Clamp( m_boltTimer / BoltCooldown, 0.0f, 1.0f );
            Color c = ready >= 1.0f ? Color{ 255, 170, 60, 255 } : Color{ 140, 90, 40, 255 };
            DrawRectangle( (int)x, (int)( y + 54 * s ), (int)( bw * ready ), (int)( 8 * s ), c );
        }
        else
        {
            Color heat = m_overheat ? Color{ 255, 80, 30, 255 }
                                    : Color{ (unsigned char)( 80 + 175 * m_heat / 100 ),
                                             (unsigned char)( 200 - 80 * m_heat / 100 ),
                                             (unsigned char)( 255 - 200 * m_heat / 100 ), 255 };
            DrawRectangle( (int)x, (int)( y + 54 * s ), (int)( bw * m_heat / 100.0f ), (int)( 8 * s ), heat );
            if ( m_heroKind == HeroE::IONE )
            {
                // Ione: under the swarm's load, the takeover's readiness.
                float ready = 1.0f - Clamp( m_boltTimer / 9.0f, 0.0f, 1.0f );
                Color c = ready >= 1.0f ? Color{ 120, 230, 255, 255 } : Color{ 50, 100, 120, 255 };
                DrawRectangle( (int)x, (int)( y + 64 * s ), (int)( bw * ready ), (int)( 4 * s ), c );
            }
        }
        if ( m_overheat && fmodf( m_time, 0.4f ) < 0.25f )
        {
            const char *hot = trAs( "hud.overheat", heroKey( m_heroKind ) );
            text( hot, x + bw - MeasureTextEx( m_font, hot, 18 * s, 1.0f ).x, y + 4 * s, 18, { 255, 120, 60, 255 } );
        }
        text( TextFormat( tr( "hud.stock" ), m_stims, m_scrap ), x, y + 72 * s, 20, { 200, 220, 210, 230 } );
        drawAilments( x + 190 * s, y + 74 * s, s );
    }

    // The press: its bar in three parts (tank, core, tank), and a marker over each weak spot that can be hit now.
    if ( m_pressActive && !m_pressDead )
    {
        float tough = toughness( m_difficulty );
        float pw = 640.0f * s, px = w * 0.5f - pw * 0.5f, py = 40.0f * s, gap = 10.0f * s;
        float part = ( pw - 2.0f * gap ) / 3.0f;
        text( bossTitle( "boss.press" ), w * 0.5f, py - 4 * s, 24, { 255, 210, 150, 240 }, true );
        const float fill[3] = { m_tank[0] / ( TankHp * tough ), m_core / ( CoreHp * tough ),
                                m_tank[1] / ( TankHp * tough ) };
        const char *names[3] = { tr( "hud.tank" ), tr( "hud.core" ), tr( "hud.tank" ) };
        bool        coreOpen = m_pressPose.m_shutter > 0.85f;
        for ( int i = 0; i < 3; ++i )
        {
            float bx = px + i * ( part + gap );
            bool  hittable = i == 1 ? coreOpen : fill[i] > 0.0f;
            Color lo = i == 1 ? Color{ 200, 80, 20, 255 } : Color{ 40, 120, 220, 255 };
            Color hi = i == 1 ? Color{ 255, 170, 60, 255 } : Color{ 120, 200, 255, 255 };
            DrawRectangle( (int)bx, (int)( py + 26 * s ), (int)part, (int)( 12 * s ), { 30, 10, 0, 200 } );
            DrawRectangleGradientH( (int)bx, (int)( py + 26 * s ), (int)( part * Clamp( fill[i], 0.0f, 1.0f ) ),
                                    (int)( 12 * s ), lo, hi );
            if ( i == 1 && !coreOpen )
                DrawRectangle( (int)bx, (int)( py + 26 * s ), (int)part, (int)( 12 * s ), { 0, 0, 0, 150 } );
            text( names[i], bx + part * 0.5f, py + 42 * s, 16,
                  hittable ? Color{ 230, 230, 230, 220 } : Color{ 120, 120, 120, 180 }, true );
        }
        Vector3 o = m_pressModel.m_origin;
        float   pulse = 0.6f + 0.4f * sinf( m_time * 6.0f );
        auto    marker = [&]( Vector3 p, Color c )
        {
            Vector2 q = GetWorldToScreenEx( p, m_cam, w, h );
            float   r = ( 16.0f + 6.0f * pulse ) * s;
            DrawPolyLinesEx( q, 4, r, 45.0f, 3.0f * s, c );
            DrawPolyLinesEx( q, 4, r * 0.45f, 45.0f, 2.0f * s, c );
        };
        for ( int side = 0; side < 2; ++side )
            if ( m_tank[side] > 0.0f )
                marker( { o.x + ( side ? 9.2f : -9.2f ), 5.4f, o.z + 0.5f },
                        { 120, 200, 255, (unsigned char)( 255 * pulse ) } );
        if ( coreOpen ) marker( { o.x, 3.4f, o.z }, { 255, 170, 60, (unsigned char)( 255 * pulse ) } );
    }

    drawFoeHud( w, h, s );
    drawWorldHud( w, h, s );
    drawPartnerHud( w, h, s );
    drawElementsHud( w, h, s );
    drawAct34Hud( w, h, s );
    drawTaleHud( w, h, s );
    drawSwarmHud( w, h, s );
    drawTugHud( w, h, s );
    drawVaultHud( w, h, s );

    // A hint, the level's title, the subtitles.
    if ( m_hint )
    {
        float       a = Clamp( m_hintTimer * 2.0f, 0.0f, 1.0f );
        bool        bar = ( m_pressActive && !m_pressDead ) || ( boss() >= 0 && m_foes[boss()].m_awake ) || partsLive();
        float       hy = ( bar ? 125.0f : 50.0f ) * s;
        // Over as many lines as it needs at half the screen's width (long ones ran off both sides).
        std::stringstream        words( trAs( m_hint->m_id, heroKey( m_heroKind ) ) );
        std::vector<std::string> lines( 1 );
        float                    wide = 0.0f;
        auto                     width = [&]( const std::string &l ) { return MeasureTextEx( m_font, l.c_str(), 24 * s, 1.0f ).x; };
        for ( std::string word; words >> word; )
        {
            const std::string longer = lines.back().empty() ? word : lines.back() + " " + word;
            if ( !lines.back().empty() && width( longer ) > w * 0.5f )
                lines.push_back( word );
            else
                lines.back() = longer;
        }
        for ( const std::string &l : lines ) wide = fmaxf( wide, width( l ) );
        const float high = 30.0f * s;
        DrawRectangle( (int)( w * 0.5f - wide * 0.5f - 18 * s ), (int)( hy - 10 * s ), (int)( wide + 36 * s ),
                       (int)( high * (float)lines.size() + 14 * s ), { 0, 0, 0, (unsigned char)( 150 * a ) } );
        for ( size_t i = 0; i < lines.size(); ++i )
            text( lines[i].c_str(), w * 0.5f, hy + high * (float)i, 24, { 230, 235, 240, (unsigned char)( 255 * a ) }, true );
    }
    if ( m_titleTimer > 0.0f )
    {
        float a = Clamp( fminf( ( 6.0f - m_titleTimer ) * 1.5f, m_titleTimer * 0.8f ), 0.0f, 1.0f );
        text( tr( m_level.m_act ), w * 0.5f, h * 0.30f, 26, { 255, 190, 120, (unsigned char)( 220 * a ) }, true );
        text( tr( m_level.m_name ), w * 0.5f, h * 0.30f + 36 * s, 64, { 240, 235, 230, (unsigned char)( 255 * a ) },
              true );
        drawAnomalies( w, h, h * 0.30f + 124 * s, (unsigned char)( 240 * a ) );
    }
    if ( ( m_sectionTimer > 0.0f || m_roomTimer > 0.0f ) && m_titleTimer <= 0.0f )
    {
        // The room one has come into, over it the section it lies in, for a moment.
        auto        sec = m_level.m_sections.find( m_section );
        std::string room = "room." + m_room;
        const bool  named = !m_room.empty() && hasText( room );
        const float left = named ? m_roomTimer : m_sectionTimer, all = named ? 3.5f : 4.0f;
        const float a = Clamp( fminf( ( all - left ) * 3.0f, left ), 0.0f, 1.0f );
        if ( sec != m_level.m_sections.end() )
            text( TextFormat( "%s %d  ·  %s", tr( "ui.section" ), m_section, tr( sec->second.m_name ) ), w * 0.5f,
                  h * 0.19f, named ? 22 : 30, { 220, 214, 204, (unsigned char)( 215 * a ) }, true );
        if ( named )
            text( tr( room ), w * 0.5f, h * 0.19f + 26 * s, 42, { 246, 240, 230, (unsigned char)( 245 * a ) }, true );
    }
    if ( m_line && !m_talk && !m_menu )
    {
        float       a = Clamp( m_lineTimer * 3.0f, 0.0f, 1.0f );
        std::string speaker = m_line->m_speaker == "hero" ? heroKey( m_heroKind ) : m_line->m_speaker;
        std::string who = tr( "speaker." + speaker );
        for ( char &ch : who ) ch = (char)toupper( (unsigned char)ch );
        float ly = h - 190.0f * s;
        // The speaker's face beside the line, where there is one.
        if ( const Texture2D *face = portrait( speaker ) )
        {
            float size = 92.0f * s, px = w * 0.5f - w * 0.275f - size - 18.0f * s;
            DrawTexturePro( *face, { 0, 0, (float)face->width, (float)face->height }, { px, ly - 4.0f * s, size, size },
                            { 0, 0 }, 0.0f, { 255, 255, 255, (unsigned char)( 255 * a ) } );
            DrawRectangleLinesEx( { px, ly - 4.0f * s, size, size }, 2.0f * s,
                                  { 255, 180, 100, (unsigned char)( 120 * a ) } );
        }
        float big = m_subtitleScale;
        text( who.c_str(), w * 0.5f, ly, 22 * big, { 255, 190, 110, (unsigned char)( 255 * a ) }, true );
        wrapped( trAs( m_line->m_id, heroKey( m_heroKind ) ), w * 0.5f, ly + 30 * s * big, 28 * big, w * 0.55f,
                 { 245, 242, 236, (unsigned char)( 255 * a ) } );
    }

    // Death, the way down, and the end.
    if ( m_dead )
    {
        float a = Clamp( ( m_deadTimer - 0.5f ) / 1.2f, 0.0f, 1.0f );
        DrawRectangle( 0, 0, w, h, { 0, 0, 0, (unsigned char)( 255 * a ) } );
        if ( m_fallen ) drawFallenCard( w, h, s );
    }
    if ( m_liftGoing && !m_finished )
    {
        float a = Clamp( ( -m_liftY - 4.0f ) / 6.0f, 0.0f, 1.0f );
        DrawRectangle( 0, 0, w, h, { 0, 0, 0, (unsigned char)( 255 * a ) } );
    }
    if ( !m_finished && liftOpen() && !m_liftGoing && m_liftWait > 0.0f )
        text( tr( "hud.lift" ), w * 0.5f, h * 0.62f, 26, { 160, 255, 190, 230 }, true );
    if ( m_finished && autoAdvance() )
        DrawRectangle( 0, 0, w, h, { 0, 0, 0, (unsigned char)( 255 * Clamp( m_endTimer, 0.0f, 1.0f ) ) } );
    else if ( m_finished && m_whiteT <= 0.0f && m_card < 0 )
    {
        float a = Clamp( m_endTimer / 2.0f, 0.0f, 1.0f );
        DrawRectangle( 0, 0, w, h, { 0, 0, 0, (unsigned char)( 225 * a ) } );
        unsigned char ta = (unsigned char)( 255 * Clamp( m_endTimer - 1.0f, 0.0f, 1.0f ) );
        text( tr( m_level.m_act ), w * 0.5f, h * 0.34f, 26, { 255, 190, 120, ta }, true );
        text( tr( m_level.m_name ), w * 0.5f, h * 0.34f + 36 * s, 60, { 240, 235, 230, ta }, true );
        text( TextFormat( tr( "hud.summary" ), (int)m_time / 60, (int)m_time % 60, m_scrap, m_kills ), w * 0.5f,
              h * 0.34f + 120 * s, 26, { 210, 215, 220, ta }, true );
        text( tr( next().empty() ? "hud.again" : "hud.next" ), w * 0.5f, h * 0.34f + 180 * s, 22, { 160, 165, 170, ta },
              true );
    }
    // The map over the game, when asked for.
    if ( m_showMap && !m_talk && !m_menu && m_reading.empty() && !m_finished )
        drawMap( { w * 0.16f, h * 0.1f, w * 0.68f, h * 0.72f }, 0.8f, s );
    else if ( m_minimap && !m_talk && !m_menu && m_reading.empty() && !m_finished && m_intro <= 0.0f &&
              !m_film.playing() )
        drawMinimap( w, h, s );
    // The hub's people: the prompt, a conversation, Ottla's stims, Kiri's workshop; doors, lockers, terminals.
    drawHubHud( w, h, s );
    drawUseHud( w, h, s );
    drawLootHud( w, h, s );
    drawEndCard( w, h, s );
    drawAward( w, h, s );
    drawFilm( w, h, s );
    if ( m_film.playing() && !m_filmKey.empty() )
    {
        // The film's subtitle: who, then what, over the lower picture (as a level's lines).
        std::string who = tr( "speaker." + m_filmWho );
        for ( char &ch : who ) ch = (char)toupper( (unsigned char)ch );
        float ly = h - 150.0f * s, big = m_subtitleScale;
        text( who.c_str(), w * 0.5f, ly, 22 * big, { 255, 190, 110, 255 }, true );
        wrapped( spoken( m_filmKey ), w * 0.5f, ly + 30 * s * big, 28 * big, w * 0.6f, { 245, 242, 236, 255 } );
    }

    if ( m_intro > 0.0f && !m_film.playing() )
    {
        // The opening card: black, the act and the name, then what has brought the hero here, a paragraph at a time.
        float a = Clamp( m_intro, 0.0f, 1.0f ), t = IntroTime - m_intro;
        DrawRectangle( 0, 0, w, h, { 0, 0, 0, (unsigned char)( 255 * a ) } );
        auto fade = [&]( float from ) { return (unsigned char)( 255 * a * Clamp( ( t - from ) * 1.2f, 0.0f, 1.0f ) ); };
        float top = h * 0.22f;
        text( tr( m_level.m_act ), w * 0.5f, top, 26, { 255, 190, 120, fade( 0.3f ) }, true );
        text( tr( m_level.m_name ), w * 0.5f, top + 36 * s, 60, { 240, 235, 230, fade( 0.3f ) }, true );
        top += 150 * s;
        std::string       intro = tr( m_level.m_intro ), part;
        std::stringstream parts( intro );
        for ( int i = 0; std::getline( parts, part, '|' ); ++i )
            top += wrapped( part, w * 0.5f, top, 30, w * 0.56f, { 215, 210, 200, fade( 1.5f + i * 2.5f ) } ) + 24 * s;
        text( tr( "talk.next" ), w * 0.5f, h * 0.9f, 20, { 150, 150, 150, fade( 4.0f ) }, true );
    }
}

std::string Game::report() const
{
    char        buf[1024];
    std::string parts;
    for ( const BossPart &q : m_parts ) parts += TextFormat( "%.0f/", fmaxf( 0.0f, q.m_hp ) );
    // Things broken of those that break.
    if ( m_laterStats[0] + m_laterStats[1] + m_laterStats[3] + m_laterStats[4] + m_laterStats[5] )
        parts += TextFormat( " later=marked:%d,drawn:%d,domes:%d,shot:%d,turrets:%d,slag:%d", m_laterStats[0], m_laterStats[1], m_laterStats[5],
                             m_laterStats[2], m_laterStats[3], m_laterStats[4] );
    if ( m_newStats[0] + m_newStats[2] + m_newStats[3] + m_newStats[4] + m_newStats[5] + m_freedCount )
        parts += TextFormat( " new=thrown:%d,onfoes:%d,foam:%d,lamps:%d,arc:%d,echo:%d,freed:%d,raised:%d", m_newStats[0],
                             m_newStats[1], m_newStats[2], m_newStats[3], m_newStats[4], m_newStats[5], m_freedCount,
                             m_newStats[6] );
    if ( !m_breakables.empty() )
    {
        int broken = 0;
        for ( const Breakable &b : m_breakables ) broken += b.m_alive ? 0 : 1;
        parts += TextFormat( " broke=%d/%d", broken, (int)m_breakables.size() );
    }
    // Who waits to be spoken to: where, hidden, spoken to.
    for ( const NpcState &n : m_npcs )
    {
        const std::string &id = m_level.m_npcs[n.m_def].m_id;
        parts += TextFormat( " %s@%.0f,%.0f%s%s", id.c_str(), n.m_pos.x, n.m_pos.z, n.m_hidden ? "(h)" : "",
                             m_fired.count( "talked." + id ) ? "(t)" : "" );
    }
    if ( m_talkGoal >= 0 )
        parts += TextFormat( " goal=%d,%d", m_talkGoal / m_level.cols(), m_talkGoal % m_level.cols() );
    if ( m_motherOn ) parts += m_motherAwake ? "awake" : "asleep";
    // A swarm: its carriers standing (and where), its units.
    if ( m_swarmOn )
    {
        int units = 0;
        for ( const Foe &f : m_foes )
            units += f.m_alive && ( ( f.m_kind == FoeE::DRONE && f.m_variant == 5 ) ||
                                    ( f.m_kind == FoeE::SAW && f.m_variant == 3 ) );
        parts += TextFormat( "swarm%d:", units );
        for ( int id : m_hives )
            if ( m_foes[id].m_alive )
                parts +=
                    TextFormat( "hive@%.0f,%.0f,%.0f/", m_foes[id].m_pos.x, m_foes[id].m_pos.y, m_foes[id].m_pos.z );
    }
    int alive = 0;
    for ( const Foe &f : m_foes ) alive += f.m_alive ? 1 : 0;
    snprintf(
        buf, sizeof( buf ),
        "hero=%s finished=%d time=%.0fs deaths=%d kills=%d shots=%d hp=%.0f scrap=%d stims=%d press=%s tanks=%.0f/%.0f "
        "core=%.0f alive=%d at=%.1f,%.1f waypoint=%d/%d scene=%d boss=%s(%.0f@%.0f,%.0f) level=%d path=%d lift=%d next=%d,%d read=%d o2=%.0f seek=%d out=%d parts=%s g=%d v=%.1f,%.1f,%.1f dash=%.2f",
        heroKey( m_heroKind ), m_finished ? 1 : 0, m_time, m_deaths, m_kills, m_shots, m_hp, m_scrap, m_stims,
        m_pressDead ? "dead" : ( m_pressActive ? "active" : "asleep" ), m_tank[0], m_tank[1], m_core, alive, m_pos.x,
        m_pos.z, (int)m_waypoint, (int)m_level.m_route.size(), m_scene,
        boss() >= 0 || tugFighting() ? "alive" : ( m_fired.count( "bossdead" ) ? "dead" : "none" ),
        boss() >= 0 ? m_foes[boss()].m_hp
                    : ( tugFighting() ? fmaxf( 0.0f, m_parts[0].m_hp ) + fmaxf( 0.0f, m_parts[1].m_hp ) +
                                            fmaxf( 0.0f, m_parts[2].m_hp )
                                      : 0.0f ),
        boss() >= 0 ? m_foes[boss()].m_pos.x : m_tugPos.x, boss() >= 0 ? m_foes[boss()].m_pos.z : m_tugPos.z,
        m_progress.m_heroLevel, (int)m_path.size(), liftOpen() ? 1 : 0,
        m_path.empty() ? -1 : m_path.front() / m_level.cols(), m_path.empty() ? -1 : m_path.front() % m_level.cols(),
        m_reading.empty() ? 0 : 1, m_oxygen, m_seekAir ? 1 : 0, m_outside ? 1 : 0, parts.c_str(), m_ground ? 1 : 0,
        m_vel.x, m_vel.y, m_vel.z, m_dash );
    // How the enemies fought together (foe-seconds): waiting, to cover, in cover, on a ledge, flanking.
    const int *t = m_tacticFrames;
    // The place's size: floor cells one can walk on, the route's length (m).
    int cells = 0;
    for ( int r = 0; r < m_level.rows(); ++r )
        for ( int c = 0; c < m_level.cols(); ++c ) cells += m_level.walkable( r, c ) ? 1 : 0;
    float route = 0.0f;
    for ( size_t i = 1; i < m_level.m_route.size(); ++i )
        route += CellSize * hypotf( (float)( m_level.m_route[i].first - m_level.m_route[i - 1].first ),
                                    (float)( m_level.m_route[i].second - m_level.m_route[i - 1].second ) );
    // The boss's gifts and how much it resists the hero's weapon; what the hero aims at (kind, part or foe with its
    // health and resistance).
    std::string gifts = "-", aim = "-";
    if ( boss() >= 0 )
    {
        const Foe &b = m_foes[boss()];
        gifts = TextFormat( "%d/%d,dmg=%d,resist=%d,ward=%.0f", b.m_affix, b.m_affix2, (int)heroDamage(),
                            resist( b, heroDamage() ), b.m_ward );
    }
    if ( m_target.m_kind == 0 && m_target.m_index >= 0 && m_target.m_index < (int)m_foes.size() )
    {
        const Foe &f = m_foes[m_target.m_index];
        aim = TextFormat( "%s@%.0f,%.0f/hp%.0f/r%d", foeNoun( f ), f.m_pos.x, f.m_pos.z, f.m_hp,
                          resist( f, heroDamage() ) );
    }
    else if ( m_target.m_kind > 0 )
    {
        Vector3 p = targetPoint( m_target );
        aim = TextFormat( "kind%d/%d@%.1f,%.1f,%.1f/d%.1f/reach%.0f", m_target.m_kind, m_target.m_index, p.x, p.y, p.z,
                          Vector3Distance( Vector3Add( m_pos, { 0.0f, 1.3f, 0.0f } ), p ), m_stats.m_range );
    }
    // The waypoint the autopilot goes for (its middle, its floor's height).
    Vector3 goal = m_waypoint < m_level.m_route.size()
                       ? m_level.centre( m_level.m_route[m_waypoint].first, m_level.m_route[m_waypoint].second )
                       : Vector3{ 0.0f, 0.0f, 0.0f };
    return std::string( buf ) + TextFormat( " tactics=%d/%d/%d/%d/%d cells=%d route=%.0f bossgifts=%s aim=%s "
                                            "goal=%.1f,%.1f,%.1f y=%.1f",
                                            t[1] / 60, t[2] / 60, t[3] / 60, t[4] / 60, t[5] / 60, cells, route,
                                            gifts.c_str(), aim.c_str(), goal.x, goal.y, goal.z, m_pos.y );
}

}   // namespace spaceopera
