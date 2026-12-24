/**
 * @file LevelSets.cpp
 * @brief   Rooms with a purpose: each room of a place with "sets 1" gets a role (a cookshop, a cold room, a guard's
 *          post) and the sets that belong to it, small scenes of pieces, decals and a lamp put together by hand.
 * @details assets/sets/<name>.txt hold them, one file a family (the format: loadSets). A set stands against a wall, in
 *          a corner or in the middle of its room, never in a doorway, never so that it closes a way. The pieces
 *          themselves are built here of the level's own surfaces (Level::piece).
 * @author  Rene Weller
 */
#include "Level.h"
#include "LevelPieces.h"
#include "Rig.h"

#include <raymath.h>

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <deque>
#include <map>
#include <set>
#include <sstream>
#include <string>

namespace spaceopera
{

namespace
{

const int DR[4] = { -1, 0, 1, 0 };   ///< north, east, south, west
const int DC[4] = { 0, 1, 0, -1 };

/** @brief One thing of a set: a piece, a decal on the floor or a lamp. */
struct SetItem
{
    enum KindE
    {
        PIECE,
        DECAL,
        LAMP
    } m_kind = PIECE;
    std::string m_name;             ///< the piece's or the decal's; a lamp's colour (key, accent, cold, fire, green)
    float       m_x = 0, m_z = 0;   ///< along the wall, out of it (m; in the middle: from the set's middle)
    float       m_y = 0;            ///< a lamp's height
    float       m_turn = 0;         ///< degrees
    float       m_size = 1.0f;      ///< a decal's width (m); a lamp's strength
    float       m_reach = 4.0f;     ///< a lamp's reach (m)
    int         m_variant = -1;     ///< a piece's variant (-1: by the place)
};

/** @brief A small scene. */
struct SetDef
{
    enum AnchorE
    {
        WALL,
        CORNER,
        EDGE,     ///< by the edge of a platform, open space behind it
        MIDDLE,   ///< in the room, a way left all round it
        FREE      ///< in the room, walls and other sets may stand right beside it
    } m_anchor = WALL;
    float                m_width = 2.0f;   ///< along the wall (m)
    float                m_depth = 1.0f;   ///< out of the wall (m)
    float                m_over = 0.0f;    ///< an edge's: so far out (m) must be open space (it hangs there, too)
    std::vector<SetItem> m_items;
};

/** @brief A set in a role: how often at most, and where in the room (else wherever there is room). */
struct RoleUse
{
    std::string m_name;
    std::string m_or;   ///< where it finds no place: this, smaller one ("or <set>")
    int         m_times = 1;
    bool        m_fixed = false;          ///< near a place of its own
    float       m_x = 0.5f, m_z = 0.5f;   ///< ... in the room's width and depth (0 west, north; 1 east, south)
};

/** @brief What a room is for: its sets, the first ones first. */
struct RoleDef
{
    std::string              m_name;
    uint64_t                 m_themes = 0;              ///< one bit per ThemeE
    int                      m_min = 0, m_max = 9999;   ///< the room's cells
    bool                     m_corridor = false;        ///< for corridors (else for rooms)
    std::vector<RoleUse>     m_sets;                    ///< its sets, the first ones first
    std::vector<std::string> m_fill;                    ///< in turn, as long as there is room
    std::vector<std::string> m_centre;                  ///< in turn into the widest bare square, while it is too wide
    std::string              m_family;                  ///< the file it is from
    std::string              m_lamp;                    ///< its wall lamps' colour ("": its section's)
    float                    m_gain = 1.0f;             ///< ... this much stronger
    float                    m_camera = 1.0f;           ///< the camera so much farther off in it
};

std::map<std::string, SetDef> g_sets;
std::vector<RoleDef>          g_roles;

/** @brief A number from the place's cells and a salt (0 .. 1). */
float roll01( int r, int c, unsigned salt )
{
    unsigned h = (unsigned)r * 374761393u + (unsigned)c * 668265263u + salt * 2246822519u;
    h = ( h ^ ( h >> 13 ) ) * 1274126177u;
    return ( ( h ^ ( h >> 16 ) ) & 0xffffu ) / 65535.0f;
}

}   // namespace

void Level::loadSets( const std::string &text, const std::string &family )
{
    // set <name> wall|corner|edge|middle|free <width> <depth> [over] (over: an edge's, the open space beside it)
    //   piece <name> <x> <z> [turn] [variant] / decal <name> <x> <z> <size> [turn] / lamp <colour> <x> <y> <z> <strength>
    //   <reach>
    // role <name> <theme,theme> <least cells> <most cells> [corridor]
    //   use <set> <times> [at <x> <z>] (0 .. 1 of the room: west to east, north to south; else where there is room)
    //   or <set> (after a use: where that finds no place) / centre <set> ... (in turn into too wide a bare square)
    //   fill <set> <set> ... (in turn, until no wall has room)
    //   light <colour> <gain> (its wall lamps') / camera <factor> (seen from so much farther off)
    SetDef            *set = nullptr;
    RoleDef           *role = nullptr;
    std::istringstream all( text );
    std::string        line;
    while ( std::getline( all, line ) )
    {
        std::istringstream in( line );
        std::string        word;
        if ( !( in >> word ) || word[0] == '#' ) continue;
        if ( word == "set" )
        {
            std::string name, anchor;
            in >> name >> anchor;
            set = &g_sets[name];
            *set = SetDef{};
            role = nullptr;
            set->m_anchor = anchor == "corner"   ? SetDef::CORNER
                            : anchor == "edge"   ? SetDef::EDGE
                            : anchor == "middle" ? SetDef::MIDDLE
                            : anchor == "free"   ? SetDef::FREE
                                                 : SetDef::WALL;
            in >> set->m_width >> set->m_depth;
            if ( !( in >> set->m_over ) ) set->m_over = 0.0f;
        }
        else if ( word == "role" )
        {
            RoleDef     def;
            std::string themes, one;
            in >> def.m_name >> themes >> def.m_min >> def.m_max;
            def.m_family = family;
            def.m_corridor = (bool)( in >> one ) && one == "corridor";
            std::istringstream list( themes );
            while ( std::getline( list, one, ',' ) )
            {
                int t = (int)themeNamed( one );
                if ( t >= 0 ) def.m_themes |= 1ull << t;
            }
            g_roles.push_back( def );
            role = &g_roles.back();
            set = nullptr;
        }
        else if ( word == "use" && role )
        {
            RoleUse     use;
            std::string where;
            in >> use.m_name >> use.m_times;
            if ( in >> where && where == "at" ) use.m_fixed = (bool)( in >> use.m_x >> use.m_z );
            role->m_sets.push_back( use );
        }
        else if ( word == "or" && role && !role->m_sets.empty() )
            in >> role->m_sets.back().m_or;
        else if ( word == "light" && role )
            in >> role->m_lamp >> role->m_gain;
        else if ( word == "camera" && role )
            in >> role->m_camera;
        else if ( word == "fill" && role )
        {
            std::string name;
            while ( in >> name ) role->m_fill.push_back( name );
        }
        else if ( word == "centre" && role )
        {
            std::string name;
            while ( in >> name ) role->m_centre.push_back( name );
        }
        else if ( set )
        {
            SetItem item;
            if ( word == "piece" )
            {
                in >> item.m_name >> item.m_x >> item.m_z;
                float turn = 0.0f;
                int   variant = -1;
                if ( in >> turn ) item.m_turn = turn;
                if ( in >> variant ) item.m_variant = variant;
            }
            else if ( word == "decal" )
            {
                item.m_kind = SetItem::DECAL;
                in >> item.m_name >> item.m_x >> item.m_z >> item.m_size;
                float turn = 0.0f;
                if ( in >> turn ) item.m_turn = turn;
            }
            else if ( word == "lamp" )
            {
                item.m_kind = SetItem::LAMP;
                in >> item.m_name >> item.m_x >> item.m_y >> item.m_z >> item.m_size >> item.m_reach;
            }
            else
                continue;
            set->m_items.push_back( item );
        }
    }
}

void Level::clearSets()
{
    g_sets.clear();
    g_roles.clear();
}

void Level::placeSets( const LevelSurfaces &s, DressKit &kit )
{
    if ( g_roles.empty() ) return;
    m_displayDefs = s.m_decals;
    // The rooms: their cells, the cells at their openings.
    struct RoomCells
    {
        std::vector<std::pair<int, int>> m_cells;
        std::vector<std::pair<int, int>> m_mouths;
        int                              m_theme = 0;
        bool                             m_corridor = false;
        std::string                      m_role;   ///< what the plan says it is ("": the best fit)
    };
    std::map<int, RoomCells> rooms;
    // By the plan, where there is one; else as the walls and doors divide the place.
    for ( size_t i = 0; i < m_roles.size(); ++i )
    {
        const RoleRect &a = m_roles[i];
        RoomCells       room;
        room.m_corridor = a.m_role == "-";
        if ( !room.m_corridor ) room.m_role = a.m_role;
        for ( int r = a.m_r0; r <= a.m_r1; ++r )
            for ( int c = a.m_c0; c <= a.m_c1; ++c )
            {
                if ( !walkable( r, c ) || cell( r, c ).m_kind == CellE::DOOR ) continue;
                room.m_cells.push_back( { r, c } );
                room.m_theme = (int)theme( r, c );
                for ( int d = 0; d < 4; ++d )
                {
                    int  nr = r + DR[d], nc = c + DC[d];
                    bool out = nr < a.m_r0 || nr > a.m_r1 || nc < a.m_c0 || nc > a.m_c1;
                    if ( cell( nr, nc ).m_kind == CellE::DOOR || ( out && walkable( nr, nc ) ) )
                    {
                        room.m_mouths.push_back( { r, c } );
                        break;
                    }
                }
            }
        if ( !room.m_cells.empty() ) rooms[(int)i] = room;
    }
    for ( int r = 1; m_roles.empty() && r + 1 < m_rows; ++r )
        for ( int c = 1; c + 1 < m_cols; ++c )
        {
            int id = roomOf( r, c );
            if ( id < 0 || !walkable( r, c ) ) continue;
            RoomCells &room = rooms[id];
            room.m_corridor = roomKind( r, c ) == ROOM_CORRIDOR;
            room.m_cells.push_back( { r, c } );
            room.m_theme = (int)theme( r, c );
            for ( int d = 0; d < 4; ++d )
            {
                int nr = r + DR[d], nc = c + DC[d];
                if ( cell( nr, nc ).m_kind == CellE::DOOR || ( walkable( nr, nc ) && roomOf( nr, nc ) != id ) )
                {
                    room.m_mouths.push_back( { r, c } );
                    break;
                }
            }
        }
    // What must stay free: whoever and whatever stands there, with a cell round the people and the finds.
    std::vector<unsigned char> taken( (size_t)m_rows * m_cols, 0 );
    auto                       at = [&]( int r, int c ) -> unsigned char                       &{ return taken[(size_t)r * m_cols + c]; };
    auto                       keep = [&]( int r, int c, int reach )
    {
        for ( int dr = -reach; dr <= reach; ++dr )
            for ( int dc = -reach; dc <= reach; ++dc )
                if ( r + dr >= 0 && c + dc >= 0 && r + dr < m_rows && c + dc < m_cols )
                    at( r + dr, c + dc ) |= dr == 0 && dc == 0 ? 5 : 1;   // (4: the very cell, not the one beside it)
    };
    // (Enemies, scrap and stims on a level floor make way: a set may take their cell, they stand beside it then.)
    auto yields = [&]( const Marker &m )
    {
        // (Aboard, where it is tight, so do the other shooters, and a lamp hangs over what stands below it.)
        return std::string( m_tight ? "$%^*?<LWETYUSH,\"'`-}AR" : "$%^*?LWETYUSH," ).find( m.m_kind ) !=
                   std::string::npos &&
               cell( m.m_row, m.m_col ).m_height == 0.0f;
    };
    for ( const Marker &m : m_markers )
        if ( !yields( m ) ) keep( m.m_row, m.m_col, m.m_kind == 'P' || ( m.m_kind == 'C' && !m_tight ) ? 1 : 0 );
    for ( const Npc &n : m_npcs ) keep( n.m_row, n.m_col, 1 );
    // (And the drone press: its bed, its tanks and its legs take thirteen cells by six.)
    for ( const Marker &m : m_markers )
        for ( int dr = -1; m.m_kind == 'B' && !m_roles.empty() && dr <= 4; ++dr )
            for ( int dc = -6; dc <= 6; ++dc ) keep( m.m_row + dr, m.m_col + dc, 0 );
    for ( const Thing &t : m_things ) keep( t.m_row, t.m_col, 1 );
    for ( const Fixed &f : m_fixed ) keep( f.m_row, f.m_col, 1 );
    // (So do the creatures that live there, in a place built to a plan.)
    auto moves = [&]( const Native &n ) { return !m_roles.empty() && cell( n.m_row, n.m_col ).m_height == 0.0f; };
    for ( const Native &n : m_natives )
        if ( !moves( n ) ) keep( n.m_row, n.m_col, 0 );
    for ( const Prop &p : m_props )
    {
        int r, c;
        cellOf( p.m_pos, r, c );
        if ( r >= 0 && c >= 0 && r < m_rows && c < m_cols ) at( r, c ) |= 5;
    }
    // What a set may stand on: a floor, an ice moon's clear ice (it holds from then on).
    auto ground = [&]( int r, int c )
    { return cell( r, c ).m_kind == CellE::FLOOR || ( m_ice && cell( r, c ).m_kind == CellE::GLASS ); };
    std::map<std::string, int> used;   // how often a role was given: the least used first
    int                        placed = 0;
    std::string                names;
    for ( auto &[id, room] : rooms )
    {
        int            cells = (int)room.m_cells.size(), r0 = room.m_cells[0].first, c0 = room.m_cells[0].second;
        const RoleDef *best = nullptr, *named = nullptr;
        float          bestScore = 1e9f;
        for ( const RoleDef &def : g_roles )
        {
            if ( !room.m_role.empty() && def.m_name == room.m_role )
            {
                // (Its file may have it twice: for small rooms and for a large hall.)
                if ( !named ) best = named = &def;
                if ( def.m_family != named->m_family || cells < def.m_min || cells > def.m_max ) continue;
                best = &def;
                break;
            }
            if ( named ) continue;
            if ( !( ( def.m_themes >> room.m_theme ) & 1u ) || cells < def.m_min || cells > def.m_max ||
                 def.m_corridor != room.m_corridor || ( !m_setFamily.empty() && def.m_family != m_setFamily ) )
                continue;
            float score = used[def.m_name] + roll01( r0, c0, 700u + (unsigned)( &def - g_roles.data() ) ) * 0.9f;
            if ( score < bestScore ) bestScore = score, best = &def;
        }
        if ( !best ) continue;
        ++used[best->m_name];
        names += " " + best->m_name;
        {
            // (For tools/look_sheet.py --rooms: a free cell near the room's middle.)
            float mr = 0.0f, mc = 0.0f, near = 1e9f;
            int   sr = r0, sc = c0;
            for ( auto [r, c] : room.m_cells ) mr += (float)r / cells, mc += (float)c / cells;
            for ( auto [r, c] : room.m_cells )
                if ( ground( r, c ) && cell( r, c ).m_kind != CellE::DOOR && hypotf( r - mr, c - mc ) < near )
                    near = hypotf( r - mr, c - mc ), sr = r, sc = c;
            if ( near < 1e8f )
                TraceLog( LOG_WARNING, "ROOM: %s %d %.0f,%.0f", best->m_name.c_str(), cells, ( sc + 0.5f ) * CellSize,
                          ( sr + 0.5f ) * CellSize + ( ground( sr + 1, sc ) && cell( sr + 1, sc ).m_kind != CellE::DOOR ? 2.0f : 0.0f ) );
        }
        // (In a room as small as aboard only the doorway itself: the way in is kept by open() below.)
        const bool small = m_tight && cells < 48;
        for ( auto [mr, mc] : room.m_mouths )
        {
            keep( mr, mc, small ? 0 : 1 );
            for ( int d = 0; d < 4 && !small; ++d )
                if ( walkable( mr + DR[d], mc + DC[d] ) ) at( mr + DR[d], mc + DC[d] ) |= 4;
        }
        int top = r0, bottom = r0, left = c0, right = c0;
        for ( auto [r, c] : room.m_cells )
            top = std::min( top, r ), bottom = std::max( bottom, r ), left = std::min( left, c ),
            right = std::max( right, c );
        std::set<std::pair<int, int>> own( room.m_cells.begin(), room.m_cells.end() );
        // Every way through the room stays open: from the first mouth to the others and to whatever stands in it.
        auto open = [&]()
        {
            if ( room.m_mouths.empty() ) return true;
            std::set<std::pair<int, int>>   seen = { room.m_mouths[0] };
            std::deque<std::pair<int, int>> todo = { room.m_mouths[0] };
            while ( !todo.empty() )
            {
                auto [r, c] = todo.front();
                todo.pop_front();
                for ( int d = 0; d < 4; ++d )
                {
                    std::pair<int, int> n = { r + DR[d], c + DC[d] };
                    if ( !own.count( n ) || ( at( n.first, n.second ) & 2 ) || !seen.insert( n ).second ) continue;
                    todo.push_back( n );
                }
            }
            for ( auto q : room.m_cells )
                if ( !( at( q.first, q.second ) & 2 ) && !seen.count( q ) ) return false;
            return true;
        };
        // (What a room is known by may stand right beside a thing or a person if there is no other place.)
        bool close = false;
        // (What a planned room is known by turns its back to the camera only where no other wall takes it.)
        const bool planned = !m_roles.empty();
        bool       faced = false;
        auto       freeCell = [&]( int r, int c )
        {
            return own.count( { r, c } ) && ( at( r, c ) & ( close ? 6 : 7 ) ) == 0 && ground( r, c ) &&
                   cell( r, c ).m_height == 0.0f;
        };
        // One set into the room, if it finds a place (the n-th of its kind).
        auto put = [&]( const std::string &name, int n, const RoleUse *use = nullptr ) -> bool
        {
            auto it = g_sets.find( name );
            if ( it == g_sets.end() ) return false;
            const SetDef &def = it->second;
            {
                // Every place it could stand: its cells, its frame. The walls the camera looks at first (north, then
                // the sides); behind a south wall one sees its back.
                struct Spot
                {
                    std::vector<std::pair<int, int>> m_cells;
                    Vector3                          m_at;
                    float                            m_yaw, m_score;
                };
                std::vector<Spot> spots;
                const float       slack = m_tight ? 0.11f : 0.05f;   // (aboard a bunk of 2.2 m stands in two metres)
                int               wide = std::max( 1, (int)ceilf( def.m_width / CellSize - slack ) );
                int               deep = std::max( 1, (int)ceilf( def.m_depth / CellSize - slack ) );
                int               over = (int)ceilf( def.m_over / CellSize - 0.05f );
                const bool        edge = def.m_anchor == SetDef::EDGE;
                for ( auto [r, c] : room.m_cells )
                {
                    if ( def.m_anchor == SetDef::MIDDLE || def.m_anchor == SetDef::FREE )
                    {
                        // Its cells free and (in the middle) one more all round walkable.
                        // (Aboard it may stand with one side to a wall.)
                        Spot spot;
                        bool fine = true;
                        int  walls = 0;
                        if ( m_tight )
                            for ( int d = 0; d < 4; ++d )
                                walls |= !own.count( { d == 0 ? r - 1 : d == 2 ? r + deep : r,
                                                       d == 3 ? c - 1 : d == 1 ? c + wide : c } )
                                         << d;
                        const bool oneWall = walls == 1 || walls == 2 || walls == 4 || walls == 8;
                        for ( int i = -1; i <= deep && fine; ++i )
                            for ( int j = -1; j <= wide && fine; ++j )
                            {
                                bool inside = i >= 0 && j >= 0 && i < deep && j < wide;
                                if ( !inside && def.m_anchor == SetDef::FREE ) continue;
                                if ( oneWall && ( ( ( walls & 1 ) && i < 0 ) || ( ( walls & 4 ) && i == deep ) ||
                                                  ( ( walls & 8 ) && j < 0 ) || ( ( walls & 2 ) && j == wide ) ) )
                                    continue;
                                fine = inside ? freeCell( r + i, c + j )
                                              : own.count( { r + i, c + j } ) && !( at( r + i, c + j ) & 2 );
                                if ( inside ) spot.m_cells.push_back( { r + i, c + j } );
                            }
                        if ( !fine ) continue;
                        spot.m_at = { ( c + wide * 0.5f ) * CellSize, 0.0f, ( r + deep * 0.5f ) * CellSize };
                        spot.m_yaw = 0.0f;
                        spot.m_score = roll01( r, c, 731u + n );
                        spots.push_back( spot );
                        continue;
                    }
                    for ( int d = 0; d < 4; ++d )
                    {
                        // Against the wall in direction d: n out of it, a along it (the set's x).
                        int  nr = -DR[d], nc = -DC[d];
                        int  ar = -nc, ac = nr;   // (x = F.z, -F.x of the frame below)
                        Spot spot;
                        bool fine = true;
                        for ( int j = 0; j < wide && fine; ++j )
                        {
                            int br = r + ar * j, bc = c + ac * j;
                            fine = cell( br + DR[d], bc + DC[d] ).m_kind == ( edge ? CellE::VOID : CellE::ROCK );
                            for ( int i = 2; i <= over && fine; ++i )
                                fine = cell( br + DR[d] * i, bc + DC[d] * i ).m_kind == CellE::VOID;
                            for ( int i = 0; i < deep && fine; ++i )
                            {
                                fine = freeCell( br + nr * i, bc + nc * i );
                                spot.m_cells.push_back( { br + nr * i, bc + nc * i } );
                            }
                            // One walks past in front of it.
                            fine = fine && own.count( { br + nr * deep, bc + nc * deep } );
                        }
                        if ( fine && def.m_anchor == SetDef::CORNER )
                            fine = cell( r - ar, c - ac ).m_kind == CellE::ROCK;
                        if ( !fine ) continue;
                        float half = ( wide - 1 ) * 0.5f;
                        spot.m_at = { ( c + 0.5f + ac * half + DC[d] * 0.5f ) * CellSize, 0.0f,
                                      ( r + 0.5f + ar * half + DR[d] * 0.5f ) * CellSize };
                        spot.m_yaw = atan2f( (float)nc, (float)nr );
                        spot.m_score = roll01( r * 4 + d, c, 733u + n ) + ( d == 0 ? 0.0f : ( d == 2 ? 1.6f : 0.5f ) );
                        if ( over && d != 0 ) continue;    // (what hangs beside a platform: where the camera sees it)
                        if ( d == 2 && faced ) continue;   // (what a room is known by: not with its back to the camera)
                        spots.push_back( spot );
                    }
                }
                // One with a place of its own: as near to it as may be, a little to and fro between equals.
                if ( use && use->m_fixed )
                    for ( Spot &spot : spots )
                    {
                        float x = ( left + use->m_x * ( right - left + 1 ) ) * CellSize - spot.m_at.x,
                              z = ( top + use->m_z * ( bottom - top + 1 ) ) * CellSize - spot.m_at.z;
                        spot.m_score = hypotf( x, z ) + 0.05f * spot.m_score;
                    }
                std::sort( spots.begin(), spots.end(),
                           []( const Spot &a, const Spot &b ) { return a.m_score < b.m_score; } );
                for ( const Spot &spot : spots )
                {
                    for ( auto [r, c] : spot.m_cells ) at( r, c ) |= 2;
                    if ( !open() )
                    {
                        for ( auto [r, c] : spot.m_cells ) at( r, c ) &= ~2;
                        continue;
                    }
                    for ( auto [r, c] : spot.m_cells )
                        if ( cell( r, c ).m_kind == CellE::GLASS ) m_firm.insert( r * 1000 + c );
                    Vector3 F = { sinf( spot.m_yaw ), 0.0f, cosf( spot.m_yaw ) }, R = { F.z, 0.0f, -F.x };
                    int     sr = spot.m_cells[0].first, sc = spot.m_cells[0].second;
                    for ( const SetItem &item : def.m_items )
                    {
                        Vector3 p = Vector3Add(
                            spot.m_at, Vector3Add( Vector3Scale( R, item.m_x ), Vector3Scale( F, item.m_z ) ) );
                        float yaw = spot.m_yaw + item.m_turn * DEG2RAD;
                        if ( item.m_kind == SetItem::PIECE )
                        {
                            unsigned h = (unsigned)( roll01( sr, sc, 741u + (unsigned)( &item - def.m_items.data() ) ) *
                                                     65535.0f );
                            piece( item.m_name, item.m_variant >= 0 ? (unsigned)item.m_variant : h, h, p, yaw, kit );
                        }
                        else if ( item.m_kind == SetItem::LAMP )
                        {
                            Vector3 k = lampColour( item.m_name );
                            p.y = item.m_y;
                            m_lights.push_back( { p, Vector3Scale( k, item.m_size ), item.m_reach, 0.0f } );
                        }
                        else if ( s.m_decals )
                            floorDecal( *s.m_decals, item.m_name, p, item.m_size, yaw );
                    }
                    ++placed;
                    return true;
                }
            }
            return false;
        };
        for ( const RoleUse &use : best->m_sets )
            for ( int n = 0; n < use.m_times; ++n )
            {
                faced = planned && n == 0 && &use == best->m_sets.data();
                if ( !put( use.m_name, n, &use ) )
                {
                    // (The first one a planned room names is what one knows it by: worth a second look, and a line in
                    // the log.)
                    bool known = n == 0 && &use == best->m_sets.data() && !room.m_role.empty();
                    close = known;
                    bool stands = known && put( use.m_name, n, &use );
                    close = false;
                    if ( !stands && !use.m_or.empty() ) stands = put( use.m_or, n, &use );
                    if ( !stands && faced )
                    {
                        faced = false;
                        for ( bool beside : { false, known } )
                            if ( close = beside; !stands ) stands = put( use.m_name, n, &use );
                        close = false;
                        if ( stands && known )
                            TraceLog( LOG_WARNING, "SETS: %s has its %s with the back to the camera",
                                      best->m_name.c_str(), use.m_name.c_str() );
                    }
                    if ( stands ) continue;
                    if ( known )
                        TraceLog( LOG_WARNING, "SETS: %s stands without its %s", best->m_name.c_str(),
                                  use.m_name.c_str() );
                    break;
                }
            }
        faced = false;
        // Then what fills the walls that are still bare: in turn, until two rounds find no place.
        for ( int round = 0, missed = 0; !best->m_fill.empty() && round < 24 && missed < 2 * (int)best->m_fill.size();
              ++round )
        {
            const std::string &name =
                best->m_fill[( round + (int)( roll01( r0, c0, 757u ) * 7.0f ) ) % best->m_fill.size()];
            missed = put( name, 40 + round ) ? 0 : missed + 1;
        }
        // The widest square of its floor without a set (in cells; its middle in cells from the map's corner). What lies
        // or stands about alone does not count: a room with one crate in it still looks bare.
        auto widest = [&]( float &x, float &z )
        {
            std::map<std::pair<int, int>, int> bare;
            int                                most = 0;
            for ( auto [r, c] : own )   // (north to south, west to east)
            {
                if ( ( at( r, c ) & 2 ) || !ground( r, c ) ) continue;
                int side = 1 + std::min( { bare[{ r - 1, c }], bare[{ r, c - 1 }], bare[{ r - 1, c - 1 }] } );
                bare[{ r, c }] = side;
                if ( side > most ) most = side, x = c + 1 - side * 0.5f, z = r + 1 - side * 0.5f;
            }
            return most;
        };
        // Too wide a one gets one of the role's pieces for the middle (a hall one fights a last fight in has none).
        float bareX = 0.0f, bareZ = 0.0f;
        int   bare = widest( bareX, bareZ );
        int   centre = 0;
        close = true;
        for ( int n = 0; n < 3 && !best->m_centre.empty() && bare >= 3 && bare * bare > 0.2f * cells; ++n )
        {
            RoleUse there;
            there.m_fixed = true;
            there.m_x = ( bareX - left ) / ( right - left + 1 ), there.m_z = ( bareZ - top ) / ( bottom - top + 1 );
            bool stands = false;
            for ( size_t k = 0; k < best->m_centre.size() && !stands; ++k )
                stands = put( best->m_centre[( n + k ) % best->m_centre.size()], 80 + n, &there );
            if ( !stands ) break;
            ++centre;
            bare = widest( bareX, bareZ );
        }
        close = false;
        int filled = 0;
        for ( auto [r, c] : own ) filled += ( at( r, c ) & 2 ) != 0;
        if ( !room.m_role.empty() )
            TraceLog( LOG_WARNING, "FILL: %s cells %d furnished %d bare %d centre %d", best->m_name.c_str(), cells,
                      filled, bare, centre );
    }
    for ( const Bulkhead &b : m_bulkheads ) bulkhead( b, kit );
    for ( const Fixed &f : m_fixed )
        piece( f.m_name, 0, (unsigned)( f.m_row * 131 + f.m_col ), { ( f.m_col + 0.5f ) * CellSize, 0.0f, ( f.m_row + 0.5f ) * CellSize },
               f.m_yaw * DEG2RAD, kit );
    if ( s.m_decals ) roomSigns( *s.m_decals );
    // Whoever stood where a set stands now: to the nearest free cell of the room (a champion's mark goes along).
    std::set<int> stood;
    for ( const Marker &m : m_markers )
        if ( !( at( m.m_row, m.m_col ) & 2 ) ) stood.insert( m.m_row * 1000 + m.m_col );
    auto aside = [&]( int row, int col, int &br, int &bc )
    {
        int   id = roomOf( row, col );
        float near = 1e9f;
        for ( int r = std::max( 1, row - 9 ); r < std::min( m_rows - 1, row + 10 ); ++r )
            for ( int c = std::max( 1, col - 9 ); c < std::min( m_cols - 1, col + 10 ); ++c )
            {
                float d = hypotf( (float)( r - row ), (float)( c - col ) );
                if ( d < near && roomOf( r, c ) == id && at( r, c ) == 0 && ground( r, c ) &&
                     cell( r, c ).m_height == 0.0f && !stood.count( r * 1000 + c ) )
                    near = d, br = r, bc = c;
            }
        if ( br >= 0 ) stood.insert( br * 1000 + bc );
        return br >= 0;
    };
    for ( Marker &m : m_markers )
    {
        int br = -1, bc = -1;
        if ( m.m_kind == 'A' || m.m_kind == 'R' ) continue;   // (a lamp stays on its wall)
        if ( !yields( m ) || !( at( m.m_row, m.m_col ) & 2 ) || !aside( m.m_row, m.m_col, br, bc ) ) continue;
        auto elite = m_elites.find( m.m_row * 1000 + m.m_col );
        if ( elite != m_elites.end() )
        {
            int rank = elite->second;
            m_elites.erase( elite );
            m_elites[br * 1000 + bc] = rank;
        }
        m.m_row = br, m.m_col = bc;
        m.m_pos.x = ( bc + 0.5f ) * CellSize, m.m_pos.z = ( br + 0.5f ) * CellSize;
    }
    for ( Native &n : m_natives )
    {
        int br = -1, bc = -1;
        if ( moves( n ) && ( at( n.m_row, n.m_col ) & 2 ) && aside( n.m_row, n.m_col, br, bc ) )
            n.m_row = br, n.m_col = bc;
    }
    TraceLog( LOG_WARNING, "SETS: %d rooms, %d sets:%s", (int)rooms.size(), placed, names.c_str() );
}

Vector3 Level::lampColour( const std::string &name ) const
{
    // Of one brightness (luminance 1), so that a set's strength means the same in every colour.
    Vector3 c = { 1.0f, 0.62f, 0.25f };
    if ( name == "accent" && m_hasPalette )
        c = m_palette[2];
    else if ( name == "key" && m_hasPalette )
        c = m_palette[3];
    else if ( name == "cold" )
        c = { 0.5f, 0.78f, 1.0f };
    else if ( name == "soft" )   // where people live: warm, but not a lantern's yellow
        c = { 1.0f, 0.84f, 0.64f };
    else if ( name == "fire" )
        c = { 1.0f, 0.36f, 0.08f };
    else if ( name == "white" )   // a sickbay's
        c = { 0.86f, 0.95f, 1.0f };
    else if ( name == "violet" )      // a grow lamp's
        c = { 0.92f, 0.60f, 1.0f };   // (some green in it, or its leaves are brown)
    else if ( name == "teal" )        // water lit from below
        c = { 0.25f, 1.0f, 0.86f };
    else if ( name == "green" )
        c = { 0.35f, 1.0f, 0.45f };
    else if ( name == "red" )
        c = { 1.0f, 0.12f, 0.05f };
    float y = fmaxf( 0.2126f * c.x + 0.7152f * c.y + 0.0722f * c.z, 1e-3f );
    return Vector3Scale( c, 1.0f / y );
}

const Level::RoleRect *Level::roomAt( int r, int c ) const
{
    for ( const RoleRect &a : m_roles )
        if ( a.m_role != "-" && r >= a.m_r0 && r <= a.m_r1 && c >= a.m_c0 && c <= a.m_c1 ) return &a;
    return nullptr;
}

namespace
{

/** @return what this room is for as the sets have it (the version for its size, if its file has two), or null */
const RoleDef *roleOf( const Level::RoleRect *room )
{
    const RoleDef *named = nullptr;
    if ( !room ) return nullptr;
    const int cells = ( room->m_r1 - room->m_r0 + 1 ) * ( room->m_c1 - room->m_c0 + 1 );
    for ( const RoleDef &def : g_roles )
    {
        if ( def.m_name != room->m_role ) continue;
        if ( !named ) named = &def;
        if ( def.m_family == named->m_family && cells >= def.m_min && cells <= def.m_max ) return &def;
    }
    return named;
}

}   // namespace

float Level::roomCamera( int r, int c ) const
{
    const RoleDef *def = roleOf( roomAt( r, c ) );
    return def ? def->m_camera : 1.0f;
}

bool Level::roomLamp( int r, int c, std::string &colour, float &gain ) const
{
    const RoleDef *def = roleOf( roomAt( r, c ) );
    if ( !def || def->m_lamp.empty() ) return false;
    colour = def->m_lamp, gain = def->m_gain;
    return true;
}

void Level::ceilingLamps()
{
    constexpr float Height = 4.2f, Reach = 12.0f;
    auto            falls = []( Vector3 from, float reach, float x, float y, float z )
    {
        const float dx = from.x - x, dy = from.y - y, dz = from.z - z, d = sqrtf( dx * dx + dy * dy + dz * dz ),
                    q = d / reach;
        if ( q >= 1.0f || dy <= 0.0f ) return 0.0f;
        const float w = 1.0f - q * q * q * q;
        return w * w / ( d * d + 1.0f ) * dy / fmaxf( d, 0.01f );
    };
    for ( const RoleRect &room : m_roles )
    {
        std::vector<Vector3> floor;   // each cell's middle
        std::vector<float>   lit;
        for ( int r = room.m_r0; r <= room.m_r1; ++r )
            for ( int c = room.m_c0; c <= room.m_c1; ++c )
                if ( cell( r, c ).m_kind == CellE::FLOOR )
                    floor.push_back( { ( c + 0.5f ) * CellSize, cell( r, c ).m_height, ( r + 0.5f ) * CellSize } );
        if ( floor.size() < 16 || room.m_role.rfind( "gang_", 0 ) == 0 || room.m_role.rfind( "s_gang", 0 ) == 0 )
            continue;
        // (Out in the open there is no ceiling: the sun, the lamps at the edges, what its sets bring.)
        if ( outdoor( ( room.m_r0 + room.m_r1 ) / 2, ( room.m_c0 + room.m_c1 ) / 2 ) ) continue;
        lit.resize( floor.size(), 0.0f );
        // (On pale floors a third of the light does: measured in pictures of four places' rooms.)
        const ThemeE ground = theme( ( room.m_r0 + room.m_r1 ) / 2, ( room.m_c0 + room.m_c1 ) / 2 );
        const bool   pale = ground == ThemeE::EXCHANGER || ground == ThemeE::COLDSTORE || ground == ThemeE::CLINIC ||
                            ground == ThemeE::HALL || ground == ThemeE::CRYO || ground == ThemeE::VAULT ||
                            ground == ThemeE::PODS || ground == ThemeE::NET;
        const float  Seen = pale                ? 0.12f
                            : floor.size() < 60 ? 0.6f
                                                : 0.34f;   // (a side room: none comes from beside it)
        for ( const LevelLight &l : m_lights )
        {
            const float col = l.m_pos.x / CellSize, row = l.m_pos.z / CellSize;
            if ( col < room.m_c0 || col > room.m_c1 + 1 || row < room.m_r0 || row > room.m_r1 + 1 ) continue;
            const float y = 0.2126f * l.m_color.x + 0.7152f * l.m_color.y + 0.0722f * l.m_color.z;
            for ( size_t i = 0; i < floor.size(); ++i )
                lit[i] += y * falls( l.m_pos, l.m_radius, floor[i].x, floor[i].y, floor[i].z );
        }
        auto half = [&]()
        {
            std::vector<float> q = lit;
            std::nth_element( q.begin(), q.begin() + q.size() / 2, q.end() );
            return q[q.size() / 2];
        };
        const float before = half();
        std::string name = "white";
        float       gain = 1.0f;
        roomLamp( room.m_r0, room.m_c0, name, gain );
        // (Pale, so that a red room's things keep their colours.)
        Vector3 colour = Vector3Lerp( lampColour( name ), lampColour( "soft" ), 0.55f );
        int     lamps = 0;
        for ( ; lamps < 1 + (int)floor.size() / 50 && half() < Seen; ++lamps )
        {
            size_t best = 0;
            float  most = -1.0f;
            for ( size_t i = 0; i < floor.size(); ++i )
            {
                float need = 0.0f;
                for ( size_t k = 0; k < floor.size(); ++k )
                    need += fmaxf( Seen - lit[k], 0.0f ) * falls( { floor[i].x, floor[i].y + Height, floor[i].z },
                                                                  Reach, floor[k].x, floor[k].y, floor[k].z );
                if ( need > most ) most = need, best = i;
            }
            const Vector3 at = { floor[best].x, floor[best].y + Height, floor[best].z };
            const float   strength =
                Clamp( 1.5f * ( Seen - lit[best] ) / falls( at, Reach, floor[best].x, floor[best].y, floor[best].z ),
                       2.0f, 16.0f );
            m_lights.push_back( { at, Vector3Scale( colour, strength ), Reach, 0.0f } );
            for ( size_t k = 0; k < floor.size(); ++k )
                lit[k] += strength * falls( at, Reach, floor[k].x, floor[k].y, floor[k].z );
        }
        TraceLog( LOG_WARNING, "LIT: %s cells %d half %.3f now %.3f lamps %d", room.m_role.c_str(), (int)floor.size(),
                  before, half(), lamps );
    }
}

void Level::roomSigns( const std::vector<DecalDef> &defs )
{
    // A corridor joins two rooms: in each of them, before its mouth, what the other is for.
    std::set<const RoleRect *> signedRooms;
    for ( const RoleRect &way : m_roles )
    {
        if ( way.m_role != "-" ) continue;
        std::vector<std::pair<const RoleRect *, int>> ends;   // a room and the side of it the corridor is on
        for ( const RoleRect &a : m_roles )
        {
            if ( a.m_role == "-" ) continue;
            const bool over = way.m_c0 <= a.m_c1 && way.m_c1 >= a.m_c0,
                       beside = way.m_r0 <= a.m_r1 && way.m_r1 >= a.m_r0;
            if ( over && way.m_r1 == a.m_r0 - 1 )
                ends.push_back( { &a, 0 } );
            else if ( beside && way.m_c0 == a.m_c1 + 1 )
                ends.push_back( { &a, 1 } );
            else if ( over && way.m_r0 == a.m_r1 + 1 )
                ends.push_back( { &a, 2 } );
            else if ( beside && way.m_c1 == a.m_c0 - 1 )
                ends.push_back( { &a, 3 } );
        }
        if ( ends.size() != 2 ) continue;
        for ( int i = 0; i < 2; ++i )
        {
            const RoleRect &here = *ends[i].first;
            const int       d = ends[i].second;
            // (Behind a bulkhead door its number is painted there: beyond that.)
            for ( float in : { 1.05f, 2.75f } )
            {
                Vector3 p = { ( way.m_c0 + way.m_c1 + 1 ) * 0.5f * CellSize, 0.0f,
                              ( way.m_r0 + way.m_r1 + 1 ) * 0.5f * CellSize };
                if ( d == 0 ) p.z = here.m_r0 * CellSize + in;
                if ( d == 1 ) p.x = ( here.m_c1 + 1 ) * CellSize - in;
                if ( d == 2 ) p.z = ( here.m_r1 + 1 ) * CellSize - in;
                if ( d == 3 ) p.x = here.m_c0 * CellSize + in;
                bool numbered = false;
                for ( const Bulkhead &b : m_bulkheads )
                    numbered = numbered || Vector2Distance( { p.x, p.z }, { ( b.m_col + 0.5f ) * CellSize,
                                                                            ( b.m_row + 0.5f ) * CellSize } ) < 3.4f;
                if ( numbered && in < 2.0f ) continue;
                const size_t before = m_decals.size();
                // (A place with its own signs marks every room once, with what it is itself.)
                if ( m_ownSigns && !signedRooms.insert( &here ).second ) break;
                floorDecal( defs, "sign_" + ( m_ownSigns ? here.m_role : ends[1 - i].first->m_role ), p, 1.45f, 0.0f );
                m_signed = m_signed || m_decals.size() > before;
                break;
            }
        }
    }
}

int Level::sectionAt( int r, int c ) const
{
    // (A cell of a wall or a door belongs to the room it bounds.)
    for ( int grow : { 0, 1 } )
        for ( const RoleRect &a : m_roles )
            if ( r >= a.m_r0 - grow && r <= a.m_r1 + grow && c >= a.m_c0 - grow && c <= a.m_c1 + grow )
                return a.m_section;
    return 0;
}

void Level::bulkhead( const Bulkhead &b, DressKit &kit )
{
    // Each section's own colour, as docks have them, worn; the numbers as stencilled strokes.
    static const Color         Coat[6] = { { 74, 104, 138, 255 },  { 72, 122, 92, 255 }, { 206, 160, 66, 255 },
                                           { 186, 182, 170, 255 }, { 170, 74, 50, 255 }, { 120, 90, 114, 255 } };
    static const unsigned char Strokes[10] = { 0x3f, 0x06, 0x5b, 0x4f, 0x66, 0x6d, 0x7d, 0x07, 0x7f, 0x6f };
    const Vector3              U = { 0.0f, 1.0f, 0.0f };
    const Vector3              mid = { ( b.m_col + 0.5f ) * CellSize, 0.0f, ( b.m_row + 0.5f ) * CellSize };
    // A digit: strokes a to g; `x` its right, `y` its up, `n` towards the reader.
    auto digit = [&]( Vector3 at, Vector3 x, Vector3 y, Vector3 n, float tall, int value, Color k )
    {
        const float w = tall * 0.28f, h = tall * 0.25f, thick = tall * 0.075f;
        const float at7[7][3] = { { 0, 2 * h, 0 }, { w, h, 1 },  { w, -h, 1 }, { 0, -2 * h, 0 },
                                  { -w, -h, 1 },   { -w, h, 1 }, { 0, 0, 0 } };
        kit.m_cloth.m_color = k;
        for ( int i = 0; i < 7; ++i )
        {
            if ( !( Strokes[value % 10] & ( 1 << i ) ) ) continue;
            Vector3 p = Vector3Add( at, Vector3Add( Vector3Scale( x, at7[i][0] ), Vector3Scale( y, at7[i][1] ) ) );
            bool    up = at7[i][2] > 0.5f;
            kit.m_cloth.box( frame( x, y, n, p ),
                             { up ? thick : w - thick * 1.4f, up ? h - thick * 1.4f : thick, 0.006f } );
        }
    };
    for ( float s : { -1.0f, 1.0f } )
    {
        // The face towards the section before the door (s -1) and behind it; it names the one across.
        const int     other = s < 0.0f ? b.m_to : b.m_from;
        const Color   coat = Coat[( std::max( 1, other ) - 1 ) % 6];
        const Vector3 F = { DC[b.m_dir] * s, 0.0f, DR[b.m_dir] * s }, X = { F.z, 0.0f, -F.x };
        const Vector3 face = Vector3Add( mid, Vector3Scale( F, CellSize * 0.5f ) );
        auto          at = [&]( float x, float y, float z )
        {
            return Vector3Add(
                face, Vector3Add( Vector3Scale( X, x ), Vector3Add( Vector3Scale( U, y ), Vector3Scale( F, z ) ) ) );
        };
        // The frame: two posts and a beam that stand out of the wall, the beam in the section's coat.
        for ( float x : { -1.12f, 1.12f } )
        {
            kit.m_metal.m_color = { 92, 97, 102, 255 };
            kit.m_metal.box( frame( X, U, F, at( x, 1.4f, 0.1f ) ), { 0.15f, 1.4f, 0.2f } );
            kit.m_hazard.m_color = WHITE;
            kit.m_hazard.box( frame( X, U, F, at( x, 0.5f, 0.305f ) ), { 0.14f, 0.45f, 0.006f } );
        }
        kit.m_metal.m_color = { 92, 97, 102, 255 };
        kit.m_metal.box( frame( X, U, F, at( 0.0f, 2.82f, 0.12f ) ), { 1.35f, 0.2f, 0.24f } );
        kit.m_cloth.m_color = coat;
        kit.m_cloth.box( frame( X, U, F, at( 0.0f, 2.82f, 0.365f ) ), { 1.3f, 0.13f, 0.006f } );
        kit.m_cloth.box( frame( X, U, F, at( 0.0f, 3.025f, 0.12f ) ), { 1.3f, 0.006f, 0.2f } );
        // Beside the door a plate with the number, large.
        for ( float x : { -2.05f, 2.05f } )
        {
            kit.m_cloth.m_color = coat;
            kit.m_cloth.box( frame( X, U, F, at( x, 1.75f, 0.09f ) ), { 0.62f, 0.62f, 0.02f } );
            digit( at( x, 1.75f, 0.12f ), X, U, F, 0.85f, other, { 28, 29, 32, 255 } );
        }
        // On the floor a band across the way and the number, to be read from above (north is up).
        kit.m_cloth.m_color = coat;
        kit.m_cloth.box( frame( X, U, F, at( 0.0f, 0.014f, 0.75f ) ), { 0.95f, 0.004f, 0.1f } );
        digit( at( 0.0f, 0.016f, 2.0f ), { 1, 0, 0 }, { 0, 0, -1 }, { 0, 1, 0 }, 1.5f, other, coat );
    }
}

void Level::display( const std::string &name, const Vector3 ( &corner )[4] )
{
    if ( !m_displayDefs ) return;
    for ( size_t i = 0; i < m_displayDefs->size(); ++i )
    {
        if ( ( *m_displayDefs )[i].m_name != "display_" + name ) continue;
        Decal d;
        d.m_def = (int)i;
        for ( int k = 0; k < 4; ++k ) d.m_corner[k] = corner[k];
        d.m_cut = false;
        m_decals.push_back( d );
        return;
    }
}

void Level::floorDecal( const std::vector<DecalDef> &defs, const std::string &name, Vector3 at, float size, float yaw )
{
    for ( size_t i = 0; i < defs.size(); ++i )
    {
        if ( defs[i].m_name != name || defs[i].m_wall ) continue;
        float   w = size, h = size * defs[i].m_height / fmaxf( defs[i].m_width, 0.01f );
        Vector3 mid = { at.x, at.y + 0.012f + 0.002f * ( m_decals.size() % 4 ), at.z };
        Vector3 right = { cosf( yaw ) * w * 0.5f, 0.0f, -sinf( yaw ) * w * 0.5f };
        Vector3 down = { sinf( yaw ) * h * 0.5f, 0.0f, cosf( yaw ) * h * 0.5f };
        Decal   d;
        d.m_def = (int)i;
        d.m_corner[0] = Vector3Subtract( Vector3Subtract( mid, right ), down );
        d.m_corner[1] = Vector3Subtract( Vector3Add( mid, right ), down );
        d.m_corner[2] = Vector3Add( Vector3Add( mid, right ), down );
        d.m_corner[3] = Vector3Add( Vector3Subtract( mid, right ), down );
        d.m_cut = false;
        m_decals.push_back( d );
        return;
    }
}

void Level::piece( const std::string &name, unsigned v, unsigned h, Vector3 at, float yaw, DressKit &kit )
{
    // Its own frame: x along the wall, z out into the room.
    Vector3 F = { sinf( yaw ), 0.0f, cosf( yaw ) }, R = { F.z, 0.0f, -F.x }, U = { 0.0f, 1.0f, 0.0f };
    auto    P = [&]( float x, float y, float z )
    {
        return Vector3Add(
            at, Vector3Add( Vector3Scale( R, x ), Vector3Add( Vector3Scale( U, y ), Vector3Scale( F, z ) ) ) );
    };
    auto M = [&]( float x, float y, float z, float spin = 0.0f )
    {
        Vector3 f = { sinf( yaw + spin ), 0.0f, cosf( yaw + spin ) };
        return frame( { f.z, 0.0f, -f.x }, U, f, P( x, y, z ) );
    };
    auto lieX = [&]( float x, float y, float z ) { return frame( Vector3Negate( U ), R, F, P( x, y, z ) ); };
    auto lieZ = [&]( float x, float y, float z ) { return frame( R, F, Vector3Negate( U ), P( x, y, z ) ); };
    auto rnd = [&]( unsigned i ) { return roll01( (int)( h % 9973u ), (int)i, 751u ); };
    auto glow = [&]( float x, float y, float z, Vector3 half, Vector4 colour )
    {
        Vector3 world = { fabsf( R.x ) * half.x + fabsf( F.x ) * half.z, half.y,
                          fabsf( R.z ) * half.x + fabsf( F.z ) * half.z };
        kit.m_glows.push_back( { P( x, y, z ), world, colour } );
    };
    auto light = [&]( float x, float y, float z, const char *colour, float strength, float reach, float flicker = 0.0f )
    { m_lights.push_back( { P( x, y, z ), Vector3Scale( lampColour( colour ), strength ), reach, flicker } ); };
    auto block = [&]( float x, float z, float radius ) { m_props.push_back( { P( x, 0.0f, z ), radius } ); };
    auto box =
        [&]( MeshBuilder &b, Color k, float x, float y, float z, float hx, float hy, float hz, float spin = 0.0f )
    {
        b.m_color = k;
        b.box( M( x, y, z, spin ), { hx, hy, hz } );
    };
    auto soft = [&]( MeshBuilder &b, Color k, float x, float y, float z, float hx, float hy, float hz, float round,
                     float spin = 0.0f )
    {
        b.m_color = k;
        b.roundedBox( M( x, y, z, spin ), { hx, hy, hz }, round, 3 );
    };
    auto cyl = [&]( MeshBuilder &b, Color k, float x, float y, float z, float radius, float height, int sides = 14 )
    {
        b.m_color = k;
        b.cylinder( M( x, y, z ), radius, height, sides );
    };
    auto pipe = [&]( MeshBuilder &b, Color k, const std::vector<Vector3> &path, float radius )
    {
        std::vector<Vector3> world;
        for ( const Vector3 &q : path ) world.push_back( P( q.x, q.y, q.z ) );
        b.m_color = k;
        b.tube( world, std::vector<float>( path.size(), radius ), 8 );
    };
    const Color   Steel = { 150, 154, 158, 255 }, Dark = { 62, 66, 70, 255 }, Iron = { 98, 102, 106, 255 };
    const Color   Shell = { 66, 74, 70, 255 }, Frame = { 26, 31, 35, 255 }, Linen = { 196, 182, 150, 255 };
    const Color   Strap = { 150, 138, 108, 255 }, Black = { 26, 27, 30, 255 }, Rubber = { 40, 41, 44, 255 };
    const Color   Paint[6] = { { 168, 62, 44, 255 },  { 64, 116, 88, 255 },   { 206, 158, 62, 255 },
                               { 74, 100, 132, 255 }, { 188, 184, 172, 255 }, { 112, 82, 104, 255 } };
    const Vector4 Bulb = { 7.0f, 4.6f, 2.0f, 0.0f }, Cold = { 1.2f, 3.0f, 4.6f, 0.0f },
                  Teal = { 0.5f, 3.2f, 2.6f, 0.0f };
    const Vector4 Screen = { 0.5f, 2.2f, 1.6f, 0.0f }, Red = { 5.0f, 0.4f, 0.2f, 0.0f },
                  Green = { 0.4f, 4.0f, 0.6f, 0.0f };

    // The small things that lie on tables, shelves and trays: a few of one kind, in rows that are not quite rows.
    auto goods = [&]( unsigned kind, float x0, float x1, float y, float z, unsigned salt )
    {
        int n = std::max( 1, (int)( ( x1 - x0 ) / 0.26f ) );
        for ( int i = 0; i < n; ++i )
        {
            float x = x0 + ( i + 0.5f ) * ( x1 - x0 ) / n + ( rnd( salt + i ) - 0.5f ) * 0.05f,
                  q = rnd( salt + 40 + i );
            switch ( kind % 6 )
            {
            case 0:   // an arm or a leg that was taken off its owner: rods, joints, a hand's plate
                kit.m_metal.m_color = q < 0.5f ? Steel : Color{ 176, 150, 128, 255 };
                kit.m_metal.cylinder(
                    MatrixMultiply( MatrixRotateX( PI * 0.5f ), M( x, y + 0.05f, z - 0.24f, q - 0.5f ) ), 0.045f, 0.24f,
                    8 );
                cyl( kit.m_metal, Dark, x, y, z + 0.02f, 0.055f, 0.1f, 8 );
                box( kit.m_metal, Iron, x, y + 0.05f, z + 0.18f, 0.035f, 0.03f, 0.13f, q - 0.5f );
                break;
            case 1:   // a jar with something kept in it
                kit.m_glows.push_back(
                    { P( x, y + 0.13f, z ), { 0.055f, 0.1f, 0.055f }, Vector4Scale( Teal, 0.35f + 0.4f * q ) } );
                cyl( kit.m_metal, Dark, x, y + 0.23f, z, 0.075f, 0.045f, 10 );
                cyl( kit.m_metal, Dark, x, y, z, 0.075f, 0.03f, 10 );
                break;
            case 2:   // tools
                box( kit.m_metal, q < 0.4f ? Steel : Iron, x, y + 0.02f, z, 0.02f, 0.02f, 0.15f, q * 0.8f - 0.4f );
                box( kit.m_crate, Paint[(int)( q * 5.9f )], x, y + 0.03f, z + 0.12f, 0.03f, 0.03f, 0.07f,
                     q * 0.8f - 0.4f );
                break;
            case 3:   // bales of cloth
                soft( kit.m_cloth, Paint[(int)( q * 5.9f )], x, y + 0.08f, z, 0.11f, 0.08f, 0.2f, 0.05f,
                      ( q - 0.5f ) * 0.3f );
                break;
            case 4:   // bowls of grain, dried things
                cyl( kit.m_metal, Iron, x, y, z, 0.11f, 0.07f, 12 );
                cyl( kit.m_cloth,
                     q < 0.35f ? Color{ 206, 168, 92, 255 }
                               : ( q < 0.7f ? Color{ 150, 84, 52, 255 } : Color{ 120, 132, 74, 255 } ),
                     x, y + 0.05f, z, 0.095f, 0.04f, 12 );
                break;
            default:   // boxes and tins
                box( kit.m_crate, Paint[(int)( q * 5.9f )], x, y + 0.07f + 0.04f * q, z, 0.08f, 0.07f + 0.04f * q, 0.1f,
                     ( q - 0.5f ) * 0.5f );
                break;
            }
        }
    };
    auto stool = [&]( float x, float z )
    {
        cyl( kit.m_metal, Iron, x, 0.0f, z, 0.04f, 0.42f, 8 );
        cyl( kit.m_metal, Dark, x, 0.0f, z, 0.17f, 0.03f, 12 );
        cyl( kit.m_cloth, Paint[(int)( rnd( 11 ) * 5.9f )], x, 0.42f, z, 0.19f, 0.07f, 14 );
    };
    // Smooth paint has no picture that would darken it: a colour as it is meant to be seen.
    auto seen = []( Color k )
    {
        return Color{ (unsigned char)( k.r * k.r / 255 ), (unsigned char)( k.g * k.g / 255 ),
                      (unsigned char)( k.b * k.b / 255 ), 255 };
    };
    auto crateOf = [&]( float x, float y, float z, float half, Color k, float spin )
    {
        if ( k.r != Shell.r && k.r != Frame.r ) k = seen( k );
        // A pressed box in its frame: the edges stand out, so it reads as a crate from above, too. (Nothing aboard is of
        // wood: a station has none.)
        box( kit.m_enamel, k, x, y + half, z, half * 0.96f, half * 0.96f, half * 0.96f, spin );
        Matrix m = M( x, y + half, z, spin );
        kit.m_enamel.m_color = { (unsigned char)( k.r * 0.6f ), (unsigned char)( k.g * 0.6f ),
                                 (unsigned char)( k.b * 0.6f ), 255 };
        for ( float a : { -0.92f, 0.92f } )
            for ( float b : { -0.92f, 0.92f } )
            {
                kit.m_enamel.box( MatrixMultiply( MatrixTranslate( a * half, 0.0f, b * half ), m ),
                                  { half * 0.1f, half, half * 0.1f } );
                kit.m_enamel.box( MatrixMultiply( MatrixTranslate( a * half, b * half, 0.0f ), m ),
                                  { half * 0.1f, half * 0.1f, half } );
                kit.m_enamel.box( MatrixMultiply( MatrixTranslate( 0.0f, a * half, b * half ), m ),
                                  { half, half * 0.1f, half * 0.1f } );
            }
    };
    auto sack = [&]( float x, float y, float z, float spin, Color k )
    {
        soft( kit.m_cloth, k, x, y + 0.13f, z, 0.31f, 0.13f, 0.2f, 0.11f, spin );
        Matrix m = M( x, y + 0.14f, z, spin );
        kit.m_cloth.m_color = { (unsigned char)( k.r * 0.7f ), (unsigned char)( k.g * 0.7f ),
                                (unsigned char)( k.b * 0.7f ), 255 };
        kit.m_cloth.box( MatrixMultiply( MatrixTranslate( 0.32f, 0.0f, 0.0f ), m ), { 0.04f, 0.05f, 0.08f } );
    };

    if ( name == "stall" )
    {
        // A trader's stall: a counter with trays, a striped awning over its back half, a bulb under it.
        box( kit.m_enamel, Frame, 0.0f, 0.42f, 0.95f, 1.15f, 0.42f, 0.36f );
        box( kit.m_enamel, Shell, 0.0f, 0.88f, 0.98f, 1.22f, 0.035f, 0.44f );
        for ( float x : { -0.76f, 0.0f, 0.76f } ) box( kit.m_enamel, Dark, x, 0.42f, 1.32f, 0.025f, 0.4f, 0.012f );
        for ( int i = 0; i < 3; ++i )
        {
            float x = -0.8f + i * 0.8f;
            box( kit.m_metal, Dark, x, 0.93f, 1.0f, 0.36f, 0.02f, 0.34f );
            goods( v + ( i == 1 ? 0 : ( h >> ( i + 3 ) ) % 2 ), x - 0.32f, x + 0.32f, 0.95f, 0.86f, 100 + i * 20 );
            goods( v, x - 0.32f, x + 0.32f, 0.95f, 1.18f, 160 + i * 20 );
        }
        for ( float x : { -1.2f, 1.2f } )
        {
            cyl( kit.m_metal, Iron, x, 0.0f, 0.12f, 0.03f, 2.5f, 8 );
            cyl( kit.m_metal, Iron, x, 0.0f, 0.78f, 0.03f, 2.15f, 8 );
        }
        Color stripe = Paint[( h >> 5 ) % 6];
        for ( int i = 0; i < 8; ++i )
        {
            kit.m_cloth.m_color = i % 2 ? Linen : stripe;
            float a = -1.32f + i * 0.33f, b = a + 0.33f, sag = 0.05f * sinf( ( i + 0.5f ) / 8.0f * PI );
            kit.m_cloth.quad( P( a, 2.55f, 0.02f ), P( b, 2.55f, 0.02f ), P( b, 2.12f - sag, 0.86f ),
                              P( a, 2.12f - sag, 0.86f ) );
            kit.m_cloth.quad( P( a, 2.12f - sag, 0.86f ), P( b, 2.12f - sag, 0.86f ), P( b, 1.96f - sag, 0.88f ),
                              P( a, 1.96f - sag, 0.88f ) );
        }
        crateOf( -0.7f, 0.0f, 0.3f, 0.26f, Shell, 0.15f );
        sack( 0.65f, 0.0f, 0.3f, 0.3f, Strap );
        glow( 0.0f, 1.86f, 0.9f, { 0.06f, 0.07f, 0.06f }, Bulb );
        light( 0.0f, 1.7f, 1.2f, "accent", 3.2f, 4.2f );
        block( -0.6f, 0.85f, 0.62f );
        block( 0.6f, 0.85f, 0.62f );
    }
    else if ( name == "scale" )
    {
        // The appraiser's scale: a post with a beam, two pans on chains, what is weighed in one of them.
        cyl( kit.m_metal, Dark, 0.0f, 0.0f, 0.0f, 0.34f, 0.06f, 18 );
        cyl( kit.m_metal, Steel, 0.0f, 0.06f, 0.0f, 0.045f, 1.75f, 10 );
        float  tip = 0.12f;
        Matrix beam = MatrixMultiply( MatrixRotateZ( tip ), M( 0.0f, 1.78f, 0.0f ) );
        kit.m_metal.m_color = { 190, 160, 96, 255 };
        kit.m_metal.box( beam, { 0.82f, 0.035f, 0.03f } );
        for ( float s : { -1.0f, 1.0f } )
        {
            float x = s * 0.78f, top = 1.78f + s * 0.78f * tip, pan = top - 0.82f;
            for ( float a : { 0.0f, 2.094f, 4.189f } )
                pipe( kit.m_metal, Iron, { { x, top, 0.0f }, { x + 0.28f * cosf( a ), pan, 0.28f * sinf( a ) } },
                      0.008f );
            cyl( kit.m_metal, { 190, 160, 96, 255 }, x, pan - 0.03f, 0.0f, 0.31f, 0.035f, 20 );
            if ( s < 0.0f )
                goods( 0, x - 0.2f, x + 0.2f, pan, 0.0f, 300 );
            else
                for ( int i = 0; i < 4; ++i )
                    cyl( kit.m_metal, Iron, x - 0.1f + ( i % 2 ) * 0.18f, pan, -0.08f + ( i / 2 ) * 0.16f, 0.06f,
                         0.08f + 0.04f * i, 10 );
        }
        block( 0.0f, 0.0f, 0.55f );
    }
    else if ( name == "chair" )
    {
        // The chair people are appraised in: a pillar, a long padded couch with straps, a lamp on a jointed arm.
        cyl( kit.m_metal, Dark, 0.0f, 0.0f, 0.0f, 0.4f, 0.08f, 18 );
        cyl( kit.m_metal, Steel, 0.0f, 0.08f, 0.0f, 0.14f, 0.42f, 12 );
        Color pad = { 96, 44, 40, 255 };
        soft( kit.m_cloth, pad, 0.0f, 0.62f, 0.0f, 0.33f, 0.08f, 0.45f, 0.06f );
        kit.m_cloth.m_color = pad;
        kit.m_cloth.roundedBox( MatrixMultiply( MatrixRotateX( 0.75f ), M( 0.0f, 0.86f, -0.72f ) ),
                                { 0.32f, 0.08f, 0.42f }, 0.06f, 3 );
        kit.m_cloth.roundedBox( MatrixMultiply( MatrixRotateX( 0.4f ), M( 0.0f, 0.48f, 0.78f ) ),
                                { 0.3f, 0.07f, 0.38f }, 0.06f, 3 );
        soft( kit.m_cloth, Linen, 0.0f, 1.17f, -1.0f, 0.2f, 0.06f, 0.12f, 0.05f );
        for ( float z : { -0.2f, 0.25f } ) box( kit.m_cloth, Strap, 0.0f, 0.705f, z, 0.35f, 0.012f, 0.045f );
        for ( float x : { -0.42f, 0.42f } ) soft( kit.m_metal, Iron, x, 0.78f, -0.12f, 0.05f, 0.03f, 0.3f, 0.02f );
        pipe( kit.m_metal, Steel, { { 0.62f, 0.0f, -0.5f }, { 0.62f, 1.75f, -0.5f }, { 0.2f, 2.0f, -0.1f } }, 0.03f );
        cyl( kit.m_metal, Dark, 0.62f, 0.0f, -0.5f, 0.2f, 0.04f, 14 );
        cyl( kit.m_metal, Steel, 0.1f, 1.92f, 0.0f, 0.24f, 0.08f, 18 );
        glow( 0.1f, 1.9f, 0.0f, { 0.15f, 0.015f, 0.15f }, { 9.0f, 9.0f, 8.0f, 0.0f } );
        light( 0.1f, 1.7f, 0.05f, "key", 5.0f, 3.8f );
        block( 0.0f, -0.35f, 0.62f );
        block( 0.0f, 0.6f, 0.5f );
    }
    else if ( name == "shelf" )
    {
        // A steel rack, its boards full: boxes, jars, bales.
        for ( float x : { -0.92f, 0.92f } )
            for ( float z : { 0.1f, 0.56f } ) box( kit.m_metal, Iron, x, 1.02f, z, 0.025f, 1.02f, 0.025f );
        for ( int i = 0; i < 4; ++i )
        {
            float y = 0.14f + i * 0.6f;
            box( kit.m_metal, Dark, 0.0f, y, 0.33f, 0.94f, 0.02f, 0.27f );
            if ( i < 3 || ( h & 1 ) )
                for ( int k = 0; k < 4; ++k )
                {
                    float q = rnd( 20 + i * 4 + k );
                    if ( q < 0.12f ) continue;
                    float hy = 0.1f + 0.13f * rnd( 50 + i * 4 + k );
                    box( kit.m_enamel, q < 0.55f ? Shell : seen( Paint[(int)( q * 5.9f )] ), -0.68f + k * 0.45f,
                         y + 0.02f + hy, 0.34f, 0.17f + 0.03f * q, hy, 0.18f, ( q - 0.5f ) * 0.25f );
                }
            else
                goods( v % 2 ? 1 : 5, -0.85f, 0.85f, y + 0.02f, 0.34f, 80 );
        }
        block( -0.5f, 0.33f, 0.45f );
        block( 0.5f, 0.33f, 0.45f );
    }
    else if ( name == "jars" )
    {
        // Specimens on a low cabinet, lit from behind the glass.
        box( kit.m_metal, { 104, 112, 110, 255 }, 0.0f, 0.42f, 0.32f, 0.8f, 0.42f, 0.28f );
        for ( float x : { -0.4f, 0.4f } ) box( kit.m_metal, Dark, x, 0.45f, 0.61f, 0.36f, 0.34f, 0.01f );
        for ( int i = 0; i < 4; ++i )
        {
            float x = -0.58f + i * 0.39f, tall = 0.2f + 0.12f * rnd( i );
            kit.m_glows.push_back( { P( x, 0.86f + tall, 0.32f ),
                                     { 0.1f, tall, 0.1f },
                                     Vector4Scale( Teal, 0.4f + 0.5f * rnd( 9 + i ) ) } );
            cyl( kit.m_metal, Dark, x, 0.84f, 0.32f, 0.15f, 0.05f, 14 );
            cyl( kit.m_metal, Iron, x, 0.86f + 2.0f * tall, 0.32f, 0.15f, 0.07f, 14 );
        }
        light( 0.0f, 1.3f, 0.8f, "green", 1.0f, 3.0f );
        block( 0.0f, 0.32f, 0.7f );
    }
    else if ( name == "freezer" )
    {
        // A chest freezer, its lid up, frost and light inside.
        soft( kit.m_metal, { 196, 204, 206, 255 }, 0.0f, 0.42f, 0.42f, 0.85f, 0.42f, 0.38f, 0.05f );
        box( kit.m_metal, Black, 0.0f, 0.8f, 0.42f, 0.76f, 0.05f, 0.3f );
        glow( 0.0f, 0.846f, 0.42f, { 0.72f, 0.01f, 0.26f }, Vector4Scale( Cold, 0.55f ) );
        goods( 0, -0.65f, 0.65f, 0.83f, 0.42f, 400 );
        kit.m_metal.m_color = { 176, 186, 190, 255 };
        kit.m_metal.roundedBox( MatrixMultiply( MatrixRotateX( -1.25f ), M( 0.0f, 1.22f, 0.02f ) ),
                                { 0.85f, 0.04f, 0.38f }, 0.03f, 2 );
        for ( int i = 0; i < 3; ++i )
            soft( kit.m_cloth, { 226, 236, 242, 255 }, -0.5f + i * 0.5f, 0.05f, 0.86f, 0.22f, 0.04f, 0.1f, 0.04f,
                  rnd( i ) );
        light( 0.0f, 1.2f, 0.7f, "cold", 2.0f, 3.4f );
        block( -0.4f, 0.42f, 0.48f );
        block( 0.4f, 0.42f, 0.48f );
    }
    else if ( name == "rail" )
    {
        // A cold room's rail: long wrapped bundles on hooks. One does not ask.
        for ( float x : { -1.5f, 1.5f } )
        {
            cyl( kit.m_metal, Steel, x, 0.0f, 0.5f, 0.05f, 2.3f, 10 );
            box( kit.m_metal, Dark, x, 0.03f, 0.5f, 0.2f, 0.03f, 0.3f );
        }
        kit.m_metal.m_color = Steel;
        kit.m_metal.cylinder( lieX( -1.5f, 2.3f, 0.5f ), 0.05f, 3.0f, 10 );
        for ( int i = 0; i < 5; ++i )
        {
            float x = -1.16f + i * 0.58f + ( rnd( i ) - 0.5f ) * 0.12f, q = rnd( 7 + i );
            if ( q < 0.12f ) continue;
            box( kit.m_metal, Iron, x, 2.16f, 0.5f, 0.012f, 0.12f, 0.012f );
            soft( kit.m_cloth, q < 0.55f ? Color{ 206, 204, 192, 255 } : Color{ 168, 176, 178, 255 }, x, 1.22f, 0.5f,
                  0.17f, 0.82f, 0.15f, 0.12f, ( q - 0.5f ) * 0.8f );
            for ( float y : { 0.72f, 1.25f, 1.74f } )
                soft( kit.m_cloth, Strap, x, y, 0.5f, 0.178f, 0.025f, 0.158f, 0.02f, ( q - 0.5f ) * 0.8f );
        }
        block( -1.0f, 0.5f, 0.42f );
        block( 0.0f, 0.5f, 0.42f );
        block( 1.0f, 0.5f, 0.42f );
    }
    else if ( name == "crates" )
    {
        crateOf( -0.45f, 0.0f, 0.5f, 0.44f, Shell, 0.06f );
        crateOf( 0.48f, 0.0f, 0.46f, 0.38f, v % 2 ? Paint[1] : Frame, -0.12f );
        crateOf( -0.36f, 0.88f, 0.48f, 0.3f, v % 3 ? Frame : Paint[3], 0.4f );
        if ( v % 2 ) crateOf( 0.2f, 0.0f, 1.12f, 0.27f, Shell, 0.65f );
        block( -0.45f, 0.5f, 0.55f );
        block( 0.48f, 0.46f, 0.5f );
    }
    else if ( name == "opencrate" )
    {
        // A crate just opened: its lid against it, straw and what came in it.
        for ( float s : { -1.0f, 1.0f } )
        {
            box( kit.m_enamel, Shell, 0.0f, 0.3f, 0.45f + s * 0.4f, 0.62f, 0.3f, 0.03f );
            box( kit.m_enamel, Shell, s * 0.6f, 0.3f, 0.45f, 0.03f, 0.3f, 0.4f );
        }
        box( kit.m_cloth, { 188, 194, 190, 255 }, 0.0f, 0.42f, 0.45f, 0.57f, 0.03f, 0.37f );
        goods( v, -0.5f, 0.5f, 0.45f, 0.34f, 500 );
        goods( v, -0.45f, 0.45f, 0.45f, 0.6f, 520 );
        kit.m_enamel.m_color = Frame;
        kit.m_enamel.box( MatrixMultiply( MatrixRotateX( 1.15f ), M( 0.15f, 0.36f, 1.05f, 0.1f ) ),
                          { 0.6f, 0.025f, 0.4f } );
        for ( int i = 0; i < 6; ++i )
            box( kit.m_cloth, { 188, 194, 190, 255 }, -0.9f + rnd( i ) * 1.8f, 0.012f, 0.9f + rnd( 8 + i ) * 0.6f, 0.1f,
                 0.008f, 0.02f, rnd( 16 + i ) * 6.0f );
        block( 0.0f, 0.45f, 0.62f );
    }
    else if ( name == "sacks" )
    {
        const Color tone[3] = { Strap, { 176, 152, 110, 255 }, { 140, 126, 98, 255 } };
        for ( int i = 0; i < 3; ++i )
            for ( int k = 0; k < 2; ++k )
                sack( -0.66f + i * 0.66f, 0.0f, 0.32f + k * 0.44f, ( rnd( i * 2 + k ) - 0.5f ) * 0.35f,
                      tone[( i + k ) % 3] );
        for ( int i = 0; i < 2; ++i )
            sack( -0.32f + i * 0.66f, 0.25f, 0.4f + 0.12f * i, 0.4f + rnd( 9 + i ) * 0.6f, tone[( i + 1 ) % 3] );
        if ( v % 2 ) sack( 0.05f, 0.5f, 0.44f, 1.2f, tone[0] );
        // One has split: a fan of grain.
        kit.m_cloth.m_color = { 214, 176, 96, 255 };
        kit.m_cloth.blob( M( 0.75f, 0.0f, 1.0f ), { 0.36f, 0.09f, 0.28f }, 0.2f, h, 6 );
        block( -0.5f, 0.5f, 0.5f );
        block( 0.5f, 0.5f, 0.5f );
    }
    else if ( name == "barrels" )
    {
        const Color k[3] = { Paint[v % 6], Paint[( v + 2 ) % 6], { 120, 110, 100, 255 } };
        const float x[4] = { -0.62f, 0.0f, 0.62f, -0.3f }, z[4] = { 0.42f, 0.38f, 0.44f, 0.94f };
        for ( int i = 0; i < ( v % 3 ? 4 : 3 ); ++i )
        {
            cyl( kit.m_rust, k[i % 3], x[i], 0.0f, z[i], 0.29f, 0.88f, 18 );
            for ( float y : { 0.02f, 0.3f, 0.58f, 0.85f } )
                cyl( kit.m_rust, { 90, 84, 78, 255 }, x[i], y, z[i], 0.305f, 0.03f, 18 );
            cyl( kit.m_metal, Iron, x[i], 0.86f, z[i], 0.26f, 0.015f, 18 );
            cyl( kit.m_metal, Dark, x[i] + 0.13f, 0.87f, z[i] + 0.05f, 0.04f, 0.03f, 8 );
        }
        block( -0.45f, 0.5f, 0.5f );
        block( 0.45f, 0.45f, 0.45f );
    }
    else if ( name == "pallet" )
    {
        for ( int i = 0; i < 5; ++i ) box( kit.m_enamel, Frame, -0.6f + i * 0.3f, 0.14f, 0.0f, 0.12f, 0.02f, 0.6f );
        for ( float z : { -0.5f, 0.0f, 0.5f } ) box( kit.m_enamel, Dark, 0.0f, 0.06f, z, 0.72f, 0.06f, 0.06f );
        for ( int i = 0; i < 4; ++i )
            crateOf( i % 2 ? 0.34f : -0.34f, 0.16f, i / 2 ? 0.28f : -0.28f, 0.29f, i % 3 ? Shell : Paint[( v + i ) % 6],
                     0.02f * i );
        crateOf( 0.02f, 0.74f, 0.05f, 0.27f, Frame, 0.3f );
        // The net over it.
        for ( float x : { -0.66f, -0.22f, 0.22f, 0.66f } )
            pipe( kit.m_cloth, Strap,
                  { { x, 0.16f, -0.62f },
                    { x * 0.95f, 0.78f, -0.6f },
                    { x * 0.7f, 1.3f, 0.0f },
                    { x * 0.95f, 0.78f, 0.6f },
                    { x, 0.16f, 0.62f } },
                  0.014f );
        block( 0.0f, 0.0f, 0.82f );
    }
    else if ( name == "tarp" )
    {
        // Something large under a tarpaulin, tied down.
        kit.m_cloth.m_color = v % 2 ? Color{ 78, 96, 88, 255 } : Color{ 132, 118, 92, 255 };
        kit.m_cloth.blob( M( 0.0f, 0.15f, 0.62f ), { 1.0f, 0.85f, 0.56f }, 0.22f, h, 9 );
        kit.m_cloth.blob( M( 0.7f, 0.05f, 0.7f ), { 0.45f, 0.45f, 0.42f }, 0.25f, h + 7, 7 );
        for ( float x : { -0.55f, 0.1f, 0.6f } )
            pipe( kit.m_cloth, Strap,
                  { { x, 0.02f, 1.24f }, { x, 0.72f, 1.05f }, { x, 1.0f, 0.62f }, { x, 0.7f, 0.12f } }, 0.018f );
        block( -0.4f, 0.62f, 0.6f );
        block( 0.55f, 0.65f, 0.55f );
    }
    else if ( name == "stove" )
    {
        // The cookshop's hearth: a block stove with its fire, two big pots, a flue up the wall, the board beside it.
        box( kit.m_rust, { 92, 86, 82, 255 }, -0.55f, 0.42f, 0.5f, 0.68f, 0.42f, 0.4f );
        box( kit.m_metal, Dark, -0.55f, 0.86f, 0.5f, 0.72f, 0.03f, 0.44f );
        for ( float x : { -0.88f, -0.24f } )
        {
            box( kit.m_metal, Black, x, 0.42f, 0.905f, 0.2f, 0.16f, 0.01f );
            glow( x, 0.38f, 0.915f, { 0.15f, 0.09f, 0.01f }, { 9.0f, 2.8f, 0.5f, 0.0f } );
        }
        const Color soup[2] = { { 176, 96, 44, 255 }, { 128, 132, 70, 255 } };
        for ( int i = 0; i < 2; ++i )
        {
            float x = -0.88f + i * 0.64f;
            cyl( kit.m_metal, i ? Steel : Iron, x, 0.89f, 0.5f, 0.26f, 0.32f, 20 );
            cyl( kit.m_cloth, soup[i], x, 1.12f, 0.5f, 0.235f, 0.075f, 20 );
            for ( float s : { -1.0f, 1.0f } ) box( kit.m_metal, Dark, x + s * 0.28f, 1.1f, 0.5f, 0.05f, 0.015f, 0.05f );
        }
        pipe( kit.m_metal, Steel, { { -0.8f, 1.2f, 0.6f }, { -0.68f, 1.5f, 0.72f } }, 0.014f );
        pipe( kit.m_rust, { 86, 80, 76, 255 }, { { -0.55f, 0.88f, 0.16f }, { -0.55f, 3.0f, 0.16f } }, 0.11f );
        box( kit.m_enamel, Frame, 0.75f, 0.42f, 0.48f, 0.52f, 0.42f, 0.36f );
        box( kit.m_enamel, Shell, 0.75f, 0.87f, 0.48f, 0.58f, 0.035f, 0.42f );
        box( kit.m_enamel, { 176, 146, 104, 255 }, 0.6f, 0.92f, 0.55f, 0.2f, 0.015f, 0.14f, 0.2f );
        for ( int i = 0; i < 4; ++i )
            cyl( kit.m_cloth, i % 2 ? Color{ 188, 92, 48, 255 } : Color{ 122, 142, 74, 255 }, 0.5f + i * 0.08f, 0.93f,
                 0.5f + ( i % 2 ) * 0.08f, 0.035f, 0.035f, 8 );
        for ( int i = 0; i < 3; ++i )
            cyl( kit.m_metal, Color{ 200, 196, 184, 255 }, 1.08f, 0.905f + i * 0.035f, 0.36f, 0.11f, 0.03f, 14 );
        light( -0.55f, 0.6f, 1.3f, "fire", 2.6f, 3.6f );
        light( 0.2f, 1.9f, 0.9f, "accent", 2.4f, 4.0f );
        block( -0.85f, 0.5f, 0.5f );
        block( -0.2f, 0.5f, 0.5f );
        block( 0.75f, 0.48f, 0.55f );
    }
    else if ( name == "table" )
    {
        // A round table, stools, what was left on it.
        cyl( kit.m_metal, Dark, 0.0f, 0.0f, 0.0f, 0.26f, 0.04f, 16 );
        cyl( kit.m_metal, Iron, 0.0f, 0.0f, 0.0f, 0.05f, 0.72f, 10 );
        cyl( kit.m_enamel, Shell, 0.0f, 0.72f, 0.0f, 0.58f, 0.05f, 24 );
        cyl( kit.m_enamel, Frame, 0.0f, 0.715f, 0.0f, 0.6f, 0.035f, 24 );
        for ( int i = 0; i < 3; ++i )
        {
            float a = 0.7f + i * 2.09f + rnd( i ) * 0.5f;
            cyl( kit.m_metal, { 196, 190, 176, 255 }, 0.33f * cosf( a ), 0.77f, 0.33f * sinf( a ), 0.1f, 0.05f, 14 );
            cyl( kit.m_cloth, { 164, 92, 46, 255 }, 0.33f * cosf( a ), 0.79f, 0.33f * sinf( a ), 0.08f, 0.035f, 14 );
            stool( 0.95f * cosf( a ), 0.95f * sinf( a ) );
        }
        cyl( kit.m_metal, Paint[( h >> 3 ) % 6], 0.02f, 0.77f, 0.03f, 0.07f, 0.24f, 10 );
        block( 0.0f, 0.0f, 0.66f );
    }
    else if ( name == "longtable" )
    {
        // (A ship's, variant 1: pressed steel and pale plastic, bolted down.)
        const Color  Top = v ? Color{ 214, 216, 210, 255 } : Shell, Leg = v ? Color{ 120, 128, 132, 255 } : Frame;
        MeshBuilder &stuff = v ? kit.m_enamel : kit.m_enamel;
        box( stuff, Top, 0.0f, 0.74f, 0.0f, 1.35f, 0.04f, 0.42f );
        for ( float x : { -1.1f, 1.1f } )
        {
            box( stuff, Leg, x, 0.36f, 0.0f, 0.05f, 0.36f, 0.32f );
            box( stuff, Leg, x, 0.04f, 0.0f, 0.07f, 0.04f, 0.4f );
        }
        for ( float s : { -1.0f, 1.0f } )
        {
            box( stuff, v ? Color{ 62, 116, 122, 255 } : Frame, 0.0f, 0.43f, s * 0.82f, 1.25f, 0.035f, 0.15f );
            for ( float x : { -1.0f, 1.0f } ) box( kit.m_metal, Iron, x, 0.2f, s * 0.82f, 0.03f, 0.2f, 0.12f );
        }
        goods( 4, -1.1f, 0.2f, 0.78f, -0.12f, 600 );
        goods( 5, 0.4f, 1.1f, 0.78f, 0.14f, 620 );
        glow( 0.3f, 0.86f, -0.05f, { 0.04f, 0.07f, 0.04f }, Bulb );
        light( 0.3f, 1.3f, 0.0f, v ? "soft" : "accent", 1.6f, 3.0f );
        block( -0.75f, 0.0f, 0.7f );
        block( 0.75f, 0.0f, 0.7f );
    }
    else if ( name == "lockers" )
    {
        for ( int i = 0; i < 4; ++i )
        {
            float x = -0.72f + i * 0.48f;
            Color k = i == (int)( v % 4 ) ? Paint[( h >> 2 ) % 6] : Color{ 112, 124, 124, 255 };
            box( kit.m_metal, k, x, 0.96f, 0.28f, 0.23f, 0.94f, 0.25f );
            box( kit.m_metal, Dark, x, 1.92f, 0.28f, 0.235f, 0.02f, 0.255f );
            for ( float y : { 1.5f, 1.58f, 1.66f } ) box( kit.m_metal, Black, x, y, 0.535f, 0.12f, 0.012f, 0.005f );
            box( kit.m_metal, Steel, x + 0.16f, 1.0f, 0.54f, 0.015f, 0.07f, 0.015f );
        }
        box( kit.m_metal, { 112, 124, 124, 255 }, 0.98f, 0.96f, 0.7f, 0.015f, 0.9f, 0.21f );   // one door open
        soft( kit.m_cloth, Paint[3], -0.4f, 1.99f, 0.28f, 0.24f, 0.06f, 0.16f, 0.05f, 0.2f );
        crateOf( 0.45f, 1.94f, 0.27f, 0.16f, Shell, 0.3f );
        block( -0.45f, 0.3f, 0.45f );
        block( 0.5f, 0.3f, 0.45f );
    }
    else if ( name == "desk" )
    {
        // The post's desk: two screens, papers, a mug, the chair pushed back.
        box( kit.m_metal, Iron, 0.0f, 0.74f, 0.5f, 0.95f, 0.035f, 0.42f );
        box( kit.m_metal, { 104, 112, 110, 255 }, -0.66f, 0.36f, 0.5f, 0.24f, 0.36f, 0.36f );
        box( kit.m_metal, Dark, 0.88f, 0.36f, 0.5f, 0.03f, 0.36f, 0.36f );
        for ( int i = 0; i < 2; ++i )
        {
            float x = -0.35f + i * 0.62f, turn = i ? -0.25f : 0.2f;
            box( kit.m_metal, Black, x, 1.06f, 0.28f, 0.27f, 0.18f, 0.03f, turn );
            Matrix m = M( x, 1.06f, 0.28f, turn );
            kit.m_glows.push_back( { Vector3Transform( { 0.0f, 0.0f, 0.04f }, m ),
                                     { fabsf( R.x ) * 0.22f + 0.012f, 0.14f, fabsf( R.z ) * 0.22f + 0.012f },
                                     i ? Screen : Vector4Scale( Bulb, 0.3f ) } );
            box( kit.m_metal, Dark, x, 0.82f, 0.28f, 0.03f, 0.06f, 0.03f );
        }
        for ( int i = 0; i < 4; ++i )
            box( kit.m_cloth, { 220, 214, 196, 255 }, -0.2f + rnd( i ) * 0.8f, 0.778f + i * 0.004f,
                 0.62f + rnd( i + 5 ) * 0.16f, 0.1f, 0.003f, 0.14f, rnd( i + 9 ) * 1.5f );
        cyl( kit.m_metal, Paint[0], 0.72f, 0.775f, 0.66f, 0.045f, 0.1f, 10 );
        soft( kit.m_cloth, Rubber, 0.1f, 0.48f, 1.25f, 0.25f, 0.05f, 0.24f, 0.05f, 0.5f );
        soft( kit.m_cloth, Rubber, 0.22f, 0.85f, 1.47f, 0.24f, 0.26f, 0.04f, 0.04f, 0.5f );
        cyl( kit.m_metal, Iron, 0.1f, 0.0f, 1.25f, 0.04f, 0.45f, 8 );
        cyl( kit.m_metal, Dark, 0.1f, 0.0f, 1.25f, 0.24f, 0.05f, 12 );
        light( 0.0f, 1.3f, 0.9f, "green", 0.9f, 2.6f );
        block( -0.5f, 0.5f, 0.55f );
        block( 0.5f, 0.5f, 0.55f );
    }
    else if ( name == "bunk" )
    {
        for ( float x : { -1.0f, 1.0f } )
            for ( float z : { 0.08f, 0.84f } ) box( kit.m_metal, Iron, x, 0.86f, z, 0.03f, 0.86f, 0.03f );
        for ( float y : { 0.4f, 1.38f } )
        {
            box( kit.m_metal, Dark, 0.0f, y, 0.46f, 1.0f, 0.03f, 0.4f );
            soft( kit.m_cloth, { 178, 172, 156, 255 }, 0.0f, y + 0.1f, 0.46f, 0.94f, 0.08f, 0.36f, 0.05f );
            soft( kit.m_cloth, y < 1.0f ? Paint[1] : Paint[3], 0.3f, y + 0.17f, 0.47f, 0.62f, 0.05f, 0.38f, 0.045f,
                  0.05f );
            soft( kit.m_cloth, { 214, 208, 192, 255 }, -0.72f, y + 0.22f, 0.46f, 0.18f, 0.07f, 0.26f, 0.06f );
        }
        for ( float y : { 0.7f, 1.0f, 1.3f } ) box( kit.m_metal, Steel, 0.84f, y, 0.9f, 0.16f, 0.015f, 0.015f );
        soft( kit.m_cloth, Dark, -0.4f, 0.1f, 0.75f, 0.24f, 0.1f, 0.14f, 0.06f, 0.2f );
        block( -0.55f, 0.46f, 0.52f );
        block( 0.55f, 0.46f, 0.52f );
    }
    else if ( name == "weapons" )
    {
        // The guards' rack: batons and carbines upright, two shields leaning beside it.
        box( kit.m_metal, Dark, 0.0f, 0.1f, 0.24f, 0.8f, 0.1f, 0.2f );
        box( kit.m_metal, Iron, 0.0f, 1.12f, 0.14f, 0.8f, 0.05f, 0.05f );
        for ( int i = 0; i < 6; ++i )
        {
            float x = -0.64f + i * 0.256f;
            if ( i % 2 )
            {
                cyl( kit.m_metal, Black, x, 0.2f, 0.24f, 0.028f, 0.95f, 8 );
                glow( x, 1.12f, 0.25f, { 0.03f, 0.05f, 0.03f }, Vector4Scale( Cold, 0.5f ) );
            }
            else
            {
                box( kit.m_metal, Black, x, 0.72f, 0.24f, 0.022f, 0.52f, 0.04f );
                box( kit.m_enamel, Frame, x, 0.36f, 0.25f, 0.028f, 0.16f, 0.055f );
                box( kit.m_metal, Dark, x, 0.72f, 0.31f, 0.018f, 0.1f, 0.05f );
            }
        }
        for ( int i = 0; i < 2; ++i )
        {
            kit.m_metal.m_color = i ? Color{ 84, 96, 112, 255 } : Color{ 96, 108, 124, 255 };
            kit.m_metal.roundedBox(
                MatrixMultiply( MatrixRotateX( -0.22f ), M( 1.15f + i * 0.12f, 0.62f, 0.34f + i * 0.16f, -0.15f ) ),
                { 0.3f, 0.6f, 0.03f }, 0.03f, 2 );
        }
        block( -0.3f, 0.24f, 0.45f );
        block( 0.5f, 0.24f, 0.45f );
    }
    else if ( name == "board" )
    {
        // On the wall: the price list and the papers pinned round it, a lamp over them.
        box( kit.m_enamel, Frame, 0.0f, 1.55f, 0.06f, 0.95f, 0.55f, 0.03f );
        box( kit.m_enamel, { 38, 46, 50, 255 }, 0.0f, 1.55f, 0.09f, 0.88f, 0.48f, 0.01f );
        for ( int i = 0; i < 8; ++i )
            box( kit.m_cloth, i % 3 ? Color{ 222, 214, 192, 255 } : Color{ 212, 180, 110, 255 },
                 -0.7f + ( i % 4 ) * 0.46f + rnd( i ) * 0.06f, 1.76f - ( i / 4 ) * 0.42f + rnd( i + 9 ) * 0.05f, 0.105f,
                 0.13f + 0.04f * rnd( i + 3 ), 0.16f, 0.004f );
        box( kit.m_metal, Dark, 0.0f, 2.22f, 0.24f, 0.4f, 0.04f, 0.07f );
        glow( 0.0f, 2.175f, 0.24f, { 0.34f, 0.01f, 0.05f }, Bulb );
        light( 0.0f, 1.9f, 0.6f, "accent", 1.8f, 3.0f );
    }
    else if ( name == "lanterns" )
    {
        // A string of lights from the wall to a post out in the room.
        cyl( kit.m_metal, Iron, 1.6f, 0.0f, 1.7f, 0.04f, 2.6f, 8 );
        box( kit.m_metal, Dark, 1.6f, 0.05f, 1.7f, 0.2f, 0.05f, 0.2f );
        std::vector<Vector3> wire;
        for ( int i = 0; i <= 10; ++i )
        {
            float t = i / 10.0f;
            wire.push_back( { -1.6f + 3.2f * t, 2.62f - 0.5f * 4.0f * t * ( 1.0f - t ), 0.05f + 1.65f * t } );
        }
        pipe( kit.m_metal, Black, wire, 0.012f );
        for ( int i = 1; i < 10; i += 2 )
        {
            Vector3 q = wire[i];
            glow( q.x, q.y - 0.09f, q.z, { 0.05f, 0.065f, 0.05f },
                  i % 4 == 1 ? Bulb : Vector4{ 6.0f, 2.6f, 0.9f, 0.0f } );
        }
        light( 0.0f, 1.9f, 0.9f, "accent", 2.4f, 4.6f );
        block( 1.6f, 1.7f, 0.22f );
    }
    else if ( name == "rug" )
    {
        Color k = Paint[( v * 5 ) % 6];
        box( kit.m_cloth, k, 0.0f, 0.008f, 0.0f, 1.25f, 0.008f, 0.85f );
        for ( float s : { -1.0f, 1.0f } )
        {
            box( kit.m_cloth, Linen, 0.0f, 0.0165f, s * 0.7f, 1.1f, 0.003f, 0.035f );
            box( kit.m_cloth, Linen, s * 1.07f, 0.0165f, 0.0f, 0.035f, 0.003f, 0.7f );
            for ( int i = 0; i < 9; ++i )
                box( kit.m_cloth, Strap, s * 1.3f, 0.006f, -0.72f + i * 0.18f, 0.06f, 0.004f, 0.015f );
        }
        for ( int i = 0; i < 3; ++i )
            box( kit.m_cloth, i % 2 ? Linen : Paint[( v + 2 ) % 6], -0.6f + i * 0.6f, 0.0165f, 0.0f, 0.18f, 0.003f,
                 0.18f, PI * 0.25f );
    }
    else if ( name == "cart" )
    {
        // A handcart with its load.
        for ( float s : { -1.0f, 1.0f } )
        {
            kit.m_enamel.m_color = Dark;
            kit.m_enamel.cylinder( lieZ( -0.1f, 0.34f, s * 0.5f - 0.03f ), 0.34f, 0.06f, 20 );
            kit.m_metal.m_color = Iron;
            kit.m_metal.cylinder( lieZ( -0.1f, 0.34f, s * 0.5f - 0.045f ), 0.09f, 0.09f, 10 );
            box( kit.m_enamel, Frame, 0.9f, 0.5f, s * 0.3f, 0.5f, 0.03f, 0.03f );
            box( kit.m_enamel, Shell, 0.0f, 0.62f, s * 0.38f, 0.72f, 0.12f, 0.025f );
        }
        box( kit.m_enamel, Shell, 0.0f, 0.5f, 0.0f, 0.74f, 0.03f, 0.4f );
        box( kit.m_metal, Iron, 1.38f, 0.5f, 0.0f, 0.03f, 0.025f, 0.34f );
        box( kit.m_enamel, Dark, 0.55f, 0.24f, 0.0f, 0.03f, 0.24f, 0.05f );
        for ( int i = 0; i < 3; ++i )
            sack( -0.42f + i * 0.42f, 0.53f, ( rnd( i ) - 0.5f ) * 0.2f, 1.4f + rnd( i + 4 ) * 0.4f,
                  i % 2 ? Strap : Linen );
        block( 0.0f, 0.0f, 0.7f );
        block( 0.9f, 0.0f, 0.35f );
    }
    else if ( name == "hopper" )
    {
        // A grain hopper from the drum's farming days, its paint faded, a heap of the last grain under its mouth.
        Color faded = { 124, 146, 108, 255 };
        for ( float x : { -0.62f, 0.62f } )
            for ( float z : { -0.62f, 0.62f } )
                box( kit.m_rust, { 104, 96, 84, 255 }, x, 0.85f, z, 0.05f, 0.85f, 0.05f );
        kit.m_rust.m_color = faded;
        kit.m_rust.lathe( M( 0.0f, 0.0f, 0.0f ),
                          { { 0.14f, 0.55f },
                            { 0.16f, 0.62f },
                            { 0.84f, 1.35f },
                            { 0.86f, 1.4f },
                            { 0.86f, 2.6f },
                            { 0.8f, 2.68f },
                            { 0.0f, 2.8f } },
                          24 );
        for ( float y : { 1.4f, 1.98f, 2.56f } )
            cyl( kit.m_rust, { 96, 100, 84, 255 }, 0.0f, y, 0.0f, 0.89f, 0.05f, 24 );
        cyl( kit.m_metal, Iron, 0.0f, 2.74f, 0.0f, 0.24f, 0.1f, 14 );
        kit.m_cloth.m_color = { 214, 176, 96, 255 };
        kit.m_cloth.blob( M( 0.0f, 0.0f, 0.0f ), { 0.55f, 0.24f, 0.5f }, 0.12f, h, 8 );
        for ( float s : { -0.16f, 0.16f } ) box( kit.m_metal, Steel, s, 1.35f, 0.96f, 0.02f, 1.35f, 0.02f );
        for ( int i = 0; i < 8; ++i ) box( kit.m_metal, Steel, 0.0f, 0.3f + i * 0.32f, 0.96f, 0.16f, 0.015f, 0.015f );
        block( 0.0f, 0.0f, 0.95f );
    }
    else if ( name == "conveyor" )
    {
        // A sorting belt, crates on it, its motor at one end.
        for ( float x : { -1.3f, 0.0f, 1.3f } )
            for ( float s : { -0.3f, 0.3f } ) box( kit.m_metal, Iron, x, 0.36f, s, 0.04f, 0.36f, 0.04f );
        for ( float s : { -0.38f, 0.38f } ) box( kit.m_rust, Paint[2], 0.0f, 0.76f, s, 1.6f, 0.07f, 0.03f );
        box( kit.m_cloth, Rubber, 0.0f, 0.77f, 0.0f, 1.58f, 0.03f, 0.34f );
        for ( int i = 0; i < 12; ++i )
            box( kit.m_cloth, Black, -1.45f + i * 0.264f, 0.803f, 0.0f, 0.012f, 0.004f, 0.33f );
        for ( float x : { -1.6f, 1.6f } )
        {
            kit.m_metal.m_color = Steel;
            kit.m_metal.cylinder( lieZ( x, 0.77f, -0.34f ), 0.07f, 0.68f, 12 );
        }
        soft( kit.m_metal, Paint[1], 1.35f, 0.42f, 0.0f, 0.2f, 0.16f, 0.24f, 0.05f );
        crateOf( -0.9f, 0.8f, 0.02f, 0.2f, Shell, 0.15f );
        goods( v, -0.45f, 0.5f, 0.8f, 0.0f, 700 );
        crateOf( 0.85f, 0.8f, -0.05f, 0.17f, Paint[0], 0.5f );
        for ( float x : { -1.1f, 0.0f, 1.1f } ) block( x, 0.0f, 0.55f );
    }
    else if ( name == "pump" )
    {
        // A pump on its bed: motor, housing, a red valve wheel, a pipe up the wall and one to the drain in the floor.
        box( kit.m_metal, Dark, 0.0f, 0.08f, 0.6f, 0.95f, 0.08f, 0.36f );
        kit.m_rust.m_color = Paint[3];
        kit.m_rust.cylinder( lieX( -0.85f, 0.5f, 0.6f ), 0.29f, 0.85f, 20 );
        for ( int i = 0; i < 6; ++i )
        {
            kit.m_metal.m_color = Dark;
            kit.m_metal.cylinder( lieX( -0.78f + i * 0.13f, 0.5f, 0.6f ), 0.31f, 0.03f, 20 );
        }
        kit.m_metal.m_color = Steel;
        kit.m_metal.cylinder( lieX( 0.0f, 0.5f, 0.6f ), 0.09f, 0.25f, 12 );
        soft( kit.m_metal, Iron, 0.5f, 0.5f, 0.6f, 0.28f, 0.34f, 0.28f, 0.08f );
        pipe( kit.m_rust, { 128, 112, 96, 255 },
              { { 0.5f, 0.8f, 0.6f }, { 0.5f, 1.4f, 0.55f }, { 0.5f, 1.6f, 0.3f }, { 0.5f, 3.0f, 0.18f } }, 0.1f );
        pipe( kit.m_rust, { 128, 112, 96, 255 },
              { { 0.78f, 0.42f, 0.6f }, { 1.15f, 0.42f, 0.62f }, { 1.3f, 0.34f, 0.8f }, { 1.3f, 0.02f, 1.0f } },
              0.09f );
        for ( float y : { 0.86f, 1.45f } ) cyl( kit.m_metal, Iron, 0.5f, y, 0.58f, 0.16f, 0.05f, 16 );
        for ( int i = 0; i < 4; ++i )
        {
            kit.m_rust.m_color = Paint[0];
            kit.m_rust.box( MatrixMultiply( MatrixRotateZ( i * PI * 0.25f ), M( 0.5f, 1.14f, 0.84f ) ),
                            { 0.19f, 0.018f, 0.018f } );
        }
        pipe( kit.m_metal, Iron, { { 0.5f, 1.14f, 0.56f }, { 0.5f, 1.14f, 0.86f } }, 0.025f );
        glow( -0.2f, 0.83f, 0.6f, { 0.04f, 0.03f, 0.04f }, v % 3 ? Green : Red );
        block( -0.45f, 0.6f, 0.5f );
        block( 0.5f, 0.6f, 0.45f );
    }
    else if ( name == "workbench" )
    {
        // A bench with a vice, tools on the board above it, a lamp over the work.
        box( kit.m_enamel, Shell, 0.0f, 0.86f, 0.45f, 1.05f, 0.05f, 0.4f );
        for ( float x : { -0.95f, 0.95f } )
            for ( float z : { 0.14f, 0.76f } ) box( kit.m_metal, Iron, x, 0.4f, z, 0.04f, 0.42f, 0.04f );
        box( kit.m_metal, Dark, 0.0f, 0.24f, 0.45f, 0.95f, 0.02f, 0.34f );
        crateOf( -0.55f, 0.26f, 0.45f, 0.19f, Paint[2], 0.1f );
        box( kit.m_metal, Iron, 0.72f, 1.0f, 0.66f, 0.1f, 0.09f, 0.15f );
        box( kit.m_metal, Steel, 0.72f, 1.02f, 0.86f, 0.09f, 0.06f, 0.04f );
        goods( 2, -0.9f, 0.4f, 0.91f, 0.42f, 800 );
        goods( 0, -0.5f, 0.3f, 0.91f, 0.62f, 820 );
        box( kit.m_enamel, { 82, 88, 84, 255 }, 0.0f, 1.58f, 0.05f, 1.0f, 0.42f, 0.02f );
        for ( int i = 0; i < 7; ++i )
            box( kit.m_metal, i % 2 ? Steel : Paint[i % 6], -0.82f + i * 0.27f, 1.58f + 0.08f * ( i % 3 - 1 ), 0.09f,
                 0.025f + 0.02f * rnd( i ), 0.14f + 0.08f * rnd( i + 9 ), 0.015f );
        box( kit.m_metal, Dark, 0.0f, 2.16f, 0.42f, 0.5f, 0.035f, 0.1f );
        glow( 0.0f, 2.12f, 0.42f, { 0.44f, 0.01f, 0.07f }, { 7.0f, 6.6f, 5.6f, 0.0f } );
        light( 0.0f, 1.8f, 0.7f, "key", 3.2f, 3.8f );
        block( -0.5f, 0.45f, 0.55f );
        block( 0.5f, 0.45f, 0.55f );
    }
    else if ( name == "machine" )
    {
        // A lathe the size of a bed: housing, chuck, the work in it, a tray of chips.
        soft( kit.m_rust, { 88, 116, 104, 255 }, 0.0f, 0.4f, 0.5f, 1.25f, 0.4f, 0.38f, 0.06f );
        soft( kit.m_rust, { 98, 126, 114, 255 }, -0.82f, 1.02f, 0.5f, 0.42f, 0.34f, 0.34f, 0.07f );
        kit.m_metal.m_color = Steel;
        kit.m_metal.cylinder( lieX( -0.4f, 1.0f, 0.5f ), 0.2f, 0.12f, 18 );
        kit.m_metal.cylinder( lieX( -0.28f, 1.0f, 0.5f ), 0.07f, 0.95f, 12 );
        soft( kit.m_metal, Iron, 0.85f, 0.95f, 0.5f, 0.2f, 0.18f, 0.2f, 0.05f );
        box( kit.m_metal, Dark, 0.1f, 0.83f, 0.55f, 0.85f, 0.03f, 0.3f );
        for ( int i = 0; i < 9; ++i )
            box( kit.m_metal, Steel, -0.5f + rnd( i ) * 1.2f, 0.87f, 0.35f + rnd( i + 9 ) * 0.4f, 0.03f, 0.008f, 0.012f,
                 rnd( i + 20 ) * 6.0f );
        for ( int i = 0; i < 3; ++i )
            glow( -0.98f + i * 0.12f, 1.2f, 0.845f, { 0.025f, 0.025f, 0.008f },
                  i == 0 ? Green : ( i == 1 ? Red : Bulb ) );
        block( -0.75f, 0.5f, 0.55f );
        block( 0.0f, 0.5f, 0.5f );
        block( 0.75f, 0.5f, 0.55f );
    }
    else if ( name == "generator" )
    {
        soft( kit.m_rust, Paint[2], 0.0f, 0.62f, 0.55f, 0.95f, 0.5f, 0.42f, 0.06f );
        box( kit.m_metal, Dark, 0.0f, 0.08f, 0.55f, 1.02f, 0.08f, 0.46f );
        box( kit.m_grate, Dark, -0.45f, 0.62f, 0.98f, 0.34f, 0.34f, 0.012f );
        box( kit.m_metal, Iron, 0.45f, 0.75f, 0.98f, 0.3f, 0.2f, 0.012f );
        for ( int i = 0; i < 3; ++i )
            glow( 0.28f + i * 0.17f, 0.82f, 0.995f, { 0.035f, 0.035f, 0.006f }, i == 2 && v % 2 ? Red : Green );
        for ( int i = 0; i < 6; ++i ) box( kit.m_metal, Dark, -0.6f + i * 0.13f, 1.125f, 0.55f, 0.04f, 0.012f, 0.3f );
        pipe( kit.m_rust, { 90, 78, 70, 255 },
              { { 0.7f, 1.1f, 0.45f }, { 0.7f, 1.5f, 0.4f }, { 0.7f, 1.7f, 0.2f }, { 0.7f, 3.0f, 0.16f } }, 0.08f );
        pipe( kit.m_cloth, Black,
              { { -0.9f, 0.3f, 0.7f }, { -1.15f, 0.05f, 0.9f }, { -1.2f, 0.03f, 1.4f }, { -0.7f, 0.03f, 1.6f } },
              0.035f );
        light( 0.4f, 1.0f, 1.3f, "green", 0.7f, 2.2f );
        block( -0.5f, 0.55f, 0.58f );
        block( 0.5f, 0.55f, 0.58f );
    }
    else if ( name == "screen" )
    {
        // A folding screen of cloth: what is behind it is nobody's business.
        for ( int i = 0; i < 3; ++i )
        {
            float  x = -0.72f + i * 0.72f, turn = i % 2 ? 0.35f : -0.35f;
            Matrix m = M( x, 0.0f, 0.0f, turn );
            kit.m_cloth.m_color = v % 2 ? Color{ 126, 148, 132, 255 } : Color{ 190, 178, 148, 255 };
            kit.m_cloth.box( MatrixMultiply( MatrixTranslate( 0.0f, 0.98f, 0.0f ), m ), { 0.36f, 0.78f, 0.012f } );
            kit.m_metal.m_color = Iron;
            for ( float s : { -0.37f, 0.37f } )
                kit.m_metal.box( MatrixMultiply( MatrixTranslate( s, 0.92f, 0.0f ), m ), { 0.018f, 0.92f, 0.018f } );
            for ( float y : { 0.2f, 1.78f } )
                kit.m_metal.box( MatrixMultiply( MatrixTranslate( 0.0f, y, 0.0f ), m ), { 0.37f, 0.018f, 0.018f } );
        }
        for ( float x : { -0.7f, 0.0f, 0.7f } ) block( x, 0.0f, 0.3f );
    }
    else if ( name == "washbasin" )
    {
        soft( kit.m_metal, { 188, 194, 192, 255 }, 0.0f, 0.82f, 0.34f, 0.95f, 0.12f, 0.28f, 0.05f );
        box( kit.m_metal, { 40, 58, 62, 255 }, 0.0f, 0.935f, 0.36f, 0.84f, 0.006f, 0.2f );
        for ( float x : { -0.8f, 0.8f } ) box( kit.m_metal, Iron, x, 0.36f, 0.3f, 0.04f, 0.36f, 0.04f );
        for ( float x : { -0.45f, 0.45f } )
        {
            pipe( kit.m_metal, Steel,
                  { { x, 0.94f, 0.1f }, { x, 1.22f, 0.12f }, { x, 1.24f, 0.3f }, { x, 1.14f, 0.34f } }, 0.022f );
            box( kit.m_metal, { 150, 176, 184, 255 }, x, 1.68f, 0.04f, 0.3f, 0.3f, 0.012f );
        }
        pipe( kit.m_rust, { 120, 108, 96, 255 }, { { 0.0f, 0.72f, 0.3f }, { 0.0f, 0.3f, 0.3f }, { 0.0f, 0.12f, 0.1f } },
              0.05f );
        soft( kit.m_cloth, Linen, 0.98f, 1.2f, 0.12f, 0.03f, 0.28f, 0.14f, 0.025f );
        cyl( kit.m_metal, Iron, -0.65f, 0.0f, 0.75f, 0.17f, 0.28f, 14 );
        block( -0.45f, 0.34f, 0.45f );
        block( 0.45f, 0.34f, 0.45f );
    }
    else if ( name == "growrack" )
    {
        // The farm's growing trays: most plants dead, a few still green under the one lamp that burns.
        for ( float x : { -1.1f, 1.1f } )
            for ( float z : { 0.12f, 0.72f } )
                box( kit.m_metal, { 158, 170, 158, 255 }, x, 1.0f, z, 0.03f, 1.0f, 0.03f );
        for ( int i = 0; i < 3; ++i )
        {
            float y = 0.32f + i * 0.72f;
            box( kit.m_metal, { 138, 156, 140, 255 }, 0.0f, y, 0.42f, 1.12f, 0.07f, 0.34f );
            box( kit.m_rock, { 78, 62, 48, 255 }, 0.0f, y + 0.065f, 0.42f, 1.06f, 0.012f, 0.28f );
            for ( int k = 0; k < 9; ++k )
            {
                float q = rnd( i * 9 + k ), x = -0.96f + k * 0.24f, z = 0.28f + 0.28f * rnd( 40 + i * 9 + k );
                bool  green = i == 2 ? q > 0.35f : q > 0.8f;
                float tall = green ? 0.1f + 0.12f * q : 0.05f + 0.06f * q;
                kit.m_cloth.m_color = green ? Color{ 96, 142, 70, 255 } : Color{ 142, 118, 74, 255 };
                kit.m_cloth.blob( M( x, y + 0.07f, z ), { 0.1f, tall, 0.09f }, 0.35f, h + i * 9 + k, 5 );
            }
        }
        box( kit.m_metal, Dark, 0.0f, 2.1f, 0.42f, 0.9f, 0.03f, 0.08f );
        glow( 0.0f, 2.065f, 0.42f, { 0.8f, 0.01f, 0.05f }, { 4.4f, 3.0f, 4.4f, 0.0f } );
        m_lights.push_back( { P( 0.0f, 1.95f, 0.9f ), { 1.8f, 1.35f, 1.7f }, 3.2f, 0.0f } );
        block( -0.6f, 0.42f, 0.55f );
        block( 0.6f, 0.42f, 0.55f );
    }
    else if ( name == "watertank" )
    {
        cyl( kit.m_rust, { 112, 132, 128, 255 }, 0.0f, 0.12f, 0.75f, 0.68f, 1.75f, 26 );
        for ( float y : { 0.14f, 0.72f, 1.3f, 1.84f } ) cyl( kit.m_metal, Iron, 0.0f, y, 0.75f, 0.7f, 0.05f, 26 );
        cyl( kit.m_metal, Dark, 0.0f, 0.0f, 0.75f, 0.72f, 0.12f, 26 );
        cyl( kit.m_metal, Iron, 0.18f, 1.87f, 0.75f, 0.22f, 0.07f, 16 );
        pipe( kit.m_rust, { 128, 112, 96, 255 },
              { { -0.3f, 1.86f, 0.7f }, { -0.3f, 2.2f, 0.6f }, { -0.3f, 2.35f, 0.3f }, { -0.3f, 2.4f, 0.0f } }, 0.07f );
        pipe( kit.m_metal, Steel, { { 0.45f, 0.45f, 1.25f }, { 0.52f, 0.45f, 1.45f }, { 0.52f, 0.34f, 1.48f } },
              0.03f );
        cyl( kit.m_metal, Iron, 0.55f, 0.0f, 1.5f, 0.17f, 0.26f, 14 );
        cyl( kit.m_metal, { 60, 92, 96, 255 }, 0.55f, 0.2f, 1.5f, 0.15f, 0.03f, 14 );
        block( 0.0f, 0.75f, 0.76f );
    }
    else if ( name == "hoist" )
    {
        // A chain hoist on a gallows, an engine half taken apart hanging in it.
        for ( float x : { -1.0f, 1.0f } )
        {
            box( kit.m_rust, Paint[2], x, 1.15f, 0.0f, 0.06f, 1.15f, 0.06f );
            box( kit.m_rust, Paint[2], x, 0.05f, 0.0f, 0.08f, 0.05f, 0.5f );
        }
        box( kit.m_rust, Paint[2], 0.0f, 2.32f, 0.0f, 1.12f, 0.08f, 0.07f );
        for ( float x : { -0.12f, 0.12f } )
            pipe( kit.m_metal, Steel, { { x, 2.26f, 0.0f }, { x * 2.4f, 1.3f, 0.0f } }, 0.016f );
        soft( kit.m_metal, Dark, 0.0f, 1.0f, 0.0f, 0.46f, 0.28f, 0.3f, 0.06f, 0.2f );
        for ( int i = 0; i < 4; ++i )
            cyl( kit.m_metal, i == 2 ? Paint[0] : Steel, -0.3f + i * 0.2f, 1.26f, 0.0f, 0.07f, 0.14f, 10 );
        pipe( kit.m_cloth, Black, { { 0.35f, 0.85f, 0.2f }, { 0.55f, 0.4f, 0.4f }, { 0.4f, 0.03f, 0.6f } }, 0.025f );
        box( kit.m_metal, Iron, 0.1f, 0.03f, 0.1f, 0.5f, 0.03f, 0.35f, 0.1f );
        block( 0.0f, 0.0f, 0.55f );
        block( -1.0f, 0.0f, 0.2f );
        block( 1.0f, 0.0f, 0.2f );
    }
    else if ( name == "junk" )
    {
        for ( int i = 0; i < 16; ++i )
        {
            MeshBuilder &b = i % 3 == 0 ? kit.m_rust : ( i % 3 == 1 ? kit.m_metal : kit.m_box );
            b.m_color = i % 4 ? ( i % 2 ? Iron : Color{ 132, 104, 84, 255 } ) : Paint[(int)( rnd( i ) * 5.9f )];
            float a = rnd( i ) * 6.28f, d = 0.75f * rnd( i + 20 ), low = 0.42f * ( 1.0f - d );
            b.box( place( P( d * cosf( a ), low + 0.08f * rnd( i + 60 ), 0.62f + d * 0.65f * sinf( a ) ),
                          { rnd( i + 30 ) - 0.5f, rnd( i + 40 ) * 6.0f, rnd( i + 50 ) - 0.5f } ),
                   { 0.1f + 0.24f * rnd( i + 3 ), 0.025f + 0.05f * rnd( i + 5 ), 0.08f + 0.18f * rnd( i + 7 ) } );
        }
        kit.m_rust.m_color = { 120, 96, 78, 255 };
        kit.m_rust.cylinder( MatrixMultiply( MatrixRotateZ( 1.2f ), M( -0.3f, 0.3f, 0.7f, 0.6f ) ), 0.06f, 1.1f, 10 );
        block( -0.3f, 0.62f, 0.55f );
        block( 0.4f, 0.62f, 0.5f );
    }
    else if ( name == "drain" )
    {
        // A grating in the floor, square to the room, where water has somewhere to go.
        box( kit.m_metal, Black, 0.0f, 0.004f, 0.0f, 0.42f, 0.004f, 0.42f );
        for ( float s : { -0.44f, 0.44f } )
        {
            box( kit.m_metal, Iron, s, 0.014f, 0.0f, 0.03f, 0.014f, 0.47f );
            box( kit.m_metal, Iron, 0.0f, 0.014f, s, 0.47f, 0.014f, 0.03f );
        }
        for ( int i = 0; i < 7; ++i ) box( kit.m_metal, Iron, -0.36f + i * 0.12f, 0.014f, 0.0f, 0.018f, 0.012f, 0.42f );
    }
    else if ( name == "bucket" )
    {
        cyl( kit.m_metal, Iron, 0.0f, 0.0f, 0.0f, 0.16f, 0.28f, 14 );
        cyl( kit.m_metal, { 58, 88, 92, 255 }, 0.0f, 0.22f, 0.0f, 0.14f, 0.03f, 14 );
        pipe( kit.m_enamel, Shell, { { 0.1f, 0.05f, 0.1f }, { 0.5f, 1.3f, -0.35f } }, 0.018f );
    }
    else if ( name == "bench" )
    {
        box( kit.m_enamel, Shell, 0.0f, 0.44f, 0.3f, 0.95f, 0.035f, 0.2f );
        for ( float x : { -0.75f, 0.75f } ) box( kit.m_metal, Iron, x, 0.2f, 0.3f, 0.04f, 0.2f, 0.16f );
        if ( v % 2 ) soft( kit.m_cloth, Paint[( h >> 4 ) % 6], 0.5f, 0.55f, 0.3f, 0.24f, 0.08f, 0.16f, 0.06f, 0.4f );
        block( -0.4f, 0.3f, 0.35f );
        block( 0.4f, 0.3f, 0.35f );
    }
    else if ( name == "can" )
    {
        // A freighter's cargo can: two metres through, lying in its cradle, ribs round it, a band in its owner's colour.
        static const Color Can[4] = {
            { 226, 230, 232, 255 }, { 176, 194, 200, 255 }, { 214, 206, 188, 255 }, { 160, 174, 184, 255 }
        };
        const Color k = Can[v % 4];
        kit.m_box.m_color = k;
        kit.m_box.cylinder( lieX( -1.6f, 1.12f, 1.1f ), 0.96f, 3.2f, 26 );
        kit.m_metal.m_color = Dark;
        for ( float x : { -1.52f, -0.55f, 0.55f, 1.4f } )
            kit.m_metal.cylinder( lieX( x, 1.12f, 1.1f ), 1.0f, 0.12f, 26 );
        for ( float x : { -1.68f, 1.6f } ) kit.m_metal.cylinder( lieX( x, 1.12f, 1.1f ), 0.72f, 0.08f, 20 );
        kit.m_cloth.m_color = Paint[( h >> 4 ) % 6];
        kit.m_cloth.cylinder( lieX( 0.8f, 1.12f, 1.1f ), 0.968f, 0.34f, 26 );
        for ( float x : { -1.05f, 1.05f } )
        {
            box( kit.m_metal, Iron, x, 0.14f, 1.1f, 0.12f, 0.14f, 1.0f );
            for ( float z : { 0.38f, 1.82f } ) box( kit.m_metal, Iron, x, 0.36f, z, 0.1f, 0.3f, 0.1f );
        }
        block( -0.85f, 1.1f, 0.95f );
        block( 0.85f, 1.1f, 0.95f );
    }
    else if ( name == "corerack" )
    {
        // Cores in their rack: three shelves of cold boxes, each with a light that breathes for whoever is in it.
        for ( float x : { -1.15f, 0.0f, 1.15f } )
            for ( float z : { 0.06f, 0.6f } ) box( kit.m_metal, Iron, x, 1.12f, z, 0.035f, 1.12f, 0.035f );
        for ( int i = 0; i < 3; ++i )
        {
            const float y = 0.18f + i * 0.7f;
            box( kit.m_metal, Dark, 0.0f, y - 0.04f, 0.33f, 1.18f, 0.03f, 0.3f );
            for ( int k = 0; k < 6; ++k )
            {
                const float x = -0.95f + k * 0.38f, q = rnd( i * 7 + k );
                if ( q > 0.93f ) continue;   // one that was sold
                box( kit.m_metal, { 122, 134, 142, 255 }, x, y + 0.24f, 0.32f, 0.155f, 0.24f, 0.25f );
                glow( x, y + 0.26f, 0.575f, { 0.03f, 0.14f, 0.008f },
                      Vector4Scale( { 0.4f, 1.7f, 4.4f, 0.0f }, 0.45f + 0.6f * q ) );
            }
        }
        box( kit.m_metal, Iron, 0.0f, 2.26f, 0.33f, 1.2f, 0.04f, 0.32f );
        light( 0.0f, 1.3f, 1.1f, "cold", 1.1f, 2.8f );
        block( -0.6f, 0.3f, 0.6f );
        block( 0.6f, 0.3f, 0.6f );
    }
    else if ( name == "suits" )
    {
        // Pressure suits by the lock, hung from a rail by their shoulders, the helmets on the shelf over them.
        pipe( kit.m_metal, Steel, { { -1.05f, 1.72f, 0.3f }, { 1.05f, 1.72f, 0.3f } }, 0.025f );
        for ( float x : { -1.05f, 1.05f } ) box( kit.m_metal, Iron, x, 1.05f, 0.18f, 0.03f, 1.05f, 0.16f );
        box( kit.m_metal, Iron, 0.0f, 2.0f, 0.22f, 1.08f, 0.02f, 0.2f );
        for ( int i = 0; i < 3; ++i )
        {
            const float x = -0.68f + i * 0.68f;
            if ( rnd( 60 + i ) > 0.85f ) continue;   // someone is out
            const Color k = i == 1 ? Color{ 196, 104, 50, 255 } : Color{ 196, 194, 184, 255 };
            soft( kit.m_cloth, k, x, 1.36f, 0.32f, 0.23f, 0.31f, 0.14f, 0.09f );
            for ( float s : { -1.0f, 1.0f } )
            {
                soft( kit.m_cloth, k, x + s * 0.3f, 1.25f, 0.33f, 0.07f, 0.36f, 0.08f, 0.06f );
                soft( kit.m_cloth, k, x + s * 0.11f, 0.68f, 0.32f, 0.095f, 0.44f, 0.11f, 0.07f );
                box( kit.m_metal, Dark, x + s * 0.11f, 0.16f, 0.36f, 0.08f, 0.07f, 0.15f );
            }
            box( kit.m_metal, Steel, x, 1.42f, 0.48f, 0.13f, 0.1f, 0.04f );
            glow( x, 1.45f, 0.525f, { 0.05f, 0.015f, 0.005f }, Green );
            kit.m_metal.m_color = { 206, 206, 200, 255 };
            kit.m_metal.blob( M( x, 2.17f, 0.22f ), { 0.17f, 0.17f, 0.18f }, 0.0f, h + i, 10 );
            kit.m_metal.m_color = Black;
            kit.m_metal.blob( M( x, 2.18f, 0.28f ), { 0.13f, 0.1f, 0.14f }, 0.0f, h + i, 10 );
        }
        block( -0.5f, 0.25f, 0.5f );
        block( 0.5f, 0.25f, 0.5f );
    }
    else if ( name == "handrail" )
    {
        // What one holds on to when the ship takes way: a padded rail along the wall.
        pipe( kit.m_metal, { 206, 168, 84, 255 }, { { -0.98f, 1.05f, 0.14f }, { 0.98f, 1.05f, 0.14f } }, 0.032f );
        for ( float x : { -0.8f, 0.0f, 0.8f } ) box( kit.m_metal, Iron, x, 1.05f, 0.07f, 0.03f, 0.05f, 0.07f );
        box( kit.m_metal, Dark, 0.0f, 0.22f, 0.05f, 0.98f, 0.12f, 0.05f );
    }
    else if ( name == "medbed" )
    {
        // A sickbay bed, its head at the wall: rails, a blanket turned back, a monitor on an arm, a drip.
        const Color White = { 208, 212, 212, 255 };
        for ( float x : { -0.4f, 0.4f } )
            for ( float z : { 0.25f, 1.95f } ) cyl( kit.m_metal, Iron, x, 0.0f, z, 0.03f, 0.5f, 8 );
        box( kit.m_enamel, White, 0.0f, 0.52f, 1.1f, 0.46f, 0.04f, 0.98f );
        soft( kit.m_cloth, White, 0.0f, 0.63f, 1.1f, 0.43f, 0.08f, 0.95f, 0.06f );
        soft( kit.m_cloth, White, 0.0f, 0.76f, 0.36f, 0.27f, 0.06f, 0.17f, 0.05f );
        soft( kit.m_cloth, v % 2 ? Color{ 96, 128, 134, 255 } : Color{ 120, 130, 112, 255 }, 0.02f, 0.68f, 1.42f, 0.46f,
              0.07f, 0.64f, 0.05f );
        for ( float x : { -0.48f, 0.48f } )
            pipe( kit.m_metal, Steel,
                  { { x, 0.55f, 0.6f }, { x, 0.88f, 0.6f }, { x, 0.88f, 1.2f }, { x, 0.55f, 1.2f } }, 0.016f );
        pipe( kit.m_metal, Iron, { { 0.62f, 1.7f, 0.05f }, { 0.62f, 1.6f, 0.45f } }, 0.025f );
        box( kit.m_metal, Dark, 0.62f, 1.55f, 0.5f, 0.24f, 0.17f, 0.03f );
        glow( 0.62f, 1.55f, 0.535f, { 0.2f, 0.13f, 0.006f }, Vector4Scale( Screen, 0.7f ) );
        cyl( kit.m_metal, Steel, -0.66f, 0.0f, 0.35f, 0.018f, 1.85f, 8 );
        soft( kit.m_cloth, { 176, 196, 190, 255 }, -0.66f, 1.66f, 0.4f, 0.07f, 0.13f, 0.03f, 0.03f );
        block( 0.0f, 0.6f, 0.5f );
        block( 0.0f, 1.5f, 0.5f );
    }
    else if ( name == "galley" )
    {
        // The galley's line: a steel counter with a sink and a hob, cupboards over it, cups on their hooks.
        box( kit.m_enamel, { 168, 174, 176, 255 }, 0.0f, 0.43f, 0.32f, 1.25f, 0.43f, 0.3f );
        box( kit.m_metal, Steel, 0.0f, 0.89f, 0.34f, 1.28f, 0.03f, 0.34f );
        for ( float x : { -0.83f, 0.0f, 0.83f } ) box( kit.m_metal, Dark, x, 0.45f, 0.625f, 0.39f, 0.34f, 0.008f );
        box( kit.m_enamel, { 150, 158, 160, 255 }, 0.0f, 1.92f, 0.2f, 1.25f, 0.3f, 0.19f );
        for ( float x : { -0.62f, 0.0f, 0.62f } ) box( kit.m_metal, Dark, x, 1.92f, 0.395f, 0.008f, 0.28f, 0.005f );
        box( kit.m_metal, Dark, -0.75f, 0.925f, 0.36f, 0.27f, 0.006f, 0.2f );
        pipe( kit.m_metal, Steel, { { -0.75f, 0.92f, 0.1f }, { -0.75f, 1.2f, 0.12f }, { -0.75f, 1.18f, 0.3f } },
              0.018f );
        for ( float x : { 0.55f, 0.95f } )
        {
            cyl( kit.m_metal, Black, x, 0.92f, 0.36f, 0.14f, 0.012f, 18 );
            glow( x, 0.937f, 0.36f, { 0.075f, 0.004f, 0.075f }, { 2.6f, 0.5f, 0.12f, 0.0f } );
        }
        cyl( kit.m_metal, Iron, 0.55f, 0.94f, 0.36f, 0.15f, 0.22f, 18 );
        cyl( kit.m_metal, { 150, 70, 52, 255 }, 0.05f, 0.92f, 0.3f, 0.1f, 0.24f, 14 );
        for ( int i = 0; i < 5; ++i )
            cyl( kit.m_cloth, Paint[( h + i * 5 ) % 6], -0.3f + i * 0.13f, 1.48f, 0.3f, 0.04f, 0.09f, 10 );
        glow( 0.0f, 1.6f, 0.3f, { 1.0f, 0.012f, 0.03f }, Vector4Scale( Bulb, 0.8f ) );
        light( 0.0f, 1.5f, 0.8f, "warm", 2.4f, 3.6f );
        block( -0.65f, 0.35f, 0.62f );
        block( 0.65f, 0.35f, 0.62f );
    }
    else if ( name == "scrubber" )
    {
        // Life support: filter drums side by side, a header pipe over them, a light on each that is green so far.
        for ( int i = 0; i < 3; ++i )
        {
            const float x = -0.82f + i * 0.82f;
            cyl( kit.m_metal, { 146, 156, 158, 255 }, x, 0.08f, 0.45f, 0.35f, 1.7f, 22 );
            cyl( kit.m_metal, Dark, x, 0.0f, 0.45f, 0.4f, 0.1f, 22 );
            for ( int k = 0; k < 4; ++k ) cyl( kit.m_metal, Iron, x, 0.4f + k * 0.34f, 0.45f, 0.365f, 0.05f, 22 );
            cyl( kit.m_metal, Dark, x, 1.78f, 0.45f, 0.22f, 0.1f, 16 );
            pipe( kit.m_metal, Steel, { { x, 1.85f, 0.45f }, { x, 2.15f, 0.45f }, { x, 2.2f, 0.25f } }, 0.07f );
            glow( x, 1.62f, 0.82f, { 0.04f, 0.04f, 0.01f }, rnd( 90 + i ) > 0.75f ? Red : Green );
        }
        pipe( kit.m_metal, { 128, 138, 142, 255 }, { { -1.2f, 2.22f, 0.22f }, { 1.2f, 2.22f, 0.22f } }, 0.12f );
        light( 0.0f, 1.5f, 1.2f, "green", 0.7f, 2.6f );
        block( -0.65f, 0.45f, 0.65f );
        block( 0.65f, 0.45f, 0.65f );
    }
    else if ( name == "partslot" )
    {
        // Numbered lots on the floor, each on its cloth: arms, legs, what people are worth in pieces.
        for ( int i = 0; i < 3; ++i )
        {
            float x = -1.0f + i * 1.0f;
            box( kit.m_cloth, i % 2 ? Linen : Color{ 150, 162, 150, 255 }, x, 0.008f, 0.0f, 0.42f, 0.006f, 0.55f,
                 ( rnd( i ) - 0.5f ) * 0.12f );
            goods( i == 1 ? 1 : 0, x - 0.32f, x + 0.32f, 0.015f, -0.2f, 900 + i * 20 );
            goods( 0, x - 0.32f, x + 0.32f, 0.015f, 0.3f, 960 + i * 20 );
            box( kit.m_cloth, { 226, 216, 186, 255 }, x + 0.34f, 0.09f, 0.52f, 0.07f, 0.09f, 0.004f );
        }
    }
    else if ( name.rfind( "clutter", 0 ) == 0 )
        clutter( std::max( 0, atoi( name.c_str() + 7 ) ), v << 4, at, yaw, kit );   // one of the old scatter's things
    else
    {
        PieceFrame large( *this, h, at, yaw, kit );
        if ( !large.ship( name, v ) && !large.market( name, v ) && !large.ark( name, v ) && !large.bank( name, v ) &&
             !large.prison( name, v ) && !large.siege( name, v ) && !large.court( name, v ) && !large.core( name, v ) &&
             !large.mill( name, v ) && !large.moon( name, v ) && !large.centre( name, v ) &&
             !large.outside( name, v ) && !large.yard( name, v ) && !large.refinery( name, v ) &&
             !large.iceSea( name, v ) && !large.rogue( name, v ) && !large.halden( name, v ) &&
             !large.gardens( name, v ) && !large.brannt( name, v ) && !large.tesh( name, v ) &&
             !large.outerSkin( name, v ) && !large.starLifter( name, v ) && !large.oreStream( name, v ) &&
             !large.drowned( name, v ) && !large.net( name, v ) && !large.kessel( name, v ) &&
             !large.kalvar( name, v ) && !large.shift( name, v ) && !large.talgrund( name, v ) &&
             !large.lighter( name, v ) && !large.cooling( name, v ) && !large.hub( name, v ) )
            TraceLog( LOG_WARNING, "SETS: no piece named %s", name.c_str() );
    }
    for ( MeshBuilder *b : { &kit.m_metal, &kit.m_rust, &kit.m_enamel, &kit.m_box, &kit.m_cloth, &kit.m_enamel,
                             &kit.m_rock, &kit.m_grate, &kit.m_hazard } )
        b->m_color = WHITE;
}

}   // namespace spaceopera
