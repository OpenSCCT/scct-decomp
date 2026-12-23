// vertex_stream_archives.cpp -- destructors of the vertex stream classes with one array
//
// Each destructor runs UObject::ConditionalDestroy before the array and the parent class are
// destroyed. The class names are those of the deleting destructors that call them. The array sizes
// are those of the FArray::Remove call in each array destructor; the member name is invented.
#include "../build.h"
#include "../core/member_array_types.h"
#include "../core/untransformed_vertex.h"
#include "../core/pos_norm_tex_vertex.h"
#include "../core/memory_operators.h"
#include "../object/object_destroy.h"
#include "../../unreal_types.h"
#include "../core/archive.h"
#include "../core/containers.h"
#include "../core/array_count.h"
#include "../core/array_clear.h"
#include "../core/memory_allocator.h"
#include "../math/core_math.h"
#include "../object/object.h"

struct FCoordinatePair { FLOAT U, V; };

class UVertexStreamBase : public UObject {
public:
    virtual ~UVertexStreamBase();
    virtual void Serialize(FArchive &Ar);
    BYTE unk_28[0x38 - 0x28];
};

class UVertexBuffer : public UVertexStreamBase {
public:
    virtual ~UVertexBuffer();
    TArray<FUntransformedVertex> Vertices;
};

class UVertexStreamPosNormTex : public UVertexStreamBase {
public:
    virtual ~UVertexStreamPosNormTex();
    TArray<FPosNormTexVertex> Vertices;
};

class UVertexStreamUV : public UVertexStreamBase {
public:
    virtual ~UVertexStreamUV();
    TArray<FCoordinatePair> Vertices;
};

// UVertexBuffer::~UVertexBuffer
UVertexBuffer::~UVertexBuffer()
{
    ConditionalDestroy();
}

// UVertexStreamPosNormTex::~UVertexStreamPosNormTex
UVertexStreamPosNormTex::~UVertexStreamPosNormTex()
{
    ConditionalDestroy();
}

// UVertexStreamUV::~UVertexStreamUV
UVertexStreamUV::~UVertexStreamUV()
{
    ConditionalDestroy();
}

#pragma pack(push, 4)
inline void *operator new(unsigned int, void *Mem) { return Mem; }
#define AR_INDEX(intref) (*(FCompactIndex *)&(intref))

// operator<< for FVector
inline FArchive &operator<<(FArchive &Ar, FVector &V)
{
    return Ar << V.X << V.Y << V.Z;
}

// operator<< for FUntransformedVertex
inline FArchive &operator<<(FArchive &Ar, FUntransformedVertex &V)
{
    return Ar << V.Position << V.Normal << V.Color << V.U << V.V << V.U2 << V.V2;
}

// operator<< for TArray<T>
template <class T> FArchive &operator<<(FArchive &Ar, TArray<T> &A)
{
    A.CountBytes(Ar);
    if (Ar.IsLoading()) {
        INT NewNum;
        Ar << AR_INDEX(NewNum);
        A.Empty(NewNum);
        for (INT i = 0; i < NewNum; i++)
            Ar << *new(&((T *)A.Data)[A.FArray::Add(1, sizeof(T))]) T;
    } else {
        Ar << AR_INDEX(A.ArrayNum);
        for (INT i = 0; i < A.ArrayNum; i++)
            Ar << A(i);
    }
    return Ar;
}

#pragma pack(pop)

// Not part of this item.
FArchive &operator<<(FArchive &Ar, FCompactIndex &I)
{
    if (!Ar.IsLoading() && !Ar.IsSaving()) {
        Ar.Serialize(&I.Value, 4);
    } else {
        INT Original = I.Value;
        DWORD V = Original >= 0 ? Original : -Original;
        BYTE B0 = ((I.Value >= 0) ? 0 : 0x80) + ((V < 0x40) ? V : ((V & 0x3f) + 0x40));
        I.Value = 0;
        Ar << B0;
        if (B0 & 0x40) {
            V >>= 6;
            BYTE B1 = (V < 0x80) ? V : ((V & 0x7f) + 0x80);
            Ar << B1;
            if (B1 & 0x80) {
                V >>= 7;
                BYTE B2 = (V < 0x80) ? V : ((V & 0x7f) + 0x80);
                Ar << B2;
                if (B2 & 0x80) {
                    V >>= 7;
                    BYTE B3 = (V < 0x80) ? V : ((V & 0x7f) + 0x80);
                    Ar << B3;
                    if (B3 & 0x80) {
                        V >>= 7;
                        BYTE B4 = V;
                        Ar << B4;
                        I.Value = B4;
                    }
                    I.Value = (I.Value << 7) + (B3 & 0x7f);
                }
                I.Value = (I.Value << 7) + (B2 & 0x7f);
            }
            I.Value = (I.Value << 7) + (B1 & 0x7f);
        }
        I.Value = (I.Value << 6) + (B0 & 0x3f);
        if (B0 & 0x80)
            I.Value = -I.Value;
    }
    return Ar;
}

enum { INDEX_NONE = -1 };
extern const unsigned short TArray_SerializeTag[];

class UVertexStreamVECTOR : public UVertexStreamBase {
public:
    virtual ~UVertexStreamVECTOR();
    virtual void Serialize(FArchive &Ar);
    TArray<FVector> Data;
};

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

// operator<<(FArchive &, TArray<FUntransformedVertex> &).
// operator<<(FArchive &, FUntransformedVertex &).
// Both are generated from the inline friends above.

// Scaffolding for the link, not part of the unit.
void Escape(void *);

void Driver_a6f50(FArchive *Ar, TArray<FUntransformedVertex> *A)
{
    *Ar << *A;
}

// Scaffolding for the link, not part of the unit.
void Driver_a76d0(UVertexStreamVECTOR *S, FArchive *Ar) { S->Serialize(*Ar); S->UVertexStreamVECTOR::~UVertexStreamVECTOR(); }
