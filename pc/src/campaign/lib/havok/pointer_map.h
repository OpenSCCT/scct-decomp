// pointer_map.h -- hkPointerMap, a hash table from numbers or addresses to numbers
//
// The names in this file are invented.
#ifndef CAMPAIGN_LIB_HAVOK_POINTER_MAP_H
#define CAMPAIGN_LIB_HAVOK_POINTER_MAP_H

#include "havok_base.h"

// The keys come first and the values behind them. A key of 0 marks a free place. The size is a power of two.
class hkPointerMap {
public:
    enum { FIRST_SIZE = 16 };

    hkPointerMap();
    ~hkPointerMap();

    int getSize() const { return m_numElements; }
    // Places are numbers, and a number above the last one means none.
    unsigned int getFirst() const;
    unsigned int getNext(unsigned int place) const;
    hkBool isValid(unsigned int place) const;
    unsigned int getKey(unsigned int place) const;
    unsigned int getValue(unsigned int place) const;
    void setValue(unsigned int place, unsigned int value);

    unsigned int findKey(unsigned int key) const; // 0x501440
    int get(unsigned int key, unsigned int* value) const; // 0x501480
    unsigned int getWithDefault(unsigned int key, unsigned int value) const;
    void insert(unsigned int key, unsigned int value);
    void remove(unsigned int place);
    int removeKey(unsigned int key);
    void resize(int numPlaces);
    // Looks each key up. A damaged table would keep it from ending.
    hkBool isOk() const;

private:
    static unsigned int hash(unsigned int key) { return (key >> 4) * 0x9e3779b1; }

    __forceinline unsigned int findKeyInline(unsigned int key) const
    {
        for (unsigned int i = hash(key) & m_mask; m_places[i] != 0; i = (i + 1) & m_mask) {
            if (m_places[i] == key) {
                return i;
            }
        }
        return m_mask + 1;
    }

    unsigned int* m_places;
    int m_numElements;
    int m_mask;
};

// The same with keys and values of one type each.
template<class K, class V> class hkPointerMapOf {
public:
    void insert(K key, V value) { m_map.insert((unsigned int)key, (unsigned int)value); }
    unsigned int findKey(K key) const { return m_map.findKey((unsigned int)key); }
    unsigned int getFirst() const { return m_map.getFirst(); }
    unsigned int getNext(unsigned int place) const { return m_map.getNext(place); }
    hkBool isValid(unsigned int place) const { return m_map.isValid(place); }
    V getValue(unsigned int place) const { return (V)m_map.getValue(place); }
    void setValue(unsigned int place, V value) { m_map.setValue(place, (unsigned int)value); }
    void remove(unsigned int place) { m_map.remove(place); }

private:
    hkPointerMap m_map;
};

#endif // CAMPAIGN_LIB_HAVOK_POINTER_MAP_H
