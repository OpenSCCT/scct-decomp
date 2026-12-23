/* versus_atl_strings.h -- ATL string blocks and the manager that hands them out */
#ifndef VERSUS_ATL_STRINGS_H
#define VERSUS_ATL_STRINGS_H

#include "versus_atl_memory.h"

extern "C" long __cdecl _InterlockedIncrement(long volatile *value);
#pragma intrinsic(_InterlockedIncrement)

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
    ~CAtlStringMgr() {}
    virtual CStringData *Allocate(int length, int charSize);
    virtual void Free(CStringData *data);
    virtual CStringData *Reallocate(CStringData *data, int length, int charSize);
    virtual CStringData *GetNilString();
    virtual IAtlStringMgr *Clone();

private:
    IAtlMemMgr *MemoryManager;
    CNilStringData Nil;
};

#endif
