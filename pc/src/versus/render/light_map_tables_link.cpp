// light_map_tables_link.cpp -- the tables themselves, one after the other
//
// The initializers make the link place them in this order.
#include "../../unreal_types.h"

FLOAT GFastInvExpTable[512] = { 0 };
FLOAT GFastInvSqrtExpTable[512] = { 0 };
FLOAT GFastInvMantTable[1024] = { 0 };
FLOAT GFastInvSqrtMantTable[1024] = { 0 };
DWORD GFastSqrtTable[2048] = { 0 };
