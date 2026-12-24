// hk_inline_array.h -- hkInlineArray, an array whose first elements lie in itself
//
// It differs from hkInplaceArray only in its storage, which has no alignment of its own. The names are invented.
#ifndef CAMPAIGN_LIB_HAVOK_HK_INLINE_ARRAY_H
#define CAMPAIGN_LIB_HAVOK_HK_INLINE_ARRAY_H

#include "hk_array.h"

template<class T, int NUM_ELEMENTS> class hkInlineArray : public hkArray<T> {
public:
    hkInlineArray() : hkArray<T>(m_storage, 0, NUM_ELEMENTS | NOT_OWNED) {}

    // One more element where the caller knows that there is room for it.
    void pushBackUnchecked(const T& value) { this->m_data[this->m_size++] = value; }
    // Some more elements, which the caller fills in. The caller knows that there is room for them.
    T* expandByUnchecked(int numElements)
    {
        int oldSize = this->m_size;
        this->m_size += numElements;
        return this->m_data + oldSize;
    }

    T m_storage[NUM_ELEMENTS];
};

#endif // CAMPAIGN_LIB_HAVOK_HK_INLINE_ARRAY_H
