// render_resource_archives.cpp -- Two UObject-derived classes whose Serialize writes an INT/FLOAT
// at 0x28 and a TArray at 0x2c, plus the TArray serializers they use. Class names not recovered:
// UIndexBuffer / USkinVertexBuffer.
#include "../build.h"
#include "../../unreal_types.h"
#include "../core/memory_allocator.h"
#include "../core/archive.h"
#include "../math/core_math.h"
#include "../object/object.h"
#include "../core/containers.h"

FArchive &SerializeIndex(FArchive &Ar, INT &Value);

// operator<< for FVector
inline FArchive &operator<<(FArchive &Ar, FVector &V)
{
    return Ar << V.X << V.Y << V.Z;
}

// 64-byte element; field meanings not recovered.
struct FUnnamedStruct_99630
{
    FLOAT A, B, C;
    FVector V;
    FLOAT D0, D1, D2, D3, D4, D5, D6, D7, D8, D9;
};

// operator<< for FUnnamedStruct_99630
__declspec(noinline) FArchive &operator<<(FArchive &Ar, FUnnamedStruct_99630 &S)
{
    return Ar << S.A << S.B << S.C << S.V << S.D0 << S.D1 << S.D2 << S.D3 << S.D4
              << S.D5 << S.D6 << S.D7 << S.D8 << S.D9;
}

// operator<< for TArray<FUnnamedStruct_99630>
__declspec(noinline) FArchive &operator<<(FArchive &Ar, TArray<FUnnamedStruct_99630> &A)
{
    Ar.CountBytes(A.ArrayNum * sizeof(FUnnamedStruct_99630), A.ArrayMax * sizeof(FUnnamedStruct_99630));
    if (Ar.ArIsLoading) {
        INT NewNum;
        SerializeIndex(Ar, NewNum);
        A.FArray::Empty(sizeof(FUnnamedStruct_99630), NewNum);
        for (INT i = 0; i < NewNum; i++)
            Ar << A(A.FArray::Add(1, sizeof(FUnnamedStruct_99630)));
    } else {
        SerializeIndex(Ar, A.ArrayNum);
        for (INT i = 0; i < A.ArrayNum; i++)
            Ar << A(i);
    }
    return Ar;
}

// operator<< for TArray<_WORD>
__declspec(noinline) FArchive &operator<<(FArchive &Ar, TArray<_WORD> &A)
{
    Ar.CountBytes(A.ArrayNum * sizeof(_WORD), A.ArrayMax * sizeof(_WORD));
    SerializeIndex(Ar, A.ArrayNum);
    if (Ar.ArIsLoading) {
        A.ArrayMax = A.ArrayNum;
        if (!A.Data) {
            if (!A.ArrayNum)
                return Ar;
            A.Data = GMalloc->Malloc(A.ArrayNum * sizeof(_WORD), L"operator<<(TArray)");
        } else if (A.ArrayNum) {
            A.FArray::Realloc(sizeof(_WORD));
        } else {
            A.ArrayNum = 0;
            A.ArrayMax = 0;
            GMalloc->Free(A.Data);
            A.Data = 0;
            return Ar;
        }
    }
    Ar.Serialize(A.Data, A.ArrayNum * sizeof(_WORD));
    return Ar;
}

class UIndexBuffer : public UObject
{
public:
    INT Field28;
    TArray<_WORD> Words;
    void Serialize(FArchive &Ar);
};

class USkinVertexBuffer : public UObject
{
public:
    INT Field28;
    TArray<FUnnamedStruct_99630> Items;
    void Serialize(FArchive &Ar);
};

// UIndexBuffer::Serialize
__declspec(noinline) void UIndexBuffer::Serialize(FArchive &Ar)
{
    UObject::Serialize(Ar);
    Ar << Field28 << Words;
}

// USkinVertexBuffer::Serialize
__declspec(noinline) void USkinVertexBuffer::Serialize(FArchive &Ar)
{
    UObject::Serialize(Ar);
    Ar << Field28 << Items;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);

// Stand-in for the compact index serializer.
__declspec(noinline) FArchive &SerializeIndex(FArchive &Ar, INT &Value)
{
    if (!Ar.ArIsLoading && !Ar.ArIsSaving) {
        Ar.Serialize(&Value, sizeof(INT));
        return Ar;
    }
    unsigned char B0 = (unsigned char)Value;
    Ar.Serialize(&B0, 1);
    Value = B0;
    return Ar;
}

void Driver_99520(UIndexBuffer *A, USkinVertexBuffer *B, FArchive *Ar)
{
    Escape(&GMalloc);
    UIndexBuffer First;       // the virtual table refers to Serialize
    USkinVertexBuffer Second;
    Escape(&First);
    Escape(&Second);
}
