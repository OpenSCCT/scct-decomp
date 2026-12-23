/* string_manager.cpp -- ATL string manager: gives a string block back, hands
   out the shared empty string and names itself as its own copy */

#include "strings.h"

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

// The heap object at RVA 0x374f00 wraps the process heap, which it does not own. The string
// manager at RVA 0x37509c allocates through it. The names of the two objects are invented.

extern "C" __declspec(dllimport) void *__stdcall GetProcessHeap();

CWin32Heap StringHeap(GetProcessHeap());
CAtlStringMgr StringManager(&StringHeap);
