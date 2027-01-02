// solver_memory.cpp -- the block of memory in which the constraint solver builds its lists
//
// The names in this file are invented.
#include "solver_memory.h"

// The base object has nothing but its count. An invented name.
hkSolverMemoryBase::hkSolverMemoryBase()
{
}

// Uses a block that belongs to the caller. An invented name.
hkSolverMemory::hkSolverMemory(void* data, int numBytes) : m_data(data), m_numBytes(numBytes), m_isInUse(false)
{
}

// Uses the block in the object itself. An invented name.
hkFixedSolverMemory::hkFixedSolverMemory() : hkSolverMemory(m_storage, sizeof(m_storage))
{
}

// Makes the object that the library uses from its start. An invented name.
hkCountedObject* hkFixedSolverMemory::create()
{
    return new hkFixedSolverMemory;
}
