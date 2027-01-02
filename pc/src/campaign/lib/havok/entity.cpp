// entity.cpp -- hkEntity, a body in the world
//
// The names are invented apart from that of the class.
#include "rigid_body.h"

// Copies what the body is made of.
void hkEntity::getCinfo(hkEntityCinfo& info) const
{
    hkWorldObject::getCinfo(info);
    info.m_quality = m_material.m_quality;
    info.unk_1a = unk_5c;
}

// Takes the values that may change.
void hkEntity::updateFromCinfo(const hkEntityCinfo& info)
{
    hkWorldObject::updateFromCinfo(info);
    m_material.m_quality = info.m_quality;
    unk_5c = info.unk_1a;
}

hkEntity::hkEntity(const hkEntityCinfo& info) : hkWorldObject(info)
{
    m_collidable.m_owner = this;
    m_material.m_quality = info.m_quality;
    m_simulationIsland = 0;
    m_isFixed = false;
    unk_5c = info.unk_1a;
    m_deactivator = 0;
    m_indexInIsland = -1;
}

hkEntity::~hkEntity()
{
    tellEntityDeleted(this);
    if (m_deactivator) {
        m_deactivator->removeReference();
    }
}
