// havok_base.h -- the base types of the Havok library: hkBool, hkReal, the memory manager and counted objects
//
// hkBool, hkReal and hkArray are names in the library's own type table. The other names are invented unless a
// comment gives the evidence.
#ifndef CAMPAIGN_LIB_HAVOK_BASE_H
#define CAMPAIGN_LIB_HAVOK_BASE_H

typedef float hkReal;

// A one-byte truth value. Functions return it through a hidden pointer, so it is a class with constructors.
class hkBool {
public:
    hkBool() {}
    hkBool(bool value) : m_bool(value) {}
    operator bool() const { return m_bool != 0; }

private:
    char m_bool;
};

class hkOutStream;

// What a block of memory is used for; the last argument of every allocation. The names are invented.
enum hkMemoryUse {
    HK_USE_IMPORT = 0x05,
    HK_USE_ARCHIVE = 0x06,
    HK_USE_MATH = 0x09,
    HK_USE_DISPLAY = 0x0b,
    HK_USE_VIEWER = 0x0c,
    HK_USE_STRING = 0x11,
    HK_USE_ARRAY = 0x12,
    HK_USE_LINKER = 0x10,
    HK_USE_WORLD_OBJECT = 0x10,
    HK_USE_BASE = 0x13,
    HK_USE_STREAM = 0x15,
    HK_USE_MONITOR = 0x16,
    HK_USE_MAP = 0x17,
    HK_USE_CLASS = 0x19,
    HK_USE_AGENT = 0x1a,
    HK_USE_SHAPE = 0x22,
    HK_USE_LISTENER = 0x1c,
    HK_USE_FILTER = 0x22,
    HK_USE_ACTION = 0x24,
    HK_USE_DEACTIVATOR = 0x26,
    HK_USE_CONSTRAINT = 0x27,
    HK_USE_ENTITY = 0x28
};

// Figures of a memory manager. Invented names.
struct hkMemoryStatistics {
    int m_allocated;
    int m_inUse;
    int unk_08;
    int unk_0c;
};

// The memory manager of the library (table at 0x11149704). "hkConfigMemoryStats.h" is named in one of its texts;
// all names here are invented.
class hkMemory {
public:
    // The stack from which short-lived blocks are cut.
    struct StackArea {
        StackArea() : m_current(0), m_remaining(0), m_previous(0), m_base((char*)-1) {}

        char* m_current;
        int m_remaining;
        StackArea* m_previous;
        char* m_base;
    };

    hkMemory() : m_referenceCount(1) {}

    virtual void* allocate(int numBytes, int use) = 0;
    virtual void deallocate(void* p) = 0;
    virtual void* allocateAligned(int alignment, int numBytes, int use) = 0;
    virtual void deallocateAligned(void* p) = 0;
    virtual void* allocateChunk(int numBytes, int use) = 0;
    virtual void deallocateChunk(void* p, int numBytes, int use) = 0;
    virtual void printStatistics(hkOutStream* stream) = 0;
    virtual void getStatistics(hkMemoryStatistics& statistics) = 0;
    virtual ~hkMemory() {}
    virtual void* allocateStackArea(int numBytes);
    virtual void deallocateStackArea(void* p, int numBytes);

    void setStackArea(void* area, int numBytes);
    void removeReference();

    static void replaceInstance(hkMemory* memory);

    int m_referenceCount;
    StackArea m_stack;
};

// 0x1131b3d8: the memory manager in use.
extern hkMemory* hkMemoryInstance;

// The base of every object that knows its size: operator new writes the size, operator delete reads it. Its
// constructor leaves the count alone. Invented name.
class hkBaseObject {
public:
    hkBaseObject() {}
    virtual ~hkBaseObject() {}

    unsigned short m_memorySize;
    short m_referenceCount;
};

// The base of every counted object.
class hkCountedObject : public hkBaseObject {
public:
    hkCountedObject() { m_referenceCount = 1; }

    void addReference() { ++m_referenceCount; }

    // The text of an error of the library names removeReference.
    void removeReference()
    {
        --m_referenceCount;
        if (m_referenceCount == 0) {
            delete this;
        }
    }
};

// The release of a structure that is neither counted nor of a known size.
#define HK_ALLOCATION()                      \
    void operator delete(void* p)            \
    {                                        \
        hkMemoryInstance->deallocate(p);     \
    }

// The allocation functions of a class that is neither counted nor able to tell its size.
#define HK_SIZED_ALLOCATION(CLASS, USE)                                       \
    void* operator new(unsigned int numBytes)                                 \
    {                                                                         \
        return hkMemoryInstance->allocateChunk(numBytes, USE);                \
    }                                                                         \
    void operator delete(void* p)                                             \
    {                                                                         \
        hkMemoryInstance->deallocateChunk(p, sizeof(CLASS), USE);             \
    }

// The allocation functions of a counted class.
#define HK_COUNTED_ALLOCATION(USE)                                                      \
    __forceinline void* operator new(unsigned int numBytes)                             \
    {                                                                                   \
        void* p = hkMemoryInstance->allocateChunk(numBytes, USE);                       \
        static_cast<hkBaseObject*>(p)->m_memorySize = (unsigned short)numBytes;         \
        return p;                                                                       \
    }                                                                                   \
    void operator delete(void* p)                                                       \
    {                                                                                   \
        hkMemoryInstance->deallocateChunk(p, static_cast<hkBaseObject*>(p)->m_memorySize, USE); \
    }

#endif // CAMPAIGN_LIB_HAVOK_BASE_H
