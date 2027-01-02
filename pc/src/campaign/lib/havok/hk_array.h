// hk_array.h -- the growing array of the Havok library
//
// hkArray is the name in the library's own type table ("hkArray<%s>"). The names of the members and functions are
// invented.
#ifndef CAMPAIGN_LIB_HAVOK_HK_ARRAY_H
#define CAMPAIGN_LIB_HAVOK_HK_ARRAY_H

#include "havok_base.h"

inline void* operator new(unsigned int, void* place) { return place; }

// The parts of an array that do not depend on its element type.
struct hkArrayFunctions {
    // 0x4fc3c0: gives the array room for numElements elements.
    static void __cdecl reserve(void* array, int numElements, int elementSize);
    // 0x4fc430: doubles the room of the array.
    static void __cdecl reserveMore(void* array, int elementSize);
};

// Asks for room for numElements elements (0x59fa40 for bool). The name is invented.
template<class T> inline T* hkAllocateChunk(int numElements, int use)
{
    return static_cast<T*>(hkMemoryInstance->allocateChunk(numElements * sizeof(T), use));
}

// Gives the room of numElements elements back. The name is invented.
template<class T> inline void hkDeallocateChunk(T* p, int numElements, int use)
{
    hkMemory* memory = hkMemoryInstance;
    memory->deallocateChunk(p, numElements * sizeof(T), use);
}

