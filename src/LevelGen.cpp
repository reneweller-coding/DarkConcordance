/**
 * @file LevelGen.cpp
 * @brief The level generator: the layout (rooms on a way, side rooms, corridors, doors, the exit lift), the dressing
 *        per theme (cover, pits with bridges, raised floors, stalls, shelves, stacks), and what is placed (packs,
 *        champions, lockers, terminals, capsules, pickups, lights, triggers, the autopilot's route).
 * @author Rene Weller
 */
#include "LevelGen.h"

#include <algorithm>
#include <cmath>
#include <deque>
#include <map>
#include <set>
#include <sstream>
#include <vector>

namespace spaceopera
{

namespace
{

/** @brief A small random generator of its own (xorshift), so a seed always builds the same level. */
struct Rng
{
    unsigned m_s;
    unsigned next()
    {
        m_s ^= m_s << 13;
        m_s ^= m_s >> 17;
        m_s ^= m_s << 5;
        return m_s;
    }
    float f() { return ( next() >> 8 ) * ( 1.0f / 16777216.0f ); }
    int range( int lo, int hi ) { return hi <= lo ? lo : lo + (int)( next() % (unsigned)( hi - lo + 1 ) ); }
    bool chance( float p ) { return f() < p; }
};

/** @brief Rows and columns, inclusive. */
struct Rect
{
    int m_r0, m_c0, m_r1, m_c1;
    /** @return whether it comes closer than `margin` cells to the other */
    bool hits( const Rect &o, int margin ) const
    {
        return m_r0 - margin <= o.m_r1 && o.m_r0 <= m_r1 + margin && m_c0 - margin <= o.m_c1 && o.m_c0 <= m_c1 + margin;
    }
    int width() const { return m_c1 - m_c0 + 1; }
    int height() const { return m_r1 - m_r0 + 1; }
    Rect grown( int n ) const { return { m_r0 - n, m_c0 - n, m_r1 + n, m_c1 + n }; }
};

enum RoomKind
{
    START,
    MAIN,
    SIDE,
    ARENA
};

struct Room
{
    Rect        m_r;                 ///< the floor inside the walls
    int         m_kind;              ///< START, MAIN, SIDE, ARENA
    std::string m_theme;             ///< its theme's name
    int         m_in = -1;           ///< the corridor one comes in by
    std::string m_role;              ///< what it is for (a plan's room: LevelSets.cpp), else ""
    int         m_section = 0;       ///< the section it lies in (a plan's), else 0
    char        m_size = 0;          ///< its class in the plan (PlanRoom), else 0
    bool        m_plain = false;     ///< a side room without a champion's hoard
    bool        m_window = false;    ///< a window in its floor
    bool        m_rows = false;      ///< rows of crates in it
    bool        m_channel = false;   ///< a channel across it (planned rooms, "=~")
    int         m_over = 0;          ///< so many cells north of it stay open space (planned rooms, "=^")
    /** @brief The room with what it keeps open north of it. */
    Rect reach() const { return { m_r.m_r0 - m_over, m_r.m_c0, m_r.m_r1, m_r.m_c1 }; }
};

struct Hall
{
    Rect m_r;                  ///< its floor (through both walls)
    int  m_from, m_to;         ///< the rooms it joins
    int  m_dir;                ///< from `from` to `to`: 0 north, 1 east, 2 south, 3 west
    bool m_door;               ///< a door in the wall of `to`
    bool m_lock = false;       ///< a door in the wall of `from` (out into the open)
    bool m_bulkhead = false;   ///< the door between two sections of a plan
    char m_trigger = 0;        ///< the trigger it carries (a plan's), else 0
};

/**
 * @brief A room the recipe asks for ("genroom"): what it is for, its theme, its class.
 * @details The classes: k a cabin, s small, m middling, l large, g a gangway (long, four cells wide), a an alley (long, six or
 *          seven cells wide), b the set piece's hall, or one of the halls with a plan of their own (hallPlan).
 */
struct PlanRoom
{
    std::string           m_role, m_theme;
    char                  m_size = 'm';        ///< its class
    int                   m_w = 0, m_h = 0;    ///< its own size (cells; written in metres, "14x12"), 0: its class's
    bool                  m_least = false;     ///< ("14x12+": at least so large, for what stands in it)
    float                 m_chance = 1.0f;     ///< how likely it is there at all
    char                  m_trigger = 0;       ///< a trigger in the corridor into it
    bool                  m_window = false;    ///< a window in its floor
    bool                  m_rows = false;      ///< rows of crates (or what its theme has for them)
    bool                  m_channel = false;   ///< a channel across it (planned rooms, "=~")
    int                   m_over = 0;          ///< so many cells north of it stay open space ("=^")
    bool                  m_shut = false;      ///< a side room: behind a door, with lockers and a champion
    int                   m_section = 0;       ///< its section
    std::vector<PlanRoom> m_sides;             ///< the rooms that open off it
    bool long_() const { return m_size == 'g' || m_size == 'a'; }
};

struct Pack
{
    std::string           m_letters;   ///< who (map letters)
    float                 m_weight;    ///< how often
    std::set<std::string> m_where;     ///< in rooms of these themes only (none: everywhere)
};

/**
 * @brief A set piece's hall whose furniture has its places (its role in assets/sets): always the same size, those cells kept
 *        free of people and finds, its cover standing where it does not hide them. Rows and columns from its north-west.
 */
struct HallPlan
{
    char                               m_size;     ///< its class in a plan
    int                                m_w, m_h;   ///< its size (cells)
    std::vector<Rect>                  m_holds;    ///< kept free for its sets
    std::vector<std::pair<Rect, char>> m_cover;    ///< blocks to take cover behind, and of what
};

/** @return the plan of a hall of this class, or null if it is an ordinary room's; compact: the smaller one if there is */
const HallPlan *hallPlan( char size, bool compact = false )
{
    static const std::vector<HallPlan> smaller = {
        // A bridge one crosses in a few steps: twenty metres by sixteen.
        { 'c',
          10,
          8,
          { { 0, 2, 0, 7 }, { 1, 3, 2, 6 }, { 4, 4, 5, 5 }, { 1, 0, 2, 1 }, { 1, 8, 2, 9 }, { 4, 1, 4, 2 }, { 4, 7, 4, 8 } },
          {} },
    };
    if ( compact )
        for ( const HallPlan &h : smaller )
            if ( h.m_size == size ) return &h;
    static const std::vector<HallPlan> halls = {
        // A bridge: its screens over the north wall, the desks, the captain's step.
        { 'c',
          14,
          12,
          { { 0, 1, 1, 12 },
            { 2, 5, 3, 8 },
            { 5, 6, 8, 7 },
            { 2, 2, 3, 3 },
            { 2, 10, 3, 11 },
            { 5, 2, 6, 3 },
            { 5, 10, 6, 11 } },
          {} },
        // The Taxator's hall: his steps with the scales, the benches; four pillars.
        { 't',
          18,
          14,
          { { 0, 5, 2, 12 }, { 6, 3, 8, 5 }, { 6, 12, 8, 14 } },
          { { { 4, 4, 4, 4 }, '#' },
            { { 4, 13, 4, 13 }, '#' },
            { { 10, 4, 10, 4 }, '#' },
            { { 10, 13, 10, 13 }, '#' } } },
        // The ark's hall before its bridge: the shut gate in the north, rows of sleepers.
        { 'w',
          18,
          14,
          { { 0, 5, 1, 12 } },
          { { { 4, 2, 4, 5 }, '+' }, { { 4, 12, 4, 15 }, '+' }, { { 9, 2, 9, 5 }, '+' }, { { 9, 12, 9, 15 }, '+' } } },
        // Mother Sevenfold's hall: her seven seats in the north, the knot in the middle, racks of cores.
        { 'n',
          20,
          15,
          { { 0, 6, 1, 13 }, { 7, 9, 8, 10 } },
          { { { 3, 1, 3, 3 }, '|' },
            { { 3, 16, 3, 18 }, '|' },
            { { 7, 1, 7, 3 }, '|' },
            { { 7, 16, 7, 18 }, '|' },
            { { 11, 2, 11, 5 }, '|' },
            { { 11, 14, 11, 17 }, '|' } } },
        // The Dungeon's hall: the glass cell in the north, four pillars.
        { 'z',
          20,
          15,
          { { 0, 7, 1, 12 } },
          { { { 4, 4, 4, 4 }, '#' },
            { { 4, 15, 4, 15 }, '#' },
            { { 10, 4, 10, 4 }, '#' },
            { { 10, 15, 10, 15 }, '#' } } },
        // The great hearing hall: the archons' tiers in the north, the benches in rows, an aisle between them.
        { 'h',
          20,
          15,
          { { 0, 5, 1, 14 } },
          { { { 5, 2, 5, 6 }, '+' },
            { { 5, 13, 5, 17 }, '+' },
            { { 8, 2, 8, 6 }, '+' },
            { { 8, 13, 8, 17 }, '+' },
            { { 11, 2, 11, 6 }, '+' },
            { { 11, 13, 11, 17 }, '+' } } },
        // The hall of the Mill's core: the core in the north, racks along the sides, its middle open.
        { 'q',
          20,
          15,
          { { 0, 7, 1, 12 } },
          { { { 4, 2, 4, 4 }, '+' },
            { { 4, 15, 4, 17 }, '+' },
            { { 7, 2, 7, 5 }, '+' },
            { { 7, 14, 7, 17 }, '+' },
            { { 11, 3, 11, 6 }, '+' },
            { { 11, 13, 11, 16 }, '+' } } },
        // The foreman's hall: the furnace in the north, a channel down either side with a gap to cross it, crucibles.
        { 'o',
          20,
          15,
          { { 0, 7, 1, 12 } },
          { { { 3, 4, 5, 4 }, '~' },
            { { 8, 4, 10, 4 }, '~' },
            { { 3, 15, 5, 15 }, '~' },
            { { 8, 15, 10, 15 }, '~' },
            { { 5, 1, 6, 2 }, 'F' },
            { { 5, 17, 6, 18 }, 'F' },
            { { 11, 7, 12, 7 }, 'F' },
            { { 11, 12, 12, 12 }, 'F' } } },
        // The archon's hall: what it thinks with in the north, four pillars, blocks between them.
        { 'r',
          20,
          15,
          { { 0, 7, 1, 12 } },
          { { { 4, 4, 5, 4 }, '#' },
            { { 4, 15, 5, 15 }, '#' },
            { { 9, 4, 10, 4 }, '#' },
            { { 9, 15, 10, 15 }, '#' },
            { { 7, 1, 7, 2 }, '+' },
            { { 7, 17, 7, 18 }, '+' },
            { { 11, 7, 11, 8 }, '+' },
            { { 11, 11, 11, 12 }, '+' } } },
        // The yard's head piece: open space north of it with the gate's ring, stacks of girders, two openings.
        { 'y',
          20,
          15,
          { { 0, 5, 1, 14 } },
          { { { 4, 3, 5, 4 }, '#' },
            { { 4, 15, 5, 16 }, '#' },
            { { 7, 8, 8, 11 }, '~' },
            { { 10, 3, 11, 4 }, '#' },
            { { 10, 15, 11, 16 }, '#' } } },
        // The archive of lists: the great list in the north, rows of shelves, an aisle down the middle.
        { 'v',
          20,
          15,
          { { 0, 5, 1, 14 } },
          { { { 4, 1, 4, 4 }, '|' },
            { { 4, 15, 4, 18 }, '|' },
            { { 7, 3, 7, 6 }, '|' },
            { { 7, 13, 7, 16 }, '|' },
            { { 10, 1, 10, 4 }, '|' },
            { { 10, 15, 10, 18 }, '|' } } },
    };
    for ( const HallPlan &h : halls )
        if ( h.m_size == size ) return &h;
    return nullptr;
}

/** @brief What the gen... lines ask for. */
struct Recipe
{
    int                      m_rooms = 8;   ///< rooms on the way, both ends included
    int                      m_side = 3;    ///< side rooms
    int                      m_wMin = 10, m_wMax = 16, m_hMin = 8, m_hMax = 13;   ///< a room's size (cells)
    std::vector<std::string> m_themes;                                            ///< themes to choose from
    std::string              m_arenaTheme;                                        ///< the set piece's theme
    std::vector<Pack>        m_packs;                                             ///< enemy packs
    float                    m_density = 1.0f;                                    ///< packs per 100 floor cells
    float                    m_elite = 0.2f;                                      ///< share of packs led by a champion
    std::string              m_arena = "guardian";                                ///< the set piece: taxator, guardian
    std::string              m_guard = "%";                                       ///< the guardian's kinds (letters)
    std::vector<std::string> m_notes;                                             ///< terminal texts to scatter
    bool                     m_void = false;    ///< open space around the rooms instead of rock
    std::set<std::string>    m_outdoor;         ///< themes out in the open: no walls, no air
    std::set<std::string>    m_wild;            ///< themes laid out as in the wild: ragged rooms, winding ways
    std::set<std::string>    m_shape;           ///< a plan's platforms of these themes are cut to shape
    std::string              m_startTheme;      ///< the start's theme (an airlock, say)
    float                    m_oxygen = 0.0f;   ///< chance of an oxygen canister in a room out in the open
    float                    m_water = 0.0f;    ///< chance of a ball of water floating in a room
    struct Feature
    {
        char        m_what;    ///< its sign in the map
        float       m_rate;    ///< how many per room
        std::string m_where;   ///< only in a planned room of this role ("": in all)
    };
    std::vector<Feature> m_features;   ///< things per room: bore holes, geysers, coils, power cells
    struct ThingRate
    {
        std::string m_name, m_where;   ///< what, where: main, side, arena, all
        float       m_rate;
    };
    std::vector<ThingRate> m_things;             ///< things by name per room ("genthing name rate where")
    char                   m_hover = 0;          ///< who hangs over the abyss beside the rooms (balloon guards)
    float                  m_hoverRate = 0.0f;   ///< how many per room
    int                    m_power = 0;          ///< the ark: every door on the way locked until powered (its cost)
    /// "genmix small large": the shares of small (12-16 m) and of large rooms (24-32 m), the rest middling; below 0
    /// every room by gensize. A room's packs then follow its class, not its floor alone.
    float                 m_mixSmall = -1.0f, m_mixLarge = 0.0f;
    std::vector<PlanRoom> m_plan;   ///< the rooms on the way by name, in their order; none: by the dice
    bool mixed() const { return m_mixSmall >= 0.0f; }
    /// "genwealth 1 | 2 | 3": a plan's rooms as large as the place can afford aboard: 1 a poor one (a mining station),
    /// 2 an ordinary one (a freighter: a chamber 6-8 m, a room 10-12 m, a hall 16-20 m long, ways four metres wide),
    /// 3 a rich one (rooms and ways half as wide again). Rooms out in the open stay as they are. Class d is the
    /// exception with a reason: a dock, a dome. 0: the old, large rooms. "genwealth 1 alien cryo": rooms of these themes
    /// keep their own measure all the same: nobody built them for people. "genwealth 1 clinic=3": a rich laboratory in a
    /// poor mine.
    int                        m_wealth = 0;
    std::set<std::string>      m_vast;
    std::map<std::string, int> m_other;   ///< themes with a wealth of their own
    bool compact() const { return m_wealth > 0; }
    /** @return a room of this theme is as small as rooms aboard */
    bool compact( const std::string &theme ) const { return compact() && !m_vast.count( theme ) && !open( theme ); }
    /** @return how rich a room of this theme is (1 .. 3) */
    int wealth( const std::string &theme ) const
    {
        auto it = m_other.find( theme );
        return std::clamp( it == m_other.end() ? m_wealth : it->second, 1, 3 );
    }
    /** @return a plan's room of this theme lies out in the open and has its own outline (genshape, genwild) */
    bool open( const std::string &theme ) const
    {
        return !m_plan.empty() && m_outdoor.count( theme ) && ( m_shape.count( theme ) || m_wild.count( theme ) );
    }
    bool machine() const
    {
        return m_arena == "tug" || m_arena == "rig" || m_arena == "bell" || m_arena == "lance" ||
               m_arena == "platform" || m_arena == "column" || m_arena == "catcher";
    }
};

const int DR[4] = { -1, 0, 1, 0 };   ///< north, east, south, west
const int DC[4] = { 0, 1, 0, -1 };

/** @brief Smooth value noise in two dimensions (-1 .. 1): the wild rooms' ragged outlines. */
float noise2( float x, float y, unsigned seed )
{
    auto lattice = [seed]( int i, int j )
    {
        unsigned h = (unsigned)i * 374761393u + (unsigned)j * 668265263u + seed * 2246822519u;
        h = ( h ^ ( h >> 13 ) ) * 1274126177u;
        return ( ( h ^ ( h >> 16 ) ) & 0xffffu ) / 32767.5f - 1.0f;
    };
    int   i = (int)floorf( x ), j = (int)floorf( y );
    float fx = x - i, fy = y - j;
    fx = fx * fx * ( 3.0f - 2.0f * fx ), fy = fy * fy * ( 3.0f - 2.0f * fy );
    float a = lattice( i, j ), b = lattice( i + 1, j ), c = lattice( i, j + 1 ), d = lattice( i + 1, j + 1 );
    return a + ( b - a ) * fx + ( c - a ) * fy + ( a - b - c + d ) * fx * fy;
}

std::string trim( const std::string &s )
{
    size_t a = s.find_first_not_of( " \t\r" );
    size_t b = s.find_last_not_of( " \t\r" );
    return a == std::string::npos ? std::string() : s.substr( a, b - a + 1 );
}

/**
 * @brief One "genroom" line: a room on the way and the rooms that open off it.
 * @details `genroom <role> <theme> <class> [?chance] [@trigger]`, then for each side room `+` (behind a door, with a
 *          champion and lockers) or `:` (open or with a plain door) and the same again. `a|b` as a role: one of them;
 *          `=_` a window in its floor, `=+` rows of crates in it, `=~` a channel
 *          across it with two bridges, `=^` open space kept north of it (for what hangs there beside its platform).
 * @param[in] in       the line after its key
 * @param[in] section  the section it lies in
 * @param[in,out] plan the rooms so far
 */
void planRoom( std::istream &in, int section, std::vector<PlanRoom> &plan )
{
    PlanRoom    room;
    PlanRoom   *at = &room;
    int         field = 0;
    std::string word;
    room.m_section = section;
    while ( in >> word )
    {
        if ( word == "+" || word == ":" )
        {
            room.m_sides.push_back( PlanRoom{} );
            at = &room.m_sides.back();
            at->m_section = section;
            at->m_shut = word == "+";
            field = 0;
        }
        else if ( word[0] == '?' )
            at->m_chance = (float)atof( word.c_str() + 1 );
        else if ( word[0] == '@' && word.size() > 1 )
            at->m_trigger = word[1];
        else if ( isdigit( (unsigned char)word[0] ) && word.find( 'x' ) != std::string::npos )
            at->m_w = atoi( word.c_str() ) / 2, at->m_h = atoi( word.c_str() + word.find( 'x' ) + 1 ) / 2,
            at->m_least = word.back() == '+';
        else if ( word == "=_" )
            at->m_window = true;
        else if ( word == "=+" )
            at->m_rows = true;
        else if ( word == "=~" )
            at->m_channel = true;
        else if ( word == "=^" )
            at->m_over = 6;
        else if ( field == 0 )
            at->m_role = word, ++field;
        else if ( field == 1 )
            at->m_theme = word, ++field;
        else
            at->m_size = word[0];
    }
    if ( !room.m_role.empty() && !room.m_theme.empty() ) plan.push_back( room );
}

/**
 * @brief The recipe with its plan thrown: which of the rooms that may be missing are there, which role of several.
 * @param[in] r     the recipe
 * @param[in] seed  the level's
 */
Recipe thrown( Recipe r, unsigned seed )
{
    if ( r.m_plan.empty() ) return r;
    Rng                   dice{ seed * 40503u + 977u };
    std::vector<PlanRoom> plan;
    auto                  pick = [&]( PlanRoom &p )
    {
        std::vector<std::string> names;
        std::stringstream        in( p.m_role );
        std::string              one;
        while ( std::getline( in, one, '|' ) ) names.push_back( one );
        p.m_role = names[dice.next() % names.size()];
    };
    for ( PlanRoom p : r.m_plan )
    {
        if ( !dice.chance( p.m_chance ) ) continue;
        pick( p );
        std::vector<PlanRoom> sides;
        for ( PlanRoom s : p.m_sides )
            if ( dice.chance( s.m_chance ) ) pick( s ), sides.push_back( s );
        p.m_sides = sides;
        plan.push_back( p );
    }
    r.m_plan = plan;
    r.m_rooms = (int)plan.size();
    r.m_side = 0;
    if ( !r.mixed() ) r.m_mixSmall = 0.0f;   // (its rooms are of classes, too)
    return r;
}

/** @brief Splits a level file into its recipe, the header lines to pass on and its sections. */
Recipe parse( const std::string &text, std::string &head, std::string &tail )
{
    Recipe            r;
    std::stringstream in( text );
    std::string       line;
    bool              body = false;
    int               section = 0;
    while ( std::getline( in, line ) )
    {
        if ( !line.empty() && line.back() == '\r' ) line.pop_back();
        std::string t = trim( line );
        if ( !t.empty() && t[0] == '[' ) body = true;
        if ( body )
        {
            tail += line + "\n";
            continue;
        }
        std::stringstream kv( t );
        std::string       key;
        kv >> key;
        if ( key.rfind( "gen", 0 ) != 0 )
        {
            head += line + "\n";
            continue;
        }
        std::string s;
        if ( key == "genrooms" )
            kv >> r.m_rooms;
        else if ( key == "genside" )
            kv >> r.m_side;
        else if ( key == "genwealth" )
        {
            kv >> r.m_wealth;
            for ( std::string theme; kv >> theme; )
                if ( size_t at = theme.find( '=' ); at != std::string::npos )
                    r.m_other[theme.substr( 0, at )] = atoi( theme.c_str() + at + 1 );
                else
                    r.m_vast.insert( theme );
        }
        else if ( key == "gensize" )
            kv >> r.m_wMin >> r.m_wMax >> r.m_hMin >> r.m_hMax;
        else if ( key == "genmix" )
            kv >> r.m_mixSmall >> r.m_mixLarge;
        else if ( key == "gensection" )
        {
            // The sections of a plan: passed on to the level (their names, gravity and lamps).
            kv >> section;
            std::getline( kv, s );
            head += "section " + std::to_string( section ) + s + "\n";
        }
        else if ( key == "genroom" )
            planRoom( kv, section, r.m_plan );
        else if ( key == "gentheme" )
            while ( kv >> s ) r.m_themes.push_back( s );
        else if ( key == "genarenatheme" )
            kv >> r.m_arenaTheme;
        else if ( key == "genpack" )
        {
            Pack p{ "", 1.0f, {} };
            kv >> p.m_letters >> p.m_weight;
            while ( kv >> s ) p.m_where.insert( s );
            if ( !p.m_letters.empty() ) r.m_packs.push_back( p );
        }
        else if ( key == "gendensity" )
            kv >> r.m_density;
        else if ( key == "genelite" )
            kv >> r.m_elite;
        else if ( key == "genarena" )
            kv >> r.m_arena;
        else if ( key == "genguard" )
            kv >> r.m_guard;
        else if ( key == "gennote" )
            while ( kv >> s ) r.m_notes.push_back( s );
        else if ( key == "genvoid" )
        {
            int on = 0;
            kv >> on;
            r.m_void = on != 0;
        }
        else if ( key == "genoutdoor" )
            while ( kv >> s ) r.m_outdoor.insert( s );
        else if ( key == "genwild" )
            while ( kv >> s ) r.m_wild.insert( s );
        else if ( key == "genshape" )
            while ( kv >> s ) r.m_shape.insert( s );
        else if ( key == "genstarttheme" )
            kv >> r.m_startTheme;
        else if ( key == "genoxygen" )
            kv >> r.m_oxygen;
        else if ( key == "genwater" )
            kv >> r.m_water;
        else if ( key == "genfeature" )
        {
            std::string sym;
            float       rate = 0.0f;
            kv >> sym >> rate >> s;
            if ( !sym.empty() ) r.m_features.push_back( { sym[0], rate, s } );
        }
        else if ( key == "genthing" )
        {
            Recipe::ThingRate th;
            kv >> th.m_name >> th.m_rate >> th.m_where;
            if ( th.m_where.empty() ) th.m_where = "all";
            if ( !th.m_name.empty() ) r.m_things.push_back( th );
        }
        else if ( key == "genhover" )
        {
            std::string sym;
            kv >> sym >> r.m_hoverRate;
            r.m_hover = sym.empty() ? 0 : sym[0];
        }
        else if ( key == "genpower" )
        {
            kv >> r.m_power;
            head += "console " + std::to_string( r.m_power ) + "\n";
        }
    }
    if ( r.m_themes.empty() ) r.m_themes.push_back( "service" );
    if ( r.m_arenaTheme.empty() ) r.m_arenaTheme = r.m_themes[0];
    if ( r.m_packs.empty() ) r.m_packs.push_back( { "LLL", 1.0f } );
    r.m_rooms = std::max( 3, r.m_rooms );
    return r;
}

/** @brief One level being generated. */
class Gen
{
public:
    /**
     * @param[in] r       the recipe
     * @param[in] seed    this try's
     * @param[in] strict  a plan's side rooms must all find their place
     */
    Gen( const Recipe &r, unsigned seed, bool strict )
        : m_rc( r ), m_strict( strict ), m_rng{ seed * 2654435761u + 12345u }, m_wildRng{ seed * 7919u + 17u }
    {
    }

