// versus_skeletal_mesh_lod_generation_link.cpp -- link context for the detail level builder
//
// The caller's registers depend on these bodies, so the link needs them. They are not units.
#include "versus_skeletal_mesh_lod_generation.h"
#include "versus_app_memzero.h"

extern "C" __declspec(dllimport) void *__cdecl memmove(void *Dest, const void *Src,
                                                       unsigned Count);

// FStaticLODModel::Clear (versus-vd-144240)
void FStaticLODModel::Clear()
{
    SkinningStream.Empty();
    SkinPoints.Empty();
    Sections.Empty();
    unk_28.Empty();
    IndexBuffer.Indices.Empty();
    unk_50.Indices.Empty();
    unk_8c.Empty();
    Influences.Items.Empty();
    Wedges.Items.Empty();
    Faces.Items.Empty();
    Points.Items.Empty();
    DistanceFactor = 0.f;
    unk_fc = 0.f;
    NumSharedWedges = 0;
    MaxInfluences = 0;
    unk_108[0] = 0;
    unk_108[1] = 0;
}

// FArray::Add (versus-array-add)
__declspec(noinline) INT FArray::Add(INT Count, INT ElementSize)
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

// FAKEMATCH: the original is FArray::Add (0x44e0); versus_lod_model_order_faces.cpp calls it by
// this name.
struct FArrayCall : public FArray {
    INT AddCall(INT Count, INT ElementSize);
};
INT FArrayCall::AddCall(INT Count, INT ElementSize)
{
    return Add(Count, ElementSize);
}

// Retail also calls these from objects built without link-time code generation, which holds them
// to the ordinary member convention. Taking their addresses has the same effect here.
INT (FArray::*GLodLinkAdd)(INT, INT) = &FArray::Add;
INT (FArray::*GLodLinkAddZeroed)(INT, INT) = &FArray::AddZeroed;
void (FArray::*GLodLinkRemove)(INT, INT, INT) = &FArray::Remove;
