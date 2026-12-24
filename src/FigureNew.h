/**
 * @file FigureNew.h
 * @brief The looks of the newcomers among the foes (GameFoes4.cpp): the driver and the pledged, the medic, the loader,
 *        the sealer.
 * @author Rene Weller
 */
#pragma once

#include "FigureKinds.h"

#include <string>

namespace spaceopera
{

/** @brief How a newcomer is made. */
struct NewcomerLook
{
    std::string m_body;                            ///< the person under it (assets/models/people)
    Vector3     m_cloth = { 0.4f, 0.4f, 0.4f };    ///< their clothes' colour
    WeaponE     m_weapon = WeaponE::NONE;          ///< how they hold what they carry
    Vector3     m_scale = { 1.0f, 1.0f, 1.0f };    ///< width, height, depth
};

/**
 * @brief The look of a newcomer.
 * @param[in]     kind     "driver", "pledged", "freed" (its collar open, its tool gone), "medic", "loader", "sealer",
 *                         "spotter", "domer", "rigger", "rigged" (both turrets put up)
 * @param[in]     variant  0 .. 2: which of the pledged (two men, a woman)
 * @param[in,out] kit      what they wear and carry
 * @param[out]    out      the person and how they stand
 * @return false if there is none of that name
 */
bool newcomerLook( const std::string &kind, int variant, GearKit &kit, NewcomerLook &out );

}   // namespace spaceopera