    /** @return false if the rooms would not fit (another seed then) */
    bool run()
    {
        if ( !layout() ) return false;
        normalise();
        carve();
        for ( size_t i = 0; i < m_rooms.size(); ++i ) dress( (int)i );
        for ( const Room &room : m_rooms )
            if ( wild( room ) ) soften( room.m_r );
        populate();
        crownLeader();
        return true;
    }

    /** @brief One champion of the level leads its pack: its line gets " leader" (a name, two gifts, an escort). */
    void crownLeader()
    {
        std::vector<size_t> elites;
        for ( size_t i = 0; i < m_extra.size(); ++i )
            if ( m_extra[i].rfind( "elite ", 0 ) == 0 && m_extra[i].find( " boss" ) == std::string::npos )
                elites.push_back( i );
        if ( !elites.empty() ) m_extra[elites[elites.size() * 2 / 3]] += " leader";
    }

    /** @return the level file */
    std::string text( const std::string &head, const std::string &tail, unsigned seed ) const
    {
        std::string out = "# Generated (seed " + std::to_string( seed ) + ").\n" + head;
        for ( const std::string &l : m_extra ) out += l + "\n";
        out += "\n[map]\n";
        for ( std::string row : m_g )
        {
            for ( char &ch : row )
                if ( ch == '\\' ) ch = '.';   // the things' cells, kept free while the rooms were filled
            out += row + "\n";
        }
        out += "\n" + tail;
        return out;
    }

private:
    const Recipe             m_rc;
    const bool               m_strict;   ///< a plan's side rooms must all find their place
    Rng                      m_rng;
    Rng                      m_wildRng;   ///< the wild shapes' own dice: the rest of the level stays as without them
    std::vector<Room>        m_rooms;
    std::vector<Hall>        m_halls;
    Rect                     m_exit = { 0, 0, 0, 0 };
    bool                     m_hasExit = false;
    Rect                     m_tug = { 0, 0, 0, 0 };   ///< open space beside the set piece where the tug lies
    bool                     m_hasTug = false;
    int                      m_tugSide = 1;   ///< which side of the set piece (1 east, 3 west)
    int                      m_rows = 0, m_cols = 0;
    std::vector<std::string> m_g;
    std::set<int>            m_reserved;   ///< by the corridors' mouths: nothing stands there
    std::set<int>            m_foes;       ///< cells with an enemy
    std::vector<std::string> m_extra;      ///< header lines: zones, the route, notes, champions

    bool outdoor( const std::string &theme ) const { return m_rc.m_outdoor.count( theme ) > 0; }

    /** @return a theme with walls and air (for the huts out in the open) */
    std::string indoorTheme() const
    {
        if ( !m_rc.m_startTheme.empty() && !outdoor( m_rc.m_startTheme ) ) return m_rc.m_startTheme;
        for ( const std::string &t : m_rc.m_themes )
            if ( !outdoor( t ) ) return t;
        return "service";
    }

    std::string pickTheme( const std::string &previous )
    {
        if ( m_rc.mixed() )
        {
            // Rooms with a purpose: every theme in turn as often as the recipe names it, never three alike in a row.
            std::map<std::string, float> had, share;
            for ( const std::string &t : m_rc.m_themes ) share[t] += 1.0f;
            for ( const Room &r : m_rooms ) had[r.m_theme] += 1.0f;
            int alike = 0;
            for ( size_t i = m_rooms.size(); i-- > 0 && m_rooms[i].m_theme == previous; ) ++alike;
            if ( !previous.empty() && alike < 2 && m_rng.chance( 0.3f ) ) return previous;
            std::string best;
            float       least = 1e9f;
            for ( const auto &[t, k] : share )
            {
                float score = had[t] / k + m_rng.f() * 0.6f + ( t == previous ? 1.0f : 0.0f );
                if ( score < least ) least = score, best = t;
            }
            return best;
        }
        if ( !previous.empty() && m_rng.chance( 0.5f ) ) return previous;
        return m_rc.m_themes[m_rng.next() % m_rc.m_themes.size()];
    }

