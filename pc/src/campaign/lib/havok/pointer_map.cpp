// pointer_map.cpp -- hkPointerMap, a hash table from numbers or addresses to numbers
//
// The names in this file are invented.
#include "hk_array.h"
#include "pointer_map.h"
#include "text_string.h"

unsigned int hkPointerMap::getFirst() const
{
    int i;
    for (i = 0; i <= m_mask; ++i) {
        if (m_places[i] != 0) {
            break;
        }
    }
    return i;
}

unsigned int hkPointerMap::getKey(unsigned int place) const
{
    return m_places[place];
}

unsigned int hkPointerMap::getValue(unsigned int place) const
{
    return m_places[m_mask + 1 + place];
}

void hkPointerMap::setValue(unsigned int place, unsigned int value)
{
    m_places[m_mask + 1 + place] = value;
}

unsigned int hkPointerMap::getNext(unsigned int place) const
{
    int i;
    for (i = place + 1; i <= m_mask; ++i) {
        if (m_places[i] != 0) {
            break;
        }
    }
    return i;
}

hkBool hkPointerMap::isValid(unsigned int place) const
{
    return (int)place <= m_mask;
}

void hkPointerMap::insert(unsigned int key, unsigned int value)
{
    if (2 * m_numElements > m_mask) {
        resize(2 * m_mask + 2);
    }
    unsigned int i = hash(key) & m_mask;
    while (m_places[i] != 0 && m_places[i] != key) {
        i = (i + 1) & m_mask;
    }
    m_numElements += m_places[i] != key;
    m_places[i] = key;
    m_places[m_mask + 1 + i] = value;
}

unsigned int hkPointerMap::getWithDefault(unsigned int key, unsigned int value) const
{
    unsigned int found = value;
    get(key, &found);
    return found;
}

// Moves the keys behind the free place into it when they belong there.
void hkPointerMap::remove(unsigned int place)
{
    --m_numElements;
    m_places[place] = 0;
    // The start of the row of used places in front of the free one.
    unsigned int first = (place + m_mask) & m_mask;
    while (m_places[first] != 0) {
        first = (first + m_mask) & m_mask;
    }
    first = (first + 1) & m_mask;
    for (unsigned int i = (place + 1) & m_mask; m_places[i] != 0; i = (i + 1) & m_mask) {
        unsigned int key = m_places[i];
        unsigned int home = hash(key) & m_mask;
        if ((i >= first && home > place) || (i < place && (home > place || home <= i)) || (home > place && home < first)) {
            continue;
        }
        m_places[place] = key;
        m_places[m_mask + 1 + place] = m_places[m_mask + 1 + i];
        m_places[i] = 0;
        place = i;
    }
}

int hkPointerMap::removeKey(unsigned int key)
{
    unsigned int place = findKeyInline(key);
    if ((int)place <= m_mask) {
        remove(place);
        return 0;
    }
    return 1;
}

hkBool hkPointerMap::isOk() const
{
    for (int i = 0; i <= m_mask; ++i) {
        if (m_places[i] != 0) {
            unsigned int j = hash(m_places[i]) & m_mask;
            while (m_places[j] != m_places[i]) {
                j = (j + 1) & m_mask;
            }
        }
    }
    return true;
}

hkPointerMap::hkPointerMap()
{
    m_places = hkAllocateChunk<unsigned int>(2 * FIRST_SIZE, HK_USE_ARRAY);
    hkString::setMemory(m_places, 0, 2 * FIRST_SIZE * sizeof(unsigned int));
    m_numElements = 0;
    m_mask = FIRST_SIZE - 1;
}

hkPointerMap::~hkPointerMap()
{
    hkDeallocateChunk(m_places, 2 * (m_mask + 1), HK_USE_ARRAY);
}

void hkPointerMap::resize(int numPlaces)
{
    int numOldPlaces = m_mask + 1;
    unsigned int* oldPlaces = m_places;
    m_places = hkAllocateChunk<unsigned int>(2 * numPlaces, HK_USE_ARRAY);
    hkString::setMemory(m_places, 0, numPlaces * sizeof(unsigned int));
    m_numElements = 0;
    m_mask = numPlaces - 1;
    for (int i = 0; i < numOldPlaces; ++i) {
        if (oldPlaces[i] != 0) {
            insert(oldPlaces[i], oldPlaces[numOldPlaces + i]);
        }
    }
    hkDeallocateChunk(oldPlaces, 2 * numOldPlaces, HK_USE_ARRAY);
}
