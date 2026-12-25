/**
 * @file LevelPieces.h
 * @brief   What the large pieces of planned rooms are built with (LevelShip.cpp, LevelMarket.cpp): a frame at the piece's
 *          place, x along the wall and z out into the room, and in it boxes, pipes, lamps, screens.
 * @author  Rene Weller
 */
#pragma once

#include "Level.h"
#include "Rig.h"

#include <raymath.h>

#include <algorithm>
#include <cmath>
#include <string>
#include <vector>

namespace spaceopera
{

/** @brief One piece while it is built: its place, its turn, the builders it adds to. */
class Level::PieceFrame
{
public:
    /**
     * @param[in]     level  the level the lamps, blocks and screens go to
     * @param[in]     seed   a hash: what differs from one of its kind to the next
     * @param[in]     at     its place
     * @param[in]     yaw    its turn (radians)
     * @param[in,out] kit    the builders
     */
    PieceFrame( Level &level, unsigned seed, Vector3 at, float yaw, DressKit &kit )
        : m_level( level ), m_kit( kit ), m_seed( seed ), m_at( at ), m_yaw( yaw ), F{ sinf( yaw ), 0.0f, cosf( yaw ) },
          R{ F.z, 0.0f, -F.x }
    {
    }

    /**
     * @brief The larger things of a ship's rooms (LevelShip.cpp).
     * @param[in] name  which
     * @param[in] v     its variant
     * @return false if there is no such piece
     */
    bool ship( const std::string &name, unsigned v );
    /**
     * @brief The larger things of the market's rooms (LevelMarket.cpp).
     * @param[in] name  which
     * @param[in] v     its variant
     * @return false if there is no such piece
     */
    bool market( const std::string &name, unsigned v );
    /**
     * @brief What the ark's rooms are known by (LevelArk.cpp).
     * @param[in] name  which
     * @param[in] v     its variant
     * @return false if there is no such piece
     */
    bool ark( const std::string &name, unsigned v );
    /**
     * @brief What the core bank's rooms are known by (LevelBank.cpp).
     * @param[in] name  which
     * @param[in] v     its variant
     * @return false if there is no such piece
     */
    bool bank( const std::string &name, unsigned v );
    /**
     * @brief What the Dungeon's rooms are known by (LevelPrison.cpp).
     * @param[in] name  which
     * @param[in] v     its variant
     * @return false if there is no such piece
     */
    bool prison( const std::string &name, unsigned v );
    /**
     * @brief What is left of Velm's lanes in its last week (LevelSiege.cpp).
     * @param[in] name  which
     * @param[in] v     its variant
     * @return false if there is no such piece
     */
    bool siege( const std::string &name, unsigned v );
    /**
     * @brief What the hearing's rooms are known by (LevelCourt.cpp).
     * @param[in] name  which
     * @param[in] v     its variant
     * @return false if there is no such piece
     */
    bool court( const std::string &name, unsigned v );
    /**
     * @brief What the rooms round the Mill's core are known by (LevelCore.cpp).
     * @param[in] name  which
     * @param[in] v     its variant
     * @return false if there is no such piece
     */
    bool core( const std::string &name, unsigned v );
    /**
     * @brief What the Mill's halls are known by (LevelMill.cpp).
     * @param[in] name  which
     * @param[in] v     its variant
     * @return false if there is no such piece
     */
    bool mill( const std::string &name, unsigned v );
    /**
     * @brief What the computing moon's halls are known by (LevelMoon.cpp).
     * @param[in] name  which
     * @param[in] v     its variant
     * @return false if there is no such piece
     */
    bool moon( const std::string &name, unsigned v );
    /**
     * @brief What stands in the middle of a room that would else be bare (LevelCentre.cpp).
     * @param[in] name  which
     * @param[in] v     its variant
     * @return false if there is no such piece
     */
    bool centre( const std::string &name, unsigned v );
    /**
     * @brief What stands by the edges of platforms out in the open: rails, winches, masts (LevelOpen.cpp).
     * @param[in] name  which
     * @param[in] v     its variant
     * @return false if there is no such piece
     */
    bool outside( const std::string &name, unsigned v );
    /**
     * @brief What the yard at the gate is known by (LevelYard.cpp).
     * @param[in] name  which
     * @param[in] v     its variant
     * @return false if there is no such piece
     */
    bool yard( const std::string &name, unsigned v );
    /**
     * @brief What Hesper's refinery is known by (LevelRefinery.cpp).
     * @param[in] name  which
     * @param[in] v     its variant
     * @return false if there is no such piece
     */
    bool refinery( const std::string &name, unsigned v );
    /**
     * @brief What Seren's stations on the ice are known by (LevelIceSea.cpp).
     * @param[in] name  which
     * @param[in] v     its variant
     * @return false if there is no such piece
     */
    bool iceSea( const std::string &name, unsigned v );
    /**
     * @brief What the Wanderer's headquarters are known by (LevelRogue.cpp).
     * @param[in] name  which
     * @param[in] v     its variant
     * @return false if there is no such piece
     */
    bool rogue( const std::string &name, unsigned v );
    /**
     * @brief What Halden's settlement and transit camp are known by (LevelHalden.cpp).
     * @param[in] name  which
     * @param[in] v     its variant
     * @return false if there is no such piece
     */
    bool halden( const std::string &name, unsigned v );
    /**
     * @brief What the Dying Gardens are known by (LevelGardens.cpp).
     * @param[in] name  which
     * @param[in] v     its variant
     * @return false if there is no such piece
     */
    bool gardens( const std::string &name, unsigned v );
    /**
     * @brief What Brannt, the mining moon, is known by (LevelBrannt.cpp).
     * @param[in] name  which
     * @param[in] v     its variant
     * @return false if there is no such piece
     */
    bool brannt( const std::string &name, unsigned v );
    /**
     * @brief What the object of Tesh is known by (LevelTesh.cpp).
     * @param[in] name  which
     * @param[in] v     its variant
     * @return false if there is no such piece
     */
    bool tesh( const std::string &name, unsigned v );
    /**
     * @brief What the station's outer skin is known by (LevelSkin.cpp).
     * @param[in] name  which
     * @param[in] v     its variant
     * @return false if there is no such piece
     */
    bool outerSkin( const std::string &name, unsigned v );
    /**
     * @brief What the rooms of Kael's star lifter are known by (LevelKael.cpp).
     * @param[in] name  which
     * @param[in] v     its variant
     * @return false if there is no such piece
     */
    bool starLifter( const std::string &name, unsigned v );
    /**
     * @brief What the containers of the ore stream are known by (LevelStream.cpp).
     * @param[in] name  which
     * @param[in] v     its variant
     * @return false if there is no such piece
     */
    bool oreStream( const std::string &name, unsigned v );

