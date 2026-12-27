// bit_archives_assign.cpp -- the assignment of a bit writer

#include "../build.h"
#include "../../unreal_types.h"
#include "../net/bunch.h"

void __cdecl appMemcpy(void *Dest, const void *Src, INT Count);

#include "array_assign_plain.h"

__declspec(noinline) FBitWriter &FBitWriter::operator=(const FBitWriter &Other)
{
    Buffer = Other.Buffer;
    Num = Other.Num;
    Max = Other.Max;
    return *this;
}

// Scaffolding for the link, not part of the units.
void Driver_e1e50(FBitWriter *D, const FBitWriter *S, FBitWriter *E, const FBitWriter *F) { *D = *S; *E = *F; *D = *F; *E = *S; }
