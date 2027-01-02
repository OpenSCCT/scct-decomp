// evil_memory_manager.cpp -- the sound library and DirectPlay take their memory from the engine
//
// The allocation tags name the class and two of its methods. The names of the functions, the globals
// and the base class are invented.
#include "../core/containers.h"

// What a library asks for its memory (table 0x110db9a4).
class CMemoryManager {
public:
    virtual ~CMemoryManager() {}
    virtual void *Malloc(DWORD Size) = 0;
    virtual void *Realloc(void *Memory, DWORD Size) = 0;
    virtual void Free(void *Memory) = 0;
};

void SetMemoryManager(CMemoryManager *Manager);         // 0x4fbbd0

class CEvilMemoryManager : public CMemoryManager {
public:
    virtual ~CEvilMemoryManager();
    virtual void *Malloc(DWORD Size);
    virtual void *Realloc(void *Memory, DWORD Size);
    virtual void Free(void *Memory);                    // 0x1e7c20
};

extern CEvilMemoryManager GEvilMemoryManager;           // 0x111c221c
extern bool GIsEvilMemoryManagerSet;                    // 0x111c2220

// CEvilMemoryManager::~CEvilMemoryManager -- the library must not use it any more
CEvilMemoryManager::~CEvilMemoryManager()
{
    SetMemoryManager(0);
}

// InitEvilMemoryManager -- tells the library once who gives it memory
void InitEvilMemoryManager()
{
    if (!GIsEvilMemoryManagerSet) {
        SetMemoryManager(&GEvilMemoryManager);
    }
    GIsEvilMemoryManagerSet = true;
}

// CEvilMemoryManager::Malloc -- takes memory from the engine
void *CEvilMemoryManager::Malloc(DWORD Size)
{
    return GMalloc->Malloc(Size, L"CEvilMemoryManager::Malloc");
}

// CEvilMemoryManager::Realloc -- changes the size of a block
void *CEvilMemoryManager::Realloc(void *Memory, DWORD Size)
{
    return GMalloc->Realloc(Memory, Size, L"CEvilMemoryManager::Realloc");
}
