// versus_light_map_tables_link.cpp -- the tables themselves, one after the other as in retail
//
// The initializers make the link place them in this order. Retail has them in zeroed memory.
#include "unreal_types.h"

FLOAT GFastInvExpTable[512] = { 0 };            // 0x10c86be0
FLOAT GFastInvSqrtExpTable[512] = { 0 };        // 0x10c873e0
FLOAT GFastInvMantTable[1024] = { 0 };          // 0x10c87be0
FLOAT GFastInvSqrtMantTable[1024] = { 0 };      // 0x10c88be0
DWORD GFastSqrtTable[2048] = { 0 };             // 0x10c89be0
