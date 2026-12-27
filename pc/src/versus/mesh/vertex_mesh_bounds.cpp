// vertex_mesh_bounds.cpp -- bounding volumes of every animation frame of a vertex mesh

#include "vertex_mesh.h"
#include "../core/feedback_context.h"
#include "../core/array_remove.h"

// UVertMeshInstance::MeshBuildBounds
void UVertMeshInstance::MeshBuildBounds()
{
    UVertMesh *Mesh = (UVertMesh *)GetMesh();
    GWarn->StatusUpdatef(0, 0, L"Bounding mesh");

    TArray<FVector> AllFrames;
    for (INT i = 0; i < Mesh->AnimFrames; i++) {
        TArray<FVector> OneFrame;
        for (INT j = 0; j < Mesh->FrameVerts; j++) {
            FVector Vertex = Mesh->Verts(i * Mesh->FrameVerts + j).Vector();
            OneFrame.AddItem(Vertex);
            AllFrames.AddItem(Vertex);
        }
        Mesh->BoundingBoxes(i) = FBox(&OneFrame(0), OneFrame.Num());
        Mesh->BoundingSpheres(i) = FSphere(&OneFrame(0), OneFrame.Num());
    }
    Mesh->BoundingBox = FBox(&AllFrames(0), AllFrames.Num());
    Mesh->BoundingSphere = FSphere(&AllFrames(0), AllFrames.Num());
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_Bounds(UVertMeshInstance *Instance)
{
    Escape(&GMalloc);
    Instance->MeshBuildBounds();
}

// Context for the link, never a unit of its own. Each body is the one recorded, byte for byte, at
// the address its comment gives.

// The link reads the functions below as context. Other sources record them.

extern "C" double __cdecl sqrt(double);
#pragma intrinsic(sqrt)
extern "C" __declspec(dllimport) void *__cdecl memmove(void *Dest, const void *Src, size_t Count);

template <class T> inline T Min(const T A, const T B) { return (A <= B) ? A : B; }
template <class T> inline T Max(const T A, const T B) { return (A >= B) ? A : B; }

// FArray::Add (0x44e0)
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

// FArray::Empty (0x4550)
void FArray::Empty(INT ElementSize, INT Slack)
{
    ArrayNum = 0;
    if (Slack) {
        if (ArrayMax != Slack) {
            ArrayMax = Slack;
            if (!Data)
                Data = GMalloc->Malloc(ElementSize * Slack, L"FArray::Empty");
            else
                Data = GMalloc->Realloc(Data, ElementSize * Slack, L"FArray");
        }
    } else if (Data) {
        GMalloc->Free(Data);
        Data = 0;
        ArrayMax = 0;
    }
}

// FArray::Remove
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

// Retail also calls these from objects built without link-time code generation, which holds them
// to the ordinary member convention. Taking their addresses has the same effect here.
INT (FArray::*GLinkAdd)(INT, INT) = &FArray::Add;
void (FArray::*GLinkRemove)(INT, INT, INT) = &FArray::Remove;
void (FArray::*GLinkEmpty)(INT, INT) = &FArray::Empty;

// FBox::operator+=
FBox &FBox::operator+=(const FVector &Other)
{
    if (Min.X - Max.X != 1.f) {
        Min.X = ::Min(Min.X, Other.X);
        Min.Y = ::Min(Min.Y, Other.Y);
        Min.Z = ::Min(Min.Z, Other.Z);
        Max.X = ::Max(Max.X, Other.X);
        Max.Y = ::Max(Max.Y, Other.Y);
        Max.Z = ::Max(Max.Z, Other.Z);
    } else {
        Max = Other;
        Min = Max;
    }
    return *this;
}

// FSphere::FSphere
FSphere::FSphere(const FVector *Points, INT Count) : FPlane(0, 0, 0, 0)
{
    if (Count) {
        FBox Box(Points, Count);
        *this = FSphere(FVector((Box.Min.X + Box.Max.X) * 0.5f, (Box.Min.Y + Box.Max.Y) * 0.5f,
                                (Box.Min.Z + Box.Max.Z) * 0.5f), 0);
        for (INT i = 0; i < Count; i++) {
            FLOAT Dist = (X - Points[i].X) * (X - Points[i].X)
                + (Y - Points[i].Y) * (Y - Points[i].Y) + (Z - Points[i].Z) * (Z - Points[i].Z);
            if (Dist > W)
                W = Dist;
        }
        W = (FLOAT)sqrt(W) * 1.001f;
    }
}