// Retail has the long functions inside every caller, whatever their size.
template<class T> class hkArray {
public:
    HK_SIZED_ALLOCATION(hkArray, HK_USE_ARRAY)

    enum { NOT_OWNED = 0x80000000, CAPACITY_MASK = 0x7fffffff };

    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(NOT_OWNED) {}
    // Elements that the caller fills in.
    explicit hkArray(int numElements)
        : m_data(hkAllocateChunk<T>(numElements, HK_USE_ARRAY)), m_size(numElements), m_capacityAndFlags(numElements)
    {
    }
    __forceinline ~hkArray()
    {
        if ((m_capacityAndFlags & NOT_OWNED) == 0) {
            hkDeallocateChunk(m_data, (m_capacityAndFlags & CAPACITY_MASK), HK_USE_ARRAY);
        }
    }

    // Gives the room back when it is the array's own (0x57cf00).
    void releaseMemory()
    {
        if ((m_capacityAndFlags & NOT_OWNED) == 0) {
            hkDeallocateChunk(m_data, getCapacity(), HK_USE_ARRAY);
        }
    }

    // The same, and leaves an empty array behind (0x586ae0).
    __forceinline void clearAndRelease()
    {
        releaseMemory();
        m_data = 0;
        m_size = 0;
        m_capacityAndFlags = NOT_OWNED;
    }

    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    T* begin() { return m_data; }
    const T* begin() const { return m_data; }
    T* end() { return m_data + m_size; }
    const T* end() const { return m_data + m_size; }
    T& operator[](int i) { return m_data[i]; }
    const T& operator[](int i) const { return m_data[i]; }

    void clear() { m_size = 0; }
    void swap(hkArray& other)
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
    void reserve(int numElements)
    {
        if (getCapacity() < numElements) {
            hkArrayFunctions::reserve(this, numElements, sizeof(T));
        }
    }
    // Room for more elements comes in doubling steps.
    __forceinline void reserveDoubling(int numElements)
    {
        int capacity = getCapacity();
        if (capacity < numElements) {
            int doubled = 2 * capacity;
            hkArrayFunctions::reserve(this, numElements < doubled ? doubled : numElements, sizeof(T));
        }
    }
    __forceinline void setSize(int numElements)
    {
        reserveDoubling(numElements);
        m_size = numElements;
    }
    // The new elements are copies of value.
    __forceinline void setSize(int numElements, const T& value)
    {
        if (numElements > m_size) {
            int oldSize = m_size;
            reserveDoubling(numElements);
            for (int i = oldSize; i < numElements; ++i) {
                m_data[i] = value;
            }
        }
        m_size = numElements;
    }
    __forceinline hkArray& operator=(const hkArray& other)
    {
        if (getCapacity() < other.m_size) {
            if ((m_capacityAndFlags & NOT_OWNED) == 0) {
                hkDeallocateChunk(m_data, getCapacity(), HK_USE_ARRAY);
            }
            m_data = hkAllocateChunk<T>(other.m_size, HK_USE_ARRAY);
            m_capacityAndFlags = other.m_size;
        }
        m_size = other.m_size;
        copy(m_data, other.m_data, other.m_size);
        return *this;
    }
    static __forceinline void copy(T* to, const T* from, int numElements)
    {
        for (int i = 0; i < numElements; ++i) {
            to[i] = from[i];
        }
    }
    void pushBack(const T& value)
    {
        if (m_size == getCapacity()) {
            hkArrayFunctions::reserveMore(this, sizeof(T));
        }
        m_data[m_size++] = value;
    }

    // One more element, which the caller fills in.
    __forceinline T& expandOne()
    {
        if (m_size == getCapacity()) {
            hkArrayFunctions::reserveMore(this, sizeof(T));
        }
        return m_data[m_size++];
    }
    // The same, with the room made as for some more.
    __forceinline T& expandOneDoubling()
    {
        setSize(m_size + 1);
        return back();
    }
    // Some more elements, which the caller fills in; returns the first of them.
    __forceinline T* expandBy(int numElements)
    {
        int oldSize = m_size;
        int newSize = oldSize + numElements;
        reserveDoubling(newSize);
        m_size = newSize;
        return m_data + oldSize;
    }
    // One more element where there is known to be room.
    __forceinline T& expandOneUnchecked() { return m_data[m_size++]; }
    __forceinline void pushBackUnchecked(const T& value) { m_data[m_size++] = value; }
    // Makes a gap of some elements at a place and returns the first of them.
    __forceinline T* insertAt(int i, int numElements)
    {
        int newSize = m_size + numElements;
        int numBehind = m_size - i;
        reserveDoubling(newSize);
        copyBackwards(m_data + i + numElements, m_data + i, numBehind);
        m_size = newSize;
        return m_data + i;
    }
    // Puts the elements of another array in at a place.
    void insertAt(int i, const hkArray& other)
    {
        int numElements = other.m_size;
        int newSize = m_size + numElements;
        int numBehind = m_size - i;
        reserveDoubling(newSize);
        copyBackwards(m_data + i + numElements, m_data + i, numBehind);
        copyBackwards(m_data + i, other.m_data, numElements);
        m_size = newSize;
    }
    static __forceinline void copyBackwards(T* to, const T* from, int numElements)
    {
        for (int i = numElements - 1; i >= 0; --i) {
            to[i] = from[i];
        }
    }
    // Removes an element; those behind it move up.
    __forceinline void removeAtInOrder(int index)
    {
        m_size--;
        for (int i = index; i < m_size; i++) {
            m_data[i] = m_data[i + 1];
        }
    }
    void popBack() { --m_size; }
    // The first place of a value, or -1.
    int indexOf(const T& value) const
    {
        for (int i = 0; i < m_size; ++i) {
            if (m_data[i] == value) {
                return i;
            }
        }
        return -1;
    }
    T& back() { return m_data[m_size - 1]; }

    // The last element takes the place of the removed one.
    __forceinline void removeAt(int index)
    {
        --m_size;
        m_data[index] = m_data[m_size];
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;

protected:
    hkArray(T* data, int size, int capacityAndFlags)
        : m_data(data), m_size(size), m_capacityAndFlags(capacityAndFlags)
    {
    }
};

// An array with room for some elements in itself.
template<class T, int NUM_ELEMENTS> class hkInplaceArray : public hkArray<T> {
public:
    hkInplaceArray() : hkArray<T>(reinterpret_cast<T*>(m_storage), 0, NUM_ELEMENTS | NOT_OWNED) {}
    // Elements that the caller fills in.
    explicit hkInplaceArray(int numElements)
        : hkArray<T>(reinterpret_cast<T*>(m_storage), numElements, NUM_ELEMENTS | NOT_OWNED)
    {
    }

    __forceinline ~hkInplaceArray() {}

    __declspec(align(16)) char m_storage[NUM_ELEMENTS * sizeof(T)];
};

// The same without the alignment of the room.
template<class T, int NUM_ELEMENTS> class hkSmallArray : public hkArray<T> {
public:
    hkSmallArray() : hkArray<T>(reinterpret_cast<T*>(m_storage), 0, NUM_ELEMENTS | NOT_OWNED) {}

    char m_storage[NUM_ELEMENTS * sizeof(T)];
};

#endif // CAMPAIGN_LIB_HAVOK_HK_ARRAY_H
