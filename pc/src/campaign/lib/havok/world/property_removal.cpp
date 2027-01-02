// property_removal.cpp -- takes a property from a thing in the world
//
// The names are invented.
#include "../world_object.h"

// What a property holds.
struct hkPropertyValue {
    hkPropertyValue(int value) : m_value(value) {}

    int m_value;
};

// VIEW: part of hkWorldObject, to be joined with world_object.h
class hkWorldObjectProperties : public hkWorldObject {
public:
    hkPropertyValue removeProperty(int key);
};

// Forgets a property and gives its value, or 0 when there is none of that key.
hkPropertyValue hkWorldObjectProperties::removeProperty(int key)
{
    for (int i = 0; i < m_properties.getSize(); i++) {
        if (m_properties[i].m_key == key) {
            hkProperty property = m_properties[i];
            m_properties.removeAtInOrder(i);
            return hkPropertyValue(property.m_value);
        }
    }
    return hkPropertyValue(0);
}