    /**
     * @brief A room beside room `from` in direction `dir`, joined by a straight corridor `len` cells long (through
     *        both walls) and `width` wide, if it fits.
     * @param[in] slim           gangways hardly wider than the corridor are allowed (their ends open into it)
     * @param[in] along0,along1  where along `from`'s wall it may leave (0 .. 1)
     * @param[in] over           so many cells north of the new room must be open space
     */
    bool place( int from, int dir, int w, int h, int len, int width, Room &room, Hall &hall, bool slim = false,
                float along0 = 0.0f, float along1 = 1.0f, int over = 0 )
    {
        const Rect &a = m_rooms[from].m_r;
        bool        vertical = dir == 0 || dir == 2;
        int         lo = vertical ? a.m_c0 + 1 : a.m_r0 + 1;
        int         hi = vertical ? a.m_c1 - width : a.m_r1 - width;
        int         span = vertical ? w : h;
        bool        tight = span < width + 2;
        if ( slim && hi < lo ) --lo, ++hi;
        if ( hi < lo || ( tight && !( slim && span >= width ) ) ) return false;
        if ( along0 > 0.0f || along1 < 1.0f )
        {
            int from0 = lo + (int)( ( hi - lo ) * along0 + 0.5f ), to0 = lo + (int)( ( hi - lo ) * along1 + 0.5f );
            lo = from0, hi = to0;
        }
        int  k = m_rng.range( lo, hi );
        int  s0 = tight ? m_rng.range( k + width - span, k ) : m_rng.range( k + width - span + 1, k - 1 );
        if ( slim && m_rc.compact() )
        {
            // Aboard a small room has its door in a corner, mostly: that leaves it a whole wall to furnish.
            const int long0 = vertical ? a.m_c0 : a.m_r0, long1 = vertical ? a.m_c1 : a.m_r1;
            if ( long1 - long0 < 8 && along0 <= 0.0f && along1 >= 1.0f && m_rng.chance( 0.8f ) )
                k = m_rng.chance( 0.5f ) ? long0 : long1 - width + 1;
            s0 = span < 8 && m_rng.chance( 0.8f ) ? ( m_rng.chance( 0.5f ) ? k : k + width - span )
                                                  : m_rng.range( k + width - span, k );
        }
        Rect b, c;
        switch ( dir )
        {
        case 0:
            b = { a.m_r0 - len - h, s0, a.m_r0 - len - 1, s0 + w - 1 };
            c = { b.m_r1 + 1, k, a.m_r0 - 1, k + width - 1 };
            break;
        case 1:
            b = { s0, a.m_c1 + len + 1, s0 + h - 1, a.m_c1 + len + w };
            c = { k, a.m_c1 + 1, k + width - 1, b.m_c0 - 1 };
            break;
        case 2:
            b = { a.m_r1 + len + 1, s0, a.m_r1 + len + h, s0 + w - 1 };
            c = { a.m_r1 + 1, k, b.m_r0 - 1, k + width - 1 };
            break;
        default:
            b = { s0, a.m_c0 - len - w, s0 + h - 1, a.m_c0 - len - 1 };
            c = { k, b.m_c1 + 1, k + width - 1, a.m_c0 - 1 };
            break;
        }
        for ( size_t i = 0; i < m_rooms.size(); ++i )
        {
            if ( (int)i == from ) continue;
            if ( b.hits( m_rooms[i].reach(), 3 ) || c.hits( m_rooms[i].reach(), 1 ) ) return false;
        }
        for ( const Hall &o : m_halls )
            if ( b.hits( o.m_r, 2 ) || c.hits( o.m_r, 1 ) ) return false;
        if ( over > 0 )
        {
            const Rect sky = { b.m_r0 - over, b.m_c0, b.m_r0 - 1, b.m_c1 };
            for ( const Room &o : m_rooms )
                if ( sky.hits( o.m_r, 1 ) ) return false;
            for ( const Hall &o : m_halls )
                if ( sky.hits( o.m_r, 1 ) ) return false;
            if ( sky.hits( c, 0 ) ) return false;
        }
        if ( m_hasExit && ( b.hits( m_exit, 2 ) || c.hits( m_exit, 1 ) ) ) return false;
        if ( m_hasTug && ( b.hits( m_tug, 2 ) || c.hits( m_tug, 1 ) ) ) return false;
        room.m_r = b;
        hall = { c, from, (int)m_rooms.size(), dir, false };
        return true;
    }

    /**
     * @brief The berth of a machine the set piece is fought against: in the open beside the hall, on the side away from
     *        the way in (never the exit's south).
     * @param[in] a    the hall
     * @param[in] dir  the way one comes in
     * @param[in] in   the corridor one comes in by
     * @return false if something lies there
     */
    bool berth( const Rect &a, int dir, const Rect &in )
    {
        const int  side = dir == 2 || dir == 0 ? 1 : dir;
        const Rect open = side == 1 ? Rect{ a.m_r0 + 1, a.m_c1 + 1, a.m_r1 - 1, a.m_c1 + 12 }
                                    : Rect{ a.m_r0 + 1, a.m_c0 - 12, a.m_r1 - 1, a.m_c0 - 1 };
        for ( const Room &o : m_rooms )
            if ( open.hits( o.reach(), 1 ) ) return false;
        for ( const Hall &o : m_halls )
            if ( open.hits( o.m_r, 1 ) ) return false;
        if ( open.hits( in, 1 ) ) return false;
        m_tug = open, m_tugSide = side;
        return true;
    }

    bool layout()
    {
        m_rooms.clear();
        m_halls.clear();
        m_hasExit = false;
        m_hasTug = false;
        if ( !m_rc.m_plan.empty() ) return layoutPlan();
        Room start;
        start.m_kind = START;
        start.m_r = { 0, 0, m_rng.range( 8, 10 ) - 1, m_rng.range( 9, 11 ) - 1 };
        start.m_theme = m_rc.m_startTheme.empty() ? pickTheme( "" ) : m_rc.m_startTheme;
        m_rooms.push_back( start );
        int prev = m_rng.range( 0, 3 ), cur = 0;
        for ( int i = 1; i < m_rc.m_rooms; ++i )
        {
            bool arena = i == m_rc.m_rooms - 1, ok = false;
            for ( int t = 0; t < 80 && !ok; ++t )
            {
                int dir = m_rng.chance( 0.45f ) ? prev : m_rng.range( 0, 3 );
                if ( dir == ( prev + 2 ) % 4 && t < 50 ) continue;
                // The set piece's exit leaves by its south wall, so its way in may not.
                if ( arena && dir == 0 ) continue;
                int w = arena ? m_rng.range( 20, 24 ) : m_rng.range( m_rc.m_wMin, m_rc.m_wMax );
                int h = arena ? m_rng.range( 15, 18 ) : m_rng.range( m_rc.m_hMin, m_rc.m_hMax );
                int len = m_rng.range( 2, 9 );
                if ( m_rc.mixed() && !arena )
                {
                    // Rooms of three sizes: most of them small enough for the camera to show their walls. The
                    // corridors between them short, too.
                    float roll = m_rng.f();
                    if ( roll < m_rc.m_mixSmall )
                        w = m_rng.range( 6, 8 ), h = m_rng.range( 5, 7 );
                    else if ( roll < 1.0f - m_rc.m_mixLarge )
                        w = m_rng.range( 8, 11 ), h = m_rng.range( 7, 10 );
                    else
                        w = m_rng.range( 12, 16 ), h = m_rng.range( 10, 13 );
                    len = m_rng.range( 2, 6 );
                }
                int width = m_rng.chance( 0.25f ) ? 2 : 3;
                if ( arena || m_rc.m_power ) width = 3, len = std::max( len, 4 );
                Room room;
                Hall hall;
                if ( !place( cur, dir, w, h, len, width, room, hall ) ) continue;
                Rect exit = { 0, 0, 0, 0 };
                if ( arena )
                {
                    int mid = ( room.m_r.m_c0 + room.m_r.m_c1 ) / 2;
                    exit = { room.m_r.m_r1 + 1, mid - 2, room.m_r.m_r1 + 7, mid + 2 };
                    bool clash = false;
                    for ( const Room &o : m_rooms ) clash = clash || exit.hits( o.m_r, 2 );
                    for ( const Hall &o : m_halls ) clash = clash || exit.hits( o.m_r, 1 );
                    clash = clash || exit.hits( hall.m_r, 1 );
                    if ( m_rc.machine() ) clash = clash || !berth( room.m_r, dir, hall.m_r );
                    if ( clash ) continue;
                }
                room.m_kind = arena ? ARENA : MAIN;
                room.m_theme = arena ? m_rc.m_arenaTheme : pickTheme( m_rooms[cur].m_theme );
                room.m_in = (int)m_halls.size();
                hall.m_door =
                    width == 3 && ( arena || m_rc.m_power || m_rng.chance( 0.2f ) ) && !outdoor( room.m_theme );
                m_rooms.push_back( room );
                m_halls.push_back( hall );
                if ( arena ) m_exit = exit, m_hasExit = true, m_hasTug = m_rc.machine();
                prev = dir;
                cur = i;
                ok = true;
            }
            if ( !ok ) return false;
        }
        // Side rooms off the way: behind a door, loot and a champion.
        for ( int s = 0; s < m_rc.m_side; ++s )
            for ( int t = 0; t < 80; ++t )
            {
                int  from = m_rng.range( 1, m_rc.m_rooms - 2 );
                Room room;
                Hall hall;
                if ( !place( from, m_rng.range( 0, 3 ), m_rng.range( 7, 11 ), m_rng.range( 6, 9 ), m_rng.range( 2, 5 ),
                             3, room, hall ) )
                    continue;
                room.m_kind = SIDE;
                room.m_theme = m_rng.chance( 0.7f ) ? m_rooms[from].m_theme : pickTheme( "" );
                if ( !m_rc.m_outdoor.empty() ) room.m_theme = indoorTheme();   // out in the open: a hut with air
                room.m_in = (int)m_halls.size();
                hall.m_door = true;
                m_rooms.push_back( room );
                m_halls.push_back( hall );
                break;
            }
        return true;
    }

    /**
     * @brief The rooms of a plan: each after the one before it, a section's with short ways between them, a longer one
     *        with a bulkhead door from section to section; the rooms that open off each along its walls.
     * @return false if they would not fit
     */
    bool layoutPlan()
    {
        const std::vector<PlanRoom> &plan = m_rc.m_plan;
        auto                         size = [&]( const PlanRoom &p, int dir, int &w, int &h )
        {
            const char kind = p.m_size;
            const bool tight = m_rc.compact( p.m_theme );   // (a landing field stays one)
            const HallPlan *own = hallPlan( kind, tight );
            if ( p.m_w > 0 && p.m_h > 0 && !p.m_least )
            {
                w = p.m_w, h = p.m_h;
                return;
            }
            if ( tight && !own )
            {
                // {least width, most, least depth, most} (cells), by wealth.
                struct Span
                {
                    int m_w0, m_w1, m_h0, m_h1;
                };
                const int  rich = m_rc.wealth( p.m_theme ) - 1;
                const Span chamber[] = { { 3, 3, 3, 3 }, { 3, 4, 3, 3 }, { 4, 5, 4, 4 } };
                const Span small[] = { { 4, 4, 3, 3 }, { 4, 5, 3, 4 }, { 5, 6, 4, 5 } };
                const Span middling[] = { { 4, 5, 4, 4 }, { 5, 6, 4, 5 }, { 7, 8, 5, 7 } };
                const Span large[] = { { 7, 8, 6, 7 }, { 8, 10, 7, 9 }, { 10, 13, 8, 11 } };
                const Span boss[] = { { 12, 13, 10, 11 }, { 13, 15, 10, 13 }, { 15, 18, 12, 14 } };
                const Span dock = { 16, 20, 11, 14 };
                if ( kind == 'g' || kind == 'a' )
                {
                    const int len = kind == 'g' ? m_rng.range( 9, 13 ) : m_rng.range( 10, 14 );
                    const int wide = ( kind == 'g' ? 2 : 4 ) + ( rich == 2 ? 1 : 0 );
                    w = dir % 2 ? len : wide, h = dir % 2 ? wide : len;
                }
                else
                {
                    const Span &a = kind == 'k'   ? chamber[rich]
                                    : kind == 's' ? small[rich]
                                    : kind == 'l' ? large[rich]
                                    : kind == 'b' ? boss[rich]
                                    : kind == 'd' ? dock
                                                  : middling[rich];
                    w = m_rng.range( a.m_w0, a.m_w1 ), h = m_rng.range( a.m_h0, a.m_h1 );
                }
            }
            else if ( kind == 'k' )
                w = m_rng.range( 5, 6 ), h = 5;
            else if ( kind == 's' )
                w = m_rng.range( 6, 8 ), h = m_rng.range( 5, 7 );
            else if ( kind == 'l' )
                w = m_rng.range( 12, 15 ), h = m_rng.range( 9, 12 );
            else if ( kind == 'b' )
                w = m_rng.range( 20, 24 ), h = m_rng.range( 15, 18 );
            else if ( own )
                w = own->m_w, h = own->m_h;
            else if ( kind == 'g' || kind == 'a' )
            {
                // Long the way one goes on: rooms open off its sides.
                int len = kind == 'g' ? m_rng.range( 15, 20 ) : m_rng.range( 14, 19 );
                int wide = kind == 'g' ? 4 : m_rng.range( 6, 7 );
                w = dir % 2 ? len : wide, h = dir % 2 ? wide : len;
            }
            else
                w = m_rng.range( 8, 11 ), h = m_rng.range( 7, 9 );
            if ( p.m_least ) w = std::max( w, p.m_w ), h = std::max( h, p.m_h );
        };
        auto named = []( Room &room, const PlanRoom &p )
        {
            room.m_theme = p.m_theme, room.m_role = p.m_role;
            room.m_section = p.m_section, room.m_size = p.m_size;
            room.m_window = p.m_window, room.m_rows = p.m_rows, room.m_channel = p.m_channel;
            room.m_over = p.m_over;
        };
        auto             wayWidth = [&]( const PlanRoom &a, const PlanRoom &b )
        {
            bool aboard = m_rc.compact( a.m_theme ) || m_rc.compact( b.m_theme );
            return aboard && std::min( m_rc.wealth( a.m_theme ), m_rc.wealth( b.m_theme ) ) < 3 ? 2 : 3;
        };
        int              prev = m_rng.range( 0, 3 ), cur = 0;
        std::vector<int> way = { 0 };   // the rooms on the way, by their place in m_rooms
        Room             start;
        int              w = 0, h = 0;
        size( plan[0], prev, w, h );
        start.m_r = { 0, 0, h - 1, w - 1 };
        start.m_kind = START;
        named( start, plan[0] );
        m_rooms.push_back( start );
        for ( size_t i = 0; i < plan.size(); ++i )
        {
            if ( i > 0 )
            {
                const PlanRoom &p = plan[i];
                const bool      arena = i + 1 == plan.size(), ahead = p.m_section != plan[i - 1].m_section;
                bool            ok = false;
                for ( int t = 0; t < 90 && !ok; ++t )
                {
                    int dir = m_rng.chance( 0.4f ) ? prev : m_rng.range( 0, 3 );
                    if ( dir == ( prev + 2 ) % 4 || ( arena && dir == 0 ) ) continue;
                    // (In a hall with a plan the north wall is taken: a bridge's screens, the Taxator's scales.)
                    if ( hallPlan( p.m_size ) && dir == 2 ) continue;
                    // (Nor over what a room keeps open north of it.)
                    if ( ( p.m_over && dir == 2 ) || ( plan[i - 1].m_over && dir == 0 ) ) continue;
                    size( p, dir, w, h );
                    int len = ahead || arena || m_rc.m_power ? m_rng.range( 4, 6 ) : m_rng.range( 2, 4 );
                    if ( m_rc.compact() ) len = std::max( 2, len - 1 );
                    // Out of a long room by its far end: one walks its whole length.
                    float along0 = 0.0f, along1 = 1.0f;
                    if ( plan[i - 1].long_() && i > 1 )
                    {
                        const Rect &a = m_rooms[cur].m_r;
                        const Rect &in = m_halls[m_rooms[cur].m_in].m_r;
                        const bool  lying = a.width() > a.height();
                        if ( lying == ( dir % 2 == 0 ) )
                        {
                            float at = lying ? ( ( in.m_c0 + in.m_c1 ) * 0.5f - a.m_c0 ) / a.width()
                                             : ( ( in.m_r0 + in.m_r1 ) * 0.5f - a.m_r0 ) / a.height();
                            ( at < 0.5f ? along0 : along1 ) = at < 0.5f ? 0.7f : 0.3f;
                        }
                    }
                    Room room;
                    Hall hall;
                    if ( !place( cur, dir, w, h, len, wayWidth( plan[i - 1], p ), room, hall, true, along0, along1,
                                 p.m_over ) )
                        continue;
                    if ( arena )
                    {
                        // Its way out leaves by the south wall.
                        int  mid = ( room.m_r.m_c0 + room.m_r.m_c1 ) / 2;
                        Rect exit = { room.m_r.m_r1 + 1, mid - 2, room.m_r.m_r1 + 7, mid + 2 };
                        bool clash = exit.hits( hall.m_r, 1 );
                        for ( const Room &o : m_rooms ) clash = clash || exit.hits( o.reach(), 2 );
                        for ( const Hall &o : m_halls ) clash = clash || exit.hits( o.m_r, 1 );
                        if ( m_rc.machine() && !berth( room.m_r, dir, hall.m_r ) ) clash = true;
                        if ( clash ) continue;
                        m_exit = exit, m_hasExit = true, m_hasTug = m_rc.machine();
                    }
                    room.m_kind = arena ? ARENA : MAIN;
                    named( room, p );
                    room.m_in = (int)m_halls.size();
                    // A door between sections, before the set piece, and from a gangway into a room or back.
                    hall.m_bulkhead = ahead;
                    // (the ark: everywhere; out in the open there is no wall to hold one)
                    hall.m_door = ( ahead || arena || m_rc.m_power ||
                                    ( ( p.m_size == 'g' ) != ( plan[i - 1].m_size == 'g' ) ) ) &&
                                  !outdoor( p.m_theme );
                    // From a hut out into the open: its lock is in the wall behind one.
                    hall.m_lock = m_rc.open( p.m_theme ) && !outdoor( plan[i - 1].m_theme );
                    hall.m_trigger = p.m_trigger;
                    hall.m_to = (int)m_rooms.size();
                    way.push_back( hall.m_to );
                    m_rooms.push_back( room );
                    m_halls.push_back( hall );
                    prev = dir;
                    cur = way.back();
                    ok = true;
                }
                if ( !ok ) return false;
            }
            for ( const PlanRoom &s : plan[i].m_sides )
            {
                bool ok = false;
                for ( int t = 0; t < 90 && !ok; ++t )
                {
                    // Off a long room by its long walls.
                    const Rect &a = m_rooms[cur].m_r;
                    int         dir = m_rng.range( 0, 3 );
                    if ( plan[i].long_() ) dir = ( a.width() > a.height() ? 0 : 1 ) + 2 * m_rng.range( 0, 1 );
                    if ( plan[i].m_over && dir == 0 ) continue;
                    size( s, dir, w, h );
                    Room room;
                    Hall hall;
                    if ( !place( cur, dir, w, h, 2, wayWidth( plan[i], s ), room, hall, true ) ) continue;
                    room.m_kind = SIDE;
                    room.m_plain = !s.m_shut;
                    named( room, s );
                    room.m_in = (int)m_halls.size();
                    hall.m_door = s.m_shut || plan[i].m_size == 'g';
                    hall.m_trigger = s.m_trigger;
                    m_rooms.push_back( room );
                    m_halls.push_back( hall );
                    ok = true;
                }
                if ( !ok && m_strict ) return false;
            }
        }
        // The rooms on the way first, as everything after this counts on it; then the side rooms.
        std::vector<int> order = way, place( m_rooms.size() );
        for ( int i = 0; i < (int)m_rooms.size(); ++i )
            if ( std::find( way.begin(), way.end(), i ) == way.end() ) order.push_back( i );
        std::vector<Room> rooms;
        std::vector<Hall> halls;
        for ( size_t i = 0; i < order.size(); ++i ) place[order[i]] = (int)i;
        for ( int i : order )
        {
            Room room = m_rooms[i];
            if ( room.m_in >= 0 )
            {
                Hall hall = m_halls[room.m_in];
                hall.m_from = place[hall.m_from], hall.m_to = place[hall.m_to];
                room.m_in = (int)halls.size();
                halls.push_back( hall );
            }
            rooms.push_back( room );
        }
        m_rooms = rooms, m_halls = halls;
        return true;
    }

