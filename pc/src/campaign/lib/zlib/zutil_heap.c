/* zutil_heap.c -- the default allocator of D3DX's zlib (public release 1.1.4), which D3DX points at
 * the heap of the process instead of calloc and free. */

__declspec(dllimport) void *__stdcall GetProcessHeap(void);
__declspec(dllimport) void *__stdcall HeapAlloc(void *Heap, unsigned long Flags,
                                                unsigned long Bytes);
__declspec(dllimport) int __stdcall HeapFree(void *Heap, unsigned long Flags, void *Block);

#define HEAP_ZERO_MEMORY 8

/* zcalloc: allocates an array of cleared items (name from the release) */
void *zcalloc(void *opaque, unsigned int items, unsigned int size)
{
    return HeapAlloc(GetProcessHeap(), HEAP_ZERO_MEMORY, items * size);
}

/* zcfree: frees what zcalloc returned (name from the release) */
void zcfree(void *opaque, void *ptr)
{
    HeapFree(GetProcessHeap(), 0, ptr);
}
