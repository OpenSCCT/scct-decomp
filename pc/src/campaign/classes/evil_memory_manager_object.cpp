// evil_memory_manager_object.cpp -- the global memory manager CEvilMemoryManager and its clean-up at the exit
//
// The strings of its methods name the class. The other names are invented.

void SetMemoryManager(void *Manager);       // 0x4fbbd0

// What a memory manager offers to the library that uses it.
class CMemoryManager {
public:
    virtual ~CMemoryManager() {}
    virtual void *Malloc(unsigned int Size) = 0;
    virtual void *Realloc(void *Memory, unsigned int Size) = 0;
    virtual void Free(void *Memory) = 0;
};

// The manager that passes every request on to the engine.
class CEvilMemoryManager : public CMemoryManager {
public:
    CEvilMemoryManager() {}
    virtual ~CEvilMemoryManager() { SetMemoryManager(0); }      // 0x1e7c60
    virtual void *Malloc(unsigned int Size);                    // 0x1e7be0
    virtual void *Realloc(void *Memory, unsigned int Size);     // 0x1e7c00
    virtual void Free(void *Memory);                            // 0x1e7c20
};

static CEvilMemoryManager s_memoryManager;                      // 0x111c221c
