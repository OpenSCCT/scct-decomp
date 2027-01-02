// array_map.h -- hkArrayMap, pairs of keys and values in an array that is searched from its start
//
// The names in this file are invented.
#ifndef CAMPAIGN_LIB_HAVOK_ARRAY_MAP_H
#define CAMPAIGN_LIB_HAVOK_ARRAY_MAP_H

#include "hk_array.h"

template<class K, class V> class hkArrayMap {
public:
    struct Pair {
        K m_key;
        V m_value;
    };

    hkArrayMap() {}
    ~hkArrayMap();

    V* find(const K& key);
    __forceinline V* findInline(const K& key)
    {
        for (int i = 0; i < m_pairs.getSize(); ++i) {
            if (m_pairs[i].m_key == key) {
                return &m_pairs[i].m_value;
            }
        }
        return 0;
    }
    // Makes the pair when there is none.
    V& operator[](const K& key);
    int remove(const K& key);

    hkArray<Pair> m_pairs;
};

#endif // CAMPAIGN_LIB_HAVOK_ARRAY_MAP_H
