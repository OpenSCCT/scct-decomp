// Work item 0138: RVA 0x3d9d0, LTCG serializer for an unnamed struct
// holding a name followed by a 4-byte integer.
#include "versus_core_names.h"
#include "versus_core_archive.h"


// Neutral name: no evidence for the struct's real name.
struct FUnnamedStruct_3d9d0
{
    FName Name;
    INT Value;
};

__declspec(noinline) FArchive &operator<<(FArchive &Ar, FUnnamedStruct_3d9d0 &S)
{
    Ar << S.Name;
    Ar << S.Value;
    return Ar;
}

// Scaffolding for the link, not part of the unit.
void Driver_3d9d0(FArchive *Ar, FUnnamedStruct_3d9d0 *S, INT N)
{
    for (INT i = 0; i < N; i++)
        *Ar << S[i];
}
