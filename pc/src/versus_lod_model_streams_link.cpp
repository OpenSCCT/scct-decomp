// versus_lod_model_streams_link.cpp -- link context for versus_lod_model_streams.cpp
//
// The caller's registers depend on this callee's body, so the link needs it. It is not a unit.
#include "versus_lod_model_streams.h"

extern "C" __declspec(dllimport) void *__cdecl memmove(void *Dest, const void *Src, unsigned Count);
extern "C" DOUBLE __cdecl sqrt(DOUBLE X);
extern "C" __declspec(dllimport) DOUBLE __cdecl floor(DOUBLE X);
#pragma intrinsic(sqrt)

// FArray::Add (versus-array-add)
INT FArray::Add(INT Count, INT ElementSize)
{
    INT Index = ArrayNum;
    if ((ArrayNum += Count) > ArrayMax) {
        ArrayMax = ArrayNum + 3 * ArrayNum / 8 + 32;
        if (!Data)
            Data = GMalloc->Malloc(ArrayMax * ElementSize, L"FArray::Add");
        else
            Data = GMalloc->Realloc(Data, ArrayMax * ElementSize, L"FArray");
    }
    return Index;
}

// FArray::AddZeroed (versus-array-add-zeroed)
INT FArray::AddZeroed(INT ElementSize, INT Count)
{
    INT Index = Add(Count, ElementSize);
    appMemzero((BYTE *)Data + Index * ElementSize, Count * ElementSize);
    return Index;
}

// FArray::Remove (versus-array-remove)
void FArray::Remove(INT Index, INT Count, INT ElementSize)
{
    if (Count) {
        memmove((BYTE *)Data + Index * ElementSize, (BYTE *)Data + (Index + Count) * ElementSize,
                (ArrayNum - Index - Count) * ElementSize);
        ArrayNum -= Count;
        if ((3 * ArrayNum < 2 * ArrayMax || (ArrayMax - ArrayNum) * ElementSize >= 16384)
            && (ArrayMax - ArrayNum > 64 || ArrayNum == 0)) {
            ArrayMax = ArrayNum;
            if (!ArrayNum) {
                GMalloc->Free(Data);
                Data = 0;
            } else
                Data = GMalloc->Realloc(Data, ArrayMax * ElementSize, L"FArray");
        }
    }
}

inline FLOAT appFloor(FLOAT Value) { return (FLOAT)floor(Value); }

struct FNormal {
    FLOAT X, Y, Z;

    FNormal() {}
    FNormal(FLOAT InX, FLOAT InY, FLOAT InZ) : X(InX), Y(InY), Z(InZ) {}
    FNormal(const FNormal &V) : X(V.X), Y(V.Y), Z(V.Z) {}
    FNormal &operator+=(const FNormal &V) { X += V.X; Y += V.Y; Z += V.Z; return *this; }
};

struct FPackedNormal {
    DWORD X : 10;
    DWORD Y : 10;
    DWORD Z : 10;
    DWORD unk_30 : 2;

    FPackedNormal(FLOAT InX, FLOAT InY, FLOAT InZ)
    {
        Z = (INT)InZ;
        Y = (INT)InY;
        X = (INT)InX;
    }
};

inline FNormal operator-(const FVector &A, const FVector &B)
{
    return FNormal(A.X - B.X, A.Y - B.Y, A.Z - B.Z);
}

inline FNormal operator^(const FNormal &A, const FNormal &B)
{
    return FNormal(A.Y * B.Z - A.Z * B.Y, A.Z * B.X - A.X * B.Z, A.X * B.Y - A.Y * B.X);
}

// PackPointNormals (invented name): sums the face normals at every skinning point and packs
// each into three ten-bit fields.
void PackPointNormals(FStaticLODModel *Model)
{
    if (!Model->Faces.Items.Num())
        return;
    TArray<FNormal> Normals;
    Normals.AddZeroed(Model->SkinPoints.Num());
    INT i;
    for (i = 0; i < Model->Faces.Items.Num(); i++) {
        const FMeshFace &Face = Model->Faces.Items(i);
        INT A = Model->Wedges.Items(Face.iWedge[0]).iVertex;
        INT B = Model->Wedges.Items(Face.iWedge[1]).iVertex;
        INT C = Model->Wedges.Items(Face.iWedge[2]).iVertex;
        FNormal Normal = (Model->SkinPoints(C).Point - Model->SkinPoints(A).Point) ^
                         (Model->SkinPoints(A).Point - Model->SkinPoints(B).Point);
        Normals(A) += Normal;
        Normals(B) += Normal;
        Normals(C) += Normal;
    }
    for (i = 0; i < Normals.Num(); i++) {
        FNormal &Normal = Normals(i);
        FLOAT Scale = 1.f / (FLOAT)sqrt(Normal.X * Normal.X + Normal.Y * Normal.Y +
                                        Normal.Z * Normal.Z + 0.0001f);
        Normal = FNormal(Normal.X * Scale, Normal.Y * Scale, Normal.Z * Scale);
        FPackedNormal Packed(appFloor((Normals(i).X + 1.f) * 511.f + 0.5f),
                             appFloor((Normals(i).Y + 1.f) * 511.f + 0.5f),
                             appFloor((Normals(i).Z + 1.f) * 511.f + 0.5f));
        Model->SkinPoints(i).Normal = *(DWORD *)&Packed;
    }
}

// Retail also calls these from objects built without link-time code generation, which holds them
// to the ordinary member convention. Taking their addresses has the same effect here.
INT (FArray::*GLodLinkAdd)(INT, INT) = &FArray::Add;
INT (FArray::*GLodLinkAddZeroed)(INT, INT) = &FArray::AddZeroed;
void (FArray::*GLodLinkRemove)(INT, INT, INT) = &FArray::Remove;
