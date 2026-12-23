// vertex_stream_archives_serialize.cpp -- UVertexStreamVECTOR destructor and Serialize from the
// Steam Versus payload.
#include "../build.h"
#include "../core/memory_allocator.h"
#include "../core/archive.h"
#include "../math/core_math.h"
#include "../object/object.h"
#include "../object/object_destroy.h"
#include "../core/containers.h"

enum { INDEX_NONE = -1 };

extern const unsigned short TArray_SerializeTag[];

class UVertexStreamBase : public UObject {
public:
    virtual ~UVertexStreamBase();
    virtual void Serialize(FArchive &Ar);
    BYTE unk_28[0x38 - 0x28];
};

class UVertexStreamVECTOR : public UVertexStreamBase {
public:
    virtual ~UVertexStreamVECTOR();
    virtual void Serialize(FArchive &Ar);
    TArray<FVector> Data;
};

// operator<< for FCompactIndex
FArchive &operator<<(FArchive &Ar, FCompactIndex &I)
{
    if (!Ar.ArIsLoading && !Ar.ArIsSaving) {
        Ar.Serialize(&I.Value, 4);
        return Ar;
    }
    int Original = I.Value;
    unsigned long V = Original < 0 ? -Original : Original;
    unsigned char B0 = (unsigned char)(((Original >= 0) ? 0 : 0x80) + ((V < 0x40) ? V : ((V & 0x3f) + 0x40)));
    I.Value = 0;
    Ar << B0;
    if (B0 & 0x40) {
        V >>= 6;
        unsigned char B1 = (unsigned char)((V < 0x80) ? V : ((V & 0x7f) + 0x80));
        Ar << B1;
        if (B1 & 0x80) {
            V >>= 7;
            unsigned char B2 = (unsigned char)((V < 0x80) ? V : ((V & 0x7f) + 0x80));
            Ar << B2;
            I.Value = (I.Value << 7) + (B2 & 0x7f);
        }
        I.Value = (I.Value << 7) + (B1 & 0x7f);
    }
    I.Value = (I.Value << 6) + (B0 & 0x3f);
    if (B0 & 0x80) I.Value = -I.Value;
    if (Ar.ArIsSaving && I.Value != Original) I.Value = Original;
    return Ar;
}

// Serializes the elements of an array in one block.
FArchive &operator<<(FArchive &Ar, TArray<FVector> &A)
{
    Ar.CountBytes(A.ArrayNum * sizeof(FVector), A.ArrayMax * sizeof(FVector));
    Ar << *(FCompactIndex *)&A.ArrayNum;
    if (Ar.ArIsLoading) {
        A.ArrayMax = A.ArrayNum;
        if (A.Data) {
            if (A.ArrayNum) {
                A.FArray::Realloc(sizeof(FVector));
            } else {
                A.ArrayNum = 0;
                A.ArrayMax = 0;
                GMalloc->Free(A.Data);
                A.Data = 0;
                return Ar;
            }
        } else if (A.ArrayNum) {
            A.Data = (FVector *)GMalloc->Malloc(A.ArrayNum * sizeof(FVector), TArray_SerializeTag);
        } else {
            return Ar;
        }
    }
    Ar.Serialize(A.Data, A.ArrayNum * sizeof(FVector));
    return Ar;
}

UVertexStreamVECTOR::~UVertexStreamVECTOR() { ConditionalDestroy(); }

// UVertexStreamVECTOR::Serialize
void UVertexStreamVECTOR::Serialize(FArchive &Ar)
{
    UVertexStreamBase::Serialize(Ar);
    Ar << Data;
}

// Scaffolding for the link, not part of the unit.
void Driver_a76d0(UVertexStreamVECTOR *S, FArchive *Ar) { S->Serialize(*Ar); S->UVertexStreamVECTOR::~UVertexStreamVECTOR(); }
