// hk_object_array.h -- the growing array of the Havok library for elements with constructors
//
// Every name in this file is invented. The library's type table does not tell this array from hkArray.
#ifndef CAMPAIGN_LIB_HAVOK_HK_OBJECT_ARRAY_H
#define CAMPAIGN_LIB_HAVOK_HK_OBJECT_ARRAY_H

#include "hk_array.h"

template<class T> class hkObjectArray {
public:
    enum { NOT_OWNED = 0x80000000, CAPACITY_MASK = 0x7fffffff };

    hkObjectArray() : m_data(0), m_size(0), m_capacityAndFlags(NOT_OWNED) {}
    // Room for numElements elements, which the caller constructs.
    hkObjectArray(int numElements)
        : m_data(hkAllocateChunk<T>(numElements, HK_USE_ARRAY)), m_size(numElements),
          m_capacityAndFlags(numElements)
    {
    }
    __forceinline hkObjectArray(const hkObjectArray& other)
    {
        int numElements = other.m_size;
        m_data = hkAllocateChunk<T>(numElements, HK_USE_ARRAY);
        m_size = numElements;
        m_capacityAndFlags = numElements;
        T* data = m_data;
        for (int i = 0; i < other.m_size; ++i) {
            new (&data[i]) T(other.m_data[i]);
        }
    }
    __forceinline ~hkObjectArray()
    {
        for (int i = 0; i < m_size; ++i) {
            m_data[i].~T();
        }
        releaseMemory();
    }

    __forceinline hkObjectArray& operator=(const hkObjectArray& other)
    {
        if (other.m_size > getCapacity()) {
            destroy(m_data, m_size);
            setSizeUnchecked(other.m_size);
            T* data = m_data;
            for (int i = 0; i < other.m_size; ++i) {
                new (&data[i]) T(other.m_data[i]);
            }
        } else if (other.m_size > m_size) {
            int i;
            for (i = 0; i < m_size; ++i) {
                m_data[i] = other.m_data[i];
            }
            T* data = m_data;
            for (; i < other.m_size; ++i) {
                new (&data[i]) T(other.m_data[i]);
            }
        } else {
            int i;
            for (i = 0; i < other.m_size; ++i) {
                m_data[i] = other.m_data[i];
            }
            for (; i < m_size; ++i) {
                m_data[i].~T();
            }
        }
        return *this;
    }

    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    T& operator[](int i) { return m_data[i]; }
    const T& operator[](int i) const { return m_data[i]; }

    // Room for numElements elements. The elements move into it, or the free places get new elements.
    __forceinline void reserve(int numElements)
    {
        int capacity = getCapacity();
        if (numElements > capacity) {
            int doubled = 2 * capacity;
            int newCapacity = numElements < doubled ? doubled : numElements;
            // What the array had before it grew.
            struct Storage {
                T* m_data;
                int m_size;
                int m_capacityAndFlags;
            };
            Storage old;
            old.m_data = m_data;
            m_data = 0;
            old.m_size = m_size;
            m_size = 0;
            old.m_capacityAndFlags = m_capacityAndFlags;
            m_capacityAndFlags = NOT_OWNED;
            reserveDoubling(newCapacity);
            const T* oldData = old.m_data;
            T* data = m_data;
            int oldSize = old.m_size;
            for (int i = 0; i < oldSize; ++i) {
                new (&data[i]) T(oldData[i]);
            }
            destroy(old.m_data, old.m_size);
            if ((old.m_capacityAndFlags & NOT_OWNED) == 0) {
                hkDeallocateChunk(old.m_data, old.m_capacityAndFlags & CAPACITY_MASK, HK_USE_ARRAY);
            }
        } else {
            T* data = m_data;
            for (int i = m_size; i < numElements; ++i) {
                new (&data[i]) T;
            }
        }
    }
    // The new elements are constructed.
    __forceinline void setSize(int numElements)
    {
        int oldSize = m_size;
        if (numElements < oldSize) {
            for (int i = numElements; i < oldSize; ++i) {
                m_data[i].~T();
            }
        } else {
            reserve(numElements);
            T* data = m_data;
            for (int i = oldSize; i < numElements; ++i) {
                new (&data[i]) T;
            }
        }
        m_size = numElements;
    }
    // Some more elements; returns the first of them.
    __forceinline T* expandBy(int numElements)
    {
        int oldSize = m_size;
        setSize(oldSize + numElements);
        return m_data + oldSize;
    }
    // The new elements are copies of value.
    __forceinline void setSize(int numElements, const T& value)
    {
        int oldSize = m_size;
        setSize(numElements);
        if (oldSize < numElements) {
            for (int i = oldSize; i < numElements; ++i) {
                m_data[i] = value;
            }
        }
    }
    // Changes places with another array.
    void swap(hkObjectArray& other)
    {
        T* data = m_data;
        m_data = other.m_data;
        other.m_data = data;
        int size = m_size;
        m_size = other.m_size;
        other.m_size = size;
        int capacityAndFlags = m_capacityAndFlags;
        m_capacityAndFlags = other.m_capacityAndFlags;
        other.m_capacityAndFlags = capacityAndFlags;
    }
    void reserveDoubling(int numElements)
    {
        int capacity = getCapacity();
        if (capacity < numElements) {
            int doubled = 2 * capacity;
            hkArrayFunctions::reserve(this, numElements < doubled ? doubled : numElements,
                sizeof(T));
        }
    }
    // Gives the array its size without constructing or destroying anything.
    void setSizeUnchecked(int numElements)
    {
        reserveDoubling(numElements);
        m_size = numElements;
    }
    void releaseMemory()
    {
        if ((m_capacityAndFlags & NOT_OWNED) == 0) {
            hkDeallocateChunk(m_data, getCapacity(), HK_USE_ARRAY);
        }
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;

private:
    static void construct(T* data, int numElements)
    {
        for (int i = 0; i < numElements; ++i) {
            new (&data[i]) T;
        }
    }
    void destroy(T* data, int numElements)
    {
        for (int i = 0; i < numElements; ++i) {
            data[i].~T();
        }
    }
};

#endif // CAMPAIGN_LIB_HAVOK_HK_OBJECT_ARRAY_H
