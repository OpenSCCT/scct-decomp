/* atl_memory.h -- ATL memory managers: the interface and the one over a Win32 heap */
#ifndef VERSUS_LIB_ATL_ATL_MEMORY_H
#define VERSUS_LIB_ATL_ATL_MEMORY_H

struct IAtlMemMgr {
    virtual void *Allocate(unsigned int size) = 0;
    virtual void Free(void *block) = 0;
    virtual void *Reallocate(void *block, unsigned int size) = 0;
    virtual unsigned int GetSize(void *block) = 0;
};

class CWin32Heap : public IAtlMemMgr {
public:
    CWin32Heap(void *heap) : Heap(heap), bOwnHeap(false) {}
    ~CWin32Heap();
    virtual void *Allocate(unsigned int size);
    virtual void Free(void *block);
    virtual void *Reallocate(void *block, unsigned int size);
    virtual unsigned int GetSize(void *block);

private:
    void *Heap;
    bool bOwnHeap;
};

#endif
