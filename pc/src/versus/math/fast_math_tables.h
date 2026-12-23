// fast_math_tables.h -- the lookup tables of the fast square roots
#ifndef VERSUS_MATH_FAST_MATH_TABLES_H
#define VERSUS_MATH_FAST_MATH_TABLES_H

#include "../../unreal_types.h"

extern FLOAT GFastInvExpTable[512];
extern FLOAT GFastInvSqrtExpTable[512];
extern FLOAT GFastInvMantTable[1024];
extern FLOAT GFastInvSqrtMantTable[1024];
extern DWORD GFastSqrtTable[2048];

extern BYTE GCeilLogTable[257];    // name invented
extern BYTE GByteTable_10c814d8[256];

#endif
