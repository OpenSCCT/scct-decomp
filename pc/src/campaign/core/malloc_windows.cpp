// malloc_windows.cpp -- the allocator that takes its memory from Windows
#include "malloc_windows.h"
#include "app_memory.h"

#define MEM_COMMIT 0x1000
#define MEM_RELEASE 0x8000
#define PAGE_READWRITE 4

extern "C" {
__declspec(dllimport) LPVOID __stdcall VirtualAlloc(LPVOID, DWORD, DWORD, DWORD);
__declspec(dllimport) BOOL __stdcall VirtualFree(LPVOID, DWORD, DWORD);
__declspec(dllimport) void __stdcall GetSystemInfo(SYSTEM_INFO *);
__declspec(dllimport) void __stdcall InitializeCriticalSection(_RTL_CRITICAL_SECTION *);
__declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION *);
__declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION *);
}

extern DWORD GPageSize;                     // 0x111c8b40, name invented: 4096 until Init asks Windows

// Value rounded up to a multiple of Alignment, a power of two. The name is invented.
inline DWORD AlignUp(DWORD Value, DWORD Alignment) { return (Value + Alignment - 1) & ~(Alignment - 1); }

template<class T> inline T Min(T A, T B) { return A <= B ? A : B; }

// FMallocWindows::FMallocWindows: only the counters are set here. The class name is invented.
FMallocWindows::FMallocWindows()
    : bInitialized(0), unk_2067c(0), unk_20680(0), unk_20684(0), unk_20688(0), unk_2068c(0), unk_20690(0),
      unk_20694(0), unk_20698(0.0), unk_206a0(0)
{
}

// FMallocWindows::Init: lays out the tables and finds the table of every size. The name is invented.
void FMallocWindows::Init()
{
    if (bInitialized)
        return;
    bInitialized = 1;
    SYSTEM_INFO Info;
    GetSystemInfo(&Info);
    GPageSize = Info.dwPageSize;
    OsTable.FirstPool = 0;
    OsTable.FullPool = 0;
    OsTable.BlockSize = 0;
    for (DWORD i = 0; i < NUM_TABLES; i++) {
        Tables[i].FirstPool = 0;
        Tables[i].FullPool = 0;
        Tables[i].BlockSize = (4 + (i & 3)) << (1 + (i >> 2));
    }
    for (DWORD Size = 0; Size < NUM_SIZES; Size++) {
        DWORD Table = 0;
        while (Tables[Table].BlockSize < Size)
            Table++;
        SizeTables[Size] = &Tables[Table];
    }
    appMemzero(Pools, sizeof(Pools));
    InitializeCriticalSection(&Lock);
}

// FMallocWindows::Malloc: the next free block of a pool, or whole pages for a large size. The tag is not used.
void *FMallocWindows::Malloc(DWORD Size, const TCHAR *)
{
    EnterCriticalSection(&Lock);
    FFreeBlocks *Free;
    if (Size < NUM_SIZES) {
        FPoolTable *Table = SizeTables[Size];
        FPool *Pool = Table->FirstPool;
        if (!Pool) {
            DWORD Blocks = POOL_BYTES / Table->BlockSize;
            DWORD Bytes = Blocks * Table->BlockSize;
            Free = (FFreeBlocks *)VirtualAlloc(0, Bytes, MEM_COMMIT, PAGE_READWRITE);
            FPool *&Page = Pools[(DWORD)Free >> 24];
            if (!Page)
                Page = (FPool *)VirtualAlloc(0, 256 * sizeof(FPool), MEM_COMMIT, PAGE_READWRITE);
            Pool = &Page[((DWORD)Free >> 16) & 255];
            Pool->Link(Table->FirstPool);
            Pool->Memory = (BYTE *)Free;
            Pool->Bytes = Bytes;
            Pool->OsBytes = AlignUp(Bytes, GPageSize);
            Pool->Table = Table;
            Pool->Taken = 0;
            Pool->FirstFree = Free;
            Free->Count = Blocks;
            Free->Next = 0;
        }
        Pool->Taken++;
        Pool->FirstFree->Count--;
        Free = (FFreeBlocks *)((BYTE *)Pool->FirstFree + Table->BlockSize * Pool->FirstFree->Count);
        if (!Pool->FirstFree->Count) {
            Pool->FirstFree = Pool->FirstFree->Next;
            if (!Pool->FirstFree) {
                Pool->Unlink();
                Pool->Link(Table->FullPool);
            }
        }
    } else {
        DWORD OsBytes = AlignUp(Size, GPageSize);
        Free = (FFreeBlocks *)VirtualAlloc(0, OsBytes, MEM_COMMIT, PAGE_READWRITE);
        FPool *&Page = Pools[(DWORD)Free >> 24];
        if (!Page)
            Page = (FPool *)VirtualAlloc(0, 256 * sizeof(FPool), MEM_COMMIT, PAGE_READWRITE);
        FPool *Pool = &Page[((DWORD)Free >> 16) & 255];
        Pool->Memory = (BYTE *)Free;
        Pool->Bytes = Size;
        Pool->OsBytes = OsBytes;
        Pool->Table = &OsTable;
    }
    LeaveCriticalSection(&Lock);
    return Free;
}

// FMallocWindows::Realloc: keeps the block where the new size suits it, otherwise moves it.
void *FMallocWindows::Realloc(void *Original, DWORD Size, const TCHAR *Tag)
{
    void *Result = Original;
    if (Original && Size) {
        FPool *Pool = &Pools[(DWORD)Original >> 24][((DWORD)Original >> 16) & 255];
        if (Pool->Table != &OsTable) {
            if (Size > Pool->Table->BlockSize || SizeTables[Size] != Pool->Table) {
                Result = Malloc(Size, Tag);
                appMemcpy(Result, Original, Min(Size, Pool->Table->BlockSize));
                Free(Original);
            }
        } else if (Size > Pool->OsBytes || Size * 3 < Pool->OsBytes * 2) {
            Result = Malloc(Size, Tag);
            appMemcpy(Result, Original, Min(Size, Pool->Bytes));
            Free(Original);
        } else {
            Pool->Bytes = Size;
        }
    } else if (!Original && Size) {
        Result = Malloc(Size, Tag);
    } else {
        if (Original)
            Free(Original);
        Result = 0;
    }
    return Result;
}

// FMallocWindows::Free: puts the block back into its pool. Windows gets an empty pool back.
void FMallocWindows::Free(void *Original)
{
    if (!Original)
        return;
    EnterCriticalSection(&Lock);
    FPool *Pool = &Pools[(DWORD)Original >> 24][((DWORD)Original >> 16) & 255];
    if (Pool->Table != &OsTable) {
        if (!Pool->FirstFree) {
            Pool->Unlink();
            Pool->Link(Pool->Table->FirstPool);
        }
        FFreeBlocks *Free = (FFreeBlocks *)Original;
        Free->Count = 1;
        Free->Next = Pool->FirstFree;
        Pool->FirstFree = Free;
        if (--Pool->Taken == 0) {
            Pool->Unlink();
            VirtualFree(Pool->Memory, 0, MEM_RELEASE);
        }
    } else {
        VirtualFree(Original, 0, MEM_RELEASE);
    }
    LeaveCriticalSection(&Lock);
}
