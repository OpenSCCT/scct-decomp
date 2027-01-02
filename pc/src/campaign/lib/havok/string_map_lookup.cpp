// string_map_lookup.cpp -- the functions of hkStringMap that give the value of a text
//
// The names in this file are invented.
#include "string_map.h"

// Gives the value of a text. Returns 0 when the table has the text. An invented name.
int hkStringMap::get(const char* key, unsigned int* value) const
{
    int place = findKey(key);
    if (place <= m_mask) {
        *value = m_places[(m_mask + 1) + (m_mask + 1) + place];
        return 0;
    }
    return 1;
}

// Returns the value of a text, or the given one when the table does not have the text. An invented name.
unsigned int hkStringMap::getWithDefault(const char* key, unsigned int value) const
{
    unsigned int found = value;
    get(key, &found);
    return found;
}
