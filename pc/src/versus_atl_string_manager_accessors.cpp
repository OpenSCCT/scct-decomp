/* versus_atl_string_manager_accessors.cpp -- ATL string manager: gives a string block back, hands
   out the shared empty string and names itself as its own copy */

#include "versus_atl_strings.h"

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
