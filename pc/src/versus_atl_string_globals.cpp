// versus_atl_string_globals.cpp -- the heap and the manager behind every ATL string, constructed
// at startup
//
// The heap object at RVA 0x374f00 wraps the process heap, which it does not own. The string
// manager at RVA 0x37509c allocates through it. The names of the two objects are invented.

#include "versus_atl_strings.h"

extern "C" __declspec(dllimport) void *__stdcall GetProcessHeap();

CWin32Heap StringHeap(GetProcessHeap());
CAtlStringMgr StringManager(&StringHeap);