    /** @brief Moves everything so the map starts at (0, 0) with two cells of rock around. */
    void normalise()
    {
        Rect box = m_rooms[0].m_r.grown( 1 );
        auto add = [&]( const Rect &r )
        {
            box.m_r0 = std::min( box.m_r0, r.m_r0 ), box.m_c0 = std::min( box.m_c0, r.m_c0 );
            box.m_r1 = std::max( box.m_r1, r.m_r1 ), box.m_c1 = std::max( box.m_c1, r.m_c1 );
        };
        for ( const Room &r : m_rooms ) add( r.reach().grown( 1 ) );
        for ( const Hall &h : m_halls ) add( h.m_r );
        if ( m_hasExit ) add( m_exit );
        if ( m_hasTug ) add( m_tug );
        int  dr = 2 - box.m_r0, dc = 2 - box.m_c0;
        auto shift = [&]( Rect &r ) { r.m_r0 += dr, r.m_r1 += dr, r.m_c0 += dc, r.m_c1 += dc; };
        for ( Room &r : m_rooms ) shift( r.m_r );
        for ( Hall &h : m_halls ) shift( h.m_r );
        shift( m_exit );
        shift( m_tug );
        m_rows = box.m_r1 + dr + 3;
        m_cols = box.m_c1 + dc + 3;
    }

    int key( int r, int c ) const { return r * 1000 + c; }
    bool free( int r, int c ) const { return m_g[r][c] == '.' && !m_reserved.count( key( r, c ) ); }

    /** @brief The cells inside a room by a corridor's end, `depth` deep and one wider on each side. */
    Rect mouth( const Hall &h, bool atTo, int depth ) const
    {
        int         d = atTo ? h.m_dir : ( h.m_dir + 2 ) % 4;
        const Rect &c = h.m_r;
        switch ( d )
        {
        case 0: return { c.m_r0 - depth, c.m_c0 - 1, c.m_r0 - 1, c.m_c1 + 1 };
        case 1: return { c.m_r0 - 1, c.m_c1 + 1, c.m_r1 + 1, c.m_c1 + depth };
        case 2: return { c.m_r1 + 1, c.m_c0 - 1, c.m_r1 + depth, c.m_c1 + 1 };
        default: return { c.m_r0 - 1, c.m_c0 - depth, c.m_r1 + 1, c.m_c0 - 1 };
        }
    }

    void carve()
    {
        // Rock all round, or open space: then rooms out in the open have no walls, huts get one, and corridors cross
        // the void as gratings.
        m_g.assign( m_rows, std::string( m_cols, m_rc.m_void ? '~' : '#' ) );
        auto fill = [&]( const Rect &r, char ch )
        {
            for ( int y = r.m_r0; y <= r.m_r1; ++y )
                for ( int x = r.m_c0; x <= r.m_c1; ++x ) m_g[y][x] = ch;
        };
        for ( const Room &r : m_rooms )
        {
            if ( m_rc.m_void && !outdoor( r.m_theme ) ) fill( r.m_r.grown( 1 ), '#' );
            fill( r.m_r, '.' );
        }
        // In rock the machine's berth is a breach in the hall's wall, open to what lies beyond.
        if ( m_hasTug && !m_rc.m_void ) fill( m_tug, '~' );
        for ( const Hall &h : m_halls )
        {
            for ( int y = h.m_r.m_r0; y <= h.m_r.m_r1; ++y )
                for ( int x = h.m_r.m_c0; x <= h.m_r.m_c1; ++x ) m_g[y][x] = m_g[y][x] == '~' ? '=' : '.';
            if ( !m_rc.m_plan.empty() && m_rc.m_void && !outdoor( m_rooms[h.m_from].m_theme ) &&
                 !outdoor( m_rooms[h.m_to].m_theme ) )
            {
                // From room to room of a planned station: a closed gangway, not a grating across the open.
                const Rect &c = h.m_r;
                const Rect  hull = h.m_dir % 2 ? Rect{ c.m_r0 - 1, c.m_c0, c.m_r1 + 1, c.m_c1 }
                                               : Rect{ c.m_r0, c.m_c0 - 1, c.m_r1, c.m_c1 + 1 };
                for ( int y = hull.m_r0; y <= hull.m_r1; ++y )
                    for ( int x = hull.m_c0; x <= hull.m_c1; ++x )
                        if ( m_g[y][x] == '~' )
                            m_g[y][x] = '#';
                        else if ( m_g[y][x] == '=' )
                            m_g[y][x] = '.';
            }
            if ( !h.m_door && !h.m_lock ) continue;
            // The door sits in the wall of the room it leads into (a hut's lock in its own), walls on both sides of it.
            const Rect &c = h.m_r;
            const int   at = h.m_lock ? ( h.m_dir + 2 ) % 4 : h.m_dir;
            int         wall = at == 0 ? c.m_r0 : ( at == 2 ? c.m_r1 : ( at == 1 ? c.m_c1 : c.m_c0 ) );
            if ( h.m_bulkhead )
                m_extra.push_back( "bulkhead " +
                                   cellText( h.m_dir % 2 ? c.m_r0 + 1 : wall, h.m_dir % 2 ? wall : c.m_c0 + 1 ) + " " +
                                   std::to_string( h.m_dir ) + " " + std::to_string( m_rooms[h.m_from].m_section ) +
                                   " " + std::to_string( m_rooms[h.m_to].m_section ) );
            for ( int i = 0; i < 3; ++i )
            {
                int r = h.m_dir == 0 || h.m_dir == 2 ? wall : c.m_r0 + i;
                int col = h.m_dir == 0 || h.m_dir == 2 ? c.m_c0 + i : wall;
                m_g[r][col] = i == 1 ? '/' : '#';
            }
        }
        if ( m_hasExit )
        {
            // The way out: a corridor through the south wall, the gate, the freight lift in its well.
            const Rect &a = m_rooms[m_rc.m_rooms - 1].m_r;
            int         mid = ( a.m_c0 + a.m_c1 ) / 2;
            fill( { a.m_r1 + 1, mid - 1, a.m_r1 + 4, mid + 1 }, '.' );
            if ( m_rc.m_void ) fill( { a.m_r1 + 5, mid - 2, a.m_r1 + 7, mid + 2 }, '#' );   // a housing round the well
            fill( { a.m_r1 + 5, mid - 1, a.m_r1 + 6, mid + 1 }, '~' );
            m_g[a.m_r1 + 2][mid] = 'G';
            m_g[a.m_r1 + 6][mid] = 'X';
            m_g[a.m_r1 + 4][mid + 1] = 'R';
            for ( int r = a.m_r1 - 2; r <= a.m_r1 + 4; ++r )
                for ( int c = mid - 2; c <= mid + 2; ++c ) m_reserved.insert( key( r, c ) );
        }
        // What a hall's furniture needs: nothing else is put there.
        const Room &last = m_rooms[std::max( 0, m_rc.m_rooms - 1 )];
        if ( const HallPlan *own = hallPlan( last.m_size, m_rc.compact() ) )
            for ( const Rect &f : own->m_holds )
                for ( int r = f.m_r0; r <= f.m_r1; ++r )
                    for ( int c = f.m_c0; c <= f.m_c1; ++c )
                        m_reserved.insert( key( last.m_r.m_r0 + r, last.m_r.m_c0 + c ) );
        // (And along the north edge of a platform with something hanging beside it.)
        for ( const Room &room : m_rooms )
            if ( room.m_over && room.m_kind != ARENA )
                for ( int c = room.m_r.m_c0 + 2; c <= room.m_r.m_c1 - 2; ++c )
                    for ( int r = room.m_r.m_r0; r <= room.m_r.m_r0 + 1; ++r ) m_reserved.insert( key( r, c ) );
        wilden();
        shapen();
        for ( const Hall &h : m_halls )
            for ( bool atTo : { false, true } )
            {
                Rect m = mouth( h, atTo, m_rc.compact() ? 1 : 3 );
                for ( int r = m.m_r0; r <= m.m_r1; ++r )
                    for ( int c = m.m_c0; c <= m.m_c1; ++c ) m_reserved.insert( key( r, c ) );
            }
    }

    /** @brief Whether a room is laid out as in the wild (a main room or the start of a genwild theme). */
    bool wild( const Room &room ) const
    {
        return ( room.m_kind == MAIN || room.m_kind == START ) && m_rc.m_wild.count( room.m_theme ) > 0;
    }

    /**
     * @brief A plan's platforms out in the open are built to a shape, not cut from a sheet: one to three corners are
     *        missing, now and then a bay in a long side. The ways in and the middle stay, and all of it hangs together.
     */
    void shapen()
    {
        for ( size_t i = 0; i < m_rooms.size(); ++i )
        {
            const Room &room = m_rooms[i];
            const Rect &a = room.m_r;
            if ( room.m_kind == ARENA || !m_rc.open( room.m_theme ) || !m_rc.m_shape.count( room.m_theme ) ) continue;
            std::set<int> keep;
            for ( const Hall &h : m_halls )
            {
                if ( h.m_from != (int)i && h.m_to != (int)i ) continue;
                const Rect m = mouth( h, h.m_to == (int)i, 3 );
                for ( int r = m.m_r0; r <= m.m_r1; ++r )
                    for ( int c = m.m_c0; c <= m.m_c1; ++c ) keep.insert( key( r, c ) );
            }
            const int mr = ( a.m_r0 + a.m_r1 ) / 2, mc = ( a.m_c0 + a.m_c1 ) / 2;
            for ( int r = mr - 2; r <= mr + 2; ++r )
                for ( int c = mc - 3; c <= mc + 3; ++c ) keep.insert( key( r, c ) );
            auto cut = [&]( const Rect &f )
            {
                for ( int r = f.m_r0; r <= f.m_r1; ++r )
                    for ( int c = f.m_c0; c <= f.m_c1; ++c )
                        if ( keep.count( key( r, c ) ) || m_g[r][c] != '.' ) return false;
                std::vector<std::string> saved = m_g;
                for ( int r = f.m_r0; r <= f.m_r1; ++r )
                    for ( int c = f.m_c0; c <= f.m_c1; ++c ) m_g[r][c] = '~';
                if ( connected( a ) ) return true;
                m_g = saved;
                return false;
            };
            const int first = m_wildRng.range( 0, 3 ), corners = m_wildRng.range( 1, 3 );
            for ( int k = 0, done = 0; k < 4 && done < corners; ++k )
            {
                const int q = ( first + k * 3 ) % 4;    // 0 north-west, 1 north-east, 2 south-west, 3 south-east
                if ( room.m_over && q < 2 ) continue;   // (its north edge is what something hangs beside)
                for ( int h = m_wildRng.range( 2, a.height() / 3 ), w = m_wildRng.range( 2, a.width() / 3 ); h && w; )
                {
                    const int r0 = q < 2 ? a.m_r0 : a.m_r1 - h + 1, c0 = q % 2 ? a.m_c1 - w + 1 : a.m_c0;
                    if ( cut( { r0, c0, r0 + h - 1, c0 + w - 1 } ) )
                    {
                        ++done;
                        break;
                    }
                    if ( w > h )
                        --w;
                    else
                        --h;
                }
            }
            if ( a.width() >= 12 && m_wildRng.chance( 0.4f ) )
            {
                const int w = m_wildRng.range( 3, 4 ), c0 = m_wildRng.range( a.m_c0 + 3, a.m_c1 - 2 - w );
                if ( room.m_over || m_wildRng.chance( 0.5f ) )
                    cut( { a.m_r1, c0, a.m_r1, c0 + w - 1 } );
                else
                    cut( { a.m_r0, c0, a.m_r0, c0 + w - 1 } );
            }
        }
    }

