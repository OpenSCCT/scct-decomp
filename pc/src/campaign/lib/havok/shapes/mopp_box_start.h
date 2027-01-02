// mopp_box_start.h -- how a machine for a box starts on the program of a tree of boxes
//
// The names are invented.
#ifndef CAMPAIGN_LIB_HAVOK_SHAPES_MOPP_BOX_START_H
#define CAMPAIGN_LIB_HAVOK_SHAPES_MOPP_BOX_START_H

#include "../../../math/app_round.h"
#include "mopp_machines.h"

// Begins with a box between two corners.
__forceinline void hkMoppBoxMachine::start(const hkVector4& min, const hkVector4& max, hkMoppBoxQuery& query)
{
    m_minX = appRound((min.x - m_code->m_offset.x) * m_code->m_offset.w) - 1;
    m_maxX = appRound((max.x - m_code->m_offset.x) * m_code->m_offset.w) - 1;
    m_minY = appRound((min.y - m_code->m_offset.y) * m_code->m_offset.w) - 1;
    m_maxY = appRound((max.y - m_code->m_offset.y) * m_code->m_offset.w) - 1;
    m_minZ = appRound((min.z - m_code->m_offset.z) * m_code->m_offset.w) - 1;
    m_maxZ = appRound((max.z - m_code->m_offset.z) * m_code->m_offset.w) - 1;
    query.m_minX = m_minX >> 16;
    query.m_maxX = (m_maxX >> 16) + 1;
    query.m_minY = m_minY >> 16;
    query.m_maxY = (m_maxY >> 16) + 1;
    query.m_minZ = m_minZ >> 16;
    query.m_maxZ = (m_maxZ >> 16) + 1;
    query.m_offsetX = 0;
    query.m_offsetY = 0;
    query.m_offsetZ = 0;
    query.m_keyOffset = 0;
    query.m_shift = 0;
    query.m_properties[0] = 0;
}

// How far a box that is turned reaches along the axes.
__forceinline void hkGetTurnedReach(const hkVector4& halfExtents, const hkTransform& transform, hkVector4& reach)
{
    hkReal x = halfExtents(0);
    hkReal y = halfExtents(1);
    hkReal z = halfExtents(2);
    hkRotation extents;
    extents.m_column0.setMul(x, transform.m_rotation.m_column0);
    extents.m_column1.setMul(y, transform.m_rotation.m_column1);
    extents.m_column2.setMul(z, transform.m_rotation.m_column2);
    extents.m_column0.setAbs(extents.m_column0);
    extents.m_column1.setAbs(extents.m_column1);
    extents.m_column2.setAbs(extents.m_column2);
    reach.setAdd(extents.m_column0, extents.m_column1);
    reach.setAdd(reach, extents.m_column2);
}

// Begins with a box that is turned: the box along the axes around it.
__forceinline void hkMoppBoxMachine::start(const hkVector4& halfExtents, const hkTransform& transform, hkReal tolerance,
                                           hkMoppBoxQuery& query)
{
    hkVector4 reach;
    hkGetTurnedReach(halfExtents, transform, reach);
    {
        // The lower corner is the second vector of a pair in the image.
        hkVector4 corners[2];
        corners[0].setAll(tolerance);
        reach.setAdd(reach, corners[0]);
        corners[1].setNeg(reach);
        reach.setAdd(reach, transform.m_translation);
        corners[1].setAdd(corners[1], transform.m_translation);
        start(corners[1], reach, query);
    }
}

#endif // CAMPAIGN_LIB_HAVOK_SHAPES_MOPP_BOX_START_H
