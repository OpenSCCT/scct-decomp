// skeletal_mesh_bounds.cpp -- bounding volumes of a skeletal mesh's reference pose

#include "skeletal_mesh_bounds.h"
#include "../core/array_remove.h"
#include "../level/primitive_construction.h"
#include "../core/archive.h"
#include "../core/lazy_array.h"

// USkeletalMeshInstance::MeshBuildBounds: fits the box and the sphere around the points of the
// reference pose, then makes the box twice as large, except downwards, where it grows by a tenth of
// its half height.
void USkeletalMeshInstance::MeshBuildBounds()
{
    USkeletalMesh *Mesh = (USkeletalMesh *)GetMesh();
    GWarn->StatusUpdatef(0, 0, L"Bounding skeletal mesh");
    Mesh->Points.Load();

    TArray<FVector> Points;
    for (INT i = 0; i < Mesh->Points.Num(); i++)
        Points.AddItem(Mesh->Points(i));
    Mesh->BoundingBox = FBox(&Points(0), Points.Num());
    Mesh->BoundingSphere = FSphere(&Points(0), Points.Num());

    // The frame keeps the temporary of a scaled vector for the upper corner. A factor of one leaves
    // no other trace; whether the lower corner had one too cannot be seen.
    FBox Box = Mesh->BoundingBox;
    FVector Center = Box.GetCenter();
    FVector NewMin = Box.GetExtrema(0) + (Box.GetExtrema(0) - Center);
    NewMin.Z = Box.GetExtrema(0).Z + (Box.GetExtrema(0).Z - Center.Z) * 0.1f;
    FVector NewMax = Box.GetExtrema(1) + (Box.GetExtrema(1) - Center) * 1.f;
    Mesh->BoundingBox = FBox(NewMin, NewMax);
    Mesh->BoundingSphere.W *= 1.4f;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_SkeletalBounds(USkeletalMeshInstance *Instance)
{
    Escape(&GMalloc);
    Instance->MeshBuildBounds();
}

// Link context, never a unit: the callers of these functions take the register conventions the link gives
// them from these bodies. Each function has its own unit in the file of its class.

// The link reads the functions below as context. Other sources record them.

extern "C" __declspec(dllimport) void *__cdecl memmove(void *Dest, const void *Src, size_t Count);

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

// TLazyArray::~TLazyArray: the package file forgets the array.
template<class T> TLazyArray<T>::~TLazyArray()
{
    if (SavedAr)
        SavedAr->DetachLazyLoader(this);
}

template TLazyArray<FVector>::~TLazyArray();
template TLazyArray<FElement_4>::~TLazyArray();
template TLazyArray<FElement_c>::~TLazyArray();
template TLazyArray<FElement_a>::~TLazyArray();
template TLazyArray<FElement_8>::~TLazyArray();
template TLazyArray<_WORD>::~TLazyArray();
