// string_map.h -- hkStringMap, a hash table from texts to numbers or addresses
//
// The names in this file are invented.
#ifndef CAMPAIGN_LIB_HAVOK_STRING_MAP_H
#define CAMPAIGN_LIB_HAVOK_STRING_MAP_H

#include "havok_base.h"

// The hash values of the texts come first, then the texts, then the numbers. The texts stay with the caller. A hash
// value of -1 marks a free place. The size is a power of two.
class hkStringMap {
public:
    enum { FREE = -1 };

    hkStringMap();  // 0x6edaf0
    ~hkStringMap(); // 0x6edb30

    int getSize() const { return m_numElements; }
    // Places are numbers, and a number above the last one means none.
    int getFirst() const;
    int getNext(int place) const;
    hkBool isValid(int place) const;
    const char* getKey(int place) const;
    unsigned int getValue(int place) const;
    void setValue(int place, unsigned int value);

    void insert(const char* key, unsigned int value); // 0x6ed7e0
    int findKey(const char* key) const;
    int get(const char* key, unsigned int* value) const; // 0x6ed910
    unsigned int getWithDefault(const char* key, unsigned int value) const; // 0x6ed950
    void remove(unsigned int place);
    int removeKey(const char* key);
    // Looks each text up. A damaged table would keep it from ending.
    hkBool isOk() const;

private:
    __forceinline static int hash(const char* key)
    {
        unsigned int value = 0;
        for (int i = 0; key[i] != 0; ++i) {
            value = 31 * value + key[i];
        }
        return value & 0x7fffffff;
    }

    int* m_places;
    int m_numElements;
    int m_mask;
};

// The same with values of one type.
template<class V> class hkStringMapOf {
public:
    HK_SIZED_ALLOCATION(hkStringMapOf, HK_USE_MAP)

    void insert(const char* key, V value) { m_map.insert(key, (unsigned int)value); }
    int get(const char* key, V* value) const { return m_map.get(key, (unsigned int*)value); }
    int getFirst() const { return m_map.getFirst(); }
    int getNext(int place) const { return m_map.getNext(place); }
    hkBool isValid(int place) const { return m_map.isValid(place); }
    const char* getKey(int place) const { return m_map.getKey(place); }

private:
    hkStringMap m_map;
};

#endif // CAMPAIGN_LIB_HAVOK_STRING_MAP_H