    /**
     * @brief Out in the wild the rooms lose their rectangles: rounded, their edges ragged by a slow noise; and the
     *        corridors between two of them swell and narrow (two to five cells). The corridors' mouths and the rooms'
     *        middles stay as they were (the route, the start and the capsules use them); a swelling never reaches
     *        anything open but its own corridor; what the shaping cuts off a room goes back to rock.
     */
    void wilden()
    {
        if ( m_rc.m_wild.empty() ) return;
        unsigned seed = m_wildRng.next();
        for ( size_t i = 0; i < m_rooms.size(); ++i )
        {
            if ( !wild( m_rooms[i] ) ) continue;
            const Rect   &a = m_rooms[i].m_r;
            const char    cut = m_rc.m_void ? '~' : '#';   // what is cut off goes back to rock (a floe's: open water)
            std::set<int> keep;
            for ( const Hall &h : m_halls )
            {
                if ( h.m_from != (int)i && h.m_to != (int)i ) continue;
                Rect m = mouth( h, h.m_to == (int)i, 3 );
                for ( int r = m.m_r0; r <= m.m_r1; ++r )
                    for ( int c = m.m_c0; c <= m.m_c1; ++c ) keep.insert( key( r, c ) );
            }
            int mr = ( a.m_r0 + a.m_r1 ) / 2, mc = ( a.m_c0 + a.m_c1 ) / 2;
            for ( int r = mr - 1; r <= mr + 1; ++r )
                for ( int c = mc - 1; c <= mc + 1; ++c ) keep.insert( key( r, c ) );
            // A rounded rectangle (a superellipse), its rim moved in and out by the noise: the corners go, the
            // straight edges wander.
            float hy = a.height() * 0.5f, hx = a.width() * 0.5f;
            for ( int r = a.m_r0; r <= a.m_r1; ++r )
                for ( int c = a.m_c0; c <= a.m_c1; ++c )
                {
                    if ( keep.count( key( r, c ) ) || m_g[r][c] != '.' ) continue;
                    float u = fabsf( c + 0.5f - ( a.m_c0 + hx ) ) / hx, v = fabsf( r + 0.5f - ( a.m_r0 + hy ) ) / hy;
                    float rho = powf( powf( u, 2.6f ) + powf( v, 2.6f ), 1.0f / 2.6f );
                    float rim = 0.93f + 0.22f * noise2( c * 0.33f, r * 0.33f, seed ) +
                                0.08f * noise2( c * 0.9f, r * 0.9f, seed + 7u );
                    if ( rho > rim ) m_g[r][c] = cut;
                }
            // What no longer reaches the middle goes back to rock.
            std::set<int>   seen = { key( mr, mc ) };
            std::deque<int> q = { key( mr, mc ) };
            while ( !q.empty() )
            {
                int cur = q.front();
                q.pop_front();
                for ( int d = 0; d < 4; ++d )
                {
                    int nr = cur / 1000 + DR[d], nc = cur % 1000 + DC[d];
                    if ( nr < a.m_r0 || nr > a.m_r1 || nc < a.m_c0 || nc > a.m_c1 || m_g[nr][nc] != '.' ) continue;
                    if ( seen.insert( key( nr, nc ) ).second ) q.push_back( key( nr, nc ) );
                }
            }
            for ( int r = a.m_r0; r <= a.m_r1; ++r )
                for ( int c = a.m_c0; c <= a.m_c1; ++c )
                    if ( m_g[r][c] == '.' && !seen.count( key( r, c ) ) ) m_g[r][c] = cut;
        }
        for ( const Hall &h : m_halls )
        {
            if ( !wild( m_rooms[h.m_from] ) || !wild( m_rooms[h.m_to] ) ) continue;
            const Rect   &c = h.m_r;
            bool          along = h.m_dir == 0 || h.m_dir == 2;   // it runs north-south
            int           len = along ? c.height() : c.width();
            std::set<int> own;
            auto          ours = [&]( int r, int col )
            { return ( r >= c.m_r0 && r <= c.m_r1 && col >= c.m_c0 && col <= c.m_c1 ) || own.count( key( r, col ) ); };
            for ( int side : { -1, 1 } )
                for ( int t = 1; t + 1 < len; ++t )   // never at its ends, where the rooms' walls are
                {
                    float n = noise2( t * 0.3f, side * 7.0f + h.m_from * 3.1f + h.m_to * 1.7f, seed + 11u );
                    int   shift = n > 0.22f ? 1 : ( n < -0.3f ? -1 : 0 );
                    if ( shift == 0 ) continue;
                    int lo = along ? c.m_c0 : c.m_r0, hi = along ? c.m_c1 : c.m_r1;
                    int across = side < 0 ? ( shift > 0 ? lo - 1 : lo ) : ( shift > 0 ? hi + 1 : hi );
                    int r = along ? c.m_r0 + t : across, col = along ? across : c.m_c0 + t;
                    if ( shift > 0 )
                    {
                        // Swell into rock that touches nothing open but this corridor.
                        if ( m_g[r][col] != '#' ) continue;
                        bool alone = true;
                        for ( int dr = -1; dr <= 1 && alone; ++dr )
                            for ( int dc = -1; dc <= 1 && alone; ++dc )
                                alone = ours( r + dr, col + dc ) || m_g[r + dr][col + dc] == '#';
                        if ( !alone ) continue;
                        m_g[r][col] = '.';
                        own.insert( key( r, col ) );
                    }
                    else
                    {
                        // Narrow where it is three wide, to two.
                        int open = 0;
                        for ( int k = lo; k <= hi; ++k ) open += m_g[along ? r : k][along ? k : col] == '.';
                        if ( open >= 3 && m_g[r][col] == '.' ) m_g[r][col] = '#';
                    }
                }
        }
    }

    /**
     * @brief The blocks the dressing set into a wild room (ridges, boulders, mounds) lose their square corners: a
     *        corner with open floor on both its sides and between them goes, now and then one more cell along an
     *        edge. Only floor is opened, so the room stays whole.
     */
    void soften( const Rect &room )
    {
        auto solid = [&]( int r, int c )
        {
            char ch = m_g[r][c];
            return ch == '#' || ch == '1' || ch == '2';
        };
        for ( int pass = 0; pass < 2; ++pass )
        {
            std::vector<int> open;
            for ( int r = room.m_r0 + 1; r < room.m_r1; ++r )
                for ( int c = room.m_c0 + 1; c < room.m_c1; ++c )
                {
                    if ( !solid( r, c ) ) continue;
                    int sides = 0;
                    for ( int k = 0; k < 4; ++k )
                    {
                        int  d = k, e = ( k + 1 ) % 4;
                        bool a = m_g[r + DR[d]][c + DC[d]] == '.', b = m_g[r + DR[e]][c + DC[e]] == '.',
                             x = m_g[r + DR[d] + DR[e]][c + DC[d] + DC[e]] == '.';
                        if ( a && b && x ) ++sides;
                    }
                    if ( sides >= 1 && m_wildRng.chance( pass == 0 ? 0.75f : 0.3f ) ) open.push_back( key( r, c ) );
                }
            for ( int k : open ) m_g[k / 1000][k % 1000] = '.';
        }
    }

    /**
     * @brief A rock standing in a wild room (or a mound, `ch` a height): a few cells grown together, never cutting the
     *        room.
     */
    void islet( const Rect &room, char ch = '#', int least = 3, int most = 6 )
    {
        int              r0 = m_wildRng.range( room.m_r0 + 1, std::max( room.m_r0 + 1, room.m_r1 - 1 ) );
        int              c0 = m_wildRng.range( room.m_c0 + 1, std::max( room.m_c0 + 1, room.m_c1 - 1 ) );
        int              n = m_wildRng.range( least, most );
        std::vector<int> cells = { key( r0, c0 ) };
        for ( int t = 0; t < 60 && (int)cells.size() < n; ++t )
        {
            int pick = cells[m_wildRng.next() % cells.size()], d = m_wildRng.range( 0, 3 );
            int r = pick / 1000 + DR[d], c = pick % 1000 + DC[d];
            if ( r <= room.m_r0 || r >= room.m_r1 || c <= room.m_c0 || c >= room.m_c1 ) continue;
            if ( std::find( cells.begin(), cells.end(), key( r, c ) ) == cells.end() ) cells.push_back( key( r, c ) );
        }
        for ( int k : cells )
            if ( !free( k / 1000, k % 1000 ) ) return;
        std::vector<std::string> saved = m_g;
        for ( int k : cells ) m_g[k / 1000][k % 1000] = ch;
        if ( !connected( room ) ) m_g = saved;
    }

    /** @brief Whether every walkable cell of the room reaches every other (steps of half a metre at most). */
    bool connected( const Rect &room ) const
    {
        auto walk = [&]( int r, int c )
        {
            char ch = m_g[r][c];
            return ch == '.' || ch == '=' || ( ch >= '1' && ch <= '9' );
        };
        auto height = [&]( int r, int c )
        {
            char ch = m_g[r][c];
            return ch >= '1' && ch <= '9' ? ch - '0' : 0;
        };
        int total = 0, sr = -1, sc = -1;
        for ( int r = room.m_r0; r <= room.m_r1; ++r )
            for ( int c = room.m_c0; c <= room.m_c1; ++c )
                if ( walk( r, c ) )
                {
                    ++total;
                    if ( sr < 0 ) sr = r, sc = c;
                }
        if ( sr < 0 ) return false;
        std::set<int>   seen = { key( sr, sc ) };
        std::deque<int> q = { key( sr, sc ) };
        while ( !q.empty() )
        {
            int cur = q.front();
            q.pop_front();
            int r = cur / 1000, c = cur % 1000;
            for ( int d = 0; d < 4; ++d )
            {
                int nr = r + DR[d], nc = c + DC[d];
                if ( nr < room.m_r0 || nr > room.m_r1 || nc < room.m_c0 || nc > room.m_c1 ) continue;
                if ( !walk( nr, nc ) || abs( height( nr, nc ) - height( r, c ) ) > 1 ) continue;
                if ( !seen.insert( key( nr, nc ) ).second ) continue;
                q.push_back( key( nr, nc ) );
            }
        }
        return (int)seen.size() == total;
    }

    /** @brief Fills a rectangle of free cells with `ch` (and its inside with `inner`) unless that cuts the room. */
    bool block( const Rect &room, const Rect &f, char ch, char inner = 0 )
    {
        if ( f.m_r0 < room.m_r0 || f.m_c0 < room.m_c0 || f.m_r1 > room.m_r1 || f.m_c1 > room.m_c1 ) return false;
        for ( int r = f.m_r0; r <= f.m_r1; ++r )
            for ( int c = f.m_c0; c <= f.m_c1; ++c )
                if ( !free( r, c ) ) return false;
        std::vector<std::string> saved = m_g;
        for ( int r = f.m_r0; r <= f.m_r1; ++r )
            for ( int c = f.m_c0; c <= f.m_c1; ++c )
            {
                bool edge = r == f.m_r0 || r == f.m_r1 || c == f.m_c0 || c == f.m_c1;
                m_g[r][c] = inner && !edge ? inner : ch;
            }
        if ( connected( room ) ) return true;
        m_g = saved;
        return false;
    }

    /** @brief A random rectangle of the given size inside the room, a cell off its walls. */
    Rect anywhere( const Rect &room, int h, int w )
    {
        int r = m_rng.range( room.m_r0 + 1, std::max( room.m_r0 + 1, room.m_r1 - h ) );
        int c = m_rng.range( room.m_c0 + 1, std::max( room.m_c0 + 1, room.m_c1 - w ) );
        return { r, c, r + h - 1, c + w - 1 };
    }

    /**
     * @brief A channel right across a planned room, wall to wall, south of its middle (its landmark stands north of it);
     *        two bridges of grating over it, the ways in stay clear.
     * @param[in] r  the room
     */
    void channel( const Rect &r )
    {
        std::vector<std::string> saved = m_g;
        const int                y = r.m_r0 + (int)( r.height() * 0.64f );
        const int                west = r.m_c0 + r.width() / 4 - 1, east = r.m_c0 + r.width() * 3 / 4 - 1;
        for ( int x = r.m_c0; x <= r.m_c1; ++x )
        {
            const bool bridge = x == west || x == west + 1 || x == east || x == east + 1;
            if ( free( y, x ) ) m_g[y][x] = bridge ? '=' : '~';
        }
        if ( !connected( r ) ) m_g = saved;
    }

