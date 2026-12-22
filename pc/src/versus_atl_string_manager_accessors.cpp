/* versus_atl_string_manager_accessors.cpp -- ATL string manager: gives a string block back, hands
   out the shared empty string and names itself as its own copy.
   The classes are the ones of versus_atl_string_manager.cpp. */

extern "C" long __cdecl _InterlockedIncrement(long volatile *value);
#pragma intrinsic(_InterlockedIncrement)

struct IAtlMemMgr {
    virtual void *Allocate(unsigned int size) = 0;
    virtual void Free(void *block) = 0;
};

struct IAtlStringMgr;

/* Header in front of the characters of every string. */
struct CStringData {
    void AddRef() { _InterlockedIncrement(&nRefs); }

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

/* The shared empty string. */
struct CNilStringData : public CStringData {
    unsigned short achNil[2];
};

class CAtlStringMgr : public IAtlStringMgr {
public:
    virtual void Free(CStringData *data);
    virtual CStringData *GetNilString();
    virtual IAtlStringMgr *Clone();

private:
    IAtlMemMgr *MemoryManager;
    CNilStringData Nil;
};

/* CAtlStringMgr::Free */
void CAtlStringMgr::Free(CStringData *data)
{
    MemoryManager->Free(data);
}

/* CAtlStringMgr::GetNilString -- every user of the empty string holds a reference */
CStringData *CAtlStringMgr::GetNilString()
{
    Nil.AddRef();
    return &Nil;
}

/* CAtlStringMgr::Clone */
IAtlStringMgr *CAtlStringMgr::Clone()
{
    return this;
}
