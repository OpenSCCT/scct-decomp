// world_object.cpp -- hkWorldObject, what bodies and phantoms have in common
//
// The names are invented apart from that of the class.
#include "world_object.h"

hkWorldObject::~hkWorldObject()
{
    if (m_collidable.m_shape) {
        const_cast<hkShape*>(m_collidable.m_shape)->removeReference();
    }
}

// Copies what the object is made of.
void hkWorldObject::getCinfo(hkWorldObjectCinfo& info) const
{
    info.m_shape = const_cast<hkShape*>(m_collidable.m_shape);
    info.m_type = (char)m_collidable.m_type;
    info.m_properties.reserveDoubling(m_properties.getSize());
    for (int i = 0; i < m_properties.getSize(); i++) {
        const hkProperty* property = &m_properties[i];
        info.m_properties.pushBackUnchecked(hkProperty(property->m_key, property->m_value));
    }
    info.m_collisionFilterInfo = m_collidable.m_collisionFilterInfo;
}

// Takes the filter number and the properties. The shape stays.
void hkWorldObject::updateFromCinfo(const hkWorldObjectCinfo& info)
{
    if (m_collidable.m_collisionFilterInfo != info.m_collisionFilterInfo) {
        m_collidable.m_collisionFilterInfo = info.m_collisionFilterInfo;
    }
    m_properties.setSize(info.m_properties.getSize());
    for (int i = 0; i < info.m_properties.getSize(); i++) {
        m_properties[i] = hkProperty(info.m_properties[i].m_key, info.m_properties[i].m_value);
    }
}

// Ties a value to the object unless there is one under this number.
void hkWorldObject::addProperty(int key, int value)
{
    for (int i = 0; i < m_properties.getSize(); i++) {
        if (m_properties[i].m_key == key) {
            return;
        }
    }
    m_properties.pushBack(hkProperty(key, value));
}

hkWorldObject::hkWorldObject(const hkWorldObjectCinfo& info)
    : m_world(0),
      m_collidable(info.m_shape, info.m_type)
{
    m_collidable.m_owner = this;
    if (m_collidable.m_shape) {
        const_cast<hkShape*>(m_collidable.m_shape)->addReference();
    }
    updateFromCinfo(info);
}

hkWorldObjectCinfo::hkWorldObjectCinfo()
{
    m_collisionFilterInfo = 0;
    m_shape = 0;
    m_type = hkCollidable::TYPE_BODY;
}
