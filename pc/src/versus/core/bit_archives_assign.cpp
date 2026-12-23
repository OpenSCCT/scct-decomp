// bit_archives_assign.cpp -- FBitWriter::Assign
//
// TArray<BYTE> at 0x40 and two WORD fields at 0x4c/0x4e.

#include "../build.h"
#include "../../unreal_types.h"
#include "containers.h"

typedef unsigned short WORD;

void __cdecl appMemcpy(void *Dest, const void *Src, INT Count);

class FByteArray : public FArray
{
public:
    FByteArray &operator=(const FByteArray &Other)
    {
        if (this != &Other) {
            FArray::Empty(sizeof(BYTE), Other.ArrayNum);
            appMemcpy(Data, Other.Data, Other.ArrayNum * sizeof(BYTE));
            ArrayNum = Other.ArrayNum;
        }
        return *this;
    }
};

class FBitWriter
{
public:
    BYTE unk_0[0x40];
    FByteArray Bytes;
    WORD A;
    WORD B;
    __declspec(noinline) FBitWriter &Assign(const FBitWriter &Other);
};

FBitWriter &FBitWriter::Assign(const FBitWriter &Other)
{
    Bytes = Other.Bytes;
    A = Other.A;
    B = Other.B;
    return *this;
}

// Scaffolding for the link, not part of the units.
void Driver_e1e50(FBitWriter *D, const FBitWriter *S, FBitWriter *E, const FBitWriter *F) { D->Assign(*S); E->Assign(*F); D->Assign(*F); E->Assign(*S); }
