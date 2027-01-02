// array_views.h -- members of hkArray that hk_array.h lacks, and small helpers for pointers
//
// Retail has them only as uncalled functions of their own, because every caller has them inline. The names are invented.
#ifndef CAMPAIGN_LIB_HAVOK_ARRAY_VIEWS_H
#define CAMPAIGN_LIB_HAVOK_ARRAY_VIEWS_H

#include "hk_array.h"

// VIEW: part of hkArray, to be joined with hk_array.h
template<class T> class hkArrayView : public hkArray<T> {
public:
    // An array over room that belongs to someone else.
    hkArrayView(T* data, int size, int capacity) : hkArray<T>(data, size, capacity | NOT_OWNED) {}
    // Sets the size where there is known to be room.
    void setSizeUnchecked(int numElements) { m_size = numElements; }
    // Some more elements where there is known to be room; returns the first of them.
    T* expandByUnchecked(int numElements)
    {
        int oldSize = m_size;
        m_size = oldSize + numElements;
        return m_data + oldSize;
    }
};

// A thing some bytes behind another one.
template<class T> inline T* hkAddBytes(void* base, int numBytes)
{
    return reinterpret_cast<T*>(static_cast<char*>(base) + numBytes);
}

#endif // CAMPAIGN_LIB_HAVOK_ARRAY_VIEWS_H
