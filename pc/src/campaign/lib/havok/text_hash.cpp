// text_hash.cpp -- the hash value of a text in a table of texts
//
// The names in this file are invented.
#include "text_string.h"

// VIEW: part of hkStringMap, to be joined with string_map.h
class hkTextHashTable {
public:
    int findKey(const char* key) const;

    int* m_places;
    int m_numElements;
    int m_mask;
};

// The hash value of a text without its highest bit. hkStringMap has it in line everywhere. An invented name.
static int hash(const char* key)
{
    int value = 0;
    while (*key) {
        value = 31 * value + *key++;
    }
    return value & 0x7fffffff;
}

// FAKEMATCH: hkStringMap::findKey, whose use of hash keeps the separate copy of it
int hkTextHashTable::findKey(const char* key) const
{
    int value = hash(key);
    for (int i = value & m_mask; m_places[i] != -1; i = (i + 1) & m_mask) {
        if (m_places[i] == value && hkString::compare(key, (const char*)m_places[m_mask + 1 + i]) == 0) {
            return i;
        }
    }
    return m_mask + 1;
}
