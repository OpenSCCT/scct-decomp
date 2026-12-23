// names.cpp -- the names a Magma menu file can use, table by table

#include "../build.h"
#include "../../unreal_types.h"
#include "names.h"
#include <string.h>

// GetMgmName
const char *GetMgmName(INT Table, INT Index)
{
    return GMgmNames[Table][Index];
}

// FindMgmNameIndex
INT FindMgmNameIndex(INT Table, const char *Name)
{
    for (INT i = 0; i < GMgmNameCounts[Table]; i++) {
        if (_stricmp(Name, GMgmNames[Table][i]) == 0)
            return i;
    }
    return -1;
}