    /**
     * @brief What the drowned quarter's rooms are known by (LevelDrowned.cpp).
     * @param[in] name  which
     * @param[in] v     its variant
     * @return false if there is no such piece
     */
    bool drowned( const std::string &name, unsigned v );

    /**
     * @brief What the net's memories are known by (LevelNet.cpp).
     * @param[in] name  which
     * @param[in] v     its variant
     * @return false if there is no such piece
     */
    bool net( const std::string &name, unsigned v );

    /**
     * @brief What the rooms of Kessel are known by (LevelKessel.cpp).
     * @param[in] name  which
     * @param[in] v     its variant
     * @return false if there is no such piece
     */
    bool kessel( const std::string &name, unsigned v );

    /**
     * @brief What the rooms of Kalvar are known by (LevelKalvar.cpp).
     * @param[in] name  which
     * @param[in] v     its variant
     * @return false if there is no such piece
     */
    bool kalvar( const std::string &name, unsigned v );

    /**
     * @brief What the rooms of Ione's night shift are known by (LevelShift.cpp).
     * @param[in] name  which
     * @param[in] v     its variant
     * @return false if there is no such piece
     */
    bool shift( const std::string &name, unsigned v );

    /**
     * @brief What the rooms of Talgrund are known by (LevelTalgrund.cpp).
     * @param[in] name  which
     * @param[in] v     its variant
     * @return false if there is no such piece
     */
    bool talgrund( const std::string &name, unsigned v );

