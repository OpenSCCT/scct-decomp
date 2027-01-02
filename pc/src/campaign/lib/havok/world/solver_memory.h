// solver_memory.h -- the block of memory in which the constraint solver builds its lists
//
// The names in this file are invented. The solver functions at 0x56d510 to 0x56db20 read the object.
#ifndef CAMPAIGN_LIB_HAVOK_WORLD_SOLVER_MEMORY_H
#define CAMPAIGN_LIB_HAVOK_WORLD_SOLVER_MEMORY_H

#include "../havok_base.h"

// The base without any memory (table at 0x1116fc84).
class hkSolverMemoryBase : public hkCountedObject {
public:
    HK_COUNTED_ALLOCATION(HK_USE_BASE)

    hkSolverMemoryBase();
    virtual ~hkSolverMemoryBase() {}
};

// A block that belongs to the caller (table at 0x1116fc88).
class hkSolverMemory : public hkCountedObject {
public:
    HK_COUNTED_ALLOCATION(HK_USE_BASE)

    hkSolverMemory(void* data, int numBytes);
    virtual ~hkSolverMemory() {}

    void* m_data;
    int m_numBytes;
    hkBool m_isInUse;
};

// A block of 16 KB in the object itself (table at 0x1116fc8c).
class hkFixedSolverMemory : public hkSolverMemory {
public:
    hkFixedSolverMemory();
    virtual ~hkFixedSolverMemory() {}

    static hkCountedObject* create();

    __declspec(align(16)) char m_storage[0x4000];
};

#endif // CAMPAIGN_LIB_HAVOK_WORLD_SOLVER_MEMORY_H
