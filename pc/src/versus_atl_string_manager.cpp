/* versus_atl_string_manager.cpp -- ATL string manager: hands out reference-counted string blocks */

#include "versus_atl_strings.h"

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
