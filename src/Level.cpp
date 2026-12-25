/**
 * @file Level.cpp
 * @brief Reading a level file, the grid's queries, and the geometry with its dressing (per zone's theme), props and
 *        signs.
 * @author Rene Weller
 */
#include "Level.h"

#include "LevelGen.h"
#include "MeshBuilder.h"

#include <raymath.h>

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <sstream>

namespace spaceopera
{

unsigned hashCell( int r, int c, int salt )
{
    // Multiplied unsigned: wrapping round is defined there (GCC takes an int's overflow as never happening and builds
    // other levels than MSVC).
    unsigned h = (unsigned)r * 73856093u ^ (unsigned)c * 19349663u ^ (unsigned)salt * 83492791u;
    h ^= h >> 13;
    h *= 0x5bd1e995u;
    return h ^ ( h >> 15 );
}

const std::vector<AnomalyDef> &anomalyDefs()
{
    // The recipe lines are the Depths' own values made harder (tiefen.txt).
    static const std::vector<AnomalyDef> defs = {
        { "tough", "", 1.5f },
        { "frenzy", "", 1.0f, 1.2f },
        { "swarm", "gendensity 1.9\n" },
        { "champions", "genelite 0.65\n" },
        { "dark", "ambient 0.008 0.009 0.011 0.006 0.006 0.008\nfog 0.012 0.045 0.6 1.2\n", 1.0f, 1.0f, 1.0f, 1.0f,
          1.0f, false, 0.2f },
        { "lowgrav", "gravity 3.6\n", 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, false, 0.15f },
        { "burst", "", 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, true },
        { "drain", "", 1.0f, 1.0f, 1.0f, 0.6f, 1.0f, false, 0.25f },
        { "merciless", "", 1.0f, 1.0f, 1.3f },
        { "rich", "", 1.0f, 1.0f, 1.0f, 1.0f, 2.0f, false, 0.15f }
    };
    return defs;
}

float hash01( int r, int c, int salt )
{
    return ( hashCell( r, c, salt ) & 0xffff ) / 65535.0f;
}

namespace
{

/** @brief Cuts the blanks off both ends. */
std::string trim( const std::string &s )
{
    size_t a = s.find_first_not_of( " \t\r" );
    size_t b = s.find_last_not_of( " \t\r" );
    return a == std::string::npos ? std::string() : s.substr( a, b - a + 1 );
}

/** @brief Splits at '|' and trims the parts. */
std::vector<std::string> fields( const std::string &s )
{
    std::vector<std::string> out;
    std::stringstream        ss( s );
    std::string              part;
    while ( std::getline( ss, part, '|' ) ) out.push_back( trim( part ) );
    return out;
}

const int DR[4] = { -1, 0, 1, 0 };   ///< north, east, south, west
const int DC[4] = { 0, 1, 0, -1 };
const int CR[4] = { -1, -1, 1, 1 };   ///< a cell's corners: north-west, north-east, south-east, south-west
const int CC[4] = { -1, 1, 1, -1 };

constexpr float CutSize = 0.75f;      ///< an outer corner cut off this far along both its edges
constexpr float FillSize = 0.55f;     ///< an inner corner filled this far
constexpr float Natural = 0.98f;      ///< ... both in raw rock: a step of the grid becomes a slope of 45 degrees
constexpr float NicheDepth = 0.35f;   ///< how far a niche stands back

/** @brief How a theme dresses its cells. */
struct Look
{
    int   m_walls;          ///< 0 rock, 1 stacked containers, 2 bulkheads
    Color m_lining;         ///< colour of the wall panels
    float m_liningChance;   ///< share of wall faces with panels
    float m_hazardChance;   ///< share of panels with a hazard band
    int   m_pipes;          ///< rows of pipes along the walls
    Color m_pipe;           ///< their colour
    Color m_floor;          ///< colour of the floors
    Color m_rock;           ///< colour of the rock
    float m_propChance;     ///< share of wall-side cells with a prop
};

const Look Looks[(int)ThemeE::COUNT] = {
    { 0,
      { 215, 205, 190, 255 },
      0.85f,
      0.15f,
      2,
      { 255, 255, 255, 255 },
      { 255, 248, 236, 255 },
      { 255, 255, 255, 255 },
      0.18f },
    { 0,
      { 150, 178, 210, 255 },
      0.7f,
      0.1f,
      3,
      { 175, 205, 240, 255 },
      { 195, 212, 235, 255 },
      { 185, 198, 220, 255 },
      0.14f },
    { 0,
      { 215, 140, 95, 255 },
      0.3f,
      0.3f,
      1,
      { 255, 195, 150, 255 },
      { 255, 228, 205, 255 },
      { 255, 210, 180, 255 },
      0.1f },
    { 0,
      { 236, 244, 252, 255 },
      1.0f,
      0.05f,
      2,
      { 220, 232, 250, 255 },
      { 222, 234, 248, 255 },
      { 210, 222, 240, 255 },
      0.16f },
    { 0,
      { 220, 168, 112, 255 },
      0.6f,
      0.5f,
      2,
      { 255, 205, 160, 255 },
      { 220, 196, 170, 255 },
      { 255, 232, 210, 255 },
      0.24f },
    { 1,
      { 200, 200, 200, 255 },
      0.0f,
      0.0f,
      0,
      { 255, 255, 255, 255 },
      { 205, 200, 190, 255 },
      { 255, 255, 255, 255 },
      0.3f },
    { 2,
      { 190, 196, 204, 255 },
      0.6f,
      0.2f,
      2,
      { 200, 190, 170, 255 },
      { 214, 212, 208, 255 },
      { 255, 255, 255, 255 },
      0.16f },
    { 2,
      { 225, 230, 236, 255 },
      0.95f,
      0.0f,
      1,
      { 220, 225, 235, 255 },
      { 225, 228, 235, 255 },
      { 255, 255, 255, 255 },
      0.45f },
    { 2,
      { 150, 112, 82, 255 },
      0.9f,
      0.0f,
      1,
      { 200, 150, 110, 255 },
      { 190, 160, 135, 255 },
      { 200, 170, 150, 255 },
      0.35f },
    { 3,
      { 200, 190, 175, 255 },
      0.0f,
      0.0f,
      1,
      { 190, 170, 150, 255 },
      { 205, 196, 186, 255 },
      { 255, 255, 255, 255 },
      0.4f },
    { 2,
      { 168, 172, 180, 255 },
      0.4f,
      0.4f,
      1,
      { 185, 175, 155, 255 },
      { 176, 180, 188, 255 },
      { 255, 255, 255, 255 },
      0.0f },
    { 2,
      { 205, 210, 222, 255 },
      0.95f,
      0.0f,
      1,
      { 200, 205, 215, 255 },
      { 120, 124, 134, 255 },
      { 255, 255, 255, 255 },
      0.0f },
    { 0,
      { 200, 225, 245, 255 },
      0.0f,
      0.0f,
      0,
      { 255, 255, 255, 255 },
      { 170, 188, 204, 255 },
      { 196, 224, 246, 255 },
      0.14f },
    { 2,
      { 176, 120, 80, 255 },
      0.7f,
      0.45f,
      2,
      { 210, 150, 90, 255 },
      { 150, 128, 108, 255 },
      { 255, 255, 255, 255 },
      0.22f },
    { 0,
      { 190, 120, 80, 255 },
      0.0f,
      0.0f,
      0,
      { 255, 255, 255, 255 },
      { 205, 165, 125, 255 },
      { 178, 112, 82, 255 },
      0.16f },
    { 2,
      { 205, 218, 232, 255 },
      0.9f,
      0.05f,
      1,
      { 190, 205, 225, 255 },
      { 92, 100, 116, 255 },
      { 255, 255, 255, 255 },
      0.4f },
    { 2,
      { 120, 118, 122, 255 },
      0.6f,
      0.5f,
      2,
      { 230, 140, 60, 255 },
      { 98, 96, 100, 255 },
      { 255, 255, 255, 255 },
      0.22f },
    { 0,
      { 60, 64, 76, 255 },
      0.0f,
      0.0f,
      0,
      { 255, 255, 255, 255 },
      { 236, 240, 248, 255 },
      { 70, 76, 90, 255 },
      0.1f },
    { 1,
      { 200, 200, 200, 255 },
      0.0f,
      0.0f,
      0,
      { 255, 255, 255, 255 },
      { 150, 150, 155, 255 },
      { 255, 255, 255, 255 },
      0.3f },
    { 0, { 40, 42, 50, 255 }, 0.0f, 0.0f, 0, { 255, 255, 255, 255 }, { 58, 60, 70, 255 }, { 34, 36, 44, 255 }, 0.18f },
    // PARK, CLINIC, ARENA, YARD, HALL, CRYO, PRISON, MOON, CONTAINER, FURNACE, SERVER, NET.
    { 0, { 0, 0, 0, 255 }, 0.0f, 0.0f, 0, { 255, 255, 255, 255 }, { 120, 150, 84, 255 }, { 92, 132, 70, 255 }, 0.32f },
    { 2,
      { 236, 238, 240, 255 },
      0.95f,
      0.0f,
      1,
      { 220, 225, 232, 255 },
      { 232, 230, 224, 255 },
      { 255, 255, 255, 255 },
      0.35f },
    { 0,
      { 0, 0, 0, 255 },
      0.0f,
      0.0f,
      0,
      { 255, 255, 255, 255 },
      { 222, 196, 150, 255 },
      { 206, 176, 132, 255 },
      0.22f },
    { 2,
      { 214, 176, 60, 255 },
      0.6f,
      0.5f,
      1,
      { 232, 186, 70, 255 },
      { 150, 150, 156, 255 },
      { 255, 255, 255, 255 },
      0.25f },
    { 0,
      { 0, 0, 0, 255 },
      0.0f,
      0.0f,
      0,
      { 255, 255, 255, 255 },
      { 190, 182, 172, 255 },
      { 128, 118, 108, 255 },
      0.12f },
    { 2,
      { 150, 176, 212, 255 },
      0.9f,
      0.05f,
      2,
      { 180, 212, 242, 255 },
      { 176, 194, 214, 255 },
      { 255, 255, 255, 255 },
      0.3f },
    { 2,
      { 124, 100, 88, 255 },
      0.7f,
      0.3f,
      1,
      { 205, 125, 80, 255 },
      { 112, 102, 96, 255 },
      { 255, 255, 255, 255 },
      0.25f },
    { 0,
      { 0, 0, 0, 255 },
      0.0f,
      0.0f,
      0,
      { 255, 255, 255, 255 },
      { 146, 144, 140, 255 },
      { 112, 110, 108, 255 },
      0.15f },
    { 1,
      { 200, 200, 200, 255 },
      0.0f,
      0.0f,
      0,
      { 255, 255, 255, 255 },
      { 150, 150, 156, 255 },
      { 255, 255, 255, 255 },
      0.3f },
    { 0, { 0, 0, 0, 255 }, 0.0f, 0.0f, 0, { 255, 255, 255, 255 }, { 92, 82, 76, 255 }, { 84, 66, 56, 255 }, 0.22f },
    { 2,
      { 62, 68, 80, 255 },
      0.9f,
      0.05f,
      2,
      { 92, 112, 142, 255 },
      { 72, 76, 84, 255 },
      { 255, 255, 255, 255 },
      0.35f },
    { 2,
      { 205, 218, 236, 255 },
      0.9f,
      0.0f,
      0,
      { 255, 255, 255, 255 },
      { 64, 74, 96, 255 },
      { 255, 255, 255, 255 },
      0.3f },
};

/** @brief Paint of the house fronts in a habitat, faded. */
const Color FrontPaint[5] = {
    { 170, 140, 105, 255 }, { 105, 135, 135, 255 }, { 150, 95, 80, 255 }, { 135, 135, 140, 255 }, { 165, 150, 120, 255 }
};

/** @brief Washing on the lines across a street. */
const Color Washing[5] = {
    { 190, 185, 170, 255 }, { 70, 90, 130, 255 }, { 160, 60, 50, 255 }, { 200, 170, 90, 255 }, { 90, 120, 80, 255 }
};

/** @brief Paint colours of the containers in a hold. */
const Color ContainerPaint[6] = { { 170, 70, 40, 255 },  { 60, 95, 140, 255 },   { 75, 120, 80, 255 },
                                  { 190, 140, 50, 255 }, { 120, 120, 125, 255 }, { 140, 55, 60, 255 } };

/** @brief A theme's name in the level file. */
ThemeE themeOf( const std::string &name )
{
    if ( name == "exchanger" ) return ThemeE::EXCHANGER;
    if ( name == "shaft" ) return ThemeE::SHAFT;
    if ( name == "coldstore" ) return ThemeE::COLDSTORE;
    if ( name == "works" ) return ThemeE::WORKS;
    if ( name == "cargo" ) return ThemeE::CARGO;
    if ( name == "gangway" ) return ThemeE::GANGWAY;
    if ( name == "bridge" ) return ThemeE::BRIDGE;
    if ( name == "bar" ) return ThemeE::BAR;
    if ( name == "street" ) return ThemeE::STREET;
    if ( name == "hull" ) return ThemeE::HULL;
    if ( name == "vault" ) return ThemeE::VAULT;
    if ( name == "ice" ) return ThemeE::ICE;
    if ( name == "deck" ) return ThemeE::DECK;
    if ( name == "dusk" ) return ThemeE::DUSK;
    if ( name == "pods" ) return ThemeE::PODS;
    if ( name == "station" ) return ThemeE::STATION;
    if ( name == "snow" ) return ThemeE::SNOW;
    if ( name == "hold" ) return ThemeE::HOLD;
    if ( name == "alien" ) return ThemeE::ALIEN;
    if ( name == "park" ) return ThemeE::PARK;
    if ( name == "clinic" ) return ThemeE::CLINIC;
    if ( name == "arena" ) return ThemeE::ARENA;
    if ( name == "yard" ) return ThemeE::YARD;
    if ( name == "hall" ) return ThemeE::HALL;
    if ( name == "cryo" ) return ThemeE::CRYO;
    if ( name == "prison" ) return ThemeE::PRISON;
    if ( name == "moon" ) return ThemeE::MOON;
    if ( name == "container" ) return ThemeE::CONTAINER;
    if ( name == "furnace" ) return ThemeE::FURNACE;
    if ( name == "server" ) return ThemeE::SERVER;
    if ( name == "net" ) return ThemeE::NET;
    return ThemeE::SERVICE;
}

}   // namespace

ThemeE themeNamed( const std::string &name )
{
    ThemeE t = themeOf( name );
    return t == ThemeE::SERVICE && name != "service" ? (ThemeE)-1 : t;
}

bool Level::load( const std::string &path, unsigned seed )
{
    char *text = LoadFileText( path.c_str() );
    if ( !text ) return false;
    std::string all( text );
    UnloadFileText( text );
    // A place with anomalies ("anomalies n": up to n): one to three by the seed, their lines into the recipe's head.
    m_anomalies.clear();
    size_t at = all.find( "\nanomalies " ), head = all.find( "\n[" );
    if ( at != std::string::npos && head != std::string::npos && at < head )
    {
        int      most = atoi( all.c_str() + at + 11 );
        unsigned h = seed * 2654435761u ^ 0x9e3779b9u;
        h ^= h >> 15;
        h *= 0x2c1b3c6du;
        h ^= h >> 12;
        int count = std::min( most, std::max( m_anomalyMin, 1 + ( h % 100 < 45 ? 1 : 0 ) + ( h % 100 < 15 ? 1 : 0 ) ) );
        std::vector<int> pool;
        for ( int i = 0; i < (int)anomalyDefs().size(); ++i ) pool.push_back( i );
        std::string extra;
        for ( int i = 0; i < count && !pool.empty(); ++i )
        {
            h = h * 1664525u + 1013904223u;
            int k = (int)( ( h >> 8 ) % pool.size() );
            m_anomalies.push_back( pool[k] );
            extra += anomalyDefs()[pool[k]].m_lines;
            pool.erase( pool.begin() + k );
        }
        all.insert( head + 1, extra );
    }
    // A recipe becomes a level file first: generated from the seed.
    if ( isRecipe( all ) ) all = m_generated = generateLevel( all, seed );
    return loadText( all );
}

bool Level::loadText( const std::string &text )
{
    std::stringstream in( text );

    enum
    {
        HEAD,
        MAP,
        LINES,
        HINTS,
        NPCS,
        TALK
    } section = HEAD;
    std::vector<std::string> map;
    std::string              line;
    while ( std::getline( in, line ) )
    {
        if ( !line.empty() && line.back() == '\r' ) line.pop_back();
        std::string t = trim( line );
        if ( t == "[map]" )
        {
            section = MAP;
            continue;
        }
        if ( t == "[lines]" )
        {
            section = LINES;
            continue;
        }
        if ( t == "[hints]" )
        {
            section = HINTS;
            continue;
        }
        if ( t == "[npcs]" )
        {
            section = NPCS;
            continue;
        }
        if ( t == "[talk]" )
        {
            section = TALK;
            continue;
        }
        if ( section == MAP )
        {
            if ( t.empty() )
            {
                section = HEAD;
                continue;
            }
            map.push_back( line );
            continue;
        }
        if ( t.empty() || t[0] == '#' ) continue;
        if ( section == LINES )
        {
            auto f = fields( t );
            if ( f.size() >= 3 ) m_lines.push_back( { f[0], f[1], f[2] } );
            continue;
        }
        if ( section == HINTS )
        {
            auto f = fields( t );
            if ( f.size() >= 2 ) m_hints.push_back( { f[0], f[1] } );
            continue;
        }
        if ( section == NPCS )
        {
            // name | row col | look | first node | flag:node ...
            auto f = fields( t );
            if ( f.size() < 4 ) continue;
            Npc               n;
            std::stringstream rc( f[1] );
            n.m_id = f[0];
            rc >> n.m_row >> n.m_col;
            n.m_look = f[2];
            n.m_start = f[3];
            if ( f.size() > 4 )
            {
                std::stringstream after( f[4] );
                std::string       pair;
                while ( after >> pair )
                {
                    size_t colon = pair.find( ':' );
                    if ( colon != std::string::npos )
                        n.m_after.push_back( { pair.substr( 0, colon ), pair.substr( colon + 1 ) } );
                }
            }
            m_npcs.push_back( n );
            continue;
        }
        if ( section == TALK )
        {
            // node | speaker | event | answer>node ...
            auto f = fields( t );
            if ( f.size() < 2 ) continue;
            TalkNode n;
            n.m_id = f[0];
            n.m_speaker = f[1];
            n.m_event = f.size() > 2 && f[2] != "-" ? f[2] : "";
            if ( f.size() > 3 )
            {
                std::stringstream answers( f[3] );
                std::string       pair;
                while ( answers >> pair )
                {
                    size_t arrow = pair.find( '>' );
                    if ( arrow != std::string::npos )
                        n.m_answers.push_back( { pair.substr( 0, arrow ), pair.substr( arrow + 1 ) } );
                }
            }
            m_talk.push_back( n );
            continue;
        }
        std::stringstream kv( t );
        std::string       key;
        kv >> key;
        if ( key == "name" )
            m_name = trim( t.substr( 4 ) );
        else if ( key == "act" )
            m_act = trim( t.substr( 3 ) );
        else if ( key == "gravity" )
            kv >> m_gravity;
        else if ( key == "fog" )
            kv >> m_fog.x >> m_fog.y >> m_fog.z >> m_fog.w;
        else if ( key == "fogcolor" )
            kv >> m_fogColor.x >> m_fogColor.y >> m_fogColor.z;
        else if ( key == "ambient" )
            kv >> m_ambUp.x >> m_ambUp.y >> m_ambUp.z >> m_ambDown.x >> m_ambDown.y >> m_ambDown.z;
        else if ( key == "sets" )
        {
            // "sets 1" (roles of any family) or "sets ship".
            kv >> m_setFamily;
            m_sets = m_setFamily != "0";
            if ( m_setFamily == "0" || m_setFamily == "1" ) m_setFamily.clear();
        }
        else if ( key == "section" )
        {
            int         n = 0;
            std::string what;
            kv >> n;
            Section &sec = m_sections[n];
            kv >> sec.m_name;
            while ( kv >> what )
                if ( what == "gravity" )
                    kv >> sec.m_gravity;
                else if ( what == "lamp" )
                    kv >> sec.m_lamp >> sec.m_gain;
                else if ( what == "sun" )
                    kv >> sec.m_sun;
        }
        else if ( key == "tightrooms" )
        {
            int on = 0;
            kv >> on;
            m_tight = on != 0;
        }
        else if ( key == "roomrole" )
        {
            RoleRect at;
            kv >> at.m_r0 >> at.m_c0 >> at.m_r1 >> at.m_c1 >> at.m_section >> at.m_role;
            m_roles.push_back( at );
        }
        else if ( key == "bulkhead" )
        {
            Bulkhead b;
            kv >> b.m_row >> b.m_col >> b.m_dir >> b.m_from >> b.m_to;
            m_bulkheads.push_back( b );
        }
        else if ( key == "neutral" )
        {
            std::string name;
            while ( kv >> name ) m_neutral.push_back( name );
        }
        else if ( key == "bare" )
        {
            std::string name;
            while ( kv >> name ) m_bare |= 1ull << (int)themeOf( name );
        }
        else if ( key == "camera" )
            kv >> m_near;   // the camera's distance here, times the player's own (0.85: closer)
        else if ( key == "lampgain" )
        {
            kv >> m_lampGain;
            if ( !( kv >> m_lampReach ) ) m_lampReach = 1.0f;
        }
        else if ( key == "walls" )
            kv >> m_wallHeight;
        else if ( key == "zone" )
        {
            Zone        z;
            std::string theme;
            kv >> z.m_r0 >> z.m_c0 >> z.m_r1 >> z.m_c1 >> theme;
            z.m_theme = themeOf( theme );
            m_zones.push_back( z );
        }
        else if ( key == "sign" )
        {
            int         r = 0, c = 0;
            std::string texture;
            kv >> r >> c >> texture;
            m_signRequests.push_back( { texture, { r, c } } );
        }
        else if ( key == "sky" )
            kv >> m_sky;
        else if ( key == "thrust" )
        {
            int on = 0;
            kv >> on;
            m_thrust = on != 0;
        }
        else if ( key == "next" )
        {
            std::getline( kv, m_next );
            size_t a = m_next.find_first_not_of( " \t" );
            m_next = a == std::string::npos ? "" : m_next.substr( a );
            while ( !m_next.empty() && ( m_next.back() == ' ' || m_next.back() == '\r' ) ) m_next.pop_back();
        }
        else if ( key == "ownsigns" )
            m_ownSigns = true;
        else if ( key == "cover" )
            kv >> m_cover;
        else if ( key == "whiteout" )
            kv >> m_whiteout;
        else if ( key == "endcard" )
            kv >> m_endCard >> m_endMusic >> m_endFlag;
        else if ( key == "epilogue" )
            kv >> m_epilogue;
        else if ( key == "walltex" || key == "floortex" || key == "hallfloor" )
        {
            std::string th, tex;
            kv >> th >> tex;
            ( key == "walltex" ? m_wallTex : key == "floortex" ? m_floorTex : m_hallTex ).push_back( { th, tex } );
        }
        else if ( key == "fixed" )
        {
            Fixed f;
            kv >> f.m_row >> f.m_col >> f.m_yaw >> f.m_name;
            m_fixed.push_back( f );
        }
        else if ( key == "thing" )
        {
            Thing th;
            kv >> th.m_row >> th.m_col >> th.m_name;
            m_things.push_back( th );
        }
        else if ( key == "view" || key == "vista" || key == "waves" || key == "evidence" || key == "shadow" ||
                  key == "crust" || key == "cuts" || key == "pulses" || key == "jetfuel" || key == "reluctant" ||
                  key == "waterfalls" || key == "swarm" || key == "swarmcap" || key == "swarmhives" ||
                  key == "swarmhurt" || key == "clock" || key == "zaps" || key == "crowd" || key == "pressureafter" ||
                  key == "ventlook" || key == "lava" || key == "duel" || key == "squad" || key == "shadow" ||
                  key == "teller" || key == "grade" || key == "rain" || key == "census" || key == "bossname" ||
                  key == "film" || key == "endfilm" || key == "pressuremax" )
        {
            std::string rest;
            std::getline( kv, rest );
            m_keys[key] = trim( rest );
            if ( key == "view" ) m_view = trim( rest );
        }
        else if ( key == "gate" )
            kv >> m_gate;
        else if ( key == "ambience" )
            kv >> m_ambience;
        else if ( key == "music" )
            kv >> m_music;
        else if ( key == "meter" )
        {
            int indoor = 0;
            kv >> m_meter >> m_meterSecs >> indoor;
            m_meterIndoor = indoor != 0;
        }
        else if ( key == "climate" )
            kv >> m_bandHotF >> m_bandColdF;
        else if ( key == "talkmusic" )
            kv >> m_talkMusic;
        else if ( key == "skycolor" )
            kv >> m_skyColor.x >> m_skyColor.y >> m_skyColor.z;
        else if ( key == "wind" )
        {
            float deg = 0.0f;
            kv >> deg >> m_windStrength >> m_gusts;
            m_windDir = { sinf( deg * DEG2RAD ), 0.0f, cosf( deg * DEG2RAD ) };
        }
        else if ( key == "ice" || key == "dark" || key == "plasma" )
        {
            int on = 0;
            kv >> on;
            ( key == "ice" ? m_ice : key == "dark" ? m_dark : m_plasma ) = on != 0;
        }
        else if ( key == "below" )
            kv >> m_below;
        else if ( key == "planet" )
            kv >> m_planetTex >> m_planetGlow;
        else if ( key == "turns" )
            kv >> m_turns;
        else if ( key == "faction" )
            kv >> m_faction;
        else if ( key == "pressure" )
            kv >> m_pressure;
        else if ( key == "machine" )
            kv >> m_machine;
        else if ( key == "menutitle" )
            kv >> m_menuTitle;
        else if ( key == "console" )
            kv >> m_consoleCost;
        else if ( key == "bossvariant" )
            kv >> m_bossVariant;
        else if ( key == "npcafter" )
        {
            std::string id, event;
            kv >> id >> event;
            m_npcAfter[id] = event;
        }
        else if ( key == "bossmusic" )
            kv >> m_bossMusic;
        else if ( key == "route" )
        {
            int r = 0, c = 0;
            while ( kv >> r >> c ) m_route.push_back( { r, c } );
        }
        else if ( key == "peaceful" )
        {
            int on = 0;
            kv >> on;
            m_peaceful = on != 0;
        }
        else if ( key == "view" )
            kv >> m_view;
        else if ( key == "back" )
            kv >> m_back;
        else if ( key == "autotalk" )
        {
            std::getline( kv, m_autotalk );   // one or more, in order
            m_autotalk = trim( m_autotalk );
        }
        else if ( key == "intro" )
            kv >> m_intro;
        else if ( key == "exit" )
        {
            std::string to, flag, again;
            kv >> to >> flag >> again;
            m_exits.push_back( { to, flag } );
            if ( again == "again" ) m_repeat.insert( to );
        }
        else if ( key == "board" )
            kv >> m_boardRow >> m_boardCol >> m_boardWidth;
        else if ( key == "ilka" )
            kv >> m_ilkaRow >> m_ilkaCol;
        else if ( key == "area" )
            kv >> m_area;
        else if ( key == "coriolis" )
            kv >> m_coriolis;
        else if ( key == "space" || key == "vacuum" )
        {
            int on = 0;
            kv >> on;
            ( key == "space" ? m_space : m_vacuum ) = on != 0;
        }
        else if ( key == "flares" )
            kv >> m_flares;
        else if ( key == "star" )
            kv >> m_starAt.x >> m_starAt.y >> m_starAt.z >> m_starAt.w;
        else if ( key == "sundir" )
            kv >> m_sunDir.x >> m_sunDir.y >> m_sunDir.z;
        else if ( key == "suncolor" )
            kv >> m_sunColor.x >> m_sunColor.y >> m_sunColor.z;
        else if ( key == "tug" )
            kv >> m_tugRow >> m_tugCol >> m_tugSide;
        else if ( key == "relay" || key == "mother" )
        {
            int r = 0, c = 0;
            kv >> r >> c;
            ( key == "relay" ? m_relays : m_mothers ).push_back( { r, c } );
        }
        else if ( key == "water" )
        {
            Vector4 w = { 0, 0, 0, 0 };
            kv >> w.x >> w.y >> w.z;
            m_water.push_back( w );
        }
        else if ( key == "outdoor" )
        {
            std::string name;
            while ( kv >> name ) m_outdoorThemes.insert( (int)themeOf( name ) );
        }
        else if ( key == "birds" )
            kv >> m_birds;
        else if ( key == "ilkaway" )
        {
            int r, c;
            while ( kv >> r >> c ) m_ilkaWay.push_back( { r, c } );
        }
        else if ( key == "raise" )
        {
            // A marker's cell raised (the map has room for one character a cell: the marker, not the height).
            Raise up = { 0, 0, 0.0f };
            kv >> up.m_row >> up.m_col >> up.m_height;
            m_raise.push_back( up );
        }
        else if ( key == "native" )
        {
            Native n = { 0, 0, 0 };
            kv >> n.m_row >> n.m_col >> n.m_which;
            m_natives.push_back( n );
        }
        else if ( key == "natives" )
        {
            std::string name;
            while ( kv >> name ) m_nativeNames.push_back( name );
        }
        else if ( key == "elite" )
        {
            int         r = 0, c = 0;
            std::string boss;
            kv >> r >> c >> boss;
            m_elites[r * 1000 + c] = boss == "boss" ? 2 : ( boss == "leader" ? 3 : 1 );
        }
        else if ( key == "lock" || key == "note" )
        {
            int         r = 0, c = 0;
            std::string what;
            kv >> r >> c >> what;
            ( key == "lock" ? m_locks : m_notes )[r * 1000 + c] = what;
        }
    }

    m_rows = (int)map.size();
    m_cols = 0;
    for ( auto &row : map ) m_cols = std::max( m_cols, (int)row.size() );
    m_cells.assign( (size_t)m_rows * m_cols, Cell() );
    for ( int r = 0; r < m_rows; ++r )
        for ( int c = 0; c < m_cols; ++c )
        {
            char  ch = c < (int)map[r].size() ? map[r][c] : '#';
            Cell &cell = m_cells[(size_t)r * m_cols + c];
            if ( ch == '#' ) continue;
            cell.m_kind = CellE::FLOOR;
            if ( ch == '~' )
                cell.m_kind = CellE::VOID;
            else if ( ch == '=' )
                cell.m_kind = CellE::GRATE;
            else if ( ch == '_' )
                cell.m_kind = CellE::GLASS;
            else if ( ch == '+' )
                cell.m_kind = CellE::COUNTER;
            else if ( ch == '/' )
                cell.m_kind = CellE::DOOR;
            else if ( ch == '&' || ch == '!' )
                m_markers.push_back( { ch, r, c, {} } );   // a locker to search, a terminal to read
            else if ( ch == '{' )
                cell.m_kind = CellE::VOID, m_markers.push_back( { ch, r, c, {} } );   // hangs over the abyss
            else if ( ch == '$' || ch == '%' || ch == '^' || ch == '*' || ch == '?' || ch == '@' || ch == ':' ||
                      ch == ';' || ch == '<' || ch == '>' || ch == '|' || ch == ',' || ch == '(' || ch == ')' ||
                      ch == '[' || ch == ']' || ch == '{' || ch == '}' || ch == '"' || ch == '\'' || ch == '`' ||
                      ch == '-' || ch == '0' )
                m_markers.push_back( { ch, r, c, {} } );   // the later enemies and things (see Game::load)
            else if ( ch == 'F' )
                cell.m_kind = CellE::FIN, cell.m_height = FinHeight;
            else if ( ch >= '1' && ch <= '9' )
                cell.m_height = ( ch - '0' ) * 0.5f;
            else if ( ch >= 'a' && ch <= 'z' )
                cell.m_trigger = ch;
            else if ( ch >= 'A' && ch <= 'Z' )
                m_markers.push_back( { ch, r, c, {} } );
        }
    for ( const Raise &up : m_raise )
        if ( up.m_row >= 0 && up.m_col >= 0 && up.m_row < m_rows && up.m_col < m_cols )
            m_cells[(size_t)up.m_row * m_cols + up.m_col].m_height = up.m_height;
    for ( Marker &m : m_markers ) m.m_pos = centre( m.m_row, m.m_col );
    for ( Thing &t : m_things ) t.m_pos = centre( t.m_row, t.m_col );
    // The twilight band as shares of the map's width (a generated map's width is known only now).
    if ( m_bandHotF > 0.0f ) m_bandHot = (int)( m_bandHotF * m_cols ), m_bandCold = (int)( m_bandColdF * m_cols );
    // An ice moon: the open floors are clear ice over the ocean (raised floors stay snow, the huts stay floors).
    // A moon being peeled: its open ground is a crust of slabs over glowing rock (they break like the ice).
    bool crust = m_keys.count( "crust" ) > 0;
    if ( crust ) m_ice = true, m_below = "magma";
    if ( m_ice )
        for ( int r = 0; r < m_rows; ++r )
            for ( int c = 0; c < m_cols; ++c )
            {
                Cell &k = m_cells[(size_t)r * m_cols + c];
                if ( k.m_kind == CellE::FLOOR && k.m_height == 0.0f &&
                     ( theme( r, c ) == ThemeE::ICE || ( crust && theme( r, c ) == ThemeE::MOON ) ) )
                    k.m_kind = CellE::GLASS;
            }
    return m_rows > 0;
}

float Level::num( const std::string &key, float def ) const
{
    return num( key, 0, def );
}

float Level::num( const std::string &key, int i, float def ) const
{
    auto it = m_keys.find( key );
    if ( it == m_keys.end() ) return def;
    std::stringstream ss( it->second );
    float             v = def;
    for ( int k = 0; k <= i; ++k )
        if ( !( ss >> v ) ) return def;
    return v;
}

std::string Level::word( const std::string &key ) const
{
    auto it = m_keys.find( key );
    return it == m_keys.end() ? "" : it->second;
}

const Cell &Level::cell( int r, int c ) const
{
    static const Cell rock;
    if ( r < 0 || c < 0 || r >= m_rows || c >= m_cols ) return rock;
    return m_cells[(size_t)r * m_cols + c];
}

void Level::setGlass( int r, int c )
{
    if ( r < 0 || c < 0 || r >= m_rows || c >= m_cols ) return;
    Cell &k = m_cells[(size_t)r * m_cols + c];
    k.m_kind = CellE::GLASS;
    k.m_height = 0.0f;
}

void Level::setVoid( int r, int c )
{
    if ( r < 0 || c < 0 || r >= m_rows || c >= m_cols ) return;
    Cell &k = m_cells[(size_t)r * m_cols + c];
    k.m_kind = CellE::VOID;
    k.m_height = 0.0f;
    k.m_trigger = 0;
}

void Level::openDoor( int r, int c )
{
    if ( r < 0 || c < 0 || r >= m_rows || c >= m_cols ) return;
    m_cells[(size_t)r * m_cols + c].m_open = true;
}

bool Level::natural( int r, int c ) const
{
    if ( cell( r, c ).m_kind != CellE::ROCK || Looks[(int)theme( r, c )].m_walls != 0 ) return false;
    ThemeE t = theme( r, c );
    return t == ThemeE::DUSK || t == ThemeE::SNOW || t == ThemeE::ICE || t == ThemeE::MOON || t == ThemeE::SHAFT;
}

bool Level::outdoor( int r, int c ) const
{
    return m_outdoorThemes.count( (int)theme( r, c ) ) > 0;
}

ThemeE Level::theme( int r, int c ) const
{
    for ( const Zone &z : m_zones )
        if ( r >= z.m_r0 && r <= z.m_r1 && c >= z.m_c0 && c <= z.m_c1 ) return z.m_theme;
    return ThemeE::SERVICE;
}

void Level::cellOf( Vector3 p, int &r, int &c ) const
{
    c = (int)floorf( p.x / CellSize );
    r = (int)floorf( p.z / CellSize );
}

Vector3 Level::centre( int r, int c ) const
{
    const Cell &k = cell( r, c );
    float       y = k.m_kind == CellE::FIN ? FinHeight : ( k.m_kind == CellE::VOID ? 0.0f : k.m_height );
    return { ( c + 0.5f ) * CellSize, y, ( r + 0.5f ) * CellSize };
}

float Level::floorAt( float x, float z ) const
{
    const Cell &k = cell( (int)floorf( z / CellSize ), (int)floorf( x / CellSize ) );
    switch ( k.m_kind )
    {
    case CellE::ROCK: return 1000.0f;
    case CellE::DOOR: return k.m_open ? 0.0f : 1000.0f;
    case CellE::VOID: return -1000.0f;
    case CellE::FIN: return FinHeight;
    case CellE::COUNTER: return CounterHeight;
    default: return k.m_height;
    }
}

const TalkNode *Level::talk( const std::string &id ) const
{
    for ( const TalkNode &n : m_talk )
        if ( n.m_id == id ) return &n;
    return nullptr;
}

bool Level::walkable( int r, int c ) const
{
    const Cell &k = cell( r, c );
    return k.m_kind == CellE::FLOOR || k.m_kind == CellE::GRATE || k.m_kind == CellE::FIN || k.m_kind == CellE::GLASS ||
           ( k.m_kind == CellE::DOOR && k.m_open );
}

bool Level::collide( Vector3 &pos, float radius, float step ) const
{
    bool touched = false;
    for ( int pass = 0; pass < 2; ++pass )
    {
        int r0, c0;
        cellOf( pos, r0, c0 );
        for ( int dr = -1; dr <= 1; ++dr )
            for ( int dc = -1; dc <= 1; ++dc )
            {
                int         r = r0 + dr;
                int         c = c0 + dc;
                const Cell &k = cell( r, c );
                bool        shut = k.m_kind == CellE::DOOR && !k.m_open;
                float       top = k.m_kind == CellE::ROCK || shut ? 1e9f
                                  : k.m_kind == CellE::VOID       ? -1e9f
                                  : k.m_kind == CellE::FIN        ? FinHeight
                                  : k.m_kind == CellE::COUNTER    ? CounterHeight
                                                                  : k.m_height;
                if ( top <= pos.y + step ) continue;
                float x0 = c * CellSize;
                float z0 = r * CellSize;
                float cx = Clamp( pos.x, x0, x0 + CellSize );
                float cz = Clamp( pos.z, z0, z0 + CellSize );
                float dx = pos.x - cx;
                float dz = pos.z - cz;
                float d2 = dx * dx + dz * dz;
                if ( d2 >= radius * radius ) continue;
                if ( d2 > 1e-8f )
                {
                    float d = sqrtf( d2 );
                    pos.x = cx + dx / d * radius;
                    pos.z = cz + dz / d * radius;
                }
                else
                {
                    // Inside the cell: out along the shortest way.
                    float left = pos.x - x0, right = x0 + CellSize - pos.x;
                    float up = pos.z - z0, down = z0 + CellSize - pos.z;
                    float m = std::min( std::min( left, right ), std::min( up, down ) );
                    if ( m == left )
                        pos.x = x0 - radius;
                    else if ( m == right )
                        pos.x = x0 + CellSize + radius;
                    else if ( m == up )
                        pos.z = z0 - radius;
                    else
                        pos.z = z0 + CellSize + radius;
                }
                touched = true;
            }
    }
    // Crates, barrels, scrap; never into a wall: one shoved between a crate and a wall (a wandering component does that)
    // would be caught there for good, so the crate gives and one squeezes past it.
    auto inWall = [&]( float x, float z )
    {
        int r0, c0;
        cellOf( { x, pos.y, z }, r0, c0 );
        for ( int r = r0 - 1; r <= r0 + 1; ++r )
            for ( int c = c0 - 1; c <= c0 + 1; ++c )
            {
                const Cell &k = cell( r, c );
                bool        shut = k.m_kind == CellE::DOOR && !k.m_open;
                float       top = k.m_kind == CellE::ROCK || shut ? 1e9f
                                  : k.m_kind == CellE::VOID       ? -1e9f
                                  : k.m_kind == CellE::FIN        ? FinHeight
                                  : k.m_kind == CellE::COUNTER    ? CounterHeight
                                                                  : k.m_height;
                if ( top <= pos.y + step ) continue;
                float dx = x - Clamp( x, c * CellSize, ( c + 1 ) * CellSize );
                float dz = z - Clamp( z, r * CellSize, ( r + 1 ) * CellSize );
                if ( dx * dx + dz * dz < radius * radius - 1e-4f ) return true;
            }
        return false;
    };
    for ( const Prop &p : m_props )
    {
        if ( pos.y > p.m_pos.y + 1.4f ) continue;
        float dx = pos.x - p.m_pos.x, dz = pos.z - p.m_pos.z;
        float d = sqrtf( dx * dx + dz * dz );
        float min = radius + p.m_radius;
        if ( d < min && d > 1e-4f )
        {
            float x = p.m_pos.x + dx / d * min, z = p.m_pos.z + dz / d * min;
            if ( inWall( x, z ) ) continue;
            pos.x = x, pos.z = z;
            touched = true;
        }
    }
    return touched;
}

bool Level::sightBlocked( Vector3 from, Vector3 to ) const
{
    if ( m_sight.empty() ) return false;
    Vector3 d = Vector3Subtract( to, from );
    int     steps = std::max( 1, (int)( Vector3Length( d ) / 0.2f ) );
    for ( int i = 1; i < steps; ++i )
    {
        Vector3 p = Vector3Add( from, Vector3Scale( d, (float)i / steps ) );
        int     r, c;
        cellOf( p, r, c );
        if ( r < 0 || c < 0 || r >= m_rows || c >= m_cols ) continue;
        Vector3 s = m_sight[(size_t)r * m_cols + c];
        if ( p.y < s.x || ( p.y > s.y && p.y < s.z ) ) return true;
    }
    return false;
}

void Level::stand( Vector3 centre, Vector3 radii, float top )
{
    int r0, c0, r1, c1;
    cellOf( { centre.x - radii.x * 0.7f, 0.0f, centre.z - radii.z * 0.7f }, r0, c0 );
    cellOf( { centre.x + radii.x * 0.7f, 0.0f, centre.z + radii.z * 0.7f }, r1, c1 );
    for ( int r = std::max( 0, r0 ); r <= std::min( m_rows - 1, r1 ); ++r )
        for ( int c = std::max( 0, c0 ); c <= std::min( m_cols - 1, c1 ); ++c )
            m_sight[(size_t)r * m_cols + c].x = std::max( m_sight[(size_t)r * m_cols + c].x, top );
}

void Level::hang( Vector3 centre, Vector3 radii, float low, float high )
{
    int r0, c0, r1, c1;
    cellOf( { centre.x - radii.x * 0.7f, 0.0f, centre.z - radii.z * 0.7f }, r0, c0 );
    cellOf( { centre.x + radii.x * 0.7f, 0.0f, centre.z + radii.z * 0.7f }, r1, c1 );
    for ( int r = std::max( 0, r0 ); r <= std::min( m_rows - 1, r1 ); ++r )
        for ( int c = std::max( 0, c0 ); c <= std::min( m_cols - 1, c1 ); ++c )
        {
            Vector3 &s = m_sight[(size_t)r * m_cols + c];
            s.y = std::min( s.y, low );
            s.z = std::max( s.z, high );
        }
}

bool Level::raycast( Vector3 from, Vector3 to, Vector3 &hit, Vector3 &normal ) const
{
    Vector3 d = Vector3Subtract( to, from );
    float   len = Vector3Length( d );
    int     steps = std::max( 1, (int)( len / 0.08f ) );
    Vector3 prev = from;
    int     pr, pc;
    cellOf( from, pr, pc );
    for ( int i = 1; i <= steps; ++i )
    {
        Vector3 p = Vector3Add( from, Vector3Scale( d, (float)i / steps ) );
        int     r, c;
        cellOf( p, r, c );
        const Cell &k = cell( r, c );
        bool        shut = k.m_kind == CellE::DOOR && !k.m_open;
        float       top = k.m_kind == CellE::ROCK || shut                        ? 1e9f
                          : k.m_kind == CellE::VOID                              ? -PitDepth
                          : k.m_kind == CellE::FIN                               ? FinHeight
                          : k.m_kind == CellE::GRATE || k.m_kind == CellE::GLASS ? 0.0f
                          : k.m_kind == CellE::COUNTER                           ? CounterHeight
                                                                                 : k.m_height;
        if ( p.y < top )
        {
            hit = prev;
            if ( prev.y >= top && k.m_kind != CellE::ROCK && !shut )
                normal = { 0.0f, 1.0f, 0.0f };
            else if ( c != pc )
                normal = { c > pc ? -1.0f : 1.0f, 0.0f, 0.0f };
            else if ( r != pr )
                normal = { 0.0f, 0.0f, r > pr ? -1.0f : 1.0f };
            else
                normal = Vector3Normalize( Vector3Negate( d ) );
            return true;
        }
        prev = p;
        pr = r;
        pc = c;
    }
    hit = to;
    normal = { 0.0f, 1.0f, 0.0f };
    return false;
}

void Level::planShapes()
{
    size_t cells = (size_t)m_rows * m_cols;
    m_cut.assign( cells, 0 );
    m_fill.assign( cells, 0 );
    m_niche.assign( cells, -1 );
    m_gallery.assign( cells, 0 );
    auto kind = [&]( int r, int c ) { return cell( r, c ).m_kind; };
    auto at = [&]( int r, int c ) { return (size_t)r * m_cols + c; };
    // Rock and bulkheads take shapes; stacked containers and house fronts stay square.
    // Raw rock (outside, in a shaft): every corner cut or filled, half a cell deep, so that the steps of the grid
    // run together into slopes.
    auto raw = [&]( int r, int c ) { return natural( r, c ); };
    auto shaped = [&]( int r, int c )
    {
        int walls = Looks[(int)theme( r, c )].m_walls;
        return walls == 0 || walls == 2;
    };
    for ( int r = 1; r + 1 < m_rows; ++r )
        for ( int c = 1; c + 1 < m_cols; ++c )
            for ( int k = 0; k < 4; ++k )
            {
                // An outer corner of a wall (floor on both sides of it and beyond it): most are cut off. An inner
                // corner of a room (walls on both sides and beyond): more than half are filled.
                CellE side1 = kind( r + CR[k], c ), side2 = kind( r, c + CC[k] ), beyond = kind( r + CR[k], c + CC[k] );
                // (A window in the floor, a moon's crust over its glow, counts as floor.)
                auto flat = []( CellE e ) { return e == CellE::FLOOR || e == CellE::GLASS; };
                // (A garden's hedges round off their own ends and corners.)
                if ( kind( r, c ) == CellE::ROCK && shaped( r, c ) && !garden( r, c ) && flat( side1 ) &&
                     flat( side2 ) && flat( beyond ) && ( raw( r, c ) || hash01( r, c, 300 + k ) < 0.75f ) )
                    m_cut[at( r, c )] |= (unsigned char)( 1 << k );
                if ( flat( kind( r, c ) ) && shaped( r, c ) && side1 == CellE::ROCK && side2 == CellE::ROCK &&
                     beyond == CellE::ROCK && shaped( r + CR[k], c ) && shaped( r, c + CC[k] ) &&
                     !garden( r + CR[k], c ) && !garden( r, c + CC[k] ) && !garden( r + CR[k], c + CC[k] ) &&
                     ( raw( r + CR[k], c + CC[k] ) || hash01( r, c, 310 + k ) < 0.6f ) )
                    m_fill[at( r, c )] |= (unsigned char)( 1 << k );
            }
    // Niches: now and then a cell of a straight wall stands back (never two side by side, never by a cut corner).
    for ( int r = 1; r + 1 < m_rows; ++r )
        for ( int c = 1; c + 1 < m_cols; ++c )
        {
            if ( kind( r, c ) != CellE::ROCK || !shaped( r, c ) || m_cut[at( r, c )] || garden( r, c ) ) continue;
            int side = -1, opens = 0;
            for ( int d = 0; d < 4; ++d )
                if ( kind( r + DR[d], c + DC[d] ) != CellE::ROCK ) ++opens, side = d;
            if ( opens != 1 || kind( r + DR[side], c + DC[side] ) != CellE::FLOOR ) continue;
            bool straight = true;
            for ( int s : { -1, 1 } )
            {
                int ar = r + s * DC[side], ac = c + s * DR[side];   // along the wall
                if ( ar < 0 || ac < 0 || ar >= m_rows || ac >= m_cols || kind( ar, ac ) != CellE::ROCK ||
                     kind( ar + DR[side], ac + DC[side] ) != CellE::FLOOR || m_cut[at( ar, ac )] ||
                     m_niche[at( ar, ac )] >= 0 )
                    straight = false;
            }
            if ( straight && hash01( r, c, 320 ) < 0.14f ) m_niche[at( r, c )] = (signed char)side;
        }
    // Galleries along the straight walls of the halls (four cells of floor in front of them), where the walls are
    // high enough to walk beneath one: in works, clean halls and the cold, six at most.
    if ( m_wallHeight < 4.2f ) return;
    int built = 0;
    for ( int d = 0; d < 4; ++d )
    {
        auto good = [&]( int r, int c )
        {
            int group = dressGroup( theme( r, c ) );
            if ( kind( r, c ) != CellE::FLOOR || cell( r, c ).m_height != 0.0f || !shaped( r, c ) ||
                 ( group != 0 && group != 2 && group != 3 ) )
                return false;
            int wr = r + DR[d], wc = c + DC[d], e = ( d + 2 ) % 4;
            if ( kind( wr, wc ) != CellE::ROCK || wr < 0 || wc < 0 || wr >= m_rows || wc >= m_cols ||
                 m_niche[at( wr, wc )] >= 0 || ( m_cut[at( wr, wc )] & ( ( 1 << e ) | ( 1 << ( ( e + 1 ) % 4 ) ) ) ) )
                return false;
            for ( int k = 1; k <= 4; ++k )
                if ( kind( r - k * DR[d], c - k * DC[d] ) != CellE::FLOOR ) return false;
            return true;
        };
        // Runs along the wall: along the rows for north and south walls, the columns for east and west ones.
        int  lines = DR[d] != 0 ? m_rows : m_cols, length = DR[d] != 0 ? m_cols : m_rows;
        auto rc = [&]( int i, int j )
        { return DR[d] != 0 ? std::pair<int, int>{ i, j } : std::pair<int, int>{ j, i }; };
        for ( int i = 0; i < lines; ++i )
            for ( int j = 0; j < length; )
            {
                int run = 0;
                while ( j + run < length && good( rc( i, j + run ).first, rc( i, j + run ).second ) ) ++run;
                auto [r0, c0] = rc( i, j );
                if ( run >= 4 && built < 6 && hash01( r0, c0, 330 + d ) < 0.5f )
                {
                    for ( int k = 0; k < std::min( run, 10 ); ++k )
                        m_gallery[at( rc( i, j + k ).first, rc( i, j + k ).second )] |= (unsigned char)( 1 << d );
                    ++built;
                }
                j += std::max( run, 1 );
            }
    }
}

void Level::build( const LevelSurfaces &s, std::vector<Drawable> &out )
{
    m_extras.clear();
    MeshBuilder rock, floor, grate, metal, hazard, rust, foil, fins, crate, box, hull, cloth, drape, ground, plate;
    MeshBuilder sunk;   // the floors' sunken channels (LevelInterior.cpp), darkened by hand
    // A theme with walls or floors of its own builds them apart (key: surface * 2, + 1 for walls).
    std::map<int, MeshBuilder> themed;
    MeshBuilder *const allRock = &rock, *const allHull = &hull, *const allFloor = &floor, *const allGround = &ground,
                       *const allPlate = &plate;
    using Glow = GlowBox;
    std::vector<Glow> glows;
    MeshBuilder       enamel;
    DressKit          kit{ metal, rust, crate, box, cloth, hazard, grate, rock, hull, enamel, drape, glows };
    m_faces.clear();
    // The blocks one takes cover behind, whole, where the place has its own (LevelCover.cpp).
    std::vector<char> covered( (size_t)m_rows * m_cols, 0 );
    for ( int r = 0; r < m_rows; ++r )
        for ( int c = 0; c < m_cols; ++c )
        {
            auto free = [&]( int y, int x )
            { return y < m_rows && x < m_cols && cell( y, x ).m_kind == CellE::FIN && !covered[(size_t)y * m_cols + x]; };
            if ( !free( r, c ) ) continue;
            int r1 = r, c1 = c;
            while ( c1 - c < 3 && free( r, c1 + 1 ) ) ++c1;
            auto row = [&]( int y )
            {
                for ( int x = c; x <= c1; ++x )
                    if ( !free( y, x ) ) return false;
                return true;
            };
            while ( r1 - r < 3 && row( r1 + 1 ) ) ++r1;
            if ( !cover( r, c, r1, c1, kit ) ) continue;
            for ( int y = r; y <= r1; ++y )
                for ( int x = c; x <= c1; ++x ) covered[(size_t)y * m_cols + x] = 1;
        }
    // A wall's or a floor's variants as a patchwork: floors in ragged patches of a few cells, walls in short runs; the
    // plain one is laid most.
    auto variant = [&]( int surface, int r, int c, bool wall ) -> int
    {
        auto v = s.m_variants.find( surface );
        if ( v == s.m_variants.end() || v->second.empty() ) return surface;
        int n = (int)v->second.size(), k = patchPick( r, c, wall, n );
        return k < n ? v->second[k] : surface;
    };
    // ... laid in one draw with its variants (Surface::m_layerMode 2; which a triangle takes, its cell decides at the
    // build's end, as above): one draw a tile for a wall or a floor instead of three. The gardens' keep theirs apart.
    auto pick = [&]( int surface, int r, int c, bool wall ) -> int
    {
        auto p = s.m_patch.find( surface );
        return p != s.m_patch.end() ? p->second : variant( surface, r, c, wall );
    };
    // Out in the open the ground and the rock are of one surface each with its variants blended in by the shader (no
    // patches with hard edges, no tiles repeating).
    auto splatOf = [&]( int base, bool wall ) -> MeshBuilder *
    {
        // The ground with its trodden ways and its scree where the place has them (its UVs set at the end).
        auto shaped = wall ? s.m_shaped.end() : s.m_shaped.find( base );
        if ( shaped != s.m_shaped.end() ) return &themed[shaped->second * 2];
        auto it = s.m_splat.find( base );
        return it == s.m_splat.end() ? nullptr : &themed[it->second * 2 + ( wall ? 1 : 0 )];
    };
    // The gardens (LevelGarden.cpp): where the park keeps its hedges and its lawn, and the garden's surfaces are there.
    // (Their lawn has its own shade at the foot of what stands: no occlusion baked over it; parkKeys.)
    std::set<int> parkKeys;
    MeshBuilder   foliage, bark, gravel, canopy, cards, blades, boulders, needles, deepCards, lush;
    int           parkWall = s.m_themeWall[(int)ThemeE::PARK] - 1, parkFloor = s.m_themeFloor[(int)ThemeE::PARK] - 1;
    GardenKit     gardens{ foliage,
                           bark,
                           gravel,
                           boulders,
                           canopy,
                           cards,
                           blades,
                           needles,
                           deepCards,
                           lush,
                           [&]( int r, int c, bool wall ) -> MeshBuilder     &
                       {
                           int base = wall ? parkWall : parkFloor;
                           if ( base < 0 ) return wall ? *allRock : *allGround;
                           // The lawn out in the open (beyond the level's edge as at it) of one blended surface.
                           auto splat = s.m_splat.find( base );
                           int  key = !wall && splat != s.m_splat.end() &&
                                              outdoor( std::clamp( r, 0, m_rows - 1 ), std::clamp( c, 0, m_cols - 1 ) )
                                          ? splat->second * 2
                                          : variant( base, r, c, wall ) * 2 + ( wall ? 1 : 0 );
                           parkKeys.insert( key );
                           return themed[key];
                       },
                       glows };
    bool withGardens = s.m_foliage >= 0 && s.m_bark >= 0 && s.m_gravel >= 0 && s.m_cards >= 0 && s.m_blades >= 0 &&
                       s.m_boulder >= 0 && parkWall >= 0 && parkFloor >= 0;
    m_gardenKit = withGardens ? &gardens : nullptr;
    std::vector<std::pair<int, int>> meadows;   // the gardens' lawn cells: their tops last, when all stands
    m_sight.assign( (size_t)m_rows * m_cols, { 0.0f, 1e9f, -1e9f } );
    m_occTop.clear();
    m_occProps.clear();
    // The ways along the route (the gardens' paths, the trodden ground out in the open; LevelFloors.cpp).
    if ( withGardens || !s.m_shaped.empty() )
        planWays();
    else
        m_way.clear();
    planGarden( withGardens );
    planShapes();
    planRelief();
    planPits();
    planRooms();
    m_coneSpecs.clear();

    // The rock out in the open (LevelRelief.cpp): of its place's rock (the nearest open cell's), its faces in that
    // rock's colour, its tops darker as the walls' lids are.
    auto slopeRock = [&]( int r, int c, Color &face, Color &top ) -> MeshBuilder &
    {
        ThemeE t = rockTheme( r, c );
        int    own = s.m_themeWall[(int)t];
        face = own ? WHITE : Looks[(int)t].m_rock;
        top = t < ThemeE::PARK ? Color{ 70, 66, 64, 255 }
                               : Color{ (unsigned char)( face.r * 0.3f ), (unsigned char)( face.g * 0.3f ),
                                        (unsigned char)( face.b * 0.3f ), 255 };
        int base = own ? own - 1 : s.m_rock;
        if ( MeshBuilder *b = splatOf( base, true ) ) return *b;
        return themed[pick( base, r, c, true ) * 2 + 1];
    };
    // The natural ground of an open cell, as the floors below lay it.
    auto groundFor = [&]( int r, int c ) -> MeshBuilder &
    {
        int own = s.m_themeFloor[(int)theme( r, c )], base = own ? own - 1 : s.m_rock;
        if ( MeshBuilder *b = outdoor( r, c ) ? splatOf( base, false ) : nullptr ) return *b;
        int v = pick( base, r, c, false );
        return own || v != s.m_rock ? themed[v * 2] : *allGround;
    };
    // A floor cell's own floor (+ 1; 0 the common one): its kind of room's in its place (LevelFloors.cpp), else its
    // place's.
    auto ownFloorOf = [&]( int r, int c ) -> int
    {
        int t = (int)theme( r, c ), kind = roomKind( r, c );
        if ( kind != ROOM_NONE && s.m_kindFloor[t][kind - 1] ) return s.m_kindFloor[t][kind - 1];
        return s.m_themeFloor[t];
    };
    auto naturalFloor = []( ThemeE th )
    {
        return th == ThemeE::DUSK || th == ThemeE::SNOW || th == ThemeE::ICE || th == ThemeE::ALIEN ||
               th == ThemeE::PARK || th == ThemeE::ARENA || th == ThemeE::MOON || th == ThemeE::HALL;
    };
    auto platedFloor = []( ThemeE th )
    {
        return th == ThemeE::DECK || th == ThemeE::STATION || th == ThemeE::YARD || th == ThemeE::CONTAINER ||
               th == ThemeE::FURNACE || th == ThemeE::PRISON;
    };
    // The floor of an open cell as the cells below lay it (its builder, its colour): for the corners cut off a wall
    // beside it. A hall's band goes round a wall's corner (LevelFloors.cpp): so does its cut corner.
    auto floorOf = [&]( int r, int c, int corner, Color &colour ) -> MeshBuilder &
    {
        ThemeE th = theme( r, c );
        int    own = ownFloorOf( r, c ), t = (int)th;
        colour = own ? WHITE : Looks[t].m_floor;
        if ( corner >= 0 && s.m_border[t] && ( bandSides( r, c ) & ( 1u << ( 4 + corner ) ) ) )
        {
            colour = WHITE;
            return themed[pick( s.m_border[t] - 1, r, c, false ) * 2];
        }
        if ( naturalFloor( th ) )
        {
            if ( MeshBuilder *b = outdoor( r, c ) ? splatOf( own ? own - 1 : s.m_rock, false ) : nullptr ) return *b;
            int g = pick( own ? own - 1 : s.m_rock, r, c, false );
            return own || g != s.m_rock ? themed[g * 2] : *allGround;
        }
        int base = own ? own - 1 : platedFloor( th ) ? s.m_hull : s.m_floor;
        int v = pick( base, r, c, false );
        if ( own || v != base ) return themed[v * 2];
        return platedFloor( th ) ? *allPlate : *allFloor;
    };
    // At the foot of sloped rock (direction d from an open cell): stones; where an upright wall of an outdoor place had
    // its floodlight (wallKit), one on a post in front of the rock, lighting the same.
    auto slopeFoot = [&]( int r, int c, int d )
    {
        Color        face, top;
        MeshBuilder &rocks = slopeRock( r + DR[d], c + DC[d], face, top );
        rubble( r, c, d, rocks, face );
        rockFoot( r, c, d, rocks, face );
        // Scree over the ground's edge in front of it (the ground's own surface: its shapes make it scree there).
        // (On a moon's crust too: its slabs' tops lie at the ground's height, the apron's shoulder over them; phase
        // F2 left the crust out, and Brannt's rock stood on the slabs' straight edges.)
        const CellE kind = cell( r, c ).m_kind;
        if ( naturalFloor( theme( r, c ) ) && outdoor( r, c ) &&
             ( kind == CellE::FLOOR || ( kind == CellE::GLASS && m_keys.count( "crust" ) ) ) )
            screeApron( r, c, d, groundFor( r, c ) );
        if ( dressGroup( theme( r, c ) ) != 4 || hash01( r, c * 4 + d, 303 ) >= 0.08f ) return;
        Vector3 n = { (float)-DC[d], 0.0f, (float)-DR[d] };
        float   base = cell( r, c ).m_kind == CellE::FLOOR ? cell( r, c ).m_height : 0.0f;
        float   y = base + fminf( 3.2f, m_wallHeight - 0.3f );
        Vector3 post =
            Vector3Add( { ( c + 0.5f + DC[d] * 0.5f ) * CellSize, base, ( r + 0.5f + DR[d] * 0.5f ) * CellSize },
                        Vector3Scale( n, 0.22f ) );
        metal.m_color = { 62, 66, 72, 255 };
        metal.box( place( { post.x, ( base + y ) * 0.5f, post.z } ), { 0.04f, ( y - base ) * 0.5f, 0.04f } );
        metal.box( place( { post.x, y, post.z }, { 0.0f, atan2f( n.x, n.z ), 0.0f } ), { 0.16f, 0.1f, 0.12f } );
        metal.m_color = WHITE;
        Vector3 lamp = Vector3Add( post, Vector3Scale( n, 0.13f ) );
        glows.push_back(
            { { lamp.x, y - 0.05f, lamp.z },
              { fabsf( n.z ) * 0.13f + fabsf( n.x ) * 0.01f, 0.07f, fabsf( n.x ) * 0.13f + fabsf( n.z ) * 0.01f },
              { 7.0f, 6.5f, 5.0f, 0.0f } } );
        m_lights.push_back( { Vector3Add( { post.x, y - 0.2f, post.z }, Vector3Scale( n, 0.58f ) ),
                              { 3.5f, 3.3f, 2.8f },
                              6.0f,
                              0.0f } );
    };

    auto isVoid = [&]( int r, int c ) { return cell( r, c ).m_kind == CellE::VOID; };
    auto open = [&]( int r, int c ) { return cell( r, c ).m_kind != CellE::ROCK; };
    auto nearVoid = [&]( int r, int c )
    {
        for ( int dr = -1; dr <= 1; ++dr )
            for ( int dc = -1; dc <= 1; ++dc )
                if ( isVoid( r + dr, c + dc ) ) return true;
        return false;
    };
    // Props keep away from markers (spawns, capsules, doors, the swarms) and from shafts.
    auto nearMarker = [&]( int r, int c )
    {
        for ( const Marker &m : m_markers )
            if ( m.m_kind != 'R' && m.m_kind != 'A' && abs( m.m_row - r ) <= 1 && abs( m.m_col - c ) <= 1 ) return true;
        for ( const Npc &n : m_npcs )
            if ( abs( n.m_row - r ) <= 1 && abs( n.m_col - c ) <= 1 ) return true;
        return false;
    };
    // A thin rod from a to e (cables, poles, washing lines).
    auto rod = [&]( MeshBuilder &b, Vector3 a, Vector3 e, float half )
    {
        Vector3 z = Vector3Subtract( e, a );
        float   len = Vector3Length( z );
        if ( len < 1e-4f ) return;
        z = Vector3Scale( z, 1.0f / len );
        Vector3 x = fabsf( z.y ) > 0.99f ? Vector3{ 1.0f, 0.0f, 0.0f }
                                         : Vector3Normalize( Vector3CrossProduct( { 0.0f, 1.0f, 0.0f }, z ) );
        b.box( frame( x, Vector3CrossProduct( z, x ), z, Vector3Lerp( a, e, 0.5f ) ), { half, half, len * 0.5f } );
    };
    // A house front on a wall face (`face` its middle on the floor, `n` out of the wall, `yaw` turns a box's x along
    // it): a window above, most of them lit; at street level a door with a lamp, a shutter or bare wall; a striped
    // awning over some; an air box; a cable under the eaves.
    auto front = [&]( int r, int c, int d, Vector3 face, Vector3 n, float yaw, float base )
    {
        unsigned h = hashCell( r, c, 120 + d );
        bool     alongX = fabsf( n.z ) > 0.5f;
        Vector3  along = { alongX ? 1.0f : 0.0f, 0.0f, alongX ? 0.0f : 1.0f };
        auto     flat = [&]( float u, float v ) { return Vector3{ alongX ? u : 0.012f, v, alongX ? 0.012f : u }; };
        Vector3  out = Vector3Add( face, Vector3Scale( n, 0.04f ) );
        // Under a low wall the house has one storey: its window beside the door, not above it.
        float   hi = m_wallHeight - base;
        bool    window = h % 5 != 0, low = hi < 3.9f;
        Vector3 door = low && window ? Vector3Subtract( out, Vector3Scale( along, 0.45f ) ) : out;
        if ( window )
        {
            const Vector4 lit[4] = { { 1.5f, 0.95f, 0.4f, 0.0f },
                                     { 1.2f, 0.9f, 0.55f, 0.0f },
                                     { 0.4f, 0.7f, 1.1f, 0.0f },
                                     { 0.03f, 0.03f, 0.035f, 0.0f } };
            float         y = base + ( low ? 1.55f : 3.0f ), w = low ? 0.26f : 0.5f, t = low ? 0.32f : 0.38f;
            Vector3       at = low ? Vector3Add( out, Vector3Scale( along, 0.52f ) ) : out;
            metal.m_color = { 70, 66, 62, 255 };
            metal.box( place( { at.x, y, at.z }, { 0.0f, yaw, 0.0f } ), { w + 0.1f, t + 0.1f, 0.05f } );
            metal.m_color = WHITE;
            Vector3 pane = Vector3Add( at, Vector3Scale( n, 0.04f ) );
            glows.push_back( { { pane.x, y, pane.z }, flat( w, t ), lit[( h >> 4 ) % 4], true } );
            Vector3 bar = Vector3Add( pane, Vector3Scale( n, 0.02f ) );
            metal.box( place( { bar.x, y, bar.z }, { 0.0f, yaw, 0.0f } ), { w, 0.02f, 0.015f } );
            metal.box( place( { bar.x, y, bar.z }, { 0.0f, yaw, 0.0f } ), { 0.02f, t, 0.015f } );
        }
        int kind = ( h >> 8 ) % 4;
        if ( kind >= 2 && cell( r, c ).m_kind == CellE::FLOOR ) m_faces.push_back( { r, c, d, 0.06f, base } );
        if ( kind == 0 )
        {
            crate.m_color = { 60, 48, 40, 255 };
            crate.box( place( { door.x, base + 1.05f, door.z }, { 0.0f, yaw, 0.0f } ), { 0.45f, 1.05f, 0.05f } );
            crate.m_color = WHITE;
            Vector3 step = Vector3Add( door, Vector3Scale( n, 0.18f ) );
            metal.box( place( { step.x, base + 0.05f, step.z }, { 0.0f, yaw, 0.0f } ), { 0.55f, 0.05f, 0.2f } );
            Vector3 lamp = Vector3Add( door, Vector3Scale( n, 0.12f ) );
            metal.box( place( { lamp.x, base + 2.35f, lamp.z }, { 0.0f, yaw, 0.0f } ), { 0.12f, 0.06f, 0.1f } );
            glows.push_back(
                { { lamp.x, base + 2.28f, lamp.z }, { 0.08f, 0.012f, 0.08f }, { 7.0f, 4.2f, 1.6f, 0.0f }, true } );
            if ( ( h >> 12 ) % 2 )
                m_lights.push_back( { Vector3Add( { lamp.x, base + 2.1f, lamp.z }, Vector3Scale( n, 0.5f ) ),
                                      { 6.0f, 3.8f, 1.6f },
                                      4.0f,
                                      0.0f } );
        }
        else if ( kind == 1 )
        {
            rust.m_color = { 150, 140, 130, 255 };
            float wide = low && window ? 0.42f : 0.85f;   // beside a window a narrower shutter
            rust.box( place( { door.x, base + 1.1f, door.z }, { 0.0f, yaw, 0.0f } ), { wide, 1.1f, 0.04f } );
            for ( int i = 0; i < 8; ++i )
            {
                Vector3 rib = Vector3Add( door, Vector3Scale( n, 0.04f ) );
                rust.box( place( { rib.x, base + 0.2f + i * 0.26f, rib.z }, { 0.0f, yaw, 0.0f } ),
                          { wide, 0.02f, 0.02f } );
            }
            rust.m_color = WHITE;
        }
        if ( kind <= 1 && ( h >> 14 ) % 3 != 0 )
        {
            const Color stripes[3][2] = { { { 200, 80, 60, 255 }, { 235, 225, 205, 255 } },
                                          { { 70, 125, 155, 255 }, { 230, 225, 210, 255 } },
                                          { { 215, 165, 70, 255 }, { 120, 105, 90, 255 } } };
            int         paint = ( h >> 16 ) % 3;
            for ( int i = 0; i < 6; ++i )
            {
                drape.m_color = stripes[paint][i % 2];
                Vector3 a = Vector3Add( Vector3Add( out, Vector3Scale( along, -0.75f + i * 0.3f ) ),
                                        { 0.0f, base + fminf( 2.7f, hi - 0.4f ), 0.0f } );
                Vector3 e = Vector3Add( Vector3Add( a, Vector3Scale( n, 0.9f ) ), { 0.0f, -0.45f, 0.0f } );
                Vector3 z = Vector3Normalize( Vector3Subtract( e, a ) );
                drape.box( frame( along, Vector3CrossProduct( z, along ), z, Vector3Lerp( a, e, 0.5f ) ),
                           { 0.15f, 0.015f, Vector3Distance( a, e ) * 0.5f } );
            }
            drape.m_color = WHITE;
        }
        if ( ( h >> 18 ) % 6 == 0 )
            metal.box(
                place( Vector3Add( { out.x, base + fminf( 3.95f, hi - 0.3f ), out.z }, Vector3Scale( n, 0.25f ) ),
                       { 0.0f, yaw, 0.0f } ),
                { 0.35f, 0.22f, 0.25f } );
        Vector3 cable = Vector3Add( out, Vector3Scale( n, 0.06f ) );
        cable.y = base + fminf( 4.15f, hi - 0.15f );
        rod( rust, Vector3Subtract( cable, Vector3Scale( along, CellSize * 0.5f ) ),
             Vector3Add( cable, Vector3Scale( along, CellSize * 0.5f ) ), 0.025f );
    };

    // A plate of a station's skin: seams, a hazard band along an edge over open space; now and then a tie-down ring,
    // a conduit, a radiator panel or an antenna mast (those two stand in the way).
    auto hullPlate = [&]( int r, int c, Vector3 mid )
    {
        unsigned h = hashCell( r, c, 140 );
        metal.m_color = { 70, 72, 78, 255 };
        metal.box( place( { mid.x - CellSize * 0.5f + 0.02f, 0.006f, mid.z } ), { 0.02f, 0.006f, CellSize * 0.5f } );
        metal.box( place( { mid.x, 0.006f, mid.z - CellSize * 0.5f + 0.02f } ), { CellSize * 0.5f, 0.006f, 0.02f } );
        metal.m_color = WHITE;
        for ( int d = 0; d < 4; ++d )
        {
            if ( !isVoid( r + DR[d], c + DC[d] ) ) continue;
            Vector3 e = { mid.x + DC[d] * ( CellSize * 0.5f - 0.15f ), 0.01f,
                          mid.z + DR[d] * ( CellSize * 0.5f - 0.15f ) };
            hazard.box( place( e ), { DC[d] ? 0.12f : CellSize * 0.5f, 0.01f, DR[d] ? 0.12f : CellSize * 0.5f } );
        }
        if ( nearMarker( r, c ) ) return;
        bool edge = nearVoid( r, c );
        if ( h % 23 == 0 )
            rust.cylinder( place( { mid.x + 0.4f, 0.0f, mid.z - 0.3f } ), 0.12f, 0.06f, 10 );
        else if ( h % 31 == 1 && !edge )
        {
            // A radiator panel on its frame, faintly warm along its top.
            float yaw = ( h >> 8 ) % 2 ? 0.0f : PI * 0.5f;
            metal.box( place( { mid.x, 0.9f, mid.z }, { 0.0f, yaw, 0.0f } ), { 0.85f, 0.75f, 0.06f } );
            metal.box( place( { mid.x, 0.075f, mid.z }, { 0.0f, yaw, 0.0f } ), { 0.6f, 0.075f, 0.2f } );
            glows.push_back( { { mid.x, 1.66f, mid.z },
                               { yaw != 0.0f ? 0.02f : 0.8f, 0.02f, yaw != 0.0f ? 0.8f : 0.02f },
                               { 1.6f, 0.4f, 0.1f, 0.0f } } );
            m_props.push_back( { mid, 0.7f } );
        }
        else if ( h % 37 == 2 && !edge )
        {
            // An antenna mast with a dish and a red light on top.
            metal.cylinder( place( { mid.x, 0.0f, mid.z } ), 0.07f, 3.6f, 8 );
            metal.lathe( place( { mid.x, 3.2f, mid.z }, { 0.6f, ( h >> 6 ) % 6 * 1.0f, 0.0f } ),
                         { { 0.0f, 0.0f }, { 0.55f, 0.18f }, { 0.6f, 0.22f } }, 16 );
            glows.push_back( { { mid.x, 3.65f, mid.z }, { 0.05f, 0.05f, 0.05f }, { 8.0f, 0.4f, 0.2f, 0.0f } } );
            m_props.push_back( { mid, 0.3f } );
        }
        else if ( h % 13 == 3 )
        {
            // A conduit across the plate.
            if ( ( h >> 9 ) % 2 )
                rust.cylinder( place( { mid.x - CellSize * 0.5f, 0.1f, mid.z + 0.5f }, { 0.0f, 0.0f, -PI * 0.5f } ),
                               0.08f, CellSize, 8 );
            else
                rust.cylinder( place( { mid.x + 0.5f, 0.1f, mid.z - CellSize * 0.5f }, { PI * 0.5f, 0.0f, 0.0f } ),
                               0.08f, CellSize, 8 );
        }
    };

#ifdef _MSC_VER
  #pragma warning( push )
  #pragma warning( disable : 4456 )   // the builders below stand in for the common ones
#endif
    for ( int r = 0; r < m_rows; ++r )
        for ( int c = 0; c < m_cols; ++c )
        {
            const Cell &k = cell( r, c );
            int         ownWall = s.m_themeWall[(int)theme( r, c )], ownFloor = ownFloorOf( r, c );
            int         rockS = pick( ownWall ? ownWall - 1 : s.m_rock, r, c, true );
            int         hullS = pick( ownWall ? ownWall - 1 : s.m_hull, r, c, true );
            int         floorS = pick( ownFloor ? ownFloor - 1 : s.m_floor, r, c, false );
            int         groundS = pick( ownFloor ? ownFloor - 1 : s.m_rock, r, c, false );
            int         plateS = pick( ownFloor ? ownFloor - 1 : s.m_hull, r, c, false );
            // A wall standing in a garden (a service room's, a house among the trees): of the gardens' pale stone,
            // not of hedge or cave rock.
            bool inGarden = false;
            bool walled = k.m_kind == CellE::ROCK || k.m_kind == CellE::DOOR;
            for ( int dr = -1; dr <= 1 && withGardens && walled && !garden( r, c ); ++dr )
                for ( int dc = -1; dc <= 1; ++dc ) inGarden = inGarden || garden( r + dr, c + dc );
            MeshBuilder &rock = inGarden ? boulders : ownWall || rockS != s.m_rock ? themed[rockS * 2 + 1] : *allRock;
            MeshBuilder &hull = ownWall || hullS != s.m_hull ? themed[hullS * 2 + 1] : *allHull;
            MeshBuilder &floor = ownFloor || floorS != s.m_floor ? themed[floorS * 2] : *allFloor;
            MeshBuilder *outside = outdoor( r, c ) ? splatOf( ownFloor ? ownFloor - 1 : s.m_rock, false ) : nullptr;
            MeshBuilder &ground = outside                           ? *outside
                                  : ownFloor || groundS != s.m_rock ? themed[groundS * 2]
                                                                    : *allGround;
            MeshBuilder &plate = ownFloor || plateS != s.m_hull ? themed[plateS * 2] : *allPlate;
            // Its own surfaces carry their colour: the tints are for the common ones.
            Look look = Looks[(int)theme( r, c )];
            if ( ownWall ) look.m_rock = look.m_lining = WHITE, look.m_liningChance *= 0.3f;
            if ( inGarden ) look.m_rock = { 215, 212, 205, 255 }, look.m_walls = 0;
            if ( ownFloor ) look.m_floor = WHITE;
            float   x0 = c * CellSize;
            float   z0 = r * CellSize;
            Vector3 mid = { x0 + CellSize * 0.5f, 0.0f, z0 + CellSize * 0.5f };
            if ( k.m_kind == CellE::ROCK && garden( r, c ) )
            {
                gardenCell( r, c, gardens );   // a hedge, the garden behind it or forest
                continue;
            }
            if ( k.m_kind == CellE::ROCK && sloped( r, c ) )
            {
                // Rock out in the open: from the ground's edge a steep face leaning back to an uneven top
                // (LevelRelief.cpp); where its corners are cut, the floor in front goes on into them.
                m_sight[(size_t)r * m_cols + c].x = m_wallHeight;
                Color        face, top;
                MeshBuilder &rocks = slopeRock( r, c, face, top );
                reliefCell( r, c, rocks, face, top );
                unsigned char cut = m_cut[(size_t)r * m_cols + c];
                for ( int q = 0; q < 4 && cut; ++q )
                {
                    if ( !( cut & ( 1 << q ) ) ) continue;
                    int          fr = r + CR[q], fc = c + CC[q];
                    float        h = cell( fr, fc ).m_height;
                    Vector2      corner = { mid.x + CC[q] * CellSize * 0.5f, mid.z + CR[q] * CellSize * 0.5f };
                    Vector2      a = { corner.x - CC[q] * ( Natural + 0.02f ), corner.y };
                    Vector2      b = { corner.x, corner.y - CR[q] * ( Natural + 0.02f ) };
                    MeshBuilder &fb = groundFor( fr, fc );
                    fb.m_color = s.m_themeFloor[(int)theme( fr, fc )] ? WHITE : Looks[(int)theme( fr, fc )].m_floor;
                    fb.prism( MatrixIdentity(),
                              { { { corner.x, -0.5f, corner.y }, { a.x, -0.5f, a.y }, { b.x, -0.5f, b.y } },
                                { { corner.x, h, corner.y }, { a.x, h, a.y }, { b.x, h, b.y } } } );
                    fb.m_color = WHITE;
                }
                continue;
            }
            if ( k.m_kind == CellE::ROCK )
            {
                m_sight[(size_t)r * m_cols + c].x = m_wallHeight;   // a wall, or rock up to its lid
                bool border = false;
                for ( int d = 0; d < 4; ++d ) border = border || open( r + DR[d], c + DC[d] );
                // Its outline from above: outer corners cut off, or the side of its niche moved in.
                unsigned char        cut = m_cut[(size_t)r * m_cols + c];
                int                  niche = m_niche[(size_t)r * m_cols + c];
                std::vector<Vector2> outline;
                {
                    float ax = x0, bx = x0 + CellSize, az = z0, bz = z0 + CellSize;
                    if ( niche == 0 ) az += NicheDepth;
                    if ( niche == 1 ) bx -= NicheDepth;
                    if ( niche == 2 ) bz -= NicheDepth;
                    if ( niche == 3 ) ax += NicheDepth;
                    const Vector2 corner[4] = { { ax, az }, { bx, az }, { bx, bz }, { ax, bz } };
                    for ( int q = 0; q < 4; ++q )
                        if ( cut & ( 1 << q ) )
                        {
                            float cs = natural( r, c ) ? Natural : CutSize;
                            outline.push_back( Vector2MoveTowards( corner[q], corner[( q + 3 ) % 4], cs ) );
                            outline.push_back( Vector2MoveTowards( corner[q], corner[( q + 1 ) % 4], cs ) );
                        }
                        else
                            outline.push_back( corner[q] );
                }
                // A block of the wall between two heights: a box, or a prism of the outline.
                auto shape = [&]( MeshBuilder &b, float y0, float y1 )
                {
                    if ( !cut && niche < 0 )
                    {
                        b.box( place( { mid.x, ( y0 + y1 ) * 0.5f, mid.z } ),
                               { CellSize * 0.5f, ( y1 - y0 ) * 0.5f, CellSize * 0.5f } );
                        return;
                    }
                    std::vector<Vector3> low, high;
                    for ( Vector2 p : outline ) low.push_back( { p.x, y0, p.y } ), high.push_back( { p.x, y1, p.y } );
                    b.prism( MatrixIdentity(), { low, high } );
                };
                // Every wall cell gets a lid (seen from above) of what the wall is made of: rock, the containers' roofs,
                // a ship's plating, a house's flat roof with its clutter; the ones by an open cell a full block.
                Vector3 lid = { CellSize * 0.5f, 0.01f, CellSize * 0.5f };
                if ( m_sets )
                {
                    // Where the rooms count, the walls' tops do not: near black, a pale coping along the rim, so the
                    // eye falls into the rooms (Dark Alliance's walls end in the dark).
                    MeshBuilder &top = look.m_walls == 0 ? rock : hull;
                    top.m_color = border ? Color{ 20, 21, 23, 255 } : Color{ 9, 9, 10, 255 };
                    shape( top, m_wallHeight, m_wallHeight + 0.02f );
                    top.m_color = WHITE;
                    for ( int d = 0; d < 4 && !cut && niche < 0; ++d )
                    {
                        if ( !open( r + DR[d], c + DC[d] ) ) continue;
                        metal.m_color = { 104, 106, 104, 255 };
                        metal.box( place( { mid.x + DC[d] * 0.88f, m_wallHeight + 0.05f, mid.z + DR[d] * 0.88f } ),
                                   { DC[d] ? 0.12f : CellSize * 0.5f, 0.05f, DR[d] ? 0.12f : CellSize * 0.5f } );
                        metal.m_color = WHITE;
                    }
                }
                else if ( look.m_walls == 0 )
                {
                    rock.m_color = { (unsigned char)( look.m_rock.r * 0.3f ), (unsigned char)( look.m_rock.g * 0.3f ),
                                     (unsigned char)( look.m_rock.b * 0.3f ), 255 };
                    if ( theme( r, c ) < ThemeE::PARK ) rock.m_color = { 70, 66, 64, 255 };
                    shape( rock, m_wallHeight, m_wallHeight + 0.02f );
                    rock.m_color = look.m_rock;
                }
                else if ( look.m_walls == 1 && border )
                {
                    box.m_color = ContainerPaint[hashCell( r / 3, c / 3, 91 ) % 6];
                    box.box( place( { mid.x, m_wallHeight - 0.02f, mid.z } ), lid );
                    box.m_color = WHITE;
                }
                else if ( look.m_walls == 3 )
                {
                    // Flat roofs (the camera looks down on them): a skylight lit from below, a low vent.
                    hull.m_color = { 125, 116, 104, 255 };
                    hull.box( place( { mid.x, m_wallHeight + 0.01f, mid.z } ), lid );
                    hull.m_color = WHITE;
                    unsigned h = hashCell( r, c, 97 );
                    if ( h % 5 == 0 )
                    {
                        metal.box( place( { mid.x, m_wallHeight + 0.05f, mid.z } ), { 0.42f, 0.05f, 0.42f } );
                        glows.push_back( { { mid.x, m_wallHeight + 0.1f, mid.z },
                                           { 0.34f, 0.01f, 0.34f },
                                           { 0.07f, 0.05f, 0.025f, 0.0f },
                                           true } );
                    }
                    else if ( h % 5 == 1 )
                        metal.box(
                            place( { mid.x, m_wallHeight + 0.15f, mid.z }, { 0.0f, ( h >> 8 ) % 4 * 0.4f, 0.0f } ),
                            { 0.4f, 0.15f, 0.3f } );
                }
                else
                {
                    hull.m_color = { 92, 96, 104, 255 };
                    shape( hull, m_wallHeight, m_wallHeight + 0.02f );
                    hull.m_color = WHITE;
                }
                if ( !border )
                {
                    // Inside the rock only its top shows; by a garden, which lies low, its side too.
                    bool byGarden = inGarden;
                    if ( byGarden && look.m_walls != 3 )
                    {
                        MeshBuilder &wall = look.m_walls >= 1 ? hull : rock;
                        wall.m_color = look.m_walls == 0 ? look.m_rock : Color{ 92, 96, 104, 255 };
                        shape( wall, -0.5f, m_wallHeight );
                        wall.m_color = WHITE;
                    }
                    continue;
                }
                // A cut corner keeps its top plain; a niche's crown stands back with it.
                Vector3 back = niche >= 0 ? Vector3{ DC[niche] * NicheDepth, 0.0f, DR[niche] * NicheDepth }
                                          : Vector3{ 0.0f, 0.0f, 0.0f };
                if ( !cut && !m_sets ) crownKit( r, c, look.m_walls, Vector3Subtract( mid, back ), kit );
                if ( look.m_walls == 1 )
                {
                    // A hold: containers stacked two high, each its own paint, steel rails where they meet.
                    float h = m_wallHeight * 0.5f;
                    for ( int level = 0; level < 2; ++level )
                    {
                        box.m_color = ContainerPaint[hashCell( r / 3, c / 3, 90 + level ) % 6];
                        box.box( place( { mid.x, h * ( level + 0.5f ), mid.z } ),
                                 { CellSize * 0.5f, h * 0.5f - 0.03f, CellSize * 0.5f } );
                    }
                    box.m_color = WHITE;
                    for ( int d = 0; d < 4; ++d )
                    {
                        if ( !open( r + DR[d], c + DC[d] ) ) continue;
                        Vector3 face = { mid.x + DC[d] * ( CellSize * 0.5f + 0.02f ), 0.0f,
                                         mid.z + DR[d] * ( CellSize * 0.5f + 0.02f ) };
                        float   yaw = DC[d] != 0 ? PI * 0.5f : 0.0f;
                        for ( float y : { 0.06f, h - 0.06f, h + 0.06f, m_wallHeight - 0.06f } )
                            metal.box( place( { face.x, y, face.z }, { 0.0f, yaw, 0.0f } ),
                                       { CellSize * 0.5f, 0.06f, 0.03f } );
                        // Door bars on some faces.
                        if ( hashCell( r, c, 95 + d ) % 3 == 0 )
                            for ( float u : { -0.45f, -0.15f, 0.15f, 0.45f } )
                            {
                                Vector3 at = Vector3Add( face, { DR[d] != 0 ? u : 0.0f, 0.0f, DC[d] != 0 ? u : 0.0f } );
                                metal.box( place( { at.x, h * 0.5f, at.z } ), { 0.025f, h * 0.45f, 0.025f } );
                            }
                    }
                    continue;
                }
                float        bottom = nearVoid( r, c ) && !m_space ? -PitDepth : -0.5f;
                MeshBuilder &wall = look.m_walls >= 2 ? hull : rock;
                wall.m_color = look.m_walls == 3 ? FrontPaint[hashCell( r / 4, c / 4, 98 ) % 5] : look.m_rock;
                // In two blocks, split where the occlusion of the floor's corner has faded (0.7 m over the lowest floor
                // beside it): baked into the corners of the faces, it darkens only the wall's foot.
                float foot = 1e9f;
                for ( int d = 0; d < 4; ++d )
                {
                    const Cell &n = cell( r + DR[d], c + DC[d] );
                    if ( n.m_kind != CellE::ROCK ) foot = fminf( foot, n.m_kind == CellE::FLOOR ? n.m_height : 0.0f );
                }
                foot = Clamp( foot + 0.7f, bottom + 0.1f, m_wallHeight - 0.1f );
                shape( wall, bottom, foot );
                shape( wall, foot, m_wallHeight );
                wall.m_color = WHITE;
                // Where a corner is cut off, the floor in front goes on into it.
                for ( int q = 0; q < 4 && cut; ++q )
                {
                    if ( !( cut & ( 1 << q ) ) ) continue;
                    Color        colour;
                    MeshBuilder &fb = floorOf( r + CR[q], c + CC[q], ( q + 2 ) % 4, colour );
                    float        h = cell( r + CR[q], c + CC[q] ).m_height;
                    Vector2      corner = { mid.x + CC[q] * CellSize * 0.5f, mid.z + CR[q] * CellSize * 0.5f };
                    float        cs = this->natural( r, c ) ? Natural : CutSize;
                    Vector2      a = { corner.x - CC[q] * ( cs + 0.02f ), corner.y };
                    Vector2      b = { corner.x, corner.y - CR[q] * ( cs + 0.02f ) };
                    fb.m_color = colour;
                    fb.prism( MatrixIdentity(),
                              { { { corner.x, -0.5f, corner.y }, { a.x, -0.5f, a.y }, { b.x, -0.5f, b.y } },
                                { { corner.x, h, corner.y }, { a.x, h, a.y }, { b.x, h, b.y } } } );
                    fb.m_color = WHITE;
                }
                // Bulkheads light their cut corners (a line up the middle of the bevel) and the floor of a niche.
                int     group = dressGroup( theme( r, c ) );
                Vector4 line = group == 0   ? Vector4{ 2.6f, 1.4f, 0.3f, 0.0f }
                               : group == 2 ? Vector4{ 1.4f, 1.8f, 2.4f, 0.0f }
                               : group == 3 ? Vector4{ 1.2f, 1.7f, 2.2f, 0.0f }
                                            : Vector4{ -1.0f, 0.0f, 0.0f, 0.0f };
                for ( int q = 0; q < 4 && look.m_walls == 2 && line.x >= 0.0f; ++q )
                {
                    if ( !( cut & ( 1 << q ) ) ) continue;
                    Vector2 at = { mid.x + CC[q] * ( CellSize * 0.5f - CutSize * 0.5f ) + CC[q] * 0.012f,
                                   mid.z + CR[q] * ( CellSize * 0.5f - CutSize * 0.5f ) + CR[q] * 0.012f };
                    glows.push_back( { { at.x, m_wallHeight * 0.5f, at.y },
                                       { 0.02f, m_wallHeight * 0.5f - 0.35f, 0.02f },
                                       line,
                                       true } );
                }
                if ( niche >= 0 )
                {
                    // The niche's floor: a dark plate as high as the floor in front of it.
                    float   h = cell( r + DR[niche], c + DC[niche] ).m_height;
                    Vector3 dir = { (float)DC[niche], 0.0f, (float)DR[niche] };
                    Vector3 p = Vector3Add( mid, Vector3Scale( dir, CellSize * 0.5f - NicheDepth * 0.5f ) );
                    Vector3 half = { DC[niche] ? NicheDepth * 0.5f : CellSize * 0.5f, ( h + 0.5f ) * 0.5f,
                                     DR[niche] ? NicheDepth * 0.5f : CellSize * 0.5f };
                    metal.m_color = { 58, 60, 64, 255 };
                    metal.box( place( { p.x, ( h - 0.5f ) * 0.5f, p.z } ), half );
                    metal.m_color = WHITE;
                    if ( look.m_walls == 2 && line.x >= 0.0f )
                    {
                        Vector3 b = Vector3Add( mid, Vector3Scale( dir, CellSize * 0.5f - NicheDepth + 0.02f ) );
                        Vector3 strip = { DC[niche] ? 0.012f : 0.85f, 0.012f, DR[niche] ? 0.012f : 0.85f };
                        glows.push_back( { { b.x, h + 0.12f, b.z }, strip, line, true } );
                        glows.push_back( { { b.x, fminf( 2.7f, m_wallHeight - 0.4f ), b.z }, strip, line, true } );
                    }
                }
                continue;
            }
            if ( k.m_kind == CellE::DOOR )
            {
                // A door: the deck (of the place's sill plates where it has them), two jambs, a lintel of what the walls
                // are made of, a hazard band across the threshold; the leaves are the game's (they move). They run
                // along x when the walls are east and west.
                int          sill = s.m_sill[(int)theme( r, c )];
                MeshBuilder &deck = sill ? themed[pick( sill - 1, r, c, false ) * 2] : floor;
                deck.box( place( { mid.x, -0.25f, mid.z } ), { CellSize * 0.5f, 0.25f, CellSize * 0.5f } );
                bool         alongX = !open( r, c - 1 ) || !open( r, c + 1 );
                Vector3      axis = alongX ? Vector3{ 1.0f, 0.0f, 0.0f } : Vector3{ 0.0f, 0.0f, 1.0f };
                MeshBuilder &wall = look.m_walls == 0 ? rock : look.m_walls == 1 ? box : hull;
                wall.m_color = look.m_walls == 3   ? FrontPaint[hashCell( r / 4, c / 4, 98 ) % 5]
                               : look.m_walls == 0 ? look.m_rock
                                                   : WHITE;
                wall.box( place( { mid.x, ( DoorHeight + m_wallHeight ) * 0.5f, mid.z } ),
                          { alongX ? CellSize * 0.5f : 0.3f, ( m_wallHeight - DoorHeight ) * 0.5f,
                            alongX ? 0.3f : CellSize * 0.5f } );
                hang( mid, { 1.0f, 0.0f, 1.0f }, DoorHeight, m_wallHeight );   // the lintel, for the camera
                wall.m_color = WHITE;
                for ( float side : { -1.0f, 1.0f } )
                {
                    Vector3 j = Vector3Add( mid, Vector3Scale( axis, side * ( CellSize * 0.5f - 0.08f ) ) );
                    metal.box( place( { j.x, DoorHeight * 0.5f, j.z } ),
                               { alongX ? 0.08f : 0.34f, DoorHeight * 0.5f, alongX ? 0.34f : 0.08f } );
                }
                hazard.box( place( { mid.x, 0.008f, mid.z } ),
                            { alongX ? CellSize * 0.5f : 0.14f, 0.008f, alongX ? 0.14f : CellSize * 0.5f } );
                // A hatch's fittings on both faces: a status light over the lintel, a control panel by the jamb.
                Vector3 across = alongX ? Vector3{ 0.0f, 0.0f, 1.0f } : Vector3{ 1.0f, 0.0f, 0.0f };
                for ( float side : { -1.0f, 1.0f } )
                {
                    Vector3 f = Vector3Add( mid, Vector3Scale( across, side * 0.31f ) );
                    metal.m_color = { 60, 64, 70, 255 };
                    metal.box( place( { f.x, DoorHeight + 0.18f, f.z } ),
                               { alongX ? 0.22f : 0.03f, 0.06f, alongX ? 0.03f : 0.22f } );
                    glows.push_back(
                        { Vector3Add( f, { across.x * side * 0.035f, DoorHeight + 0.18f, across.z * side * 0.035f } ),
                          { alongX ? 0.18f : 0.006f, 0.025f, alongX ? 0.006f : 0.18f },
                          { 0.3f, 3.2f, 0.8f, 0.0f },
                          true } );
                    Vector3 panel = Vector3Add( Vector3Add( mid, Vector3Scale( across, side * 0.36f ) ),
                                                Vector3Scale( axis, CellSize * 0.5f - 0.08f ) );   // on the jamb
                    metal.box( place( { panel.x, 1.3f, panel.z } ),
                               { alongX ? 0.07f : 0.02f, 0.11f, alongX ? 0.02f : 0.07f } );
                    glows.push_back(
                        { Vector3Add( panel, { across.x * side * 0.025f, 1.36f, across.z * side * 0.025f } ),
                          { alongX ? 0.04f : 0.005f, 0.02f, alongX ? 0.005f : 0.04f },
                          { 3.0f, 2.0f, 0.4f, 0.0f },
                          true } );
                    metal.m_color = WHITE;
                }
                continue;
            }
            auto fillCorners = [&]()
            {
                // A room's inner corners filled with a slanted block of its walls (seen from above the rooms lose their
                // square corners).
                unsigned char fill =
                    k.m_kind == CellE::FLOOR || k.m_kind == CellE::GLASS ? m_fill[(size_t)r * m_cols + c] : 0;
                for ( int q = 0; q < 4 && fill; ++q )
                {
                    if ( !( fill & ( 1 << q ) ) ) continue;
                    MeshBuilder &wall = look.m_walls >= 2 ? hull : rock;
                    Vector2      corner = { mid.x + CC[q] * CellSize * 0.5f, mid.z + CR[q] * CellSize * 0.5f };
                    float        fs = natural( r + CR[q], c + CC[q] ) ? Natural : FillSize;
                    Vector2      a = { corner.x - CC[q] * fs, corner.y }, b = { corner.x, corner.y - CR[q] * fs };
                    float        bottom = nearVoid( r, c ) && !m_space ? -PitDepth : -0.5f;
                    auto         wedge = [&]( float y0, float y1 )
                    {
                        wall.prism( MatrixIdentity(),
                                    { { { corner.x, y0, corner.y }, { a.x, y0, a.y }, { b.x, y0, b.y } },
                                      { { corner.x, y1, corner.y }, { a.x, y1, a.y }, { b.x, y1, b.y } } } );
                    };
                    wall.m_color = look.m_rock;
                    float foot = Clamp( k.m_height + 0.7f, bottom + 0.1f, m_wallHeight - 0.1f );   // (as the walls)
                    wedge( bottom, foot );
                    wedge( foot, m_wallHeight );
                    wall.m_color =
                        look.m_walls == 2 ? Color{ 92, 96, 104, 255 }
                        : theme( r, c ) < ThemeE::PARK
                            ? Color{ 70, 66, 64, 255 }
                            : Color{ (unsigned char)( look.m_rock.r * 0.3f ), (unsigned char)( look.m_rock.g * 0.3f ),
                                     (unsigned char)( look.m_rock.b * 0.3f ), 255 };
                    wedge( m_wallHeight, m_wallHeight + 0.02f );
                    wall.m_color = WHITE;
                }
            };
            if ( k.m_kind == CellE::GLASS )
            {
                fillCorners();
                // A window in the floor: only its frame here (the game lays the panes over open space). Ice has no
                // frame: only its broken edge, thick and pale, where open water begins.
                m_glass.push_back( { r, c } );
                if ( m_ice )
                {
                    const int own = s.m_themeWall[(int)ThemeE::ICE];
                    for ( int d = 0; d < 4; ++d )
                        if ( isVoid( r + DR[d], c + DC[d] ) )
                        {
                            Vector3 e = { mid.x + DC[d] * ( CellSize * 0.5f - 0.1f ), 0.0f,
                                          mid.z + DR[d] * ( CellSize * 0.5f - 0.1f ) };
                            floor.m_color = { 205, 228, 240, 255 };
                            floor.box( place( { e.x, -0.35f, e.z } ),
                                       { DC[d] ? 0.1f : CellSize * 0.5f, 0.33f, DR[d] ? 0.1f : CellSize * 0.5f } );
                            floor.m_color = WHITE;
                            if ( !own || m_keys.count( "crust" ) ) continue;
                            // A floe's broken rim: blocks it has pushed up, half in the water, no two alike.
                            MeshBuilder &ice = themed[pick( own - 1, r, c, true ) * 2 + 1];
                            for ( int i = 0; i < 2; ++i )
                            {
                                const int     q = r * 8 + d * 2 + i;
                                const float   along = ( i - 0.5f ) * 1.0f + ( hash01( q, c, 951 ) - 0.5f ) * 0.5f,
                                              beyond = 0.1f + 0.4f * hash01( q, c, 952 ),
                                              big = 0.5f + 0.45f * hash01( q, c, 953 );
                                const Vector3 at = { e.x + DR[d] * along + DC[d] * beyond,
                                                     -0.2f + 0.18f * hash01( q, c, 954 ),
                                                     e.z + DC[d] * along + DR[d] * beyond };
                                ice.m_color = { 214, 234, 246, 255 };
                                // (Plates that broke off, tipped: five to seven corners, their edges sharp.)
                                std::vector<Vector3> under, over;
                                const int            corners = 5 + hashCell( q, c, 958 ) % 3;
                                const float          thick = 0.09f + 0.12f * hash01( q, c, 959 );
                                for ( int k = 0; k < corners; ++k )
                                {
                                    const float a = -( k + 0.6f * hash01( q * 8 + k, c, 960 ) ) * 2.0f * PI / corners,
                                                w = big * ( 0.72f + 0.4f * hash01( q * 8 + k, c, 961 ) );
                                    under.push_back( { cosf( a ) * w * 1.06f, -thick, sinf( a ) * w * 0.9f } );
                                    over.push_back( { cosf( a ) * w, thick, sinf( a ) * w * 0.84f } );
                                }
                                ice.prism(
                                    place( at, { 0.9f * ( hash01( q, c, 955 ) - 0.5f ), 6.28f * hash01( q, c, 956 ),
                                                 0.9f * ( hash01( q, c, 957 ) - 0.5f ) } ),
                                    { under, over } );
                                ice.m_color = WHITE;
                            }
                        }
                    for ( int d = 0; d < 4; ++d )
                        if ( sloped( r + DR[d], c + DC[d] ) ) slopeFoot( r, c, d );   // (a moon's crust by its rock)
                    continue;
                }
                for ( int d = 0; d < 4; ++d )
                {
                    if ( cell( r + DR[d], c + DC[d] ).m_kind == CellE::GLASS ) continue;
                    Vector3 e = { mid.x + DC[d] * ( CellSize * 0.5f - 0.06f ), 0.0f,
                                  mid.z + DR[d] * ( CellSize * 0.5f - 0.06f ) };
                    metal.box( place( { e.x, -0.25f, e.z } ),
                               { DC[d] ? 0.08f : CellSize * 0.5f, 0.27f, DR[d] ? 0.08f : CellSize * 0.5f } );
                }
                metal.box( place( { mid.x - CellSize * 0.5f, -0.04f, mid.z } ), { 0.025f, 0.04f, CellSize * 0.5f } );
                metal.box( place( { mid.x, -0.04f, mid.z - CellSize * 0.5f } ), { CellSize * 0.5f, 0.04f, 0.025f } );
                continue;
            }
            if ( k.m_kind == CellE::COUNTER && theme( r, c ) >= ThemeE::PARK )
            {
                // Waist high in the later places: a bed, a bench, a rack of computers, a desk, a bunk, a console.
                floor.box( place( { mid.x, -0.25f, mid.z } ), { CellSize * 0.5f, 0.25f, CellSize * 0.5f } );
                ThemeE t = theme( r, c );
                if ( t == ThemeE::CLINIC || t == ThemeE::PRISON )
                {
                    metal.box( place( { mid.x, 0.3f, mid.z } ), { 0.5f, 0.3f, 0.9f } );
                    cloth.m_color = t == ThemeE::CLINIC ? Color{ 230, 234, 238, 255 } : Color{ 110, 100, 90, 255 };
                    cloth.roundedBox( place( { mid.x, 0.66f, mid.z } ), { 0.48f, 0.08f, 0.88f }, 0.05f, 2 );
                    cloth.m_color = WHITE;
                    if ( t == ThemeE::CLINIC )
                        glows.push_back(
                            { { mid.x, 1.2f, mid.z - 0.85f }, { 0.25f, 0.18f, 0.02f }, { 0.4f, 2.0f, 1.4f, 0.0f } } );
                }
                else if ( t == ThemeE::HALL || t == ThemeE::PARK || t == ThemeE::ARENA )
                {
                    // A stone bench (in a garden of its pale stone: of the walls' it would be of hedge).
                    MeshBuilder &stone = m_gardenKit && t == ThemeE::PARK ? m_gardenKit->m_stone : rock;
                    stone.m_color = { 150, 140, 128, 255 };
                    stone.box( place( { mid.x, 0.42f, mid.z } ), { 0.95f, 0.06f, 0.32f } );
                    stone.box( place( { mid.x, 0.2f, mid.z } ), { 0.8f, 0.2f, 0.2f } );
                    stone.box( place( { mid.x, 0.85f, mid.z + 0.3f } ), { 0.95f, 0.4f, 0.05f } );
                    stone.m_color = &stone == &rock ? look.m_rock : WHITE;
                }
                else if ( t == ThemeE::CRYO || t == ThemeE::SERVER )
                {
                    metal.m_color = t == ThemeE::CRYO ? Color{ 190, 210, 230, 255 } : Color{ 70, 74, 84, 255 };
                    metal.box( place( { mid.x, 0.55f, mid.z } ), { 0.85f, 0.55f, 0.6f } );
                    metal.m_color = WHITE;
                    Vector4 g =
                        t == ThemeE::CRYO ? Vector4{ 0.4f, 1.6f, 4.5f, 0.0f } : Vector4{ 0.3f, 3.0f, 1.2f, 0.0f };
                    for ( float u : { -0.55f, -0.2f, 0.15f, 0.5f } )
                        glows.push_back( { { mid.x + u, 0.7f + 0.2f * ( hashCell( r, c, (int)( u * 10 ) + 50 ) % 3 ),
                                             mid.z + 0.61f },
                                           { 0.06f, 0.03f, 0.01f },
                                           g } );
                }
                else if ( t == ThemeE::NET )
                {
                    // Remembered furniture: a school desk, a kitchen table, a canteen bench; a little unsure of itself.
                    crate.m_color = hashCell( r, c, 3 ) % 2 ? Color{ 170, 130, 90, 255 } : Color{ 200, 200, 196, 255 };
                    crate.box( place( { mid.x, 0.74f, mid.z } ), { 0.8f, 0.04f, 0.5f } );
                    for ( float sx : { -0.7f, 0.7f } )
                        for ( float sz : { -0.4f, 0.4f } )
                            crate.box( place( { mid.x + sx, 0.36f, mid.z + sz } ), { 0.04f, 0.36f, 0.04f } );
                    crate.m_color = WHITE;
                    glows.push_back( { { mid.x, 0.79f, mid.z }, { 0.8f, 0.004f, 0.5f }, { 0.3f, 0.6f, 1.2f, 0.0f } } );
                }
                else
                {
                    metal.box( place( { mid.x, 0.5f, mid.z } ), { 0.8f, 0.5f, 0.6f } );
                    glows.push_back( { { mid.x, 1.02f, mid.z }, { 0.6f, 0.01f, 0.4f }, { 4.0f, 2.2f, 0.5f, 0.0f } } );
                }
                continue;
            }
            if ( k.m_kind == CellE::COUNTER &&
                 ( theme( r, c ) == ThemeE::PODS || theme( r, c ) == ThemeE::HOLD || theme( r, c ) == ThemeE::STATION ||
                   ( m_sets && theme( r, c ) == ThemeE::BRIDGE ) ) )
            {
                // Waist high, one shoots over it: in an ark a sleeper's pod (white, a window of blue light, frost
                // on it), in a transport a crate of cores (blue slits), in the station a console.
                floor.box( place( { mid.x, -0.25f, mid.z } ), { CellSize * 0.5f, 0.25f, CellSize * 0.5f } );
                ThemeE t = theme( r, c );
                if ( t == ThemeE::PODS )
                {
                    crate.m_color = { 225, 230, 236, 255 };
                    crate.roundedBox( place( { mid.x, 0.45f, mid.z } ), { 0.62f, 0.45f, 0.88f }, 0.3f, 3 );
                    crate.m_color = WHITE;
                    glows.push_back( { { mid.x, 0.91f, mid.z }, { 0.32f, 0.01f, 0.55f }, { 0.5f, 1.8f, 4.0f, 0.0f } } );
                }
                else if ( t == ThemeE::HOLD )
                {
                    box.box( place( { mid.x, 0.5f, mid.z } ), { 0.85f, 0.5f, 0.85f } );
                    for ( float u : { -0.45f, 0.0f, 0.45f } )
                        glows.push_back( { { mid.x + u, 0.6f, mid.z + 0.86f },
                                           { 0.08f, 0.3f, 0.01f },
                                           { 0.4f, 1.6f, 4.5f, 0.0f } } );
                }
                else
                {
                    metal.box( place( { mid.x, 0.5f, mid.z } ), { 0.8f, 0.5f, 0.6f } );
                    glows.push_back( { { mid.x, 1.02f, mid.z }, { 0.6f, 0.01f, 0.4f }, { 4.0f, 1.8f, 0.4f, 0.0f } } );
                }
                continue;
            }
            if ( k.m_kind == CellE::COUNTER )
            {
                // A bar counter: the deck under it, a dark body, a worn top, a warm strip of light along its front.
                floor.box( place( { mid.x, -0.25f, mid.z } ), { CellSize * 0.5f, 0.25f, CellSize * 0.5f } );
                crate.m_color = { 70, 52, 40, 255 };
                crate.box( place( { mid.x, CounterHeight * 0.5f - 0.03f, mid.z } ),
                           { CellSize * 0.5f, CounterHeight * 0.5f - 0.03f, CellSize * 0.42f } );
                crate.m_color = WHITE;
                metal.m_color = { 120, 105, 90, 255 };
                metal.box( place( { mid.x, CounterHeight - 0.03f, mid.z } ),
                           { CellSize * 0.5f, 0.03f, CellSize * 0.47f } );
                metal.m_color = WHITE;
                for ( int d = 0; d < 4; ++d )
                    if ( DR[d] != 0 && walkable( r + DR[d], c ) )
                        glows.push_back( { { mid.x, 0.9f, mid.z + DR[d] * CellSize * 0.43f },
                                           { CellSize * 0.5f, 0.015f, 0.01f },
                                           { 3.0f, 1.6f, 0.6f, 0.0f } } );
                // A bar stool before it on the guests' side (the south).
                if ( walkable( r + 1, c ) )
                {
                    Vector3 stool = { mid.x, 0.0f, mid.z + 1.3f };
                    rust.cylinder( place( stool ), 0.04f, 0.74f, 8 );
                    rust.lathe( place( { stool.x, 0.74f, stool.z } ),
                                { { 0.0f, 0.0f }, { 0.2f, 0.0f }, { 0.2f, 0.05f }, { 0.0f, 0.05f } }, 14 );
                    rust.lathe( place( { stool.x, 0.3f, stool.z } ),
                                { { 0.14f, 0.0f }, { 0.16f, 0.0f }, { 0.16f, 0.02f }, { 0.14f, 0.02f } }, 14 );
                    m_seats.push_back( { stool, PI, 0.79f } );
                    m_props.push_back( { stool, 0.22f } );
                }
                continue;
            }
            if ( k.m_kind == CellE::VOID && m_space && !m_below.empty() )
                continue;   // open water or the clouds: the game draws what is down there
            if ( k.m_kind == CellE::VOID && m_space )
            {
                // Open space under the plates: now and then a girder of the station's frame far below.
                unsigned h = hashCell( r, c, 7 );
                if ( h % 7 == 0 )
                    metal.box( place( { mid.x, -6.0f - ( h >> 8 ) % 5 * 4.0f, mid.z },
                                      { 0.0f, ( h >> 4 ) % 2 ? 0.0f : PI * 0.5f, 0.0f } ),
                               { 0.3f, 0.4f, CellSize * 0.5f } );
            }
            else if ( k.m_kind == CellE::VOID )
            {
                // The shaft: a faint heat glow far down, and girders across at depth.
                glows.push_back( { { mid.x, -PitDepth, mid.z },
                                   { CellSize * 0.5f, 0.05f, CellSize * 0.5f },
                                   { 0.35f, 0.1f, 0.03f, 0.0f } } );
                unsigned h = hashCell( r, c, 7 );
                if ( h % 5 == 0 )
                    metal.box( place( { mid.x, -4.0f - ( h >> 8 ) % 4 * 3.5f, mid.z },
                                      { 0.0f, ( h >> 4 ) % 2 ? 0.0f : PI * 0.5f, 0.0f } ),
                               { 0.15f, 0.25f, CellSize * 0.5f } );
            }
            else if ( k.m_kind == CellE::GRATE )
            {
                grate.box( place( { mid.x, -0.06f, mid.z } ), { CellSize * 0.5f, 0.06f, CellSize * 0.5f } );
                for ( int d = 0; d < 4; ++d )
                {
                    if ( !isVoid( r + DR[d], c + DC[d] ) ) continue;
                    // Rails on the sides over the shaft.
                    Vector3 edge = { mid.x + DC[d] * 0.9f, 0.0f, mid.z + DR[d] * 0.9f };
                    float   yaw = DC[d] != 0 ? 0.0f : PI * 0.5f;
                    metal.box( place( { edge.x, 1.0f, edge.z }, { 0.0f, yaw, 0.0f } ),
                               { 0.03f, 0.03f, CellSize * 0.5f } );
                    metal.box( place( { edge.x, 0.5f, edge.z } ), { 0.03f, 0.5f, 0.03f } );
                }
            }
            else if ( k.m_kind == CellE::FIN && !covered[(size_t)r * m_cols + c] )
            {
                // A heat exchanger: plates between a base and a grating top, pipes through them.
                metal.m_color = look.m_lining;
                metal.box( place( { mid.x, 0.25f, mid.z } ), { CellSize * 0.5f, 0.25f, CellSize * 0.5f } );
                for ( int i = 0; i < 9; ++i )
                    fins.box( place( { x0 + 0.12f + i * 0.22f, 1.35f, mid.z } ),
                              { 0.025f, 1.0f, CellSize * 0.5f - 0.06f } );
                grate.box( place( { mid.x, FinHeight - 0.06f, mid.z } ), { CellSize * 0.5f, 0.06f, CellSize * 0.5f } );
                for ( float y : { 0.9f, 1.7f } )
                    rust.cylinder( place( { x0, y, mid.z }, { 0.0f, 0.0f, -PI * 0.5f } ), 0.09f, CellSize, 10 );
                for ( float dx : { 0.05f, CellSize - 0.05f } )
                    metal.box( place( { x0 + dx, 1.25f, mid.z } ), { 0.05f, 1.25f, CellSize * 0.5f } );
                metal.m_color = WHITE;
            }
            else
            {
                // Out in nature the ground is stone, dust or snow; a refinery's or a station's deck is hull plating. Under
                // a block of the place's own (LevelCover.cpp) it goes on.
                float  h = k.m_kind == CellE::FIN ? 0.0f : k.m_height;
                ThemeE th = theme( r, c );
                bool   natural = th == ThemeE::DUSK || th == ThemeE::SNOW || th == ThemeE::ICE || th == ThemeE::ALIEN ||
                                 th == ThemeE::PARK || th == ThemeE::ARENA || th == ThemeE::MOON || th == ThemeE::HALL;
                bool   plated = th == ThemeE::DECK || th == ThemeE::STATION || th == ThemeE::YARD ||
                                th == ThemeE::CONTAINER || th == ThemeE::FURNACE || th == ThemeE::PRISON;
                MeshBuilder &fb = natural ? ground : ( plated ? plate : floor );
                // A garden's lawn: only its top, in patches, with grass on it (where no step shows its side).
                bool meadow = m_gardenKit && th == ThemeE::PARK && h == 0.0f;
                for ( int d = 0; d < 4 && meadow; ++d )
                {
                    const Cell &n = cell( r + DR[d], c + DC[d] );
                    meadow = n.m_kind == CellE::ROCK || ( n.m_kind != CellE::VOID && n.m_height == 0.0f );
                }
                if ( meadow )
                    meadows.push_back( { r, c } );
                else
                {
                    // Its top a grid of half metres: the occlusion at the walls' feet and round what stands is baked
                    // into its corners. A sunken channel's opening left out of it (quarter metres there).
                    fb.m_color = look.m_floor;
                    int      i0, i1, j0, j1;
                    bool     pit = pitRect( r, c, i0, i1, j0, j1 );
                    unsigned band = s.m_border[(int)th] ? bandSides( r, c ) : 0;
                    if ( band )
                    {
                        // A hall's band along its walls (and round a wall's corner), half a metre of the place's
                        // border, flush in the floor; a thin dark joint where it meets the floor (LevelFloors.cpp).
                        MeshBuilder &bb = themed[pick( s.m_border[(int)th] - 1, r, c, false ) * 2];
                        int          steps = pit ? 8 : 4;
                        auto hole = [&]( int i, int j ) { return pit && i >= i0 && i < i1 && j >= j0 && j < j1; };
                        auto inBand = [&]( int i, int j ) { return bandSquare( band, i, j, steps ); };
                        fb.top( x0, z0, CellSize, h, steps,
                                [&]( int i, int j ) { return !hole( i, j ) && !inBand( i, j ); } );
                        bb.top( x0, z0, CellSize, h, steps,
                                [&]( int i, int j ) { return !hole( i, j ) && inBand( i, j ); } );
                        fb.sides( x0, z0, CellSize, -0.5f, h );
                        bandJoints( r, c, band, s, metal );
                        if ( pit ) pitCell( r, c, h, sunk, rust, metal, glows );
                    }
                    else if ( pit )
                    {
                        fb.slabHole( x0, z0, CellSize, -0.5f, h, 8, i0, i1, j0, j1 );
                        pitCell( r, c, h, sunk, rust, metal, glows );
                    }
                    else
                        fb.slab( x0, z0, CellSize, -0.5f, h, 4 );
                    fb.m_color = WHITE;
                    // Where the floor changes to the next cell's (a corridor's mouth, another room, another place): a
                    // plate across (a threshold, wider at a corridor's mouth) or a joint, so that it looks built.
                    // Where floors change along more than a doorway (a corridor open to a hall along its length: in
                    // the Werft a bright steel band ran down the picture), a dark joint alone.
                    auto changes = [&]( int ar, int ac, int d )
                    {
                        const Cell &a = cell( ar, ac ), &b = cell( ar + DR[d], ac + DC[d] );
                        ThemeE      at = theme( ar, ac ), bt = theme( ar + DR[d], ac + DC[d] );
                        return a.m_kind == CellE::FLOOR && b.m_kind == CellE::FLOOR && a.m_height == b.m_height &&
                               !naturalFloor( at ) && !naturalFloor( bt ) &&
                               ownFloorOf( ar, ac ) != ownFloorOf( ar + DR[d], ac + DC[d] );
                    };
                    for ( int d = 1; d <= 2 && !natural; ++d )
                    {
                        int         nr = r + DR[d], nc = c + DC[d];
                        const Cell &n = cell( nr, nc );
                        ThemeE      nth = theme( nr, nc );
                        int         sill = s.m_sill[(int)th] ? s.m_sill[(int)th] : s.m_sill[(int)nth];
                        if ( !sill || n.m_kind != CellE::FLOOR || n.m_height != h || naturalFloor( nth ) ||
                             ownFloorOf( nr, nc ) == ownFloor )
                            continue;
                        // How long the change runs along this edge (cells, both ways, up to four).
                        int run = 1;
                        for ( int sgn : { -1, 1 } )
                            for ( int k = 1;
                                  k <= 3 && changes( r + ( d == 1 ? sgn * k : 0 ), c + ( d == 2 ? sgn * k : 0 ), d );
                                  ++k )
                                ++run;
                        Vector3 at = { mid.x + DC[d] * CellSize * 0.5f, h - 0.001f, mid.z + DR[d] * CellSize * 0.5f };
                        if ( run > 2 )
                        {
                            metal.m_color = { 38, 40, 44, 255 };
                            metal.box( place( { at.x, h + 0.002f, at.z } ),
                                       { DC[d] ? 0.012f : CellSize * 0.5f, 0.003f, DR[d] ? 0.012f : CellSize * 0.5f } );
                            metal.m_color = WHITE;
                            continue;
                        }
                        bool  mouth = roomOf( nr, nc ) != roomOf( r, c ) &&
                                      ( roomKind( r, c ) == ROOM_CORRIDOR || roomKind( nr, nc ) == ROOM_CORRIDOR );
                        float across = mouth ? 0.18f : 0.08f;
                        MeshBuilder &plates = themed[pick( sill - 1, r, c, false ) * 2];
                        plates.box( place( at ),
                                    { DC[d] ? across : CellSize * 0.5f, 0.009f, DR[d] ? across : CellSize * 0.5f } );
                    }
                }
                if ( !natural && !m_sets && hashCell( r, c, 3 ) % 9 == 0 && m_pit[(size_t)r * m_cols + c] == PIT_NONE )
                    grate.box( place( { mid.x, h + 0.01f, mid.z } ), { 0.7f, 0.012f, 0.7f } );
                // Dry tufts on the dust out in the open (with air): in patches, more by the rock's foot; the second
                // half only on middle and high.
                if ( th == ThemeE::DUSK && s.m_blades >= 0 && outdoor( r, c ) && !m_vacuum )
                {
                    float patch = smoothNoise( { mid.x * 0.15f, 3.3f, mid.z * 0.15f }, 907u );
                    int   rocky = 0;
                    for ( int d = 0; d < 4; ++d ) rocky += cell( r + DR[d], c + DC[d] ).m_kind == CellE::ROCK;
                    int n = (int)Clamp( patch * 4.0f + 1.0f, 0.0f, 3.0f ) + rocky;
                    for ( int i = 0; i < n * 2; ++i )
                    {
                        int     salt = r * 16 + i;
                        Vector3 p = { x0 + 0.1f + 1.8f * hash01( salt, c, 912 ), h,
                                      z0 + 0.1f + 1.8f * hash01( salt, c, 913 ) };
                        float   tone = 0.75f + 0.3f * hash01( salt, c, 914 ), turn = 6.28f * hash01( salt, c, 915 );
                        // (Half as large again as the gardens' lawn tufts: dry grass stands in tall clumps.)
                        float w = 0.5f + 0.45f * hash01( salt, c, 916 ), t = 0.32f + 0.45f * hash01( salt, c, 917 );
                        MeshBuilder &to = i < n ? blades : lush;
                        to.m_color = { (unsigned char)( 240 * tone ), (unsigned char)( 205 * tone ),
                                       (unsigned char)( 140 * tone ), 255 };
                        for ( int k = 0; k < 2; ++k )
                        {
                            Vector3 e = { cosf( turn + k * PI * 0.5f ) * w * 0.5f, 0.0f,
                                          sinf( turn + k * PI * 0.5f ) * w * 0.5f };
                            to.card( { p.x - e.x, h + t, p.z - e.z }, { p.x + e.x, h + t, p.z + e.z },
                                     { p.x + e.x, h, p.z + e.z }, { p.x - e.x, h, p.z - e.z }, { 0.0f, 1.0f, 0.0f } );
                        }
                        to.m_color = WHITE;
                    }
                }
                if ( theme( r, c ) == ThemeE::HULL ) hullPlate( r, c, mid );
            }

            // Under a floor next to a shaft: the shaft's wall (in open space only the plate's edge and a rib).
            if ( k.m_kind != CellE::VOID && k.m_kind != CellE::GRATE && nearVoid( r, c ) && m_space )
            {
                metal.box( place( { mid.x, -0.9f, mid.z } ), { CellSize * 0.5f, 0.4f, CellSize * 0.5f } );
                if ( ( r + c ) % 2 == 0 ) metal.box( place( { mid.x, -2.0f, mid.z } ), { 0.15f, 0.7f, 0.15f } );
            }
            else if ( k.m_kind != CellE::VOID && k.m_kind != CellE::GRATE && nearVoid( r, c ) )
                rock.box( place( { mid.x, ( -PitDepth - 0.5f ) * 0.5f, mid.z } ),
                          { CellSize * 0.5f, ( PitDepth - 0.5f ) * 0.5f, CellSize * 0.5f } );

            fillCorners();

            float base = k.m_kind == CellE::FLOOR ? k.m_height : 0.0f;
            for ( int d = 0; d < 4; ++d )
            {
                int nr = r + DR[d];
                int nc = c + DC[d];
                if ( k.m_kind == CellE::FLOOR && isVoid( nr, nc ) )
                {
                    // A hazard stripe along the edge of a shaft.
                    Vector3 e = { mid.x + DC[d] * 0.82f, base + 0.008f, mid.z + DR[d] * 0.82f };
                    hazard.box( place( e ),
                                { DC[d] ? 0.18f : CellSize * 0.5f, 0.008f, DR[d] ? 0.18f : CellSize * 0.5f } );
                }
                if ( open( nr, nc ) ) continue;
                if ( sloped( nr, nc ) )
                {
                    // Sloped rock leans back from here: nothing hangs on it; stones at its foot.
                    if ( k.m_kind != CellE::VOID ) slopeFoot( r, c, d );
                    continue;
                }
                // A wall face: lining, ribs, pipes (as the zone's theme has them). A face whose end is cut off stays
                // plain; a niche's face stands back with it.
                Vector3 n = { (float)-DC[d], 0.0f, (float)-DR[d] };   // into this cell
                Vector3 face = { mid.x + DC[d] * CellSize * 0.5f, 0.0f, mid.z + DR[d] * CellSize * 0.5f };
                if ( nr >= 0 && nc >= 0 && nr < m_rows && nc < m_cols )
                {
                    size_t wallAt = (size_t)nr * m_cols + nc;
                    int    e = ( d + 2 ) % 4;
                    if ( m_cut[wallAt] & ( ( 1 << e ) | ( 1 << ( ( e + 1 ) % 4 ) ) ) ) continue;
                    if ( m_niche[wallAt] == e ) face = Vector3Subtract( face, Vector3Scale( n, NicheDepth ) );
                }
                if ( garden( nr, nc ) )
                {
                    // A hedge: no panels, ribs, pipes, posters or planters; low plants at its foot.
                    if ( k.m_kind == CellE::FLOOR && k.m_height == 0.0f ) hedgeFoot( r, c, d, *m_gardenKit );
                    continue;
                }
                if ( m_gardenKit && k.m_kind == CellE::FLOOR && k.m_height == 0.0f && theme( r, c ) == ThemeE::PARK &&
                     cell( nr, nc ).m_kind == CellE::ROCK )
                {
                    // A wall by a garden (a house's, the street's beyond): ivy down from its top now and then, low
                    // plants at its foot.
                    unsigned h = hashCell( r, c * 4 + d, 551 );
                    Vector3  away = { (float)-DC[d], 0.0f, (float)-DR[d] };
                    Vector3  rim = { mid.x + DC[d] * CellSize * 0.5f, m_wallHeight, mid.z + DR[d] * CellSize * 0.5f };
                    if ( h % 5 < 3 ) creeper( rim, away, m_wallHeight * ( 0.4f + 0.12f * ( h % 4 ) ), h, *m_gardenKit );
                    hedgeFoot( r, c, d, *m_gardenKit );
                }
                float yaw = DC[d] != 0 ? PI * 0.5f : 0.0f;   // a box's x along the face
                float y0 = k.m_kind == CellE::VOID ? -PitDepth + 2.0f : base;
                if ( theme( r, c ) == ThemeE::STREET && k.m_kind != CellE::VOID )
                {
                    front( r, c, d, face, n, yaw, base );
                    continue;
                }
                if ( theme( r, c ) == ThemeE::BAR && m_peaceful && DR[d] < 0 && k.m_kind == CellE::FLOOR &&
                     !( r == m_boardRow && c >= m_boardCol && c < m_boardCol + m_boardWidth ) )
                {
                    // Shelves of bottles on the back wall, the light coming through them.
                    const Vector4 glass[3] = { { 0.45f, 0.22f, 0.06f, 0.0f },
                                               { 0.12f, 0.3f, 0.1f, 0.0f },
                                               { 0.35f, 0.35f, 0.38f, 0.0f } };
                    for ( float y : { 1.35f, 2.05f } )
                    {
                        crate.m_color = { 70, 52, 40, 255 };
                        crate.box( place( { face.x, base + y, face.z + 0.36f } ), { 0.95f, 0.025f, 0.12f } );
                        crate.m_color = WHITE;
                        for ( int i = 0; i < 6; ++i )
                        {
                            unsigned hb = hashCell( r, c * 8 + i, (int)( y * 10.0f ) );
                            if ( hb % 5 == 0 ) continue;
                            float bh = 0.12f + ( hb >> 4 ) % 3 * 0.03f;
                            glows.push_back( { { face.x - 0.75f + i * 0.3f, base + y + 0.025f + bh, face.z + 0.36f },
                                               { 0.045f, bh, 0.045f },
                                               glass[( hb >> 8 ) % 3] } );
                        }
                    }
                }
                if ( k.m_kind != CellE::VOID && hash01( r, c, 11 + d ) < look.m_liningChance )
                {
                    Vector3      p = Vector3Add( face, Vector3Scale( n, 0.05f ) );
                    MeshBuilder &lining = theme( r, c ) == ThemeE::SHAFT ? rust : metal;
                    lining.m_color = look.m_lining;
                    lining.box( place( { p.x, y0 + 1.25f, p.z }, { 0.0f, yaw, 0.0f } ), { 0.93f, 1.15f, 0.04f } );
                    lining.m_color = WHITE;
                    if ( hash01( r, c, 21 + d ) < look.m_hazardChance )
                        hazard.box( place( { p.x + n.x * 0.02f, y0 + 0.15f, p.z + n.z * 0.02f }, { 0.0f, yaw, 0.0f } ),
                                    { 0.93f, 0.15f, 0.04f } );
                }
                // A face without a rib or shelves takes a decal (in front of the lining if it has one).
                bool shelved = theme( r, c ) == ThemeE::BAR && m_peaceful && DR[d] < 0;
                bool board = r == m_boardRow && c >= m_boardCol && c < m_boardCol + m_boardWidth;
                if ( k.m_kind == CellE::FLOOR && ( r + c ) % 2 != 0 && !shelved && !board )
                    m_faces.push_back(
                        { r, c, d, hash01( r, c, 11 + d ) < look.m_liningChance ? 0.1f : 0.025f, base } );
                if ( ( r + c ) % 2 == 0 )
                {
                    Vector3 p = Vector3Add( face, Vector3Scale( n, 0.12f ) );
                    float   bottom = k.m_kind == CellE::VOID ? -PitDepth : base;
                    metal.roundedBox( place( { p.x, ( bottom + m_wallHeight ) * 0.5f, p.z }, { 0.0f, yaw, 0.0f } ),
                                      { 0.18f, ( m_wallHeight - bottom ) * 0.5f, 0.12f }, 0.04f, 2 );
                }
                // Pipes along the face (they line up from cell to cell).
                Vector3 along = { DR[d] != 0 ? 1.0f : 0.0f, 0.0f, DC[d] != 0 ? 1.0f : 0.0f };
                Vector3 start = Vector3Subtract( face, Vector3Scale( along, CellSize * 0.5f ) );
                Matrix  axis = DR[d] != 0 ? MatrixRotateZ( -PI * 0.5f ) : MatrixRotateX( PI * 0.5f );
                rust.m_color = look.m_pipe;
                for ( int i = 0; i < ( m_bare >> (int)theme( r, c ) & 1u ? 0 : look.m_pipes ); ++i )
                {
                    // Two rows under the wall's top, one lower (as high as they were under 4.5 m walls).
                    float   top = m_wallHeight - base;
                    float   y = k.m_kind == CellE::VOID
                                    ? -2.0f - i * 0.45f
                                    : base + ( i == 2 ? fminf( 2.76f, top - 1.6f ) : top - 1.15f + i * 0.38f );
                    float   rad = i == 1 ? 0.07f : 0.11f;
                    Vector3 p = Vector3Add( start, Vector3Scale( n, 0.28f + rad ) );
                    rust.cylinder( MatrixMultiply( axis, MatrixTranslate( p.x, y, p.z ) ), rad, CellSize, 10 );
                }
                rust.m_color = WHITE;
                // Its fittings: what a wall of this place carries (none of it stands in the way).
                if ( k.m_kind == CellE::FLOOR && !shelved && !board )
                    if ( !( m_gallery[(size_t)r * m_cols + c] & ( 1 << d ) ) )
                        wallKit( r, c, d, face, n, base, look.m_walls, ( r + c ) % 2 != 0, kit );
            }

            // Across a street, every third column: a string of bulbs from house to house, now and then washing. (Not in a
            // street left bare: a memory's yard has its own lamps.)
            if ( theme( r, c ) == ThemeE::STREET && !( m_bare >> (int)ThemeE::STREET & 1u ) &&
                 k.m_kind == CellE::FLOOR && !open( r - 1, c ) && c % 3 == 1 )
            {
                int run = 0;
                while ( run < 9 && open( r + run, c ) ) ++run;
                if ( run >= 2 && run <= 8 )
                {
                    float za = r * CellSize + 0.1f, zb = ( r + run ) * CellSize - 0.1f, y = m_wallHeight - 0.35f;
                    auto  at = [&]( float t )
                    { return Vector3{ mid.x, y - 2.0f * t * ( 1.0f - t ), za + ( zb - za ) * t }; };
                    bool washing = hashCell( r, c, 131 ) % 3 == 0;
                    int  segs = run * 4;
                    for ( int i = 0; i < segs; ++i )
                        rod( metal, at( (float)i / segs ), at( (float)( i + 1 ) / segs ), 0.01f );
                    const Vector4 bulbs[3] = { { 9.0f, 5.5f, 2.0f, 0.0f },
                                               { 9.0f, 3.0f, 1.2f, 0.0f },
                                               { 7.0f, 6.5f, 4.0f, 0.0f } };
                    for ( int i = 1; i < segs; ++i )
                    {
                        Vector3 p = at( (float)i / segs );
                        if ( !washing )
                            glows.push_back( { { p.x, p.y - 0.06f, p.z }, { 0.045f, 0.06f, 0.045f }, bulbs[i % 3] } );
                        else if ( i % 2 )
                        {
                            drape.m_color = Washing[hashCell( r, c * 31 + i, 132 ) % 5];
                            float hang = 0.2f + 0.15f * hash01( r, c * 31 + i, 133 );
                            drape.box( place( { p.x, p.y - hang, p.z } ), { 0.01f, hang, 0.2f } );
                        }
                    }
                    drape.m_color = WHITE;
                    if ( !washing )
                    {
                        Vector3 m = at( 0.5f );
                        m_lights.push_back( { { m.x, m.y - 0.4f, m.z }, { 5.0f, 3.4f, 1.6f }, 6.0f, 0.0f } );
                    }
                }
            }

            // Props by the walls, as the theme has them. (Not in a room built to a plan: its role says what stands there.)
            if ( k.m_kind != CellE::FLOOR || k.m_height != 0.0f || k.m_trigger || nearVoid( r, c ) ||
                 nearMarker( r, c ) || ( m_sets && !m_roles.empty() && roomKind( r, c ) != ROOM_CORRIDOR ) )
                continue;
            int wall = -1, walk = 0;
            for ( int d = 0; d < 4; ++d )
            {
                if ( !open( r + DR[d], c + DC[d] ) && wall < 0 ) wall = d;
                if ( walkable( r + DR[d], c + DC[d] ) ) ++walk;
            }
            if ( wall < 0 || walk < 3 || hash01( r, c, 31 ) >= look.m_propChance * ( m_sets ? 0.25f : 1.0f ) ) continue;
            Vector3 n = { (float)-DC[wall], 0.0f, (float)-DR[wall] };
            Vector3 at = Vector3Subtract( mid, Vector3Scale( n, 0.35f ) );
            float   turn = hash01( r, c, 33 ) * 0.6f - 0.3f;
            switch ( theme( r, c ) )
            {
            case ThemeE::SERVICE:
                crate.roundedBox( place( { at.x, 0.42f, at.z }, { 0.0f, turn, 0.0f } ), { 0.5f, 0.42f, 0.45f }, 0.04f,
                                  2 );
                if ( hash01( r, c, 34 ) < 0.5f )
                    crate.roundedBox( place( { at.x, 1.08f, at.z }, { 0.0f, -turn, 0.0f } ), { 0.36f, 0.24f, 0.32f },
                                      0.04f, 2 );
                metal.box( place( { at.x, 0.42f, at.z }, { 0.0f, turn, 0.0f } ), { 0.52f, 0.05f, 0.47f } );
                m_props.push_back( { at, 0.6f } );
                break;
            case ThemeE::EXCHANGER:
                // A valve stand and a puddle of condensate.
                metal.cylinder( place( { at.x, 0.0f, at.z } ), 0.1f, 1.3f, 10 );
                rust.lathe( place( { at.x, 1.15f, at.z }, { PI * 0.5f, 0.0f, 0.0f } ),
                            { { 0.25f, -0.03f },
                              { 0.3f, -0.03f },
                              { 0.3f, -0.03f },
                              { 0.3f, 0.03f },
                              { 0.3f, 0.03f },
                              { 0.25f, 0.03f } },
                            16 );
                floor.m_color = { 30, 36, 46, 255 };
                floor.lathe( place( { mid.x, 0.006f, mid.z } ), { { 0.0f, 0.0f }, { 0.75f, 0.0f } }, 18 );
                floor.m_color = WHITE;
                m_props.push_back( { at, 0.25f } );
                break;
            case ThemeE::SHAFT:
                rust.lathe( place( { at.x, 0.0f, at.z }, { 0.0f, turn, PI * 0.5f } ),
                            { { 0.0f, -0.4f },
                              { 0.55f, -0.4f },
                              { 0.55f, -0.4f },
                              { 0.55f, -0.32f },
                              { 0.3f, -0.32f },
                              { 0.3f, 0.32f },
                              { 0.55f, 0.32f },
                              { 0.55f, 0.32f },
                              { 0.55f, 0.4f },
                              { 0.0f, 0.4f } },
                            18 );
                m_props.push_back( { at, 0.55f } );
                break;
            case ThemeE::COLDSTORE:
                foil.roundedBox( place( { at.x, 0.4f, at.z }, { 0.0f, turn, 0.0f } ), { 0.45f, 0.4f, 0.4f }, 0.12f, 3 );
                floor.m_color = { 235, 245, 255, 255 };
                floor.lathe( place( { mid.x + 0.3f, 0.006f, mid.z }, { 0.0f, turn, 0.0f } ),
                             { { 0.0f, 0.0f }, { 0.6f, 0.0f } }, 7 );
                floor.m_color = WHITE;
                m_props.push_back( { at, 0.55f } );
                break;
            case ThemeE::CARGO:
            {
                // What refugees carry: soft bags and bundles heaped by the wall, a small crate among them.
                const Color tint[4] = {
                    { 110, 120, 140, 255 }, { 140, 112, 82, 255 }, { 90, 110, 92, 255 }, { 150, 76, 66, 255 }
                };
                int bags = 2 + hashCell( r, c, 79 ) % 3;
                for ( int i = 0; i < bags; ++i )
                {
                    float   a = turn * 3.0f + i * 2.3f, d = 0.1f + 0.3f * hash01( r, c, 80 + i );
                    Vector3 half = { 0.22f + 0.14f * hash01( r, c, 86 + i ), 0.15f + 0.06f * hash01( r, c, 88 + i ),
                                     0.18f + 0.1f * hash01( r, c, 90 + i ) };
                    cloth.m_color = tint[hashCell( r, c, 84 + i ) % 4];
                    cloth.roundedBox(
                        place( { at.x + cosf( a ) * d, half.y + ( i == 3 ? 0.25f : 0.0f ), at.z + sinf( a ) * d },
                               { 0.15f * hash01( r, c, 92 + i ), a * 1.7f, 0.1f } ),
                        half, fminf( half.y, 0.13f ), 3 );
                }
                cloth.m_color = WHITE;
                if ( hashCell( r, c, 94 ) % 2 )
                    crate.roundedBox( place( { at.x - 0.25f, 0.22f, at.z + 0.1f }, { 0.0f, turn, 0.0f } ),
                                      { 0.24f, 0.22f, 0.2f }, 0.03f, 2 );
                m_props.push_back( { at, 0.6f } );
                break;
            }
            case ThemeE::GANGWAY:
            {
                // A locker against the wall.
                Vector3 l = Vector3Subtract( at, Vector3Scale( n, 0.2f ) );
                float   yaw = fabsf( n.x ) > 0.5f ? PI * 0.5f : 0.0f;
                metal.m_color = { 150, 160, 170, 255 };
                metal.roundedBox( place( { l.x, 1.0f, l.z }, { 0.0f, yaw, 0.0f } ), { 0.45f, 1.0f, 0.25f }, 0.03f, 2 );
                metal.m_color = WHITE;
                for ( int i = 0; i < 3; ++i )
                    rust.box( place( Vector3Add( { l.x, 1.6f - i * 0.08f, l.z }, Vector3Scale( n, 0.26f ) ),
                                     { 0.0f, yaw, 0.0f } ),
                              { 0.25f, 0.015f, 0.01f } );
                m_props.push_back( { l, 0.5f } );
                break;
            }
            case ThemeE::BRIDGE:
            {
                // A console against the wall: a desk, a slanted screen glowing, a seat before it.
                Vector3 l = Vector3Subtract( at, Vector3Scale( n, 0.1f ) );
                float   yaw = atan2f( n.x, n.z );
                metal.m_color = { 170, 178, 190, 255 };
                metal.roundedBox( place( { l.x, 0.45f, l.z }, { 0.0f, yaw, 0.0f } ), { 0.8f, 0.45f, 0.35f }, 0.04f, 2 );
                metal.roundedBox(
                    place( Vector3Add( { l.x, 1.15f, l.z }, Vector3Scale( n, -0.2f ) ), { -0.5f, yaw, 0.0f } ),
                    { 0.75f, 0.3f, 0.04f }, 0.02f, 2 );
                metal.m_color = WHITE;
                Vector3 screen = Vector3Add( { l.x, 1.15f, l.z }, Vector3Scale( n, -0.16f ) );
                bool    alarm = hashCell( r, c, 96 ) % 3 == 0;
                glows.push_back( { screen,
                                   { fabsf( n.x ) > 0.5f ? 0.02f : 0.65f, 0.22f, fabsf( n.z ) > 0.5f ? 0.02f : 0.65f },
                                   alarm ? Vector4{ 2.6f, 0.4f, 0.2f, 0.0f } : Vector4{ 0.35f, 1.4f, 2.2f, 0.0f } } );
                Vector3 seat = Vector3Add( l, Vector3Scale( n, 1.0f ) );
                rust.cylinder( place( { seat.x, 0.0f, seat.z } ), 0.06f, 0.45f, 8 );
                rust.roundedBox( place( { seat.x, 0.5f, seat.z }, { 0.0f, yaw, 0.0f } ), { 0.25f, 0.06f, 0.25f }, 0.03f,
                                 2 );
                m_props.push_back( { l, 0.6f } );
                break;
            }
            case ThemeE::BAR:
            {
                // A round table on one leg, two stools to sit at it.
                Vector3 t = Vector3Add( at, Vector3Scale( n, 0.25f ) );
                rust.cylinder( place( { t.x, 0.0f, t.z } ), 0.07f, 0.74f, 10 );
                crate.m_color = { 90, 64, 48, 255 };
                crate.lathe( place( { t.x, 0.74f, t.z } ),
                             { { 0.0f, 0.0f }, { 0.48f, 0.0f }, { 0.5f, 0.05f }, { 0.0f, 0.05f } }, 20 );
                crate.m_color = WHITE;
                for ( float side : { -1.0f, 1.0f } )
                {
                    float   a = turn + side * 1.2f;
                    Vector3 stool = { t.x + cosf( a ) * 0.8f, 0.0f, t.z + sinf( a ) * 0.8f };
                    rust.cylinder( place( stool ), 0.04f, 0.45f, 8 );
                    rust.lathe( place( { stool.x, 0.45f, stool.z } ),
                                { { 0.0f, 0.0f }, { 0.2f, 0.0f }, { 0.2f, 0.05f }, { 0.0f, 0.05f } }, 14 );
                    m_seats.push_back( { stool, atan2f( t.x - stool.x, t.z - stool.z ), 0.5f } );
                }
                // A lamp hanging low over it.
                rod( metal, { t.x, 2.37f, t.z }, { t.x, m_wallHeight, t.z }, 0.012f );
                rust.lathe( place( { t.x, 2.15f, t.z } ),
                            { { 0.0f, 0.22f }, { 0.08f, 0.22f }, { 0.28f, 0.0f }, { 0.26f, 0.0f } }, 16 );
                glows.push_back( { { t.x, 2.13f, t.z }, { 0.1f, 0.02f, 0.1f }, { 8.0f, 5.0f, 2.0f, 0.0f } } );
                m_lights.push_back( { { t.x, 1.9f, t.z }, { 9.0f, 5.5f, 2.2f }, 4.5f, 0.0f } );
                m_props.push_back( { t, 0.6f } );
                break;
            }
            case ThemeE::STREET:
            {
                unsigned h = hashCell( r, c, 140 );
                float    yaw = fabsf( n.x ) > 0.5f ? PI * 0.5f : 0.0f;
                switch ( h % 5 )
                {
                case 0:
                    // A tub of greens.
                    rust.m_color = { 150, 90, 60, 255 };
                    rust.lathe( place( { at.x, 0.0f, at.z } ),
                                { { 0.0f, 0.0f }, { 0.3f, 0.0f }, { 0.38f, 0.55f }, { 0.34f, 0.55f }, { 0.0f, 0.5f } },
                                16 );
                    rust.m_color = WHITE;
                    for ( int i = 0; i < 7; ++i )
                    {
                        float a = i * 0.9f + turn;
                        cloth.m_color = { 55, (unsigned char)( 95 + i * 9 ), 45, 255 };
                        cloth.roundedBox(
                            place( { at.x + cosf( a ) * 0.15f, 0.75f + ( i % 3 ) * 0.12f, at.z + sinf( a ) * 0.15f },
                                   { 0.4f, a, 0.5f } ),
                            { 0.08f, 0.3f, 0.03f }, 0.02f, 2 );
                    }
                    cloth.m_color = WHITE;
                    m_props.push_back( { at, 0.42f } );
                    break;
                case 1:
                    // Crates and a couple of bags.
                    crate.roundedBox( place( { at.x, 0.38f, at.z }, { 0.0f, turn, 0.0f } ), { 0.45f, 0.38f, 0.4f },
                                      0.04f, 2 );
                    cloth.m_color = { 50, 52, 56, 255 };
                    for ( int i = 0; i < 2; ++i )
                        cloth.roundedBox( place( { at.x + ( i ? 0.5f : -0.5f ) * ( 1.0f - fabsf( n.x ) ), 0.25f,
                                                   at.z + ( i ? 0.5f : -0.5f ) * ( 1.0f - fabsf( n.z ) ) },
                                                 { 0.1f, turn * 2.0f + i, 0.0f } ),
                                          { 0.25f, 0.25f, 0.22f }, 0.15f, 3 );
                    cloth.m_color = WHITE;
                    m_props.push_back( { at, 0.6f } );
                    break;
                case 2:
                    // A bench along the wall.
                    metal.m_color = { 90, 80, 70, 255 };
                    metal.box( place( { at.x, 0.45f, at.z }, { 0.0f, yaw, 0.0f } ), { 0.8f, 0.04f, 0.25f } );
                    for ( float u : { -0.65f, 0.65f } )
                        metal.box(
                            place( { at.x + u * ( 1.0f - fabsf( n.x ) ), 0.22f, at.z + u * ( 1.0f - fabsf( n.z ) ) },
                                   { 0.0f, yaw, 0.0f } ),
                            { 0.04f, 0.22f, 0.22f } );
                    metal.m_color = WHITE;
                    m_props.push_back( { at, 0.45f } );
                    break;
                case 3:
                {
                    // A vending machine, its front lit.
                    Vector3 l = Vector3Subtract( at, Vector3Scale( n, 0.15f ) );
                    metal.m_color = h & 64 ? Color{ 130, 45, 40, 255 } : Color{ 40, 100, 110, 255 };
                    metal.roundedBox( place( { l.x, 1.0f, l.z }, { 0.0f, yaw, 0.0f } ), { 0.45f, 1.0f, 0.35f }, 0.03f,
                                      2 );
                    metal.m_color = WHITE;
                    Vector3 panel = Vector3Add( l, Vector3Scale( n, 0.36f ) );
                    glows.push_back(
                        { { panel.x, 1.25f, panel.z },
                          { fabsf( n.x ) > 0.5f ? 0.012f : 0.34f, 0.55f, fabsf( n.z ) > 0.5f ? 0.012f : 0.34f },
                          { 1.4f, 1.7f, 2.1f, 0.0f } } );
                    m_lights.push_back( { Vector3Add( { panel.x, 1.2f, panel.z }, Vector3Scale( n, 0.6f ) ),
                                          { 2.0f, 2.6f, 3.4f },
                                          3.0f,
                                          0.0f } );
                    m_props.push_back( { l, 0.5f } );
                    break;
                }
                default:
                    // Water drums.
                    for ( int i = 0; i < 2; ++i )
                    {
                        float   a = turn + i * 2.6f;
                        Vector3 b = { at.x + cosf( a ) * 0.3f, 0.0f, at.z + sinf( a ) * 0.3f };
                        rust.m_color = i ? Color{ 70, 100, 120, 255 } : Color{ 160, 150, 140, 255 };
                        rust.lathe( place( b ), { { 0.0f, 0.0f }, { 0.3f, 0.0f }, { 0.3f, 0.95f }, { 0.0f, 0.95f } },
                                    14 );
                    }
                    rust.m_color = WHITE;
                    m_props.push_back( { at, 0.6f } );
                    break;
                }
                break;
            }
            case ThemeE::ICE:
                // A pump housing on the ice, or a pillar of pressure ice.
                if ( hash01( r, c, 35 ) < 0.5f )
                {
                    box.m_color = { 220, 205, 185, 255 };
                    box.box( place( { at.x, 0.6f, at.z }, { 0.0f, turn, 0.0f } ), { 0.55f, 0.6f, 0.45f } );
                    box.m_color = WHITE;
                    rust.cylinder( place( { at.x, 1.2f, at.z } ), 0.12f, 0.9f, 10 );
                }
                else
                {
                    rock.m_color = { 205, 230, 248, 255 };
                    rock.roundedBox( place( { at.x, 0.9f, at.z }, { 0.15f, turn, 0.1f } ), { 0.4f, 0.9f, 0.35f }, 0.2f,
                                     2 );
                    rock.m_color = WHITE;
                }
                m_props.push_back( { at, 0.6f } );
                break;
            case ThemeE::DECK:
            case ThemeE::STATION:
            {
                // A tank on a cradle; at the station its band glows with the heat it carries.
                bool st = theme( r, c ) == ThemeE::STATION;
                metal.cylinder( place( { at.x, 0.0f, at.z } ), 0.48f, 1.5f, 14 );
                ( st ? hazard : rust ).cylinder( place( { at.x, 1.5f, at.z } ), 0.5f, 0.12f, 14 );
                if ( st )
                    glows.push_back( { { at.x, 0.8f, at.z }, { 0.49f, 0.06f, 0.49f }, { 5.0f, 1.8f, 0.3f, 0.0f } } );
                m_props.push_back( { at, 0.6f } );
                break;
            }
            case ThemeE::DUSK:
            case ThemeE::SNOW:
            {
                // Boulders: warm stone in the dusk, black rock in the snow; out in the open on a low mound of the ground.
                if ( outside )
                {
                    ground.m_color = look.m_floor;
                    ground.blob( place( { at.x, -0.03f, at.z }, { 0.0f, turn, 0.0f } ), { 0.85f, 0.17f, 0.75f }, 0.25f,
                                 hashCell( r, c, 39 ), 5 );
                    ground.m_color = WHITE;
                }
                rock.m_color = theme( r, c ) == ThemeE::DUSK ? Color{ 170, 115, 85, 255 } : Color{ 60, 64, 74, 255 };
                for ( int i = 0; i < 3; ++i )
                {
                    float a = turn + i * 2.1f, d = 0.15f + 0.15f * i;
                    rock.roundedBox( place( { at.x + cosf( a ) * d, 0.25f + 0.1f * i, at.z + sinf( a ) * d },
                                            { a, a * 0.7f, 0.3f } ),
                                     { 0.35f - 0.07f * i, 0.28f, 0.3f }, 0.12f, 2 );
                }
                rock.m_color = WHITE;
                m_props.push_back( { at, 0.55f } );
                break;
            }
            case ThemeE::PODS:
            {
                // A pod against the wall, upright: frosted, its window lit.
                crate.m_color = { 225, 230, 236, 255 };
                crate.roundedBox( place( { at.x, 1.0f, at.z } ), { 0.45f, 1.0f, 0.4f }, 0.25f, 3 );
                crate.m_color = WHITE;
                glows.push_back( { Vector3Add( { at.x, 1.25f, at.z }, Vector3Scale( n, 0.41f ) ),
                                   { fabsf( n.z ) > 0.5f ? 0.25f : 0.01f, 0.4f, fabsf( n.x ) > 0.5f ? 0.25f : 0.01f },
                                   { 0.4f, 1.6f, 4.0f, 0.0f } } );
                m_props.push_back( { at, 0.55f } );
                break;
            }
            case ThemeE::HOLD:
                box.box( place( { at.x, 0.55f, at.z }, { 0.0f, turn, 0.0f } ), { 0.6f, 0.55f, 0.6f } );
                m_props.push_back( { at, 0.6f } );
                break;
            case ThemeE::PARK:
            {
                // A tree: a trunk, a crown of leaves; now and then a bench instead. In a garden one of the bred ones.
                if ( hash01( r, c, 35 ) < 0.7f && m_gardenKit )
                {
                    static const PlantE Kinds[4] = { PlantE::PARASOL, PlantE::LANTERN, PlantE::ORBS, PlantE::SPIRAL };
                    unsigned            h = hashCell( r, c, 36 );
                    plant( Kinds[h % 4], at, 0.7f + 0.15f * hash01( r, c, 37 ), h, *m_gardenKit );
                    m_props.push_back( { at, 0.35f } );
                }
                else if ( hash01( r, c, 35 ) < 0.7f )
                {
                    rust.m_color = { 110, 80, 60, 255 };
                    rust.cylinder( place( { at.x, 0.0f, at.z } ), 0.16f, 2.2f, 10 );
                    rust.m_color = WHITE;
                    cloth.m_color = hashCell( r, c, 36 ) % 2 ? Color{ 70, 120, 55, 255 } : Color{ 96, 136, 60, 255 };
                    cloth.roundedBox( place( { at.x, 2.9f, at.z }, { 0.0f, turn, 0.0f } ), { 1.1f, 0.9f, 1.0f }, 0.6f,
                                      3 );
                    cloth.roundedBox( place( { at.x + 0.4f, 3.5f, at.z - 0.2f } ), { 0.7f, 0.6f, 0.7f }, 0.45f, 3 );
                    cloth.m_color = WHITE;
                    m_props.push_back( { at, 0.35f } );
                }
                else
                {
                    float yaw = atan2f( n.x, n.z );
                    crate.m_color = { 150, 110, 76, 255 };
                    crate.box( place( { at.x, 0.45f, at.z }, { 0.0f, yaw, 0.0f } ), { 0.8f, 0.04f, 0.25f } );
                    crate.m_color = WHITE;
                    metal.box( place( { at.x, 0.22f, at.z }, { 0.0f, yaw, 0.0f } ), { 0.7f, 0.22f, 0.04f } );
                    m_props.push_back( { at, 0.5f } );
                }
                break;
            }
            case ThemeE::CLINIC:
                // A plant in a white pot.
                crate.m_color = { 238, 238, 236, 255 };
                crate.cylinder( place( { at.x, 0.0f, at.z } ), 0.3f, 0.55f, 14 );
                crate.m_color = WHITE;
                cloth.m_color = { 80, 130, 70, 255 };
                cloth.roundedBox( place( { at.x, 1.0f, at.z }, { 0.0f, turn, 0.0f } ), { 0.45f, 0.5f, 0.45f }, 0.3f,
                                  2 );
                cloth.m_color = WHITE;
                m_props.push_back( { at, 0.4f } );
                break;
            case ThemeE::ARENA:
            {
                // A banner on a pole, the colours of a house that dies for fun.
                metal.cylinder( place( { at.x, 0.0f, at.z } ), 0.06f, 4.2f, 8 );
                drape.m_color = Washing[hashCell( r, c, 37 ) % 5];
                drape.box( place( Vector3Add( { at.x, 3.1f, at.z }, Vector3Scale( n, 0.1f ) ),
                                  { 0.0f, atan2f( n.x, n.z ) + PI * 0.5f, 0.0f } ),
                           { 0.5f, 0.95f, 0.02f } );
                drape.m_color = WHITE;
                m_props.push_back( { at, 0.3f } );
                break;
            }
            case ThemeE::YARD:
            case ThemeE::CONTAINER:
                // A stack of girders, yellow; a welding rig with its arc.
                hazard.box( place( { at.x, 0.2f, at.z }, { 0.0f, turn, 0.0f } ), { 0.9f, 0.2f, 0.25f } );
                hazard.box( place( { at.x, 0.55f, at.z }, { 0.0f, turn + 0.2f, 0.0f } ), { 0.85f, 0.15f, 0.22f } );
                if ( hash01( r, c, 35 ) < 0.4f )
                    glows.push_back( { { at.x, 0.95f, at.z }, { 0.06f, 0.06f, 0.06f }, { 6.0f, 6.5f, 9.0f, 0.0f } } );
                m_props.push_back( { at, 0.6f } );
                break;
            case ThemeE::CRYO:
            case ThemeE::SERVER:
            {
                // A tall cabinet of computers, its lights in rows.
                bool cryo = theme( r, c ) == ThemeE::CRYO;
                metal.m_color = cryo ? Color{ 196, 214, 234, 255 } : Color{ 64, 68, 78, 255 };
                metal.box( place( { at.x, 1.2f, at.z }, { 0.0f, atan2f( n.x, n.z ), 0.0f } ), { 0.55f, 1.2f, 0.4f } );
                metal.m_color = WHITE;
                Vector3 face = Vector3Add( { at.x, 0.0f, at.z }, Vector3Scale( n, 0.41f ) );
                for ( int i = 0; i < 5; ++i )
                    glows.push_back(
                        { { face.x, 0.5f + i * 0.38f, face.z },
                          { fabsf( n.z ) > 0.5f ? 0.4f : 0.01f, 0.02f, fabsf( n.x ) > 0.5f ? 0.4f : 0.01f },
                          cryo ? Vector4{ 0.4f, 1.5f, 4.0f, 0.0f } : Vector4{ 0.3f, 2.6f, 1.0f, 0.0f } } );
                m_props.push_back( { at, 0.6f } );
                break;
            }
            case ThemeE::PRISON:
                // Bars of a cell against the wall.
                for ( int i = -3; i <= 3; ++i )
                {
                    Vector3 side = { n.z, 0.0f, -n.x };
                    Vector3 b = Vector3Add( at, Vector3Scale( side, i * 0.22f ) );
                    rust.cylinder( place( { b.x, 0.0f, b.z } ), 0.03f, 2.4f, 6 );
                }
                m_props.push_back( { at, 0.5f } );
                break;
            case ThemeE::FURNACE:
                // A crucible, its rim glowing with what it held.
                rust.lathe(
                    place( { at.x, 0.0f, at.z } ),
                    { { 0.0f, 0.0f }, { 0.45f, 0.0f }, { 0.6f, 0.9f }, { 0.5f, 0.9f }, { 0.4f, 0.2f }, { 0.0f, 0.2f } },
                    16 );
                glows.push_back( { { at.x, 0.85f, at.z }, { 0.42f, 0.02f, 0.42f }, { 9.0f, 3.0f, 0.5f, 0.0f } } );
                m_props.push_back( { at, 0.6f } );
                break;
            case ThemeE::NET:
                // A chair someone remembers, a lamp from a kitchen.
                crate.m_color = { 180, 140, 100, 255 };
                crate.box( place( { at.x, 0.45f, at.z } ), { 0.22f, 0.03f, 0.22f } );
                crate.box( place( Vector3Add( { at.x, 0.75f, at.z }, Vector3Scale( n, -0.2f ) ) ),
                           { 0.22f, 0.3f, 0.03f } );
                crate.m_color = WHITE;
                glows.push_back( { { at.x, 2.2f, at.z }, { 0.15f, 0.08f, 0.15f }, { 4.0f, 3.2f, 2.0f, 0.0f } } );
                m_props.push_back( { at, 0.35f } );
                break;
            case ThemeE::MOON:
            case ThemeE::HALL:
            {
                if ( outside )
                {
                    ground.m_color = look.m_floor;
                    ground.blob( place( { at.x, -0.03f, at.z }, { 0.0f, turn, 0.0f } ), { 0.85f, 0.17f, 0.75f }, 0.25f,
                                 hashCell( r, c, 39 ), 5 );
                    ground.m_color = WHITE;
                }
                rock.m_color =
                    theme( r, c ) == ThemeE::MOON ? Color{ 120, 118, 114, 255 } : Color{ 140, 128, 116, 255 };
                for ( int i = 0; i < 3; ++i )
                {
                    float a = turn + i * 2.1f, d = 0.15f + 0.15f * i;
                    rock.roundedBox( place( { at.x + cosf( a ) * d, 0.25f + 0.1f * i, at.z + sinf( a ) * d },
                                            { a, a * 0.7f, 0.3f } ),
                                     { 0.35f - 0.07f * i, 0.28f, 0.3f }, 0.12f, 2 );
                }
                rock.m_color = look.m_rock;
                m_props.push_back( { at, 0.55f } );
                break;
            }
            case ThemeE::ALIEN:
            {
                // A crystal node grown out of the wall's foot, a faint light inside it.
                rock.m_color = { 30, 32, 40, 255 };
                rock.roundedBox( place( { at.x, 0.7f, at.z }, { 0.2f, turn * 3.0f, 0.15f } ), { 0.3f, 0.7f, 0.25f },
                                 0.12f, 2 );
                rock.m_color = WHITE;
                glows.push_back( { { at.x, 0.7f, at.z }, { 0.08f, 0.45f, 0.08f }, { 0.4f, 1.2f, 2.0f, 0.0f } } );
                m_props.push_back( { at, 0.5f } );
                break;
            }
            case ThemeE::WORKS:
            default:
                if ( hash01( r, c, 35 ) < 0.5f )
                {
                    // Barrels.
                    for ( int i = 0; i < 3; ++i )
                    {
                        float   a = turn + i * 2.1f;
                        Vector3 b = { at.x + cosf( a ) * 0.32f, 0.0f, at.z + sinf( a ) * 0.32f };
                        ( i == 1 ? hazard : rust )
                            .lathe( place( b ),
                                    { { 0.0f, 0.0f },
                                      { 0.28f, 0.0f },
                                      { 0.28f, 0.0f },
                                      { 0.3f, 0.45f },
                                      { 0.28f, 0.9f },
                                      { 0.28f, 0.9f },
                                      { 0.0f, 0.9f } },
                                    14 );
                    }
                    m_props.push_back( { at, 0.65f } );
                }
                else
                {
                    // A heap of scrap.
                    for ( int i = 0; i < 9; ++i )
                    {
                        float a = hash01( r, c, 40 + i ) * 6.28f, d = hash01( r, c, 50 + i ) * 0.45f;
                        rust.box( place( { at.x + cosf( a ) * d, 0.12f + ( i % 3 ) * 0.14f, at.z + sinf( a ) * d },
                                         { hash01( r, c, 60 + i ), a, hash01( r, c, 70 + i ) } ),
                                  { 0.18f, 0.06f, 0.12f } );
                    }
                    m_props.push_back( { at, 0.55f } );
                }
                break;
            }
        }

    // Markers that are only scenery: lamps, vents, the bodies.
    for ( const Marker &m : m_markers )
    {
        Vector3 p = m.m_pos;
        if ( m.m_kind == 'R' || m.m_kind == 'A' )
        {
            // The wall it hangs on: the first of north, east, south, west. Where the dark does not count (in the dark
            // the lamps' places decide who is seen, Game::heroLit) one the camera sees from the side first, east or
            // west, then north (phase F2: on a north wall a lamp hung at the picture's top edge or above it).
            int       wall = -1;
            const int order[2][4] = { { 0, 1, 2, 3 }, { 1, 3, 0, 2 } };
            for ( int k = 0; k < 4 && wall < 0; ++k )
            {
                int d = order[m_dark ? 0 : 1][k];
                if ( !open( m.m_row + DR[d], m.m_col + DC[d] ) ) wall = d;
            }
            bool    red = m.m_kind == 'R';
            Vector3 at;
            Vector3 n = { 0.0f, 0.0f, 1.0f };
            if ( wall >= 0 )
            {
                // Lower than before (2.6 m, a red one 3.0): a lamp the camera sees, not one at the picture's top.
                n = { (float)-DC[wall], 0.0f, (float)-DR[wall] };
                float high = wall == 0 ? ( red ? 2.4f : 2.15f ) : ( red ? 2.7f : 2.35f );
                at = { p.x + DC[wall] * ( CellSize * 0.5f - 0.18f ), p.y + fminf( high, m_wallHeight - p.y - 0.35f ),
                       p.z + DR[wall] * ( CellSize * 0.5f - 0.18f ) };
                // Sloped rock leans back from there: the lamp on a post.
                if ( sloped( m.m_row + DR[wall], m.m_col + DC[wall] ) )
                    metal.box( place( { at.x, ( p.y + at.y ) * 0.5f, at.z } ),
                               { 0.035f, ( at.y - p.y ) * 0.5f, 0.035f } );
            }
            else
            {
                at = { p.x, p.y + 2.4f, p.z };
                metal.box( place( { p.x, p.y + 1.2f, p.z } ), { 0.04f, 1.2f, 0.04f } );
                for ( int i = 0; i < 3; ++i )
                {
                    float a = i * 2.094f;
                    metal.box(
                        place( { p.x + cosf( a ) * 0.35f, p.y + 0.3f, p.z + sinf( a ) * 0.35f }, { 0.0f, -a, 0.6f } ),
                        { 0.03f, 0.4f, 0.03f } );
                }
            }
            float   yaw = fabsf( n.x ) > 0.5f ? PI * 0.5f : 0.0f;
            Vector4 glow = red ? Vector4{ 9.0f, 0.6f, 0.2f, 0.0f } : Vector4{ 8.5f, 4.9f, 1.8f, 0.0f };
            // The lamp's colour follows the zone: cold light in the exchangers and the cold store.
            ThemeE  t = theme( m.m_row, m.m_col );
            Vector3 colour = red ? Vector3{ 30.0f, 3.4f, 1.4f } : Vector3{ 34.0f, 21.0f, 8.5f };
            if ( !red && ( t == ThemeE::EXCHANGER || t == ThemeE::COLDSTORE ) ) colour = { 18.0f, 26.0f, 36.0f };
            // A place with a palette: its key light, its accent where a red lamp hung, as bright as those.
            if ( m_hasPalette )
            {
                auto        sec = m_sections.find( sectionAt( m.m_row, m.m_col ) );
                const bool  own = sec != m_sections.end() && !sec->second.m_lamp.empty();
                std::string key = own ? sec->second.m_lamp : "key";
                float       gain = own ? sec->second.m_gain : 1.0f;
                // (A room's own light before its section's, and no red lamps among it.)
                const bool ofRoom = roomLamp( m.m_row, m.m_col, key, gain );
                colour = red && !ofRoom ? Vector3Scale( lampColour( "accent" ), own ? 5.0f : 9.0f )
                                        : Vector3Scale( lampColour( key ), ( red ? 14.0f : 23.0f ) * gain );
                glow = { colour.x * 0.26f, colour.y * 0.26f, colour.z * 0.26f, 0.0f };
            }
            // A street's lantern lights a lane, not a hall: under half a work lamp's light (phase F5: by Velm's light
            // plaster fronts and street floor it blew out to white).
            if ( dressGroup( t ) == 1 ) colour = Vector3Scale( colour, 0.45f );
            unsigned h = hashCell( m.m_row, m.m_col, 5 );
            // On a wall a lamp of the place's own kind with its cone of light in the haze (a steady one: a failing
            // lamp's cone would stay lit while it goes dark); on a pole or out in the open the old housing. Where the
            // place runs pipes along its walls, out in front of them (phase F4: at 2.35 m it hung between their rows,
            // which reach half a metre out, and from above one saw the pipes, not the lamp).
            float reach = Looks[(int)t].m_pipes > 0 && !( m_bare >> (int)t & 1u ) ? 0.36f : 0.0f;
            if ( wall < 0 || sloped( m.m_row + DR[wall], m.m_col + DC[wall] ) ||
                 !lamp( at, n, t, glow, colour, h % 4 != 0, kit, reach ) )
            {
                metal.roundedBox( place( at, { 0.0f, yaw, 0.0f } ), { 0.2f, 0.16f, 0.1f }, 0.04f, 2 );
                glows.push_back( { Vector3Add( at, Vector3Scale( n, 0.1f ) ),
                                   { fabsf( n.x ) > 0.5f ? 0.02f : 0.15f, 0.1f, fabsf( n.z ) > 0.5f ? 0.02f : 0.15f },
                                   glow } );
            }
            m_lights.push_back(
                { Vector3Add( at, Vector3Scale( n, 0.6f ) ), colour, red ? 10.0f : 12.5f, h % 4 == 0 ? 0.7f : 0.0f } );
        }
        else if ( m.m_kind == 'V' )
        {
            grate.box( place( { p.x, p.y + 0.02f, p.z } ), { 0.6f, 0.02f, 0.6f } );
            rust.cylinder( place( { p.x, p.y, p.z } ), 0.45f, 0.01f, 16 );
        }
        else if ( m.m_kind == 'K' )
        {
            // The bodies, wrapped in thermal foil, stacked neatly against the wall on a pallet.
            metal.box( place( { p.x, p.y + 0.08f, p.z - 0.2f } ), { 1.0f, 0.08f, 0.7f } );
            for ( int i = 0; i < 7; ++i )
            {
                int   layer = i < 3 ? 0 : ( i < 5 ? 1 : 2 );
                int   slot = i < 3 ? i : ( i < 5 ? i - 3 : i - 5 );
                float x = p.x - 0.9f + 0.6f * slot + 0.3f * layer;
                float y = p.y + 0.32f + layer * 0.34f;
                foil.roundedBox( place( { x, y, p.z - 0.2f }, { 0.0f, 0.0f, 0.04f * ( slot - 1 ) } ),
                                 { 0.27f, 0.16f, 0.88f }, 0.12f, 3 );
            }
        }
        else if ( m.m_kind == 'M' )
        {
            // A market stall against the wall: goods on a table under a striped awning on two poles, a bulb under it.
            int wall = -1;
            for ( int d = 0; d < 4 && wall < 0; ++d )
                if ( !open( m.m_row + DR[d], m.m_col + DC[d] ) ) wall = d;
            Vector3 n = wall >= 0 ? Vector3{ (float)-DC[wall], 0.0f, (float)-DR[wall] } : Vector3{ 0.0f, 0.0f, 1.0f };
            Vector3 along = { fabsf( n.z ) > 0.5f ? 1.0f : 0.0f, 0.0f, fabsf( n.z ) > 0.5f ? 0.0f : 1.0f };
            float   yaw = fabsf( n.x ) > 0.5f ? PI * 0.5f : 0.0f;
            Vector3 t = Vector3Subtract( p, Vector3Scale( n, 0.25f ) );
            crate.m_color = { 95, 72, 55, 255 };
            crate.box( place( { t.x, 0.42f, t.z }, { 0.0f, yaw, 0.0f } ), { 0.9f, 0.42f, 0.38f } );
            crate.m_color = WHITE;
            const Color goods[5] = { { 170, 60, 40, 255 },
                                     { 90, 140, 60, 255 },
                                     { 200, 160, 60, 255 },
                                     { 120, 90, 150, 255 },
                                     { 210, 120, 50, 255 } };
            for ( int i = 0; i < 6; ++i )
            {
                unsigned hg = hashCell( m.m_row, m.m_col * 7 + i, 150 );
                cloth.m_color = goods[hg % 5];
                Vector3 g = Vector3Add( t, Vector3Scale( along, -0.7f + i * 0.28f ) );
                cloth.roundedBox( place( { g.x, 0.92f, g.z }, { 0.0f, yaw + ( hg >> 4 ) % 7 * 0.2f, 0.0f } ),
                                  { 0.12f, 0.08f, 0.16f }, 0.06f, 2 );
            }
            cloth.m_color = WHITE;
            Vector3 lip = Vector3Add( p, Vector3Scale( n, 0.55f ) );
            for ( float u : { -0.95f, 0.95f } )
            {
                Vector3 pole = Vector3Add( lip, Vector3Scale( along, u ) );
                rod( metal, { pole.x, 0.0f, pole.z }, { pole.x, 2.3f, pole.z }, 0.03f );
            }
            Vector3 back = Vector3Subtract( p, Vector3Scale( n, CellSize * 0.5f - 0.05f ) );
            back.y = 2.65f;
            lip.y = 2.3f;
            Vector3 z = Vector3Normalize( Vector3Subtract( lip, back ) );
            Color   stripe =
                hashCell( m.m_row, m.m_col, 151 ) % 2 ? Color{ 200, 80, 60, 255 } : Color{ 70, 125, 155, 255 };
            for ( int i = 0; i < 7; ++i )
            {
                Vector3 off = Vector3Scale( along, -0.9f + i * 0.3f );
                Vector3 a = Vector3Add( back, off ), e = Vector3Add( lip, off );
                drape.m_color = i % 2 ? Color{ 235, 225, 205, 255 } : stripe;
                drape.box( frame( along, Vector3CrossProduct( z, along ), z, Vector3Lerp( a, e, 0.5f ) ),
                           { 0.15f, 0.015f, Vector3Distance( a, e ) * 0.5f } );
            }
            drape.m_color = WHITE;
            glows.push_back( { { p.x, 2.2f, p.z }, { 0.06f, 0.06f, 0.06f }, { 9.0f, 5.5f, 2.0f, 0.0f } } );
            m_lights.push_back( { { p.x, 1.9f, p.z }, { 8.0f, 5.0f, 2.0f }, 4.5f, 0.0f } );
            m_props.push_back( { t, 0.9f } );
        }
    }

    // The harvest board: a slate on the north wall of its cells, framed, two lamps above it.
    if ( m_boardRow >= 0 )
    {
        // Under the wall's top with its lamps, its foot a metre over the floor.
        float w = m_boardWidth * CellSize - 0.6f, h = fminf( fminf( w * 0.5f, 3.2f ), m_wallHeight - 1.75f );
        float x = ( m_boardCol + m_boardWidth * 0.5f ) * CellSize, z = m_boardRow * CellSize + 0.36f,
              y = fminf( 3.0f, m_wallHeight - 0.75f - h * 0.5f );
        metal.box( place( { x, y, z - 0.05f } ), { w * 0.5f + 0.1f, h * 0.5f + 0.1f, 0.04f } );
        m_boardCorner[0] = { x - w * 0.5f, y + h * 0.5f, z };
        m_boardCorner[1] = { x + w * 0.5f, y + h * 0.5f, z };
        m_boardCorner[2] = { x + w * 0.5f, y - h * 0.5f, z };
        m_boardCorner[3] = { x - w * 0.5f, y - h * 0.5f, z };
        for ( float side : { -0.3f, 0.3f } )
        {
            Vector3 lamp = { x + side * w, y + h * 0.5f + 0.3f, z + 0.3f };
            metal.box( place( lamp ), { 0.25f, 0.05f, 0.12f } );
            glows.push_back(
                { Vector3Add( lamp, { 0.0f, -0.05f, 0.0f } ), { 0.2f, 0.01f, 0.08f }, { 6.0f, 4.5f, 2.5f, 0.0f } } );
            m_lights.push_back( { Vector3Add( lamp, { 0.0f, -0.3f, 0.5f } ), { 9.0f, 7.0f, 4.5f }, 4.0f, 0.0f } );
        }
    }

    // Signs: on the wall north of their cell (the camera sees those faces), else on two posts facing the camera (and
    // by a garden's low edge, which has no wall to hang them on).
    for ( const auto &req : m_signRequests )
    {
        int     r = req.second.first, c = req.second.second;
        Vector3 mid = centre( r, c );
        float   w = 2.4f, h = w * 9.0f / 21.0f;
        Sign    sign;
        sign.m_texture = req.first;
        float z, y;
        if ( !open( r - 1, c ) && !garden( r - 1, c ) && !sloped( r - 1, c ) )
        {
            z = r * CellSize + 0.34f;   // in front of the ribs
            y = mid.y + fminf( 2.75f, m_wallHeight - mid.y - h * 0.5f - 0.35f );
            metal.box( place( { mid.x, y, z - 0.04f } ), { w * 0.5f + 0.06f, h * 0.5f + 0.06f, 0.03f } );
            for ( float side : { -1.0f, 1.0f } )
                metal.box( place( { mid.x + side * ( w * 0.5f - 0.2f ), y, z - 0.2f } ), { 0.04f, 0.04f, 0.16f } );
        }
        else
        {
            z = mid.z;
            y = mid.y + 2.0f;
            for ( float side : { -1.0f, 1.0f } )
                metal.box( place( { mid.x + side * ( w * 0.5f - 0.15f ), y * 0.5f, z - 0.06f } ),
                           { 0.05f, y * 0.5f, 0.05f } );
            metal.box( place( { mid.x, y, z - 0.05f } ), { w * 0.5f + 0.06f, h * 0.5f + 0.06f, 0.03f } );
        }
        sign.m_corner[0] = { mid.x - w * 0.5f, y + h * 0.5f, z };
        sign.m_corner[1] = { mid.x + w * 0.5f, y + h * 0.5f, z };
        sign.m_corner[2] = { mid.x + w * 0.5f, y - h * 0.5f, z };
        sign.m_corner[3] = { mid.x - w * 0.5f, y - h * 0.5f, z };
        sign.m_lamp = { mid.x, y + h * 0.5f + 0.25f, z + 0.25f };
        metal.box( place( { mid.x, y + h * 0.5f + 0.18f, z + 0.12f } ), { 0.3f, 0.04f, 0.12f } );
        glows.push_back(
            { { mid.x, y + h * 0.5f + 0.14f, z + 0.14f }, { 0.25f, 0.01f, 0.08f }, { 6.0f, 4.5f, 2.5f, 0.0f } } );
        // (Six tenths of it: right at a light front it blew the wall out round the sign, phase F5.)
        m_lights.push_back( { sign.m_lamp, { 4.2f, 3.3f, 2.1f }, 3.2f, 0.0f } );
        m_signs.push_back( sign );
    }

#ifdef _MSC_VER
  #pragma warning( pop )
#endif
    // A railing along every edge of a floor that drops more than a man's knee to the floor beside it.
    for ( int r = 0; r < m_rows; ++r )
        for ( int c = 0; c < m_cols; ++c )
        {
            const Cell &k = cell( r, c );
            if ( k.m_kind != CellE::FLOOR || k.m_height < 0.9f ) continue;
            for ( int d = 0; d < 4; ++d )
            {
                const Cell &n = cell( r + DR[d], c + DC[d] );
                if ( n.m_kind != CellE::FLOOR || n.m_height > k.m_height - 0.9f ) continue;
                Vector3 edge = { ( c + 0.5f + DC[d] * 0.46f ) * CellSize, k.m_height,
                                 ( r + 0.5f + DR[d] * 0.46f ) * CellSize };
                float   yaw = DC[d] != 0 ? PI * 0.5f : 0.0f;
                metal.m_color = { 96, 100, 106, 255 };
                for ( float y : { 0.5f, 0.95f } )
                    metal.box( place( { edge.x, k.m_height + y, edge.z }, { 0.0f, yaw, 0.0f } ),
                               { CellSize * 0.5f, 0.022f, 0.022f } );
                metal.box( place( { edge.x, k.m_height + 0.04f, edge.z }, { 0.0f, yaw, 0.0f } ),
                           { CellSize * 0.5f, 0.04f, 0.012f } );
                Vector3 along = { DR[d] != 0 ? 1.0f : 0.0f, 0.0f, DC[d] != 0 ? 1.0f : 0.0f };
                for ( float u : { -0.5f, 0.5f } )
                {
                    Vector3 p = Vector3Add( edge, Vector3Scale( along, u * CellSize * 0.98f ) );
                    metal.box( place( { p.x, k.m_height + 0.5f, p.z } ), { 0.025f, 0.48f, 0.025f } );
                }
                metal.m_color = WHITE;
            }
        }
    // Galleries along the walls of the halls: a walkway of slats on brackets, a railing at its edge, lights beneath it
    // (they dissolve with the walls). A ladder up the wall at one end.
    for ( int r = 0; r < m_rows; ++r )
        for ( int c = 0; c < m_cols; ++c )
            for ( int d = 0; d < 4; ++d )
            {
                if ( !( m_gallery[(size_t)r * m_cols + c] & ( 1 << d ) ) ) continue;
                Vector3 n = { (float)-DC[d], 0.0f, (float)-DR[d] };
                Vector3 a = { DR[d] != 0 ? 1.0f : 0.0f, 0.0f, DC[d] != 0 ? 1.0f : 0.0f };   // along the wall
                Vector3 mid = { ( c + 0.5f ) * CellSize, 0.0f, ( r + 0.5f ) * CellSize };
                Vector3 face = { mid.x + DC[d] * CellSize * 0.5f, 0.0f, mid.z + DR[d] * CellSize * 0.5f };
                float yaw = DC[d] != 0 ? PI * 0.5f : 0.0f, gh = Clamp( m_wallHeight - 1.5f, 2.7f, 3.4f ), depth = 1.3f;
                auto  at = [&]( float u, float y, float z )
                { return Vector3Add( Vector3Add( face, Vector3Scale( a, u ) ), { n.x * z, y, n.z * z } ); };
                auto has = [&]( int s )
                {
                    int ar = r + s * (int)a.z, ac = c + s * (int)a.x;
                    return ar >= 0 && ac >= 0 && ar < m_rows && ac < m_cols &&
                           ( m_gallery[(size_t)ar * m_cols + ac] & ( 1 << d ) );
                };
                metal.m_color = { 70, 74, 80, 255 };
                metal.box( place( at( 0.0f, gh, depth * 0.5f ), { 0.0f, yaw, 0.0f } ),
                           { CellSize * 0.5f, 0.06f, depth * 0.5f } );
                metal.m_color = { 46, 48, 52, 255 };
                for ( float u = -0.85f; u < 0.9f; u += 0.34f )
                    metal.box( place( at( u, gh + 0.065f, depth * 0.5f ), { 0.0f, yaw, 0.0f } ),
                               { 0.05f, 0.008f, depth * 0.5f - 0.05f } );
                metal.m_color = { 92, 96, 102, 255 };
                metal.box( place( at( 0.0f, gh + 0.12f, depth - 0.03f ), { 0.0f, yaw, 0.0f } ),
                           { CellSize * 0.5f, 0.06f, 0.012f } );
                for ( float y : { 0.55f, 0.98f } )
                    metal.box( place( at( 0.0f, gh + y, depth - 0.03f ), { 0.0f, yaw, 0.0f } ),
                               { CellSize * 0.5f, 0.02f, 0.02f } );
                for ( float u : { -0.5f, 0.5f } )
                    metal.box( place( at( u, gh + 0.5f, depth - 0.03f ) ), { 0.022f, 0.44f, 0.022f } );
                // A bracket from the wall under the edge, its plate on the wall.
                rod( metal, at( 0.0f, gh - 1.0f, 0.05f ), at( 0.0f, gh - 0.07f, depth - 0.15f ), 0.04f );
                metal.box( place( at( 0.0f, gh - 0.5f, 0.03f ), { 0.0f, yaw, 0.0f } ), { 0.07f, 0.52f, 0.03f } );
                // The ends: a railing across; at the first a ladder up the wall beside it.
                for ( int end : { -1, 1 } )
                {
                    if ( has( end ) ) continue;
                    float u = end * ( CellSize * 0.5f - 0.03f );
                    for ( float y : { 0.55f, 0.98f } )
                        rod( metal, at( u, gh + y, 0.05f ), at( u, gh + y, depth - 0.03f ), 0.02f );
                    metal.box( place( at( u, gh + 0.5f, depth - 0.03f ) ), { 0.022f, 0.44f, 0.022f } );
                    if ( end < 0 )
                    {
                        float lu = u - 0.45f;
                        for ( float w : { -0.22f, 0.22f } )
                            rod( metal, at( lu + w, 0.0f, 0.12f ), at( lu + w, gh + 1.0f, 0.12f ), 0.025f );
                        for ( float y = 0.3f; y < gh + 0.9f; y += 0.3f )
                            rod( metal, at( lu - 0.22f, y, 0.12f ), at( lu + 0.22f, y, 0.12f ), 0.015f );
                    }
                }
                metal.m_color = WHITE;
                // Light beneath it on the floor below.
                int     group = dressGroup( theme( r, c ) );
                Vector3 colour = group == 2   ? Vector3{ 1.6f, 1.9f, 2.3f }
                                 : group == 3 ? Vector3{ 1.4f, 1.8f, 2.2f }
                                              : Vector3{ 2.4f, 1.6f, 0.8f };
                Vector3 strip = { DR[d] ? 0.8f : 0.03f, 0.01f, DC[d] ? 0.8f : 0.03f };
                glows.push_back(
                    { at( 0.0f, gh - 0.075f, 0.6f ), strip, { colour.x, colour.y, colour.z, 0.0f }, true } );
                if ( ( r + c ) % 2 == 0 ) m_lights.push_back( { at( 0.0f, gh - 0.3f, 0.7f ), colour, 4.5f, 0.0f } );
            }
    if ( withGardens ) gardenEdges( gardens ), gardenPonds( gardens );
    dress( s, kit );
    motifs( s );
    bayLines( s );
    keepWays();
    // Shallow water over the lawn by the ways (only seen; the game draws it, GameWorld.cpp).
    if ( withGardens )
        planShallows();
    else
        m_shallows.clear();
    if ( withGardens ) gardenPaths( s );
    if ( withGardens )
    {
        // The lawn last: it darkens at the foot of everything that stands on it, and its tufts keep off it.
        m_propsByCell.assign( (size_t)m_rows * m_cols, {} );
        for ( size_t i = 0; i < m_props.size(); ++i )
        {
            int   r0, c0, r1, c1;
            float reach = m_props[i].m_radius + 1.0f;
            cellOf( { m_props[i].m_pos.x - reach, 0.0f, m_props[i].m_pos.z - reach }, r0, c0 );
            cellOf( { m_props[i].m_pos.x + reach, 0.0f, m_props[i].m_pos.z + reach }, r1, c1 );
            for ( int r = std::max( 0, r0 ); r <= std::min( m_rows - 1, r1 ); ++r )
                for ( int c = std::max( 0, c0 ); c <= std::min( m_cols - 1, c1 ); ++c )
                    m_propsByCell[(size_t)r * m_cols + c].push_back( (int)i );
        }
        for ( auto [r, c] : meadows ) groundTop( r, c, 0.0f, gardens );
        m_propsByCell.clear();
    }
    m_gardenKit = nullptr;
    // The patchworks: each triangle takes the material its cell took as a variant before (patchPick; a wall's as a
    // wall's, from just inside the face); the ground out in the open its shapes (its trodden ways, its scree).
    std::map<int, std::pair<int, int>> patched;   // a patchwork's surface -> its plain one, its variants
    for ( const auto &[base, patch] : s.m_patch ) patched[patch] = { base, (int)s.m_variants.at( base ).size() };
    std::set<int> shaped;
    for ( const auto &sh : s.m_shaped ) shaped.insert( sh.second );
    for ( auto &[key, b] : themed )
    {
        auto p = patched.find( key / 2 );
        if ( p != patched.end() )
        {
            bool wall = key % 2 == 1;
            int  n = p->second.second;
            b.tag(
                [&]( Vector3 at, Vector3 n0 )
                {
                    Vector3 in = Vector3Subtract( at, Vector3Scale( n0, 0.01f ) );
                    int     k = patchPick( (int)floorf( in.z / CellSize ), (int)floorf( in.x / CellSize ), wall, n );
                    return k < n ? k + 1 : 0;
                } );
        }
        else if ( shaped.count( key / 2 ) )
            b.mapUv( [&]( Vector3 q ) { return groundShape( q ); } );
    }
    // The occlusion baked into the corners of what was built (LevelRelief.cpp): the walls' feet, the corners, round the
    // things on the floor. Not into the gardens' plants and lawn (they have their own shade).
    prepareOcclusion();
    for ( MeshBuilder *b : { &rock, &floor, &ground, &plate, &grate, &metal, &hazard, &rust, &foil, &fins, &crate, &box,
                             &hull, &cloth, &drape } )
        shadeOcclusion( *b );
    for ( auto &tb : themed )
        if ( !parkKeys.count( tb.first ) ) shadeOcclusion( tb.second );
    // In tiles of eight cells: the frustum then leaves out what lies elsewhere, in the picture and in both shadow maps.
    auto add = [&]( MeshBuilder &b, int surface, bool cutaway, Vector4 glow = { -1.0f, 0.0f, 0.0f, 0.0f },
                    float tile = 8.0f * CellSize )
    {
        for ( Mesh mesh : b.build( tile ) )
        {
            Drawable d;
            d.m_mesh = mesh;
            d.m_surface = surface;
            d.m_transform = MatrixIdentity();
            d.m_emissive = glow;
            d.m_cutaway = cutaway;
            out.push_back( d );
        }
    };
    if ( m_sets && m_space && !m_outdoorThemes.empty() )
    {
        // A planned station by a star: over its rooms lies a roof nobody sees, but the star does not shine through it.
        MeshBuilder roof;
        for ( int r = 0; r < m_rows; ++r )
            for ( int c = 0; c < m_cols; ++c )
                if ( !outdoor( r, c ) && cell( r, c ).m_kind != CellE::VOID && cell( r, c ).m_kind != CellE::GRATE )
                    roof.box( MatrixTranslate( ( c + 0.5f ) * CellSize, m_wallHeight + 0.1f, ( r + 0.5f ) * CellSize ),
                              { CellSize * 0.5f, 0.05f, CellSize * 0.5f } );
        for ( Mesh mesh : roof.build( 8.0f * CellSize ) )
        {
            Drawable d;
            d.m_mesh = mesh;
            d.m_surface = s.m_metal;
            d.m_transform = MatrixIdentity();
            d.m_visible = d.m_spotShadow = false;
            out.push_back( d );
        }
    }
    add( rock, s.m_rock, true );
    add( floor, s.m_floor, false );

    add( ground, s.m_rock, false );
    add( plate, s.m_hull, false );
    for ( auto &tb : themed ) add( tb.second, tb.first / 2, tb.first % 2 == 1 );
    add( grate, s.m_grate, false );
    add( metal, s.m_metal, true );
    add( hazard, s.m_hazard, false );
    add( rust, s.m_rust, true );
    add( foil, s.m_foil, false );
    add( fins, s.m_metal, true );
    add( crate, s.m_crate, false );
    add( box, s.m_box, true );
    add( hull, s.m_hull, true );
    add( cloth, s.m_cloth, false );
    add( enamel, s.m_enamel, true );
    add( drape, s.m_cloth, true );
    // The channels under the floors' gratings cast no shadow (below the floor, nothing that shows lies in it but
    // their own insides; the gratings over them do).
    size_t sunkFrom = out.size();
    add( sunk, s.m_metal, false );
    for ( size_t i = sunkFrom; i < out.size(); ++i ) out[i].m_sunShadow = out[i].m_spotShadow = false;
    buildCones();
    if ( withGardens )
    {
        size_t first = out.size();
        // (In tiles twice as wide: fewer of them to draw, each lighter than a tile of walls.)
        add( foliage, s.m_foliage, true, { -1.0f, 0.0f, 0.0f, 0.0f }, 16.0f * CellSize );
        add( bark, s.m_bark, true, { -1.0f, 0.0f, 0.0f, 0.0f }, 16.0f * CellSize );
        add( boulders, s.m_boulder, true, { -1.0f, 0.0f, 0.0f, 0.0f }, 16.0f * CellSize );
        for ( size_t i = first; i < out.size(); ++i ) out[i].m_nearCut = true;
        add( gravel, s.m_gravel, false, { -1.0f, 0.0f, 0.0f, 0.0f }, 16.0f * CellSize );
        size_t deep = out.size();
        add( canopy, s.m_foliage, true, { -1.0f, 0.0f, 0.0f, 0.0f }, 16.0f * CellSize );
        add( cards, s.m_cards, true, { -1.0f, 0.0f, 0.0f, 0.0f }, 16.0f * CellSize );
        if ( s.m_needles >= 0 ) add( needles, s.m_needles, true, { -1.0f, 0.0f, 0.0f, 0.0f }, 16.0f * CellSize );
        for ( size_t i = deep; i < out.size(); ++i )
            out[i].m_nearCut = true, out[i].m_sunShadow = out[i].m_spotShadow = false;
        // The deeper leaf cards not on frugal (Gfx::detail).
        size_t inner = out.size();
        add( deepCards, s.m_cards, true, { -1.0f, 0.0f, 0.0f, 0.0f }, 16.0f * CellSize );
        for ( size_t i = inner; i < out.size(); ++i )
            out[i].m_nearCut = true, out[i].m_sunShadow = out[i].m_spotShadow = false, out[i].m_detail = 1;
    }
    // Tufts of grass (the gardens' lawn, dry ones on the dust out in the open): none on frugal, more on middle and high.
    if ( s.m_blades >= 0 )
    {
        size_t grass = out.size();
        add( blades, s.m_blades, false, { -1.0f, 0.0f, 0.0f, 0.0f }, 16.0f * CellSize );
        for ( size_t i = grass; i < out.size(); ++i )
            out[i].m_sunShadow = out[i].m_spotShadow = false, out[i].m_detail = 1;
        grass = out.size();
        add( lush, s.m_blades, false, { -1.0f, 0.0f, 0.0f, 0.0f }, 16.0f * CellSize );
        for ( size_t i = grass; i < out.size(); ++i )
            out[i].m_sunShadow = out[i].m_spotShadow = false, out[i].m_detail = 2;
    }
    // Glowing boxes of one colour go into one mesh.
    while ( !glows.empty() )
    {
        Vector4     colour = glows.front().m_glow;
        bool        cut = glows.front().m_cut;
        MeshBuilder b;
        for ( auto it = glows.begin(); it != glows.end(); )
            if ( Vector4Equals( it->m_glow, colour ) && it->m_cut == cut )
            {
                b.box( place( it->m_at ), it->m_half );
                it = glows.erase( it );
            }
            else
                ++it;
        add( b, s.m_glow, cut, colour );
    }
    // A place lit in pools (Velm, the Werft: `lampgain <gain> <reach>`): its own lamps stronger and reaching less far,
    // its ambient light lower (its file): bright under the lamps, dark between them.
    if ( m_lampGain != 1.0f || m_lampReach != 1.0f )
        for ( LevelLight &l : m_lights )
        {
            l.m_color = Vector3Scale( l.m_color, m_lampGain );
            l.m_radius *= m_lampReach;
        }
    ceilingLamps();
}

}   // namespace spaceopera
