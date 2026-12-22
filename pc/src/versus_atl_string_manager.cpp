/* versus_atl_string_manager.cpp -- ATL string manager: hands out reference-counted string blocks */

struct IAtlMemMgr {
    virtual void *Allocate(unsigned int size) = 0;
    virtual void Free(void *block) = 0;
    virtual void *Reallocate(void *block, unsigned int size) = 0;
    virtual unsigned int GetSize(void *block) = 0;
};

struct IAtlStringMgr;

/* Header in front of the characters of every string. */
struct CStringData {
    IAtlStringMgr *pStringMgr;
    int nDataLength;
    int nAllocLength;
    long nRefs;
};

struct IAtlStringMgr {
    virtual CStringData *Allocate(int length, int charSize) = 0;
    virtual void Free(CStringData *data) = 0;
    virtual CStringData *Reallocate(CStringData *data, int length, int charSize) = 0;
    virtual CStringData *GetNilString() = 0;
    virtual IAtlStringMgr *Clone() = 0;
};

/* The shared empty string. It is never freed, so its reference count starts at two. */
struct CNilStringData : public CStringData {
    CNilStringData()
    {
        pStringMgr = 0;
        nRefs = 2;
        nDataLength = 0;
        nAllocLength = 0;
        achNil[0] = 0;
        achNil[1] = 0;
    }
    void SetManager(IAtlStringMgr *manager) { pStringMgr = manager; }

    unsigned short achNil[2];
};

class CAtlStringMgr : public IAtlStringMgr {
public:
    CAtlStringMgr(IAtlMemMgr *memoryManager);
    virtual CStringData *Allocate(int length, int charSize);
    virtual void Free(CStringData *data);
    virtual CStringData *Reallocate(CStringData *data, int length, int charSize);
    virtual CStringData *GetNilString();
    virtual IAtlStringMgr *Clone();

private:
    IAtlMemMgr *MemoryManager;
    CNilStringData Nil;
};

/* CAtlStringMgr::CAtlStringMgr */
CAtlStringMgr::CAtlStringMgr(IAtlMemMgr *memoryManager) : MemoryManager(memoryManager)
{
    Nil.SetManager(this);
}

/* CAtlStringMgr::Allocate -- rounds the length up to a multiple of eight, terminator included */
CStringData *CAtlStringMgr::Allocate(int length, int charSize)
{
    length = (length + 1 + 7) & ~7;
    CStringData *data = static_cast<CStringData *>(
        MemoryManager->Allocate(sizeof(CStringData) + length * charSize));
    if (!data)
        return 0;
    data->pStringMgr = this;
    data->nRefs = 1;
    data->nAllocLength = length - 1;
    data->nDataLength = 0;
    return data;
}
