/**
 * @file FigureKinds.h
 * @brief What makes one kind of man look unlike another: the gear a figure wears over its body (rigid pieces on its
 *        bones, cloth that hangs and swings) and the kit to build it with (as in part 2, without its factions' looks).
 * @details A figure's gear is authored in the frames of its bones as the boxes of Figure.cpp stand (metres: x to the
 *          figure's left, y up, z ahead). PELVIS has its origin at the hips (0.97 m above the ground), SPINE 0.1 m above
 *          it (the chest's middle at y 0.33, the shoulders at x +-0.29, y 0.44), HEAD 0.56 m above SPINE (the head's
 *          middle near y 0.12). The arms' and legs' bones run from their joint along -y (upper arm 0.31 m, forearm with
 *          the hand 0.31, thigh 0.42, shin 0.40), the foot's from the ankle. WEAPON has its origin in the right hand's
 *          grip, +z along the weapon (a gun's muzzle at z 0.64, a haft's head at 0.86).
 * @author Rene Weller
 */
#pragma once

#include "Figure.h"
#include "MeshBuilder.h"

#include <raylib.h>

#include <map>
#include <string>
#include <tuple>
#include <vector>

namespace spaceopera
{

/** @brief The surfaces gear is made of (indices into the scene's list). */
struct GearSurfaces
{
    int m_cloth;   ///< white cloth, tinted by each piece (and every drape)
    int m_metal;   ///< steel
    int m_dark;    ///< dark plates, rubber, straps
    int m_rust;    ///< rusty steel
    int m_brass;   ///< brass
    int m_glow;    ///< what glows (the piece's glow)
};

/** @brief What a piece is made of. */
enum class GearE : int
{
    CLOTH,   ///< cloth in the colour given
    METAL,   ///< steel
    DARK,    ///< dark plate or rubber
    RUST,    ///< rusty steel
    BRASS,   ///< brass
    GLOW     ///< a light
};

/** @brief Collects a figure's gear: pieces of the same bone, stuff and colour become one mesh (one draw). */
class GearKit
{
public:
    /**
     * @brief Starts an empty kit.
     * @param[in] surfaces  what it is made of
     */
    explicit GearKit( const GearSurfaces &surfaces ) : m_surfaces( surfaces ) {}

    /**
     * @brief The builder for pieces on a bone, made of one thing; add shapes to it in the bone's frame.
     * @param[in] bone    the bone
     * @param[in] what    the stuff
     * @param[in] colour  the cloth's colour (ignored for other stuff)
     * @param[in] glow    a light's glow (GLOW only)
     * @return the builder
     */
    MeshBuilder &on( BoneE bone, GearE what, Color colour = WHITE, Vector4 glow = { -1.0f, 0.0f, 0.0f, 0.0f } );

    /**
     * @brief A rounded box.
     * @param[in] bone    the bone
     * @param[in] what    the stuff
     * @param[in] colour  the cloth's colour
     * @param[in] at      its middle
     * @param[in] half    half its size
     * @param[in] radius  its edges' radius
     * @param[in] turn    its rotation
     */
    void box( BoneE bone, GearE what, Color colour, Vector3 at, Vector3 half, float radius = 0.02f,
              Vector3 turn = { 0.0f, 0.0f, 0.0f } );

    /**
     * @brief A light: a small rounded box that glows.
     * @param[in] bone  the bone
     * @param[in] glow  its colour
     * @param[in] at    its middle
     * @param[in] half  half its size
     * @param[in] turn  its rotation
     */
    void lamp( BoneE bone, Vector4 glow, Vector3 at, Vector3 half, Vector3 turn = { 0.0f, 0.0f, 0.0f } );

    /**
     * @brief A tube through points.
     * @param[in] bone    the bone
     * @param[in] what    the stuff
     * @param[in] colour  the cloth's colour
     * @param[in] path    its middle line
     * @param[in] radius  its radius
     * @param[in] sides   segments around
     */
    void tube( BoneE bone, GearE what, Color colour, const std::vector<Vector3> &path, float radius, int sides = 6 );

    /**
     * @brief A turned profile about an axis of its own.
     * @param[in] bone     the bone
     * @param[in] what     the stuff
     * @param[in] colour   the cloth's colour
     * @param[in] at       the profile's origin
     * @param[in] turn     the axis' rotation (none: along y)
     * @param[in] profile  (radius, height) points from bottom to top (a repeated point: a hard edge)
     * @param[in] sides    segments around
     * @param[in] stretch  the ring's size along x and z (an oval)
     */
    void turned( BoneE bone, GearE what, Color colour, Vector3 at, Vector3 turn, const std::vector<Vector2> &profile,
                 int sides = 16, Vector2 stretch = { 1.0f, 1.0f } );

    /** @brief One ring of a drape: at a height (the standing figure's, metres above the ground), an oval. */
    struct Ring
    {
        float m_y;          ///< height
        float m_x;          ///< half width
        float m_z;          ///< half depth
        float m_back = 0;   ///< its middle behind the body's (m)
    };

    /**
     * @brief Cloth hung on the body: a coat, a skirt, an apron, a cape. It is skinned to the hips, the chest, the thighs
     *        and the shins, so it follows the stride and the fall and never opens a gap.
     * @param[in] colour  its colour
     * @param[in] rings   from the top down
     * @param[in] from    where the arc starts (radians; 0 ahead, pi/2 the left, pi behind)
     * @param[in] to      where it ends (from + 2 pi: all round)
     * @param[in] ragged  the hem's teeth (m; 0 a straight hem)
     */
    void drape( Color colour, const std::vector<Ring> &rings, float from = 0.0f, float to = 6.2831853f,
                float ragged = 0.0f );

    /**
     * @brief For the many (foot soldiers, not bosses): brass is drawn as golden cloth, one draw less on many bones.
     */
    void thin() { m_thin = true; }

    /** @return the gear, its meshes uploaded (the kit is empty afterwards) */
    FigureGear build();

private:
    using Key = std::tuple<int, int, int, int, int>;   ///< bone, stuff, glow (hundredths)

    /** @brief What one builder is for. */
    struct Batch
    {
        BoneE       m_bone;     ///< the bone
        GearE       m_what;     ///< the stuff
        Vector4     m_glow;     ///< the glow
        MeshBuilder m_shapes;   ///< what is in it
    };

    GearSurfaces             m_surfaces;
    bool                     m_thin = false;   ///< brass as cloth
    std::map<Key, Batch>     m_batches;
    std::vector<FigureDrape> m_drapes;
};

}   // namespace spaceopera
