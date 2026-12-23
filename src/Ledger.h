/**
 * @file Ledger.h
 * @brief What a place puts on the graphics card, so that it can be taken off again when the next one is loaded.
 * @details raylib's meshes and textures are plain values that nobody owns. A place makes some thousand of them (its
 *          walls, its pieces, the figures, its sky), and until December 2026 they all stayed when one left: about half a
 *          gigabyte a place. Now the game opens the ledger when it loads, everything built with MeshBuilder is entered
 *          by itself, textures by ownTexture(), and the game's shutdown clears it. What is made while the ledger is shut
 *          (the title's scene, models kept for the whole run) is nobody's business here.
 * @author Rene Weller
 */
#pragma once

#include <raylib.h>

#include <map>

namespace spaceopera
{

/** @brief The meshes and textures of the place that stands. */
class Ledger
{
public:
    /** @return the one ledger */
    static Ledger &book()
    {
        static Ledger ledger;
        return ledger;
    }

    /**
     * @brief Opens or shuts it: only what is made while it is open is entered.
     * @param[in] open  whether to enter
     * @return whether it was open before
     */
    bool open( bool open )
    {
        const bool was = m_open;
        m_open = open;
        return was;
    }

    /**
     * @brief Enters a mesh (uploaded).
     * @param[in] mesh  the mesh
     */
    void enter( const Mesh &mesh )
    {
        if ( m_open && mesh.vaoId > 0 ) m_meshes[mesh.vaoId] = mesh;
    }

    /**
     * @brief Enters a texture.
     * @param[in] texture  the texture
     */
    void enter( const Texture2D &texture )
    {
        if ( m_open && texture.id > 0 ) m_textures[texture.id] = texture;
    }

    /**
     * @brief Takes a mesh off the card before its place ends. One that is not entered is left alone: it went with its
     *        place, or it is kept for the whole run.
     * @param[in,out] mesh  the mesh (empty afterwards)
     */
    void free( Mesh &mesh )
    {
        if ( m_meshes.erase( mesh.vaoId ) ) UnloadMesh( mesh );
        mesh = {};
    }

    /**
     * @brief Takes a texture off the card before its place ends (one that is not entered is left alone).
     * @param[in,out] texture  the texture (empty afterwards)
     */
    void free( Texture2D &texture )
    {
        if ( m_textures.erase( texture.id ) ) UnloadTexture( texture );
        texture = {};
    }

    /** @brief Takes everything entered off the card and shuts the ledger. */
    void clear()
    {
        for ( auto &[id, mesh] : m_meshes ) UnloadMesh( mesh );
        for ( auto &[id, texture] : m_textures ) UnloadTexture( texture );
        m_meshes.clear();
        m_textures.clear();
        m_open = false;
    }

private:
    std::map<unsigned, Mesh>      m_meshes;         ///< by their vertex array
    std::map<unsigned, Texture2D> m_textures;       ///< by their number
    bool                          m_open = false;   ///< whether what is made is entered
};

/**
 * @brief Enters a texture that lives as long as its place.
 * @param[in] texture  the texture
 * @return the same
 */
inline Texture2D ownTexture( Texture2D texture )
{
    Ledger::book().enter( texture );
    return texture;
}

}   // namespace spaceopera
