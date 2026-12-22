// versus_atl_string_globals.cpp -- the heap and the manager behind every ATL string, constructed
// at startup
//
// The heap object at RVA 0x374f00 wraps the process heap, which it does not own. The string
// manager at RVA 0x37509c allocates through it. The names of the two objects are invented.

extern "C" __declspec(dllimport) void *__stdcall GetProcessHeap();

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

struct CStringData;

struct IAtlStringMgr {
    virtual CStringData *Allocate(int length, int charSize) = 0;
    virtual void Free(CStringData *data) = 0;
    virtual CStringData *Reallocate(CStringData *data, int length, int charSize) = 0;
    virtual CStringData *GetNilString() = 0;
    virtual IAtlStringMgr *Clone() = 0;
};

class CAtlStringMgr : public IAtlStringMgr {
public:
    CAtlStringMgr(IAtlMemMgr *memoryManager);
    ~CAtlStringMgr() {}
    virtual CStringData *Allocate(int length, int charSize);
    virtual void Free(CStringData *data);
    virtual CStringData *Reallocate(CStringData *data, int length, int charSize);
    virtual CStringData *GetNilString();
    virtual IAtlStringMgr *Clone();

private:
    IAtlMemMgr *MemoryManager;
    unsigned char unk_8[0x1c - 8];
};

CWin32Heap StringHeap(GetProcessHeap());
CAtlStringMgr StringManager(&StringHeap);
