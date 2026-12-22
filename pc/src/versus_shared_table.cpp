// versus_shared_table.cpp -- create and release a guarded table shared with another thread
//
// The class is not identified: the names here are invented.
#include "versus_core_misc.h"
#include "versus_app_memzero.h"

extern "C" {
__declspec(dllimport) void __stdcall InitializeCriticalSection(void *Section);
__declspec(dllimport) void __stdcall DeleteCriticalSection(void *Section);
__declspec(dllimport) void __stdcall Sleep(DWORD Milliseconds);
}

inline void *operator new(unsigned int Size) { return GMalloc->Malloc(Size, L"new"); }
inline void *operator new[](unsigned int Size) { return GMalloc->Malloc(Size, L"new"); }
inline void operator delete(void *Original) { GMalloc->Free(Original); }
inline void operator delete[](void *Original) { GMalloc->Free(Original); }

struct FCriticalSectionData {
    BYTE unk_0[24];
};

class FCriticalLock {
public:
    FCriticalLock()
    {
        Section = new FCriticalSectionData;
        InitializeCriticalSection(Section);
    }
    ~FCriticalLock()
    {
        DeleteCriticalSection(Section);
        delete Section;
    }

    FCriticalSectionData *Section;
};

struct FSharedItem {
    BYTE unk_0[36];
};

class FSharedTable {
public:
    static FSharedTable *Create(INT Count);
    static void Exit();

    static FSharedTable *Instance;
    static FSharedItem *Items;
    static INT ItemCount;
    static INT ExitState;
    static FCriticalLock *Lock;
};

// FSharedTable::Create
__declspec(noinline) FSharedTable *FSharedTable::Create(INT Count)
{
    if (!Instance) {
        Instance = new FSharedTable;
        Items = new FSharedItem[Count];
        Lock = new FCriticalLock;
        ItemCount = Count;
        appMemzero(Items, Count * sizeof(FSharedItem));
    }
    return Instance;
}

// FSharedTable::Exit
void FSharedTable::Exit()
{
    if (Instance && !ExitState) {
        ExitState = 1;
        while (ExitState == 1)
            Sleep(1000);
        if (Items) {
            delete[] Items;
            Items = 0;
        }
        delete Lock;
        if (Instance)
            delete Instance;
        Instance = 0;
    }
}

// Scaffolding for the link, not part of the unit.
void Escape(void *Value);
void Driver_Create(INT Count)
{
    Escape(FSharedTable::Create(Count));
    Escape(FSharedTable::Create(Count + 1));
    FSharedTable::Exit();
}
