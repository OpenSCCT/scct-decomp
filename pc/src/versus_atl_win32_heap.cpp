/* versus_atl_win32_heap.cpp -- ATL memory manager that hands out blocks of a Win32 heap */

#include "versus_atl_memory.h"

extern "C" {
__declspec(dllimport) void *__stdcall HeapAlloc(void *heap, unsigned long flags, unsigned int size);
__declspec(dllimport) int __stdcall HeapFree(void *heap, unsigned long flags, void *block);
__declspec(dllimport) void *__stdcall HeapReAlloc(void *heap, unsigned long flags, void *block,
                                                  unsigned int size);
__declspec(dllimport) unsigned int __stdcall HeapSize(void *heap, unsigned long flags,
                                                      const void *block);
__declspec(dllimport) int __stdcall HeapDestroy(void *heap);
}

/* CWin32Heap::~CWin32Heap -- destroys the heap when this object created it */
CWin32Heap::~CWin32Heap()
{
    if (bOwnHeap && Heap) {
        HeapDestroy(Heap);
    }
}

/* CWin32Heap::Allocate */
void *CWin32Heap::Allocate(unsigned int size)
{
    return HeapAlloc(Heap, 0, size);
}

/* CWin32Heap::Free */
void CWin32Heap::Free(void *block)
{
    if (block) {
        HeapFree(Heap, 0, block);
    }
}

/* CWin32Heap::Reallocate */
void *CWin32Heap::Reallocate(void *block, unsigned int size)
{
    if (!block) {
        return Allocate(size);
    }
    return HeapReAlloc(Heap, 0, block, size);
}

/* CWin32Heap::GetSize */
unsigned int CWin32Heap::GetSize(void *block)
{
    return HeapSize(Heap, 0, block);
}
