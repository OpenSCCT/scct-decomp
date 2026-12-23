/* versus_atl_string_reallocate.cpp -- ATL string manager: grows a string block */

#include "versus_atl_strings.h"

/* CAtlStringMgr::Reallocate -- rounds the length up as Allocate does */
CStringData *CAtlStringMgr::Reallocate(CStringData *data, int length, int charSize)
{
    length = (length + 1 + 7) & ~7;
    CStringData *grown = static_cast<CStringData *>(
        MemoryManager->Reallocate(data, sizeof(CStringData) + length * charSize));
    if (!grown)
        return 0;
    grown->nAllocLength = length - 1;
    return grown;
}
