// malloc_windows.h -- FMallocWindows, the allocator that takes its memory from Windows
//
// Blocks of up to 32768 bytes come from pools of 64 KB. A pool holds blocks of one size, and 49 tables hold the pools
// of one size each. Larger blocks are taken from Windows one by one. Nothing in the program names these classes: all
// names are invented, except those of the FMalloc functions.
#ifndef CAMPAIGN_CORE_MALLOC_WINDOWS_H
#define CAMPAIGN_CORE_MALLOC_WINDOWS_H

#include "memory_allocator.h"
#include "windows_types.h"

struct _RTL_CRITICAL_SECTION {
    void *DebugInfo;
    LONG LockCount;
    LONG RecursionCount;
    HANDLE OwningThread;
    HANDLE LockSemaphore;
    DWORD SpinCount;
};
typedef struct _RTL_CRITICAL_SECTION CRITICAL_SECTION;

struct FPoolTable;

// The free blocks of a pool that lie next to each other.
struct FFreeBlocks {
    FFreeBlocks *Next;
    DWORD Count;
};

// What is known about 64 KB of memory.
struct FPool {
    DWORD Bytes;                // in use
    DWORD OsBytes;              // taken from Windows
    DWORD Taken;                // blocks in use
    BYTE *Memory;
    FPoolTable *Table;
    FFreeBlocks *FirstFree;
    FPool *Next;
    FPool **PrevLink;           // the pointer that points to this pool

    void Link(FPool *&Before)
    {
        if (Before)
            Before->PrevLink = &Next;
        Next = Before;
        PrevLink = &Before;
        Before = this;
    }
    void Unlink()
    {
        if (Next)
            Next->PrevLink = PrevLink;
        *PrevLink = Next;
    }
};

struct FPoolTable {
    FPool *FirstPool;           // pools with free blocks
    FPool *FullPool;            // pools without
    DWORD BlockSize;
};

class FMallocWindows : public FMalloc {
public:
    enum { NUM_TABLES = 49, NUM_SIZES = 0x8001, POOL_BYTES = 0x10000, POOLS_PER_PAGE = 256 };

    FMallocWindows();                                                           // 0x7f00
    virtual void *Malloc(DWORD Size, const TCHAR *Tag);                         // 0x8090
    virtual void *Realloc(void *Original, DWORD Size, const TCHAR *Tag);        // 0x8280
    virtual void Free(void *Original);                                          // 0x83a0
    virtual void VirtualSlot3();                                                // 0x7f50
    virtual void VirtualSlot4();                                                // 0x7f60
    virtual void Init();                                                        // 0x7f70
    virtual void VirtualSlot6();                                                // 0x8040

    CRITICAL_SECTION Lock;                  // 0x4
    FPoolTable Tables[NUM_TABLES];          // 0x1c
    FPoolTable OsTable;                     // 0x268, for the blocks that Windows gives one by one
    FPool *Pools[256];                      // 0x274, by the upper eight bits of the address
    FPoolTable *SizeTables[NUM_SIZES];      // 0x674, by the size of the block
    UBOOL bInitialized;                     // 0x20678
    INT unk_2067c;
    INT unk_20680;
    INT unk_20684;
    INT unk_20688;
    INT unk_2068c;
    INT unk_20690;
    INT unk_20694;
    DOUBLE unk_20698;
    INT unk_206a0;
};

#endif // CAMPAIGN_CORE_MALLOC_WINDOWS_H
