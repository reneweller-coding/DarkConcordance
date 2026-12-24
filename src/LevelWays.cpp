/**
 * @file LevelWays.cpp
 * @brief   No place without a way through: what the big pieces block is measured against the open floor once the place is
 *          built, and blocks that shut a way are taken out.
 * @details A set keeps its cells clear of the ways, but its pieces reach beyond them, and two large ones may close a door
 *          between them on one seed in a hundred. The search runs on squares of a quarter metre, as wide as the hero:
 *          first from the start along the route, then to every larger piece of floor that is cut off by blocks alone.
 *          Each blocked square costs far more than any detour over the floor, so nothing is opened where one can walk
 *          round. What one can break is no obstacle.
 * @author  Rene Weller
 */
#include "Level.h"

#include <raylib.h>

#include <algorithm>
#include <cmath>
#include <functional>
#include <set>
#include <utility>
#include <vector>

namespace spaceopera
{

void Level::keepWays()
{
    constexpr int   Fine = 8;                              // squares along a cell
    constexpr float Size = CellSize / Fine;                // (m)
    constexpr float Body = 0.4f;                           // the hero's half width, a little to spare
    constexpr int   Free = 1, Shut = 1000, Fall = 30000;   // a square's cost: open, under a block, over a shaft
    constexpr int   Large = 160;                           // squares (10 m2): a floor worth a way
    const int       rows = m_rows * Fine, cols = m_cols * Fine;
    // What each square is: a wall (-1), a shaft or a high block (2), floor (0).
    std::vector<signed char> kind( (size_t)rows * cols, -1 );
    auto                     wall = [&]( int r, int c )
    {
        if ( r < 0 || c < 0 || r >= m_rows || c >= m_cols ) return true;
        CellE k = cell( r, c ).m_kind;
        return k == CellE::ROCK || k == CellE::COUNTER;
    };
    const int margin = (int)( Body / Size );   // squares whose middle is nearer to a wall than the hero is wide
    for ( int r = 0; r < m_rows; ++r )
        for ( int c = 0; c < m_cols; ++c )
        {
            if ( wall( r, c ) ) continue;
            CellE             k = cell( r, c ).m_kind;
            const signed char here = k == CellE::VOID || k == CellE::FIN ? 2 : 0;
            for ( int y = 0; y < Fine; ++y )
                for ( int x = 0; x < Fine; ++x )
                {
                    int dr = y < margin ? -1 : y >= Fine - margin ? 1 : 0;
                    int dc = x < margin ? -1 : x >= Fine - margin ? 1 : 0;
                    if ( ( dr && wall( r + dr, c ) ) || ( dc && wall( r, c + dc ) ) ||
                         ( dr && dc && wall( r + dr, c + dc ) ) )
                        continue;
                    kind[(size_t)( r * Fine + y ) * cols + c * Fine + x] = here;
                }
        }
    // A capsule stays where it is: its foot is no way, the blocks beside it give way.
    for ( const Marker &m : m_markers )
    {
        if ( m.m_kind != 'C' ) continue;
        const Vector3 at = centre( m.m_row, m.m_col );
        for ( int y = ( m.m_row - 1 ) * Fine; y < ( m.m_row + 2 ) * Fine; ++y )
            for ( int x = ( m.m_col - 1 ) * Fine; x < ( m.m_col + 2 ) * Fine; ++x )
                if ( y >= 0 && x >= 0 && y < rows && x < cols &&
                     hypotf( ( x + 0.5f ) * Size - at.x, ( y + 0.5f ) * Size - at.z ) < 0.75f + Body )
                    kind[(size_t)y * cols + x] = -1;
    }
    // How many blocks lie on each square (what breaks is none).
    std::vector<unsigned char> blocks( kind.size(), 0 );
    std::set<int>              loose;
    for ( const BreakSpot &b : m_breaks ) loose.insert( b.m_prop );
    auto lay = [&]( const Prop &p, int by )
    {
        const float reach = p.m_radius + Body;
        for ( int y = std::max( 0, (int)( ( p.m_pos.z - reach ) / Size ) );
              y <= std::min( rows - 1, (int)( ( p.m_pos.z + reach ) / Size ) ); ++y )
            for ( int x = std::max( 0, (int)( ( p.m_pos.x - reach ) / Size ) );
                  x <= std::min( cols - 1, (int)( ( p.m_pos.x + reach ) / Size ) ); ++x )
            {
                const float dx = ( x + 0.5f ) * Size - p.m_pos.x, dz = ( y + 0.5f ) * Size - p.m_pos.z;
                if ( dx * dx + dz * dz < reach * reach ) blocks[(size_t)y * cols + x] += (unsigned char)by;
            }
    };
    auto stands = [&]( size_t i ) { return !loose.count( (int)i ) && m_props[i].m_pos.y > -100.0f; };
    for ( size_t i = 0; i < m_props.size(); ++i )
        if ( stands( i ) ) lay( m_props[i], 1 );

    std::vector<int> cost( kind.size() ), from( kind.size() );
    std::vector<int> goal( kind.size(), 0 );   // the search's goals carry its number
    int              search = 0, opened = 0;
    // From the open squares of `at` to the nearest one of the goals: the way's last square, -1 without one.
    auto find = [&]( const std::vector<int> &at, bool shafts )
    {
        std::fill( cost.begin(), cost.end(), 2000000000 );
        std::vector<std::pair<int, int>> heap;
        for ( int i : at ) cost[(size_t)i] = 0, from[(size_t)i] = -1, heap.push_back( { 0, i } );
        std::make_heap( heap.begin(), heap.end(), std::greater<>() );
        while ( !heap.empty() )
        {
            std::pop_heap( heap.begin(), heap.end(), std::greater<>() );
            auto [k, i] = heap.back();
            heap.pop_back();
            if ( k > cost[(size_t)i] ) continue;
            if ( goal[(size_t)i] == search ) return i;
            const int r = i / cols, c = i % cols;
            for ( auto [dr, dc] : { std::pair{ -1, 0 }, { 1, 0 }, { 0, -1 }, { 0, 1 } } )
            {
                if ( r + dr < 0 || c + dc < 0 || r + dr >= rows || c + dc >= cols ) continue;
                const int n = ( r + dr ) * cols + c + dc;
                if ( kind[(size_t)n] < 0 || ( kind[(size_t)n] == 2 && !shafts ) ) continue;
                const int step = k + ( kind[(size_t)n] == 2 ? Fall : blocks[(size_t)n] ? Shut : Free );
                if ( step >= cost[(size_t)n] ) continue;
                cost[(size_t)n] = step, from[(size_t)n] = i;
                heap.push_back( { step, n } );
                std::push_heap( heap.begin(), heap.end(), std::greater<>() );
            }
        }
        return -1;
    };
    // The blocks on a way go (their pieces stay: one squeezes past their edge).
    auto open = [&]( int last, const char *why )
    {
        int gone = 0, where = last;
        for ( int i = last; i >= 0; i = from[(size_t)i] )
        {
            if ( !blocks[(size_t)i] ) continue;
            const float x = ( i % cols + 0.5f ) * Size, z = ( i / cols + 0.5f ) * Size;
            for ( size_t p = 0; p < m_props.size(); ++p )
            {
                if ( !stands( p ) ) continue;
                const float dx = m_props[p].m_pos.x - x, dz = m_props[p].m_pos.z - z,
                            reach = m_props[p].m_radius + Body;
                if ( dx * dx + dz * dz >= reach * reach ) continue;
                lay( m_props[p], -1 );
                m_props[p].m_pos.y = -1000.0f;   // (as a broken crate's circle)
                ++gone, where = i;
            }
        }
        if ( gone )
            TraceLog( LOG_WARNING, "WAYS: %s shut by %d blocks at %.0f,%.0f", why, gone, ( where % cols + 0.5f ) * Size,
                      ( where / cols + 0.5f ) * Size );
        opened += gone;
    };
    auto squares = [&]( int r, int c )
    {
        std::vector<int> all;
        for ( int y = 0; y < Fine; ++y )
            for ( int x = 0; x < Fine; ++x )
            {
                const int i = ( r * Fine + y ) * cols + c * Fine + x;
                if ( r >= 0 && c >= 0 && r < m_rows && c < m_cols && kind[(size_t)i] == 0 ) all.push_back( i );
            }
        return all;
    };
    std::vector<int> at;
    for ( const Marker &m : m_markers )
        if ( m.m_kind == 'P' ) at = squares( m.m_row, m.m_col );
    if ( at.empty() && !m_route.empty() ) at = squares( m_route[0].first, m_route[0].second );
    if ( at.empty() ) return;
    const std::vector<int> start = at;
    for ( size_t w = 0; w < m_route.size(); ++w )
    {
        // A waypoint may lie under the piece its room is known by: near by counts, as for the autopilot.
        const auto [r, c] = m_route[w];
        const float      near = w + 1 < m_route.size() ? 2.2f : 2.8f;
        const Vector3    mid = centre( r, c );
        std::vector<int> to;
        for ( int y = -2; y <= 2; ++y )
            for ( int x = -2; x <= 2; ++x )
                for ( int i : squares( r + y, c + x ) )
                    if ( hypotf( ( i % cols + 0.5f ) * Size - mid.x, ( i / cols + 0.5f ) * Size - mid.z ) < near )
                        to.push_back( i );
        if ( to.empty() ) continue;
        ++search;
        for ( int i : to ) goal[(size_t)i] = search;
        const int last = find( at, true );
        if ( last >= 0 ) open( last, "the route" );
        at = last >= 0 ? std::vector<int>{ last } : to;
    }
    // Then the rooms off the route: each larger floor that blocks alone cut off.
    std::vector<int> area( kind.size(), 0 );
    int              areas = 0;
    auto             flood = [&]( int first, int number )
    {
        std::vector<int> todo = { first };
        area[(size_t)first] = number;
        for ( size_t k = 0; k < todo.size(); ++k )
            for ( int d : { -cols, cols, -1, 1 } )
            {
                const int n = todo[k] + d;
                if ( n < 0 || n >= (int)kind.size() || ( ( d == 1 || d == -1 ) && n / cols != todo[k] / cols ) )
                    continue;
                if ( kind[(size_t)n] || blocks[(size_t)n] || area[(size_t)n] ) continue;
                area[(size_t)n] = number;
                todo.push_back( n );
            }
        return todo;
    };
    for ( int i : start )
        if ( !blocks[(size_t)i] && !area[(size_t)i] ) flood( i, ++areas );
    for ( auto [r, c] : m_route )
        for ( int i : squares( r, c ) )
            if ( !blocks[(size_t)i] && !area[(size_t)i] ) flood( i, ++areas );
    if ( areas == 0 ) return;
    const int known = areas;
    for ( size_t i = 0; i < kind.size(); ++i )
    {
        if ( kind[i] || blocks[i] || area[i] ) continue;
        const std::vector<int> part = flood( (int)i, ++areas );
        if ( (int)part.size() < Large ) continue;
        ++search;
        for ( size_t k = 0; k < kind.size(); ++k )
            if ( area[k] && area[k] <= known ) goal[k] = search;
        if ( int last = find( part, false ); last >= 0 ) open( last, "a floor" );
    }
    if ( opened ) TraceLog( LOG_WARNING, "WAYS: %d blocks taken out", opened );
    if ( !m_tight ) return;
    // In rooms as small as aboard: where the route leaves less than 1.3 m between two pieces (passable, but one gets
    // caught there in a fight). Told only: the room wants to be larger, or its main piece smaller.
    std::vector<unsigned char> narrow( blocks.size(), 0 );
    for ( int i = cols + 1; i < (int)kind.size() - cols - 1; ++i )
        for ( int d : { -cols - 1, -cols, -cols + 1, -1, 1, cols - 1, cols, cols + 1 } )
            if ( kind[(size_t)( i + d )] < 0 || blocks[(size_t)( i + d )] ) narrow[(size_t)i] = 1;
    blocks.swap( narrow );
    at = start;
    for ( size_t w = 1; w < m_route.size(); ++w )
    {
        std::vector<int> to = squares( m_route[w].first, m_route[w].second );
        if ( to.empty() ) continue;
        ++search;
        for ( int i : to ) goal[(size_t)i] = search;
        const int last = find( at, true );
        int       squeeze = 0, where = 0;
        for ( int i = last; i >= 0; i = from[(size_t)i] )
            if ( blocks[(size_t)i] && kind[(size_t)i] == 0 && goal[(size_t)i] != search ) ++squeeze, where = i;
        if ( squeeze > 1 )
            TraceLog( LOG_WARNING, "NARROW: %d at %.0f,%.0f", squeeze, ( where % cols + 0.5f ) * Size,
                      ( where / cols + 0.5f ) * Size );
        at = to;
    }
}

bool Level::openPen( Vector3 p, float body )
{
    // The floor round p in squares of a fifth of a metre: can one of that width leave it?
    constexpr int   Half = 18, N = 2 * Half + 1;
    constexpr float Size = 0.2f;
    constexpr int   Room = 260;   // squares (10 m2): that much is no pen
    std::vector<int> near;
    for ( size_t i = 0; i < m_props.size(); ++i )
        if ( m_props[i].m_pos.y > -100.0f && fabsf( m_props[i].m_pos.x - p.x ) < 5.0f + m_props[i].m_radius &&
             fabsf( m_props[i].m_pos.z - p.z ) < 5.0f + m_props[i].m_radius )
            near.push_back( (int)i );
    std::set<int> beside;
    auto          leaves = [&]( int without )
    {
        std::vector<char> seen( (size_t)N * N, 0 );
        std::vector<int>  todo = { Half * N + Half };
        seen[(size_t)todo[0]] = 1;
        for ( size_t k = 0; k < todo.size(); ++k )
        {
            const int y = todo[k] / N, x = todo[k] % N;
            if ( (int)todo.size() > Room || !x || !y || x == N - 1 || y == N - 1 ) return true;
            for ( auto [dy, dx] : { std::pair{ -1, 0 }, { 1, 0 }, { 0, -1 }, { 0, 1 } } )
            {
                const int n = ( y + dy ) * N + x + dx;
                if ( seen[(size_t)n] ) continue;
                const float px = p.x + ( x + dx - Half ) * Size, pz = p.z + ( y + dy - Half ) * Size;
                bool        shut = false;
                for ( auto [sx, sz] : { std::pair{ -body, 0.0f }, { body, 0.0f }, { 0.0f, -body }, { 0.0f, body } } )
                {
                    int r, c;
                    cellOf( { px + sx, 0.0f, pz + sz }, r, c );
                    shut = shut || !walkable( r, c );
                }
                for ( int i : near )
                    if ( !shut && i != without && hypotf( m_props[(size_t)i].m_pos.x - px, m_props[(size_t)i].m_pos.z - pz ) < m_props[(size_t)i].m_radius + body )
                        shut = true, beside.insert( i );
                if ( shut ) continue;
                seen[(size_t)n] = 1;
                todo.push_back( n );
            }
        }
        return false;
    };
    if ( leaves( -1 ) ) return false;
    // The smallest of the blocks round it whose going opens it (its piece stays: one squeezes past).
    std::vector<int> all( beside.begin(), beside.end() );
    std::sort( all.begin(), all.end(), [&]( int a, int b ) { return m_props[(size_t)a].m_radius < m_props[(size_t)b].m_radius; } );
    for ( int i : all )
        if ( leaves( i ) )
        {
            m_props[(size_t)i].m_pos.y = -1000.0f;
            return true;
        }
    return false;
}

}   // namespace spaceopera
