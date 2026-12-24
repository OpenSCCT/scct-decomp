// string_map.cpp -- hkStringMap, a hash table from texts to numbers or addresses
//
// The names in this file are invented.
#include "string_map.h"
#include "text_string.h"

int hkStringMap::getFirst() const
{
    int i;
    for (i = 0; i <= m_mask; ++i) {
        if (m_places[i] != FREE) {
            break;
        }
    }
    return i;
}

const char* hkStringMap::getKey(int place) const
{
    return (const char*)m_places[m_mask + 1 + place];
}

unsigned int hkStringMap::getValue(int place) const
{
    return m_places[2 * (m_mask + 1) + place];
}

void hkStringMap::setValue(int place, unsigned int value)
{
    m_places[2 * (m_mask + 1) + place] = value;
}

int hkStringMap::getNext(int place) const
{
    int i;
    for (i = place + 1; i <= m_mask; ++i) {
        if (m_places[i] != FREE) {
            break;
        }
    }
    return i;
}

hkBool hkStringMap::isValid(int place) const
{
    return place <= m_mask;
}

int hkStringMap::findKey(const char* key) const
{
    int value = hash(key);
    for (int i = value & m_mask; m_places[i] != FREE; i = (i + 1) & m_mask) {
        if (m_places[i] == value && hkString::compare(key, (const char*)m_places[m_mask + 1 + i]) == 0) {
            return i;
        }
    }
    return m_mask + 1;
}

// Moves the texts behind the free place into it when they belong there.
void hkStringMap::remove(unsigned int place)
{
    --m_numElements;
    m_places[place] = FREE;
    // The start of the row of used places in front of the free one.
    unsigned int first = (place + m_mask) & m_mask;
    while (m_places[first] != FREE) {
        first = (first + m_mask) & m_mask;
    }
    first = (first + 1) & m_mask;
    for (unsigned int i = (place + 1) & m_mask; m_places[i] != FREE; i = (i + 1) & m_mask) {
        unsigned int home = m_places[i] & m_mask;
        if ((i >= first && home > place) || (i < place && (home > place || home <= i)) || (home > place && home < first)) {
            continue;
        }
        m_places[place] = m_places[i];
        m_places[m_mask + 1 + place] = m_places[m_mask + 1 + i];
        m_places[2 * (m_mask + 1) + place] = m_places[2 * (m_mask + 1) + i];
        m_places[i] = FREE;
        place = i;
    }
}

int hkStringMap::removeKey(const char* key)
{
    int place = findKey(key);
    if (place <= m_mask) {
        remove(place);
        return 0;
    }
    return 1;
}

hkBool hkStringMap::isOk() const
{
    for (int i = 0; i <= m_mask; ++i) {
        int value = m_places[i];
        if (value != FREE) {
            const char* key = getKey(i);
            int j = value & m_mask;
            while (m_places[j] != value || hkString::compare(key, (const char*)m_places[m_mask + 1 + j]) != 0) {
                j = (j + 1) & m_mask;
            }
        }
    }
    return true;
}