    /**
     * @brief What the rooms of the lighter Good Hope are known by (LevelLighter.cpp).
     * @param[in] name  which
     * @param[in] v     its variant
     * @return false if there is no such piece
     */
    bool lighter( const std::string &name, unsigned v );

    /**
     * @brief What the Cooling Guts are known by (LevelCooling.cpp).
     * @param[in] name  which
     * @param[in] v     its variant
     * @return false if there is no such piece
     */
    bool cooling( const std::string &name, unsigned v );

    /**
     * @brief What the places between the missions are known by (LevelHub.cpp).
     * @param[in] name  which
     * @param[in] v     its variant
     * @return false if there is no such piece
     */
    bool hub( const std::string &name, unsigned v );

private:
    static constexpr Vector3 U = { 0.0f, 1.0f, 0.0f };
    static constexpr Color   Steel = { 150, 154, 158, 255 }, Dark = { 50, 54, 60, 255 }, Iron = { 98, 102, 106, 255 };
    static constexpr Color   Hull = { 122, 132, 140, 255 }, Black = { 24, 25, 28, 255 }, Cushion = { 46, 52, 62, 255 };
    static constexpr Color   Orange = { 206, 104, 44, 255 }, Yellow = { 214, 166, 58, 255 };
    static constexpr Vector4 Red = { 5.0f, 0.4f, 0.2f, 0.0f }, Green = { 0.4f, 4.0f, 0.6f, 0.0f },
                             Amber = { 4.6f, 2.5f, 0.8f, 0.0f }, Cold = { 0.7f, 2.4f, 3.4f, 0.0f };