    /** @brief Cover, pits, stalls, shelves, stacks: what the room's theme puts in it. */
    void dress( int i )
    {
        const Room        &room = m_rooms[i];
        const Rect        &r = room.m_r;
        const std::string &t = room.m_theme;
        bool               big = r.width() >= 12 && r.height() >= 10;
        if ( room.m_kind == START ) return;
        // A plan's rooms are furnished by their sets; only a hold has its rows of crates.
        if ( !m_rc.m_plan.empty() && room.m_kind != ARENA && !outdoor( t ) )
        {
            const bool tall = t == "cargo" || t == "works" || t == "hold";
            if ( room.m_window )
            {
                int cr = ( r.m_r0 + r.m_r1 ) / 2, cc = ( r.m_c0 + r.m_c1 ) / 2;
                // One walks on it, so it need not leave the ways in free.
                for ( int y = cr - 1; y <= cr + 1; ++y )
                    for ( int x = cc - 2; x <= cc + 1; ++x )
                        if ( m_g[y][x] == '.' ) m_g[y][x] = '_';
            }
            if ( room.m_channel ) channel( r );
            if ( room.m_rows )
                for ( int y = r.m_r0 + 2; y <= r.m_r1 - ( m_rc.compact() ? 1 : 2 ); y += 3 )
                    for ( int x = r.m_c0 + 2; x <= r.m_c1 - 3; )
                    {
                        int len = m_rng.range( 2, 5 );
                        block( r, { y, x, y, std::min( x + len - 1, r.m_c1 - 2 ) }, t == "vault" ? '|' : '+' );
                        x += len + 2;
                    }
            else if ( tall && big && m_rng.chance( 0.4f ) )
                ledge( r );
            return;
        }
        // Out in the open its sets stand on it, too: its middle stays theirs; an opening in a platform, a boulder.
        if ( room.m_kind != ARENA && m_rc.open( t ) )
        {
            const int     mr = ( r.m_r0 + r.m_r1 ) / 2, mc = ( r.m_c0 + r.m_c1 ) / 2;
            std::set<int> ours;
            for ( int y = mr - 2; y <= mr + 2; ++y )
                for ( int x = mc - 3; x <= mc + 3; ++x )
                    if ( m_reserved.insert( key( y, x ) ).second ) ours.insert( key( y, x ) );
            if ( wild( room ) )
                for ( int k = m_rng.range( 0, m_rc.m_void ? 1 : 2 ); k > 0; --k ) islet( r );
            else if ( big && !room.m_over && m_rng.chance( 0.5f ) )
                block( r, anywhere( r, 2, m_rng.range( 2, 3 ) ), '~' );
            for ( int k : ours ) m_reserved.erase( k );
            return;
        }
        if ( const HallPlan *own = room.m_kind == ARENA ? hallPlan( room.m_size, m_rc.compact() ) : nullptr )
        {
            for ( const auto &[f, ch] : own->m_cover )
                block( r, { r.m_r0 + f.m_r0, r.m_c0 + f.m_c0, r.m_r0 + f.m_r1, r.m_c0 + f.m_c1 }, ch );
            return;
        }
        if ( room.m_kind == ARENA )
        {
            // A vault's hall: racks of cores along the long walls (the fight goes on among them).
            if ( t == "vault" )
                for ( int y : { r.m_r0 + 1, r.m_r1 - 1 } )
                    for ( int x = r.m_c0 + 2; x <= r.m_c1 - 4; x += 5 ) block( r, { y, x, y, x + 2 }, '|' );
            // Four blocks to take cover behind, symmetric; the middle stays open.
            int qr = r.height() / 4, qc = r.width() / 4;
            for ( int sr : { -1, 1 } )
                for ( int sc : { -1, 1 } )
                {
                    int cr = ( r.m_r0 + r.m_r1 ) / 2 + sr * qr, cc = ( r.m_c0 + r.m_c1 ) / 2 + sc * qc;
                    block( r, { cr, cc, cr + 1, cc + 1 }, t == "bridge" ? '+' : 'F' );   // (a bridge: consoles)
                }
            return;
        }
        if ( t == "vault" )
        {
            // Rows of racks of cores with aisles between them, like shelves in a library of the dead.
            for ( int y = r.m_r0 + 2; y <= r.m_r1 - 2; y += 3 )
                for ( int x = r.m_c0 + 2; x <= r.m_c1 - 3; )
                {
                    int len = m_rng.range( 3, 6 );
                    block( r, { y, x, y, std::min( x + len - 1, r.m_c1 - 2 ) }, '|' );
                    x += len + 2;
                }
            return;
        }
        if ( t == "alien" )
        {
            // Terraces in a geometry made for nobody: raised steps and slabs at odd places.
            for ( int k = m_rng.range( 1, 3 ); k > 0; --k )
                block( r, anywhere( r, m_rng.range( 2, 4 ), m_rng.range( 2, 5 ) ), m_rng.chance( 0.5f ) ? '1' : '2' );
            for ( int k = m_rng.range( 1, 2 ); k > 0; --k ) block( r, anywhere( r, 1, m_rng.range( 2, 3 ) ), '#' );
            return;
        }
        if ( t == "park" )
        {
            // Gardens: hedges (in the wild rocks grown together), a raised lawn, benches along a path.
            // (The draws as for a straight block either way: the rest of the level stays as it was.)
            for ( int k = m_rng.range( 2, 4 ); k > 0; --k )
            {
                Rect spot = anywhere( r, 1, m_rng.range( 2, 4 ) );
                if ( wild( room ) )
                    islet( r );
                else
                    block( r, spot, '#' );
            }
            if ( big && m_rng.chance( 0.6f ) )
            {
                Rect spot = anywhere( r, m_rng.range( 3, 4 ), m_rng.range( 3, 5 ) );
                if ( !wild( room ) ) block( r, spot, '1' );   // (in the wild none: its edge would be the grid's steps)
            }
            for ( int k = m_rng.range( 1, 3 ); k > 0; --k ) block( r, anywhere( r, 1, 1 ), '+' );
            return;
        }
        if ( t == "clinic" || t == "hall" || t == "server" || t == "cryo" || t == "net" || t == "prison" )
        {
            // Rows: beds, benches, racks of computers, desks, bunks; aisles between them.
            int len0 = t == "hall" ? 4 : 2, len1 = t == "hall" ? 7 : 4;
            for ( int y = r.m_r0 + 2; y <= r.m_r1 - 2; y += t == "hall" ? 2 : 3 )
                for ( int x = r.m_c0 + 2; x <= r.m_c1 - 3; )
                {
                    int len = m_rng.range( len0, len1 );
                    block( r, { y, x, y, std::min( x + len - 1, r.m_c1 - 2 ) }, '+' );
                    x += len + 2;
                }
            if ( t == "cryo" || t == "prison" )
                for ( int k = m_rng.range( 1, 2 ); k > 0; --k ) block( r, anywhere( r, 2, 2 ), '#' );
            return;
        }
        if ( t == "arena" )
        {
            // Sand, a few pillars; the middle stays open.
            for ( int k = m_rng.range( 1, 3 ); k > 0; --k ) block( r, anywhere( r, 1, 1 ), '#' );
            return;
        }
        if ( t == "yard" || t == "container" )
        {
            // Holes in the plating (space shows through), stacks, a generator to hide behind.
            for ( int k = m_rng.range( 1, 3 ); k > 0; --k ) block( r, anywhere( r, 2, m_rng.range( 2, 3 ) ), '~' );
            for ( int k = m_rng.range( 1, 3 ); k > 0; --k ) block( r, anywhere( r, 2, 2 ), '#' );
            if ( m_rng.chance( 0.5f ) ) block( r, anywhere( r, 2, 3 ), 'F' );
            return;
        }
        if ( t == "furnace" )
        {
            // Channels of molten metal across (the level's below shows them), crucibles to hide behind.
            for ( int k = m_rng.range( 1, 2 ); k > 0; --k ) block( r, anywhere( r, 1, m_rng.range( 3, 5 ) ), '~' );
            for ( int k = m_rng.range( 1, 3 ); k > 0; --k ) block( r, anywhere( r, 2, 2 ), 'F' );
            return;
        }
        if ( t == "ice" || t == "dusk" || t == "snow" || t == "moon" )
        {
            // Out in the open: ridges of pressure ice, boulders, black rock; mounds one can stand on (in the wild
            // grown together, not squared).
            for ( int k = m_rng.range( 1, 3 ); k > 0; --k )
            {
                Rect spot = m_rng.chance( 0.5f ) ? anywhere( r, 2, 2 ) : anywhere( r, 1, m_rng.range( 2, 4 ) );
                if ( wild( room ) )
                    islet( r );
                else
                    block( r, spot, '#' );
            }
            if ( big && m_rng.chance( 0.5f ) )
            {
                Rect spot = anywhere( r, m_rng.range( 3, 4 ), m_rng.range( 3, 5 ) );
                if ( !wild( room ) ) block( r, spot, '1' );
            }
            return;
        }
        if ( t == "pods" || t == "hold" )
        {
            // Rows of sleepers' pods (crates of cores in a hold), waist high, with aisles between them.
            for ( int y = r.m_r0 + 2; y <= r.m_r1 - 2; y += 3 )
                for ( int x = r.m_c0 + 2; x <= r.m_c1 - 3; )
                {
                    int len = m_rng.range( 2, 5 );
                    block( r, { y, x, y, std::min( x + len - 1, r.m_c1 - 2 ) }, '+' );
                    x += len + 2;
                }
            if ( t == "hold" )
                for ( int k = m_rng.range( 1, 2 ); k > 0; --k ) block( r, anywhere( r, 2, 3 ), '#' );
            return;
        }
        if ( t == "deck" || t == "station" )
        {
            // Holes in the plating (the depths show through), housings, a heat sink.
            for ( int k = m_rng.range( 1, 2 ); k > 0; --k ) block( r, anywhere( r, 2, m_rng.range( 2, 3 ) ), '~' );
            for ( int k = m_rng.range( 1, 3 ); k > 0; --k ) block( r, anywhere( r, 2, 2 ), '#' );
            if ( m_rng.chance( 0.6f ) ) block( r, anywhere( r, 2, 4 ), t == "station" ? '+' : 'F' );
            return;
        }
        if ( t == "hull" )
        {
            // Out on the hull: holes in the plating (the stars show through), equipment housings, radiators.
            for ( int k = m_rng.range( 1, 2 ); k > 0; --k ) block( r, anywhere( r, 2, m_rng.range( 2, 3 ) ), '~' );
            for ( int k = m_rng.range( 2, 3 ); k > 0; --k )
                block( r, m_rng.chance( 0.5f ) ? anywhere( r, 2, 2 ) : anywhere( r, 1, 3 ), '#' );
            if ( m_rng.chance( 0.6f ) ) block( r, anywhere( r, 2, 4 ), 'F' );
            return;
        }
        if ( t == "shaft" && r.width() >= 11 && r.height() >= 9 )
        {
            // A shaft in the middle, a walk round it along the walls, a grating bridge across.
            Rect pit = { r.m_r0 + 3, r.m_c0 + 3, r.m_r1 - 3, r.m_c1 - 3 };
            for ( int y = pit.m_r0; y <= pit.m_r1; ++y )
                for ( int x = pit.m_c0; x <= pit.m_c1; ++x ) m_g[y][x] = '~';
            bool across = room.m_in >= 0 && ( m_halls[room.m_in].m_dir == 1 || m_halls[room.m_in].m_dir == 3 );
            int  mr = ( pit.m_r0 + pit.m_r1 ) / 2, mc = ( pit.m_c0 + pit.m_c1 ) / 2;
            if ( across )
                for ( int x = pit.m_c0; x <= pit.m_c1; ++x )
                    m_g[mr][x] = m_g[mr + 1 <= pit.m_r1 ? mr + 1 : mr][x] = '=';
            else
                for ( int y = pit.m_r0; y <= pit.m_r1; ++y )
                    m_g[y][mc] = m_g[y][mc + 1 <= pit.m_c1 ? mc + 1 : mc] = '=';
            return;
        }
        if ( t == "exchanger" )
        {
            for ( int y = r.m_r0 + 2, row = 0; y + 1 <= r.m_r1 - 2; y += 5, ++row )
                for ( int x = r.m_c0 + 2 + ( row % 2 ) * 3; x + 3 <= r.m_c1 - 2; x += 7 )
                    block( r, { y, x, y + 1, x + 3 }, 'F' );
        }
        else if ( t == "works" )
        {
            int machines = m_rng.range( 2, 4 );
            if ( m_rc.mixed() ) machines = std::clamp( r.width() * r.height() / 50, 0, machines );
            for ( int k = machines; k > 0; --k ) block( r, anywhere( r, 2, m_rng.range( 2, 3 ) ), 'F' );
        }
        else if ( t == "street" && m_rc.mixed() )
            ;   // (Its stalls are sets: LevelSets.cpp.)
        else if ( t == "street" )
        {
            // Market stalls in rows (waist high: one shoots over them), a few against the walls.
            for ( int y = r.m_r0 + 3; y <= r.m_r1 - 3; y += 4 )
                for ( int x = r.m_c0 + 2 + m_rng.range( 0, 2 ); x <= r.m_c1 - 3; )
                {
                    int len = m_rng.range( 2, 4 );
                    block( r, { y, x, y, std::min( x + len - 1, r.m_c1 - 2 ) }, '+' );
                    x += len + m_rng.range( 2, 3 );
                }
            for ( int k = m_rng.range( 2, 4 ); k > 0; --k )
            {
                int y = 0, x = 0;
                if ( wallCell( r, y, x ) ) m_g[y][x] = 'M';
            }
            // Market folk who did not get away, crouched against the walls.
            for ( int k = m_rng.range( 0, 2 ); k > 0; --k )
            {
                int y = 0, x = 0;
                if ( wallCell( r, y, x ) ) m_g[y][x] = 'N';
            }
        }
        else if ( t == "coldstore" && m_rc.mixed() )
        {
            // One wall across in the larger ones; the rails and shelves are sets.
            if ( r.width() * r.height() >= 80 ) block( r, anywhere( r, 1, m_rng.range( 3, 5 ) ), '#' );
        }
        else if ( t == "coldstore" )
        {
            for ( int y = r.m_r0 + 2; y <= r.m_r1 - 2; y += 3 )
                for ( int x = r.m_c0 + 2; x <= r.m_c1 - 3; )
                {
                    int len = m_rng.range( 3, 5 );
                    block( r, { y, x, y, std::min( x + len - 1, r.m_c1 - 2 ) }, '#' );
                    x += len + 2;
                }
        }
        else if ( t == "cargo" )
        {
            int stacks = m_rng.range( 3, 5 );
            if ( m_rc.mixed() ) stacks = std::clamp( r.width() * r.height() / 40, 1, stacks );   // (a small room: one)
            for ( int k = stacks; k > 0; --k )
                block( r, m_rng.chance( 0.5f ) ? anywhere( r, 2, 3 ) : anywhere( r, 3, 2 ), '#' );
        }
        else
        {
            for ( int k = m_rng.range( 1, 3 ); k > 0; --k )
                block( r, anywhere( r, m_rng.range( 1, 2 ), m_rng.range( 1, 2 ) ), '#' );
        }
        // Now and then a raised floor with a step round it; in the larger rooms indoors a walkway along a wall.
        if ( big && t != "street" && m_rng.chance( 0.3f ) )
            block( r, anywhere( r, m_rng.range( 4, 5 ), m_rng.range( 4, 6 ) ), '1', '2' );
        if ( r.width() >= 9 && r.height() >= 8 && !outdoor( t ) && t != "street" && room.m_kind == MAIN &&
             m_rng.chance( 0.45f ) )
            ledge( r );
    }

    /**
     * @brief A walkway raised along a long wall: a metre and a half up, two steps at one end; at the other, someone
     *        who shoots from up there (if the level's packs have shooters).
     * @param[in] r  the room
     */
    void ledge( const Rect &r )
    {
        for ( int tries = 0; tries < 8; ++tries )
        {
            int  side = m_rng.range( 0, 3 );   // 0 north, 1 east, 2 south, 3 west
            bool alongX = side == 0 || side == 2;
            int  len = std::min( 7, ( alongX ? r.width() : r.height() ) - 4 );
            if ( len < 5 ) return;
            int from =
                alongX ? m_rng.range( r.m_c0 + 2, r.m_c1 - 1 - len ) : m_rng.range( r.m_r0 + 2, r.m_r1 - 1 - len );
            std::vector<std::pair<int, int>> cells;
            for ( int k = 0; k < len; ++k )
                cells.push_back( alongX ? std::pair<int, int>{ side == 0 ? r.m_r0 : r.m_r1, from + k }
                                        : std::pair<int, int>{ from + k, side == 3 ? r.m_c0 : r.m_c1 } );
            bool ok = true;
            for ( auto [y, x] : cells )
            {
                ok = ok && free( y, x );
                for ( int d = 0; d < 4; ++d ) ok = ok && m_g[y + DR[d]][x + DC[d]] != '/';
            }
            if ( !ok ) continue;
            std::vector<std::string> saved = m_g;
            bool                     flip = m_rng.chance( 0.5f );   // the steps at the start or at the end
            for ( int k = 0; k < len; ++k )
            {
                int step = flip ? len - 1 - k : k;
                m_g[cells[k].first][cells[k].second] = step == 0 ? '1' : ( step == 1 ? '2' : '3' );
            }
            if ( !connected( r ) )
            {
                m_g = saved;
                continue;
            }
            // Up there, at the far end, one who shoots (a level's own shooters: carbines, shock rifles, rotary guns).
            char shooter = 0;
            for ( const Pack &p : m_rc.m_packs )
                for ( char ch : p.m_letters )
                    if ( !shooter && ( ch == 'T' || ch == 'U' || ch == '<' || ch == '%' ) ) shooter = ch;
            if ( shooter )
            {
                auto [y, x] = cells[flip ? 0 : len - 1];
                m_g[y][x] = shooter;
                m_foes.insert( key( y, x ) );
                m_extra.push_back( "raise " + std::to_string( y ) + " " + std::to_string( x ) + " 1.5" );
            }
            return;
        }
    }

    /** @return the cell lies in or on the wall of a room of this kind */
    bool inRoom( int y, int x, int kind ) const
    {
        for ( const Room &r : m_rooms )
            if ( r.m_kind == kind && y >= r.m_r.m_r0 - 1 && y <= r.m_r.m_r1 + 1 && x >= r.m_r.m_c0 - 1 &&
                 x <= r.m_r.m_c1 + 1 )
                return true;
        return false;
    }

