// versus_mgm_name_id.cpp -- the number the Magma library compares names by

#include "versus_mgm_heap.h"
#include "unreal_types.h"
#include <string.h>

// The CRC32 of a lowercase name.
class MgmId {
public:
    MgmId(DWORD InValue) : Value(InValue) {}
    MgmId(const MgmId &Other) : Value(Other.Value) {}

    DWORD Value;
};

static BYTE GBuildCrcTable = 1;
static DWORD GCrcTable[256];

// Fills the table on the first call.
__forceinline void BuildCrcTable()
{
    if (GBuildCrcTable) {
        GBuildCrcTable = 0;
        for (INT i = 0; i < 256; i++) {
            DWORD Entry = i;
            for (INT Bit = 8; Bit > 0; Bit--) {
                if (Entry & 1)
                    Entry = (Entry >> 1) ^ 0xedb88320;
                else
                    Entry >>= 1;
            }
            GCrcTable[i] = Entry;
        }
    }
}

// MgmNameId
MgmId MgmNameId(const char *Name)
{
    char Lower[4096];
    const char *Text = Lower;
    strcpy(Lower, Name);
    _strlwr(Lower);
    BuildCrcTable();
    DWORD Crc = 0xffffffff;
    INT Character;
    while ((Character = *Text++) != 0)
        Crc = (Crc >> 8) ^ GCrcTable[(Character ^ Crc) & 0xff];
    return MgmId(~Crc);
}