    /** @brief A point of the frame, in the world. */
    Vector3 spot( float x, float y, float z ) const
    {
        return Vector3Add(
            m_at, Vector3Add( Vector3Scale( R, x ), Vector3Add( Vector3Scale( U, y ), Vector3Scale( F, z ) ) ) );
    }
    /** @brief A frame at a point, turned by `spin`, leaning by `lean` (positive: its top towards +z). */
    Matrix place( float x, float y, float z, float spin = 0.0f, float lean = 0.0f ) const
    {
        const Vector3 f = { sinf( m_yaw + spin ), 0.0f, cosf( m_yaw + spin ) };
        const Matrix  m = frame( { f.z, 0.0f, -f.x }, U, f, spot( x, y, z ) );
        return lean == 0.0f ? m : MatrixMultiply( MatrixRotateX( lean ), m );
    }
    /** @brief A frame whose up is the piece's z (a cylinder in it lies). */
    Matrix lieZ( float x, float y, float z ) const { return frame( R, F, Vector3Negate( U ), spot( x, y, z ) ); }
    /** @brief A frame whose up is the piece's x. */
    Matrix lieX( float x, float y, float z ) const { return frame( Vector3Negate( U ), R, F, spot( x, y, z ) ); }
    /** @brief The i-th of this piece's chances, 0 to 1. */
    float rnd( unsigned i ) const
    {
        unsigned q = ( m_seed + 1u ) * 374761393u + i * 668265263u;
        q = ( q ^ ( q >> 13 ) ) * 1274126177u;
        return ( ( q ^ ( q >> 16 ) ) & 0xffffu ) / 65535.0f;
    }
    /**
     * @brief A colour as a builder takes it. A mesh's colour multiplies the light as it is; smooth paint has no picture
     *        that would darken it, so (m_painted) its colours are meant as seen on a screen.
     */
    Color tone( const MeshBuilder &b, Color k ) const
    {
        if ( !m_painted || &b != &m_kit.m_enamel ) return k;
        auto dark = []( unsigned char c ) { return (unsigned char)( 255.0f * powf( c / 255.0f, 2.0f ) ); };
        return { dark( k.r ), dark( k.g ), dark( k.b ), k.a };
    }
    void box( MeshBuilder &b, Color k, const Matrix &m, float hx, float hy, float hz )
    {
        b.m_color = tone( b, k );
        b.box( m, { hx, hy, hz } );
    }
    /** @brief A box with rounded edges: as many steps in them as one sees from the game's camera (a centimetre: none). */
    void soft( MeshBuilder &b, Color k, const Matrix &m, float hx, float hy, float hz, float round )
    {
        b.m_color = tone( b, k );
        if ( round < 0.015f )
            b.box( m, { hx, hy, hz } );
        else
            b.roundedBox( m, { hx, hy, hz }, round, round < 0.045f ? 1 : round < 0.08f ? 2 : 3 );
    }
    void cyl( MeshBuilder &b, Color k, float x, float y, float z, float radius, float height, int sides = 16 )
    {
        b.m_color = tone( b, k );
        b.cylinder( place( x, y, z ), radius, height, sides );
    }
    /** @brief A ball or an egg. */
    void ball( MeshBuilder &b, Color k, float x, float y, float z, Vector3 r, float rough = 0.0f, int detail = 8 )
    {
        b.m_color = tone( b, k );
        b.blob( place( x, y, z ), r, rough, m_seed + (unsigned)( ( x + z ) * 37.0f + 400.0f ), detail );
    }
    void pipe( MeshBuilder &b, Color k, const std::vector<Vector3> &path, float radius )
    {
        std::vector<Vector3> world;
        for ( const Vector3 &q : path ) world.push_back( spot( q.x, q.y, q.z ) );
        b.m_color = tone( b, k );
        b.tube( world, std::vector<float>( path.size(), radius ), 8 );
    }
    /** @brief A disc or a drum lying on its side, its round face towards the frame's front, turned by `spin`. */
    void drum( MeshBuilder &b, Color k, float x, float y, float z, float radius, float height, float spin = 0.0f,
               int sides = 24 )
    {
        b.m_color = tone( b, k );
        b.cylinder( MatrixMultiply( MatrixRotateX( PI * 0.5f ), place( x, y, z, spin ) ), radius, height, sides );
    }
    /**
     * @brief Somebody who belongs to the set: the game puts a whole person there (GameExtras.cpp).
     * @param[in] pose   standing, sitting, lying, adrift
     * @param[in] coat   the clothes' colour
     * @param[in] frame  where and how (Extra::PoseE)
     * @param[in] size   under 0.8 a child
     */
    void extra( Extra::PoseE pose, Color coat, const Matrix &frame, float size = 1.0f )
    {
        m_level.m_extras.push_back( { pose, frame, coat, size } );
    }
    /**
     * @brief Someone standing or sitting.
     * @param[in] coat  their clothes' colour
     * @param[in] x,z   where
     * @param[in] y     the ground (sitting: the seat)
     * @param[in] spin  which way they look (0: the frame's front)
     * @param[in] sit   sitting
     */
    void someone( Color coat, float x, float y, float z, float spin = 0.0f, bool sit = false );
    /** @brief A piece of a level ring, from angle a0 to a1 (0: +x, a quarter turn: +z). */
    void arc( MeshBuilder &b, Color k, float x, float y, float z, float r, float a0, float a1, float thick )
    {
        std::vector<Vector3> path;
        const int            n = std::max( 3, (int)( fabsf( a1 - a0 ) * 5.0f ) );
        for ( int i = 0; i <= n; ++i )
        {
            const float a = a0 + ( a1 - a0 ) * i / n;
            path.push_back( { x + r * cosf( a ), y, z + r * sinf( a ) } );
        }
        pipe( b, k, path, thick );
    }
    /** @brief A piece of a ring standing up, its face to the front, from angle a0 to a1 (0: +x, a quarter turn: up). */
    void hoop( MeshBuilder &b, Color k, float x, float y, float z, float r, float a0, float a1, float thick )
    {
        std::vector<Vector3> path;
        const int            n = std::max( 3, (int)( fabsf( a1 - a0 ) * 5.0f ) );
        for ( int i = 0; i <= n; ++i )
        {
            const float a = a0 + ( a1 - a0 ) * i / n;
            path.push_back( { x + r * cosf( a ), y + r * sinf( a ), z } );
        }
        pipe( b, k, path, thick );
    }
    /** @brief A body turned on a lathe: its outline from below as (radius, height). */
    void lathe( MeshBuilder &b, Color k, float x, float y, float z, const std::vector<Vector2> &outline,
                int sides = 28 )
    {
        b.m_color = tone( b, k );
        b.lathe( place( x, y, z ), outline, sides );
    }
    /** @brief The frame `m` moved by x, y, z of its own, then turned by `roll` about its front. */
    static Matrix by( const Matrix &m, float x, float y, float z, float roll = 0.0f )
    {
        const Matrix at = MatrixTranslate( x, y, z );
        return MatrixMultiply( roll == 0.0f ? at : MatrixMultiply( MatrixRotateZ( roll ), at ), m );
    }
    void glow( float x, float y, float z, Vector3 half, Vector4 colour )
    {
        const Vector3 world = { fabsf( R.x ) * half.x + fabsf( F.x ) * half.z, half.y,
                                fabsf( R.z ) * half.x + fabsf( F.z ) * half.z };
        m_kit.m_glows.push_back( { spot( x, y, z ), world, colour } );
    }
    /** @brief A round column of light: boxes set through one another. */
    void column( float x, float y, float z, float r, float half, Vector4 colour )
    {
        for ( Vector2 q :
              { Vector2{ 0.96f, 0.36f }, Vector2{ 0.8f, 0.62f }, Vector2{ 0.62f, 0.8f }, Vector2{ 0.36f, 0.96f } } )
            glow( x, y, z, { r * q.x, half, r * q.y }, colour );
    }
    void light( float x, float y, float z, const char *colour, float strength, float reach, float flicker = 0.0f )
    {
        m_level.m_lights.push_back(
            { spot( x, y, z ), Vector3Scale( m_level.lampColour( colour ), strength ), reach, flicker } );
    }
    void block( float x, float z, float radius ) { m_level.m_props.push_back( { spot( x, 0.0f, z ), radius } ); }
    /** @brief Something tall here: its lee shelters from the star's storms and its radiation (Game::exposed). */
    void lee( float x, float z, float radius ) { m_level.m_shelters.push_back( { spot( x, 0.0f, z ), radius } ); }
    /** @brief A picture on a frame's face: standing (its front is +z) or lying (its top, the upper edge away from +z). */
    void show( const std::string &what, const Matrix &m, float x, float hw, float hh, float lift, bool lies )
    {
        const float s[4][2] = { { -1, 1 }, { 1, 1 }, { 1, -1 }, { -1, -1 } };
        Vector3     corner[4];
        for ( int i = 0; i < 4; ++i )
        {
            const Vector3 q = lies ? Vector3{ x + s[i][0] * hw, lift, -s[i][1] * hh }
                                   : Vector3{ x + s[i][0] * hw, s[i][1] * hh, lift };
            corner[i] = Vector3Transform( q, m );
        }
        m_level.display( what, corner );
    }
    /** @brief What a piece had built at a moment (mark). */
    struct Mark
    {
        size_t m_metal, m_enamel, m_cloth, m_hazard, m_rust, m_glows, m_lights, m_props, m_extras;
    };
    /** @return where the builders stand now */
    Mark mark() const
    {
        return { m_kit.m_metal.count(), m_kit.m_enamel.count(), m_kit.m_cloth.count(),   m_kit.m_hazard.count(),
                 m_kit.m_rust.count(),  m_kit.m_glows.size(),   m_level.m_lights.size(), m_level.m_props.size(),
                 m_level.m_extras.size() };
    }
    /**
     * @brief Makes everything built since `from` larger about the piece's place (lamps and blocks with it).
     * @param[in] from  the mark before
     * @param[in] k     the factor
     */
    void grow( const Mark &from, float k )
    {
        auto at = [&]( Vector3 p ) { return Vector3Add( m_at, Vector3Scale( Vector3Subtract( p, m_at ), k ) ); };
        m_kit.m_metal.grow( from.m_metal, m_at, k );
        m_kit.m_enamel.grow( from.m_enamel, m_at, k );
        m_kit.m_cloth.grow( from.m_cloth, m_at, k );
        m_kit.m_hazard.grow( from.m_hazard, m_at, k );
        m_kit.m_rust.grow( from.m_rust, m_at, k );
        for ( size_t i = from.m_glows; i < m_kit.m_glows.size(); ++i )
        {
            m_kit.m_glows[i].m_at = at( m_kit.m_glows[i].m_at );
            m_kit.m_glows[i].m_half = Vector3Scale( m_kit.m_glows[i].m_half, k );
        }
        for ( size_t i = from.m_lights; i < m_level.m_lights.size(); ++i )
        {
            m_level.m_lights[i].m_pos = at( m_level.m_lights[i].m_pos );
            m_level.m_lights[i].m_radius *= k;
        }
        for ( size_t i = from.m_props; i < m_level.m_props.size(); ++i )
        {
            m_level.m_props[i].m_pos = at( m_level.m_props[i].m_pos );
            m_level.m_props[i].m_radius *= k;
        }
        for ( size_t i = from.m_extras; i < m_level.m_extras.size(); ++i )
        {
            // (Moved with it, but nobody grows.)
            Matrix       &f = m_level.m_extras[i].m_frame;
            const Vector3 to = at( { f.m12, f.m13, f.m14 } );
            f.m12 = to.x, f.m13 = to.y, f.m14 = to.z;
        }
    }
    static std::string board( unsigned n ) { return "b" + std::to_string( 1 + n % 5 ); }
    /** @brief A couch one is strapped into, looking towards -z (LevelShip.cpp). */
    void seat( float x, float y, float z, float spin, float k );
    /** @brief A lattice girder from a to c: four chords `half` off its middle line, struts and diagonals (LevelOpen.cpp). */
    void truss( MeshBuilder &b, Color k, Vector3 a, Vector3 c, float half, float thick );
    /** @brief A rod along the piece's x, its middle at x, y, z. */
    void rod( MeshBuilder &b, Color k, float x, float y, float z, float radius, float length, int sides = 16 )
    {
        b.m_color = tone( b, k );
        b.cylinder( lieX( x - length * 0.5f, y, z ), radius, length, sides );
    }
    /** @brief An H-girder along the piece's x. */
    void girder( MeshBuilder &b, Color k, float x, float y, float z, float half, float high, float wide )
    {
        box( b, k, place( x, y, z ), half, high, wide * 0.14f );
        for ( float s : { -1.0f, 1.0f } ) box( b, k, place( x, y + s * high, z ), half, high * 0.12f, wide );
    }
    /** @brief A round instrument facing the front, its needle at `at` (-1 .. 1); `hot`: a red end of its scale. */
    void gauge( float x, float y, float z, float r, float at, bool hot = false );
    /** @brief A handwheel facing the front, on its stem. */
    void wheel( Color k, float x, float y, float z, float r );
    /** @brief A desk's stretch: its cabinet, its sloped top with one or two pictures (LevelShip.cpp). */
    void desk( float x, float z, float spin, float hw, unsigned first, int pictures );

    Level    &m_level;
    DressKit &m_kit;
    unsigned  m_seed;
    Vector3   m_at;
    float     m_yaw;
    bool      m_painted = false;   ///< smooth paint in the colours one names (tone)
    Vector3   F, R;                ///< out into the room, along the wall
};

}   // namespace spaceopera