    /** @brief A free cell against a wall of the room (not by a door); false if none was found. */
    bool wallCell( const Rect &room, int &orow, int &ocol )
    {
        // (Aboard into a corner if one is free: the walls are for what the room is for.)
        if ( m_rc.compact() && ( room.width() < 8 || room.height() < 8 ) )
            for ( int t = 0, at = m_rng.range( 0, 3 ); t < 4; ++t, at = ( at + 1 ) % 4 )
            {
                const int r = at < 2 ? room.m_r1 : room.m_r0, c = at % 2 ? room.m_c0 : room.m_c1;
                const int dr = at < 2 ? 1 : -1, dc = at % 2 ? -1 : 1;
                if ( !free( r, c ) || m_g[r + dr][c] != '#' || m_g[r][c + dc] != '#' ) continue;
                orow = r, ocol = c;
                return true;
            }
        for ( int t = 0; t < 60; ++t )
        {
            int r = m_rng.range( room.m_r0, room.m_r1 ), c = m_rng.range( room.m_c0, room.m_c1 );
            if ( !free( r, c ) || ( m_rc.compact() && t < 40 && r == room.m_r0 ) ) continue;
            bool wall = false, door = false;
            for ( int d = 0; d < 4; ++d )
            {
                char n = m_g[r + DR[d]][c + DC[d]];
                wall = wall || n == '#';
                door = door || n == '/';
            }
            if ( wall && !door )
            {
                orow = r, ocol = c;
                return true;
            }
        }
        return false;
    }

    /** @brief The free cell of the rectangle nearest to (r, c) that `ok` accepts. */
    template <typename F>
    bool nearest( const Rect &in, float r, float c, int &orow, int &ocol, F ok ) const
    {
        float best = 1e9f;
        for ( int y = in.m_r0; y <= in.m_r1; ++y )
            for ( int x = in.m_c0; x <= in.m_c1; ++x )
            {
                if ( !free( y, x ) || !ok( y, x ) ) continue;
                float d = ( y - r ) * ( y - r ) + ( x - c ) * ( x - c );
                if ( d < best ) best = d, orow = y, ocol = x;
            }
        return best < 1e8f;
    }

    /** @brief An enemy pack: the leader in a free cell, the others round it, a cell apart. */
    void pack( const Rect &room, const std::string &letters, float cr, float cc, bool elite, bool boss = false )
    {
        int r0 = 0, c0 = 0;
        if ( !nearest( room, cr, cc, r0, c0, [&]( int y, int x ) { return apart( y, x ); } ) ) return;
        std::deque<int> q = { key( r0, c0 ) };
        std::set<int>   seen = { key( r0, c0 ) };
        size_t          placed = 0;
        while ( !q.empty() && placed < letters.size() )
        {
            int cur = q.front();
            q.pop_front();
            int r = cur / 1000, c = cur % 1000;
            if ( free( r, c ) && apart( r, c ) )
            {
                // A digit is one of the place's own creatures ("natives" in the level file names them): a line, not
                // a letter in the map.
                if ( letters[placed] >= '1' && letters[placed] <= '9' )
                {
                    m_reserved.insert( cur );
                    m_extra.push_back( "native " + std::to_string( r ) + " " + std::to_string( c ) + " " +
                                       std::string( 1, letters[placed] ) );
                }
                else
                    m_g[r][c] = letters[placed];
                m_foes.insert( cur );
                if ( placed == 0 && ( elite || boss ) )
                    m_extra.push_back( "elite " + std::to_string( r ) + " " + std::to_string( c ) +
                                       ( boss ? " boss" : "" ) );
                ++placed;
            }
            for ( int d = 0; d < 4; ++d )
            {
                int nr = r + DR[d], nc = c + DC[d];
                if ( nr < room.m_r0 || nr > room.m_r1 || nc < room.m_c0 || nc > room.m_c1 ) continue;
                if ( m_g[nr][nc] != '.' && !m_foes.count( key( nr, nc ) ) ) continue;
                if ( seen.insert( key( nr, nc ) ).second ) q.push_back( key( nr, nc ) );
            }
        }
    }

    bool apart( int r, int c ) const
    {
        for ( int dr = -1; dr <= 1; ++dr )
            for ( int dc = -1; dc <= 1; ++dc )
                if ( m_foes.count( key( r + dr, c + dc ) ) ) return false;
        return true;
    }

    const Pack &somePack( const std::string &theme )
    {
        // Who keeps to rooms of other themes stays out of the draw (nobody in particular: the draw as ever).
        auto  here = [&]( const Pack &p ) { return p.m_where.empty() || p.m_where.count( theme ) > 0; };
        float total = 0.0f;
        for ( const Pack &p : m_rc.m_packs ) total += here( p ) ? p.m_weight : 0.0f;
        float       pick = m_rng.f() * total;
        const Pack *last = &m_rc.m_packs.back();
        for ( const Pack &p : m_rc.m_packs )
        {
            if ( !here( p ) ) continue;
            last = &p;
            pick -= p.m_weight;
            if ( pick <= 0.0f ) return p;
        }
        return *last;
    }

    void put( const Rect &room, char what )
    {
        for ( int t = 0; t < 40; ++t )
        {
            int r = m_rng.range( room.m_r0, room.m_r1 ), c = m_rng.range( room.m_c0, room.m_c1 );
            if ( free( r, c ) )
            {
                m_g[r][c] = what;
                return;
            }
        }
    }

    void markHall( const Hall &h, char letter )
    {
        for ( int r = h.m_r.m_r0; r <= h.m_r.m_r1; ++r )
            for ( int c = h.m_r.m_c0; c <= h.m_r.m_c1; ++c )
                if ( m_g[r][c] == '.' || m_g[r][c] == '=' ) m_g[r][c] = letter;
    }

    std::string cellText( int r, int c ) const { return std::to_string( r ) + " " + std::to_string( c ); }

    void populate()
    {
        int n = m_rc.m_rooms;
        // Triggers in the corridors on the way (the lines and hints use them), before anything stands there.
        auto mainHall = [&]( int i ) -> const Hall & { return m_halls[std::min( n - 2, i )]; };
        markHall( m_halls[0], 'b' );
        if ( m_rc.m_plan.empty() )
        {
            markHall( mainHall( std::max( 1, n / 3 - 1 ) ), 'c' );
            markHall( mainHall( std::max( 2, n / 2 - 1 ) ), 'e' );
            markHall( mainHall( std::max( 3, 2 * n / 3 - 1 ) ), 'd' );
        }
        else   // where the plan says: what the lines speak of stands there
            for ( const Hall &h : m_halls )
                if ( h.m_trigger ) markHall( h, h.m_trigger );
        markHall( m_halls[n - 2], 'g' );

        // The start, with its trigger round it.
        const Rect &s = m_rooms[0].m_r;
        int         pr = 0, pc = 0;
        if ( !nearest( s, ( s.m_r0 + s.m_r1 ) * 0.5f, ( s.m_c0 + s.m_c1 ) * 0.5f, pr, pc,
                       []( int, int ) { return true; } ) )
        {
            // A small first room with two ways out: every cell of it is kept clear for them. The start stands in one.
            float best = 1e9f;
            for ( int y = s.m_r0; y <= s.m_r1; ++y )
                for ( int x = s.m_c0; x <= s.m_c1; ++x )
                {
                    const float dy = y - ( s.m_r0 + s.m_r1 ) * 0.5f, dx = x - ( s.m_c0 + s.m_c1 ) * 0.5f;
                    if ( m_g[y][x] == '.' && dy * dy + dx * dx < best ) best = dy * dy + dx * dx, pr = y, pc = x;
                }
            if ( pr == 0 ) pr = ( s.m_r0 + s.m_r1 ) / 2, pc = ( s.m_c0 + s.m_c1 ) / 2;
        }
        m_g[pr][pc] = 'P';
        for ( int dr = -1; dr <= 1; ++dr )
            for ( int dc = -1; dc <= 1; ++dc )
                if ( m_g[pr + dr][pc + dc] == '.' ) m_g[pr + dr][pc + dc] = 'a';

        // Rescue capsules along the way; the last one just before the set piece. In a plan's room by a side wall or the
        // south one: its middle and its north wall are for the piece it is known by.
        auto aside = [&]( const Rect &r, int y, int x )
        { return m_rc.m_plan.empty() || x == r.m_c0 || x == r.m_c1 || y == r.m_r1; };
        for ( int at : { n / 3, 2 * n / 3 } )
        {
            const Rect m = mouth( m_halls[m_rooms[at].m_in], true, 1 );
            int        r = 0, c = 0;
            if ( nearest( m_rooms[at].m_r, ( m.m_r0 + m.m_r1 ) * 0.5f, ( m.m_c0 + m.m_c1 ) * 0.5f, r, c,
                          [&]( int y, int x ) { return aside( m_rooms[at].m_r, y, x ); } ) )
                m_g[r][c] = 'C';
        }
        {
            const Hall &last = m_halls[m_rooms[n - 1].m_in];
            const Rect  m = mouth( last, false, 1 );
            int         r = 0, c = 0;
            if ( nearest( m_rooms[last.m_from].m_r, ( m.m_r0 + m.m_r1 ) * 0.5f, ( m.m_c0 + m.m_c1 ) * 0.5f, r, c,
                          [&]( int y, int x ) { return aside( m_rooms[last.m_from].m_r, y, x ); } ) )
                m_g[r][c] = 'C';
        }

        // The set piece: the boss away from the way in.
        {
            const Room &a = m_rooms[n - 1];
            const Rect &r = a.m_r;
            int         dir = m_halls[a.m_in].m_dir;
            float       br = ( r.m_r0 + r.m_r1 ) * 0.5f + DR[dir] * r.height() * 0.25f;
            float       bc = ( r.m_c0 + r.m_c1 ) * 0.5f + DC[dir] * r.width() * 0.25f;
            if ( m_hasTug )
            {
                // The tug's berth: by the middle of the hall's edge on its side; a boarding party on the deck.
                int er = ( r.m_r0 + r.m_r1 ) / 2, ec = m_tugSide == 1 ? r.m_c1 : r.m_c0;
                m_extra.push_back( "tug " + cellText( er, ec ) + " " + std::to_string( m_tugSide ) );
                m_extra.push_back( "machine " + m_rc.m_arena );
                // Two air posts on the deck: the fight is long.
                for ( float f : { 0.3f, 0.7f } )
                {
                    int y = 0, x = 0;
                    if ( nearest( r, r.m_r0 + ( r.m_r1 - r.m_r0 ) * f, ( r.m_c0 + r.m_c1 ) * 0.5f, y, x,
                                  []( int, int ) { return true; } ) )
                        m_g[y][x] = ';';
                }
                pack( r, somePack( a.m_theme ).m_letters, ( r.m_r0 + r.m_r1 ) * 0.5f, ( r.m_c0 + r.m_c1 ) * 0.5f,
                      false );
            }
            else if ( m_rc.m_arena == "mother" )
            {
                // Mother Sevenfold: three relays round her hall, her seven bodies in a ring at its middle.
                const float spots[3][2] = { { 0.25f, 0.2f }, { 0.25f, 0.8f }, { 0.8f, 0.5f } };
                for ( const auto &sp : spots )
                {
                    int y = 0, x = 0;
                    // In the open: every cell round it free, so it can be reached from all sides.
                    auto open = [&]( int yy, int xx )
                    {
                        for ( int dy = -1; dy <= 1; ++dy )
                            for ( int dx = -1; dx <= 1; ++dx )
                                if ( m_g[yy + dy][xx + dx] != '.' ) return false;
                        return true;
                    };
                    if ( !nearest( r, r.m_r0 + r.height() * sp[0], r.m_c0 + r.width() * sp[1], y, x, open ) ) continue;
                    m_extra.push_back( "relay " + cellText( y, x ) );
                    m_reserved.insert( key( y, x ) );
                }
                float cr = ( r.m_r0 + r.m_r1 ) * 0.5f, cc = ( r.m_c0 + r.m_c1 ) * 0.5f;
                for ( int k = 0; k < 7; ++k )
                {
                    float ang = k * 2.0f * 3.14159f / 7.0f;
                    int   y = 0, x = 0;
                    if ( !nearest( r, cr + sinf( ang ) * 3.0f, cc + cosf( ang ) * 3.5f, y, x,
                                   [&]( int yy, int xx ) { return apart( yy, xx ); } ) )
                        continue;
                    m_extra.push_back( "mother " + cellText( y, x ) );
                    m_foes.insert( key( y, x ) );
                    m_reserved.insert( key( y, x ) );
                }
            }
            else if ( m_rc.m_arena == "hydraulic" )
            {
                // The Hydrauliker in his flooded hall: two balls of water to fight round.
                int y = 0, x = 0;
                if ( nearest( r, br, bc, y, x, []( int, int ) { return true; } ) )
                    m_g[y][x] = '>', m_foes.insert( key( y, x ) );
                for ( float f : { 0.3f, 0.7f } )
                    m_extra.push_back(
                        "water " +
                        cellText( r.m_r0 + (int)( r.height() * f ), r.m_c0 + (int)( r.width() * ( 1.0f - f ) ) ) +
                        " 3.6" );
            }
            else if ( m_rc.m_arena == "taxator" )
            {
                int y = 0, x = 0;
                if ( nearest( r, br, bc, y, x, []( int, int ) { return true; } ) )
                    m_g[y][x] = '@', m_foes.insert( key( y, x ) );
            }
            else
            {
                std::string guard( 1, m_rc.m_guard[m_rng.next() % m_rc.m_guard.size()] );
                pack( r, guard, br, bc, false, true );
                for ( int k = 0; k < 2; ++k )
                    pack( r, somePack( a.m_theme ).m_letters, m_rng.range( r.m_r0, r.m_r1 ),
                          m_rng.range( r.m_c0, r.m_c1 ), false );
            }
        }

        // The rooms: packs (some led by a champion), lockers, pickups, lamps, scenery.
        size_t note = 0;
        for ( size_t i = 1; i < m_rooms.size(); ++i )
        {
            const Room &room = m_rooms[i];
            const Rect &r = room.m_r;
            if ( room.m_kind == ARENA ) continue;
            const Rect in = mouth( m_halls[room.m_in], true, 1 );
            float      ir = ( in.m_r0 + in.m_r1 ) * 0.5f, ic = ( in.m_c0 + in.m_c1 ) * 0.5f;
            int packs = std::max( 1, (int)( r.width() * r.height() * m_rc.m_density / 100.0f + m_rng.f() * 0.8f ) );
            if ( m_rc.mixed() )
            {
                // By the room's class: a small room holds one pack, sometimes two; a large one two or three.
                int area = r.width() * r.height();
                packs = area < 60 ? 1 + ( m_rng.f() < 0.3f * m_rc.m_density ? 1 : 0 )
                                  : ( area < 115 ? 1 + ( m_rng.f() < 0.8f * m_rc.m_density ? 1 : 0 )
                                                 : 2 + ( m_rng.f() < 0.5f * m_rc.m_density ? 1 : 0 ) );
            }
            if ( m_rc.compact( room.m_theme ) )
                packs = room.m_size == 'd'                         ? 3
                        : room.m_size == 'l' || room.m_size == 'b' ? 2
                                                                 : 1 + ( m_rng.f() < 0.4f * m_rc.m_density ? 1 : 0 );
            if ( room.m_kind == SIDE ) packs = 1;
            if ( room.m_plain ) packs = m_rng.chance( 0.45f ) ? 1 : 0;
            for ( int k = 0; k < packs; ++k )
            {
                // Somewhere not right at the door one came in by.
                float cr = ir, cc = ic;
                const float off = m_rc.compact() ? std::min( 5.0f, ( r.width() + r.height() ) * 0.33f ) : 5.0f;
                for ( int t = 0; t < 20 && fabsf( cr - ir ) + fabsf( cc - ic ) < off; ++t )
                    cr = (float)m_rng.range( r.m_r0, r.m_r1 ), cc = (float)m_rng.range( r.m_c0, r.m_c1 );
                bool elite = ( room.m_kind == SIDE && !room.m_plain ) || m_rng.chance( m_rc.m_elite );
                pack( r, somePack( room.m_theme ).m_letters, cr, cc, elite );
            }
            int lockers = room.m_kind == SIDE && !room.m_plain ? m_rng.range( 2, 3 ) : ( m_rng.chance( 0.3f ) ? 1 : 0 );
            if ( m_rc.compact() && room.m_size != 'l' && room.m_size != 'd' )
                lockers = std::min( lockers, room.m_size == 'k' ? 1 : 2 );   // (what the room is for needs its walls)
            for ( int k = 0; k < lockers; ++k )
            {
                int y = 0, x = 0;
                if ( wallCell( r, y, x ) ) m_g[y][x] = '&';
            }
            if ( note < m_rc.m_notes.size() && ( room.m_kind == SIDE || m_rng.chance( 0.25f ) ) )
            {
                int y = 0, x = 0;
                if ( wallCell( r, y, x ) )
                {
                    m_g[y][x] = '!';
                    m_extra.push_back( "note " + cellText( y, x ) + " " + m_rc.m_notes[note++] );
                }
            }
            put( r, 'S' );
            if ( m_rng.chance( 0.5f ) ) put( r, 'S' );
            if ( m_rng.chance( 0.35f ) ) put( r, 'H' );
            if ( room.m_kind == SIDE && m_rng.chance( 0.25f ) )
            {
                int y = 0, x = 0;
                if ( wallCell( r, y, x ) ) m_g[y][x] = 'K';
            }
            if ( ( room.m_theme == "works" || room.m_theme == "exchanger" ) && m_rng.chance( 0.4f ) ) put( r, 'V' );
            if ( outdoor( room.m_theme ) && m_rng.chance( m_rc.m_oxygen ) ) put( r, ':' );
            if ( room.m_kind != START && m_rng.chance( m_rc.m_water ) && r.width() > 6 && r.height() > 6 )
            {
                // A ball of water floating over the floor, away from the walls.
                int   y = m_rng.range( r.m_r0 + 3, r.m_r1 - 3 ), x = m_rng.range( r.m_c0 + 3, r.m_c1 - 3 );
                float radius = 2.5f + m_rng.f() * 1.6f;
                if ( !m_rc.m_plan.empty() )
                {
                    // In a plan's room it keeps off the piece the room is known by (the north wall or the middle): to one
                    // side, in the southern half, and smaller.
                    const int w = r.m_c1 - r.m_c0, h = r.m_r1 - r.m_r0;
                    x = ( x & 1 ) ? r.m_c0 + std::max( 2, w / 5 ) : r.m_c1 - std::max( 2, w / 5 );
                    y = std::min( r.m_r1 - 2, r.m_r0 + h * 3 / 4 );
                    radius = 2.2f + ( radius - 2.5f ) * 0.5f;
                }
                m_extra.push_back( "water " + cellText( y, x ) + " " + std::to_string( radius ).substr( 0, 4 ) );
            }
            if ( outdoor( room.m_theme ) && m_rng.chance( m_rc.m_oxygen * 0.5f ) ) put( r, ';' );
            if ( outdoor( room.m_theme ) && m_rng.chance( m_rc.m_oxygen * 0.4f ) ) put( r, ':' );
            if ( room.m_theme == "exchanger" && m_rng.chance( 0.2f ) ) put( r, 'D' );
            // Things by name: a free cell each, kept free (marked until the map is written).
            for ( const auto &th : m_rc.m_things )
            {
                bool here =
                    th.m_where == "all" || ( th.m_where == "side" && room.m_kind == SIDE ) ||
                    ( th.m_where == "arena" && room.m_kind == ARENA ) ||
                    ( th.m_where == "main" && room.m_kind != SIDE && room.m_kind != ARENA && room.m_kind != START ) ||
                    ( !room.m_role.empty() && th.m_where == room.m_role );
                if ( !here ) continue;
                int count = (int)th.m_rate + ( m_rng.chance( th.m_rate - (int)th.m_rate ) ? 1 : 0 );
                if ( th.m_where == room.m_role )
                {
                    // What a planned room is for: in a row across it, not strewn.
                    for ( int k = 0; k < count; ++k )
                    {
                        int y = 0, x = 0;
                        if ( !nearest( r.grown( -1 ), r.m_r0 + ( k % 2 ? 0.66f : 0.4f ) * r.height(),
                                       r.m_c0 + ( k + 0.5f ) / count * r.width(), y, x, [&]( int yy, int xx )
                                       { return m_g[yy - 1][xx] != '\\' && m_g[yy][xx - 1] != '\\'; } ) )
                            continue;
                        m_g[y][x] = '\\';
                        m_extra.push_back( "thing " + cellText( y, x ) + " " + th.m_name );
                    }
                    continue;
                }
                for ( int k = 0; k < count; ++k )
                    for ( int t = 0; t < 40; ++t )
                    {
                        int y = m_rng.range( r.m_r0 + 1, r.m_r1 - 1 ), x = m_rng.range( r.m_c0 + 1, r.m_c1 - 1 );
                        if ( !free( y, x ) ) continue;
                        m_g[y][x] = '\\';
                        m_extra.push_back( "thing " + cellText( y, x ) + " " + th.m_name );
                        break;
                    }
            }
            // The place's own things: bore holes in the ice, geysers, coils, power cells (in the side rooms).
            for ( const auto &f : m_rc.m_features )
            {
                if ( ( f.m_what == '0' && room.m_kind != SIDE ) || ( !f.m_where.empty() && f.m_where != room.m_role ) )
                    continue;
                // (A geyser or a hole in the ice: in a planned place's huts there is none.)
                if ( ( f.m_what == ')' || f.m_what == '(' ) && !m_rc.m_plan.empty() && !m_rc.open( room.m_theme ) )
                    continue;
                int count = (int)f.m_rate + ( m_rng.chance( f.m_rate - (int)f.m_rate ) ? 1 : 0 );
                for ( int k = 0; k < count; ++k ) put( r, f.m_what );
            }
            // Guards hanging under balloons over the abyss beside the room.
            if ( m_rc.m_hover && room.m_kind != SIDE )
            {
                int count =
                    (int)m_rc.m_hoverRate + ( m_rng.chance( m_rc.m_hoverRate - (int)m_rc.m_hoverRate ) ? 1 : 0 );
                for ( int k = 0; k < count; ++k )
                    for ( int t = 0; t < 40; ++t )
                    {
                        int y = m_rng.range( r.m_r0 - 3, r.m_r1 + 3 ), x = m_rng.range( r.m_c0 - 3, r.m_c1 + 3 );
                        // Two cells to every side are looked at below: so far from the edge at least.
                        if ( y < 2 || x < 2 || y >= m_rows - 2 || x >= m_cols - 2 || m_g[y][x] != '~' ) continue;
                        bool beside = false;
                        for ( int dy = -2; dy <= 2; ++dy )
                            for ( int dx = -2; dx <= 2; ++dx ) beside = beside || m_g[y + dy][x + dx] == '.';
                        if ( !beside ) continue;
                        m_g[y][x] = m_rc.m_hover;
                        break;
                    }
            }
        }
        // The ark: every door on the way stays shut until power is routed to it.
        if ( m_rc.m_power )
        {
            int k = 0;
            for ( int y = 0; y < m_rows; ++y )
                for ( int x = 0; x < m_cols; ++x )
                    if ( m_g[y][x] == '/' && !inRoom( y, x, SIDE ) )
                        m_extra.push_back( "lock " + cellText( y, x ) + " power" + std::to_string( k++ ) );
        }
        put( m_rooms[0].m_r, 'H' );
        if ( m_rc.compact() ) m_extra.push_back( "tightrooms 1" );   // (its sets stand closer: Level::placeSets)
        // Corridors on the way: now and then one or two waiting in a long one.
        for ( int h = 1; h < n - 1; ++h )
        {
            const Hall &hall = m_halls[h];
            int         len = std::max( hall.m_r.width(), hall.m_r.height() );
            if ( len < 6 || !m_rng.chance( 0.35f ) ) continue;
            std::string who = somePack( m_rooms[hall.m_from].m_theme ).m_letters.substr( 0, m_rng.range( 1, 2 ) );
            float       cr = ( hall.m_r.m_r0 + hall.m_r.m_r1 ) * 0.5f, cc = ( hall.m_r.m_c0 + hall.m_r.m_c1 ) * 0.5f;
            for ( size_t k = 0; k < who.size(); ++k )
            {
                int   y = 0, x = 0;
                auto  ok = [&]( int yy, int xx ) { return apart( yy, xx ); };
                Rect  area = hall.m_r;
                bool  found = false;
                float best = 1e9f;
                for ( int yy = area.m_r0; yy <= area.m_r1; ++yy )
                    for ( int xx = area.m_c0; xx <= area.m_c1; ++xx )
                    {
                        char ch = m_g[yy][xx];
                        if ( !( ch >= 'a' && ch <= 'z' ) && ch != '.' ) continue;
                        if ( !ok( yy, xx ) ) continue;
                        float d = ( yy - cr ) * ( yy - cr ) + ( xx - cc ) * ( xx - cc );
                        if ( d < best ) best = d, y = yy, x = xx, found = true;
                    }
                if ( !found ) break;
                // A digit is one of the place's own creatures: a line, as in the rooms (in the map it would be a
                // raised floor, a metre high in a corridor, and nobody gets past it).
                if ( who[k] >= '1' && who[k] <= '9' )
                {
                    m_reserved.insert( key( y, x ) );
                    m_extra.push_back( "native " + std::to_string( y ) + " " + std::to_string( x ) + " " +
                                       std::string( 1, who[k] ) );
                }
                else
                    m_g[y][x] = who[k];
                m_foes.insert( key( y, x ) );
            }
        }
        lamps();
        zonesAndRoute();
    }

    void lamps()
    {
        // Along each room's walls every few cells (the corners first); in a corridor one in its middle.
        for ( const Room &room : m_rooms )
        {
            const Rect &r = room.m_r;
            bool        red = room.m_theme == "works" || room.m_theme == "shaft";
            auto        lamp = [&]( int y, int x )
            {
                if ( !free( y, x ) ) return;
                m_g[y][x] =
                    room.m_kind == ARENA ? ( ( y + x ) % 2 ? 'R' : 'A' ) : ( red && m_rng.chance( 0.6f ) ? 'R' : 'A' );
            };
            const bool cut = m_rc.m_void && m_rc.open( room.m_theme );
            for ( int y : { r.m_r0, r.m_r1 } )
                for ( int x : { r.m_c0, r.m_c1 } )
                {
                    // (Where a platform's corner is missing, at the corners it has instead.)
                    int ny = y, nx = x;
                    if ( cut ) nearest( r, (float)y, (float)x, ny, nx, []( int, int ) { return true; } );
                    lamp( ny, nx );
                }
            for ( int x = r.m_c0 + 6; x < r.m_c1 - 3; x += 7 )
            {
                // (Where something is to hang beside a platform, its edge stays free: it brings its own light.)
                if ( !room.m_over ) lamp( r.m_r0, x );
                lamp( r.m_r1, x );
            }
            for ( int y = r.m_r0 + 6; y < r.m_r1 - 3; y += 7 ) lamp( y, r.m_c0 ), lamp( y, r.m_c1 );
        }
        for ( const Hall &h : m_halls )
        {
            int len = std::max( h.m_r.width(), h.m_r.height() );
            if ( len < 5 ) continue;
            bool vertical = h.m_dir == 0 || h.m_dir == 2;
            int  y = vertical ? ( h.m_r.m_r0 + h.m_r.m_r1 ) / 2 : h.m_r.m_r0;
            int  x = vertical ? h.m_r.m_c0 : ( h.m_r.m_c0 + h.m_r.m_c1 ) / 2;
            char ch = m_g[y][x];
            if ( ch == '.' || ( ch >= 'a' && ch <= 'z' ) ) m_g[y][x] = 'R';
        }
    }

    void zonesAndRoute()
    {
        auto zone = [&]( const Rect &r, const std::string &theme )
        { m_extra.push_back( "zone " + cellText( r.m_r0, r.m_c0 ) + " " + cellText( r.m_r1, r.m_c1 ) + " " + theme ); };
        if ( !m_rc.m_outdoor.empty() )
        {
            std::string line = "outdoor";
            for ( const std::string &t : m_rc.m_outdoor ) line += " " + t;
            m_extra.push_back( line );
        }
        for ( const Room &room : m_rooms ) zone( room.m_r.grown( 1 ), room.m_theme );
        for ( const Hall &h : m_halls ) zone( h.m_r.grown( 1 ), m_rooms[h.m_from].m_theme );
        if ( m_hasExit ) zone( m_exit, m_rc.m_plan.empty() ? m_rc.m_arenaTheme : m_rc.m_plan.back().m_theme );
        if ( !m_rc.m_plan.empty() )
        {
            // What each room is for and the section it and its corridor lie in.
            auto role = [&]( const Rect &r, int section, const std::string &name )
            {
                m_extra.push_back( "roomrole " + cellText( r.m_r0, r.m_c0 ) + " " + cellText( r.m_r1, r.m_c1 ) + " " +
                                   std::to_string( section ) + " " + name );
            };
            for ( const Room &room : m_rooms ) role( room.m_r, room.m_section, room.m_role );
            for ( const Hall &h : m_halls ) role( h.m_r, m_rooms[h.m_from].m_section, "-" );
        }
        // The autopilot's way: through each corridor on the way, then into the middle of the set piece.
        std::string route = "route";
        auto        add = [&]( const Rect &m )
        {
            int r = ( m.m_r0 + m.m_r1 ) / 2, c = ( m.m_c0 + m.m_c1 ) / 2;
            route += "  " + cellText( r, c );
        };
        for ( int h = 0; h < m_rc.m_rooms - 1; ++h )
        {
            add( mouth( m_halls[h], false, 1 ) );
            add( mouth( m_halls[h], true, 1 ) );
        }
        const Rect &a = m_rooms[m_rc.m_rooms - 1].m_r;
        int         y = 0, x = 0;
        if ( nearest( a, ( a.m_r0 + a.m_r1 ) * 0.5f, ( a.m_c0 + a.m_c1 ) * 0.5f, y, x,
                      []( int, int ) { return true; } ) )
            route += "  " + cellText( y, x );
        m_extra.push_back( route );
    }
};

}   // namespace

bool isRecipe( const std::string &text )
{
    std::stringstream in( text );
    std::string       line;
    while ( std::getline( in, line ) )
    {
        std::string t = trim( line );
        if ( t.rfind( "genroom", 0 ) == 0 ) return true;   // (genrooms, or a plan's genroom)
        if ( !t.empty() && t[0] == '[' ) return false;
    }
    return false;
}

std::string generateLevel( const std::string &recipe, unsigned seed )
{
    std::string head, tail;
    Recipe      rc = parse( recipe, head, tail );
    rc = thrown( rc, seed );
    for ( unsigned attempt = 0; attempt < 400; ++attempt )
    {
        Gen gen( rc, seed + attempt * 7919u, attempt < 300 );
        if ( gen.run() ) return gen.text( head, tail, seed );
    }
    return recipe;
}

}   // namespace spaceopera
