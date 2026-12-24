// skeletal_mesh_lod_generation_link.cpp -- link context for the detail level builder
//
// The caller's registers depend on these bodies, so the link needs them. They are not units.
#include "skeletal_mesh_lod_generation.h"
#include "../core/app_memzero.h"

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
    Influences.Empty();
    Wedges.Empty();
    Faces.Empty();
    Points.Empty();
    DistanceFactor = 0.f;
    unk_fc = 0.f;
    NumSharedWedges = 0;
    MaxInfluences = 0;
    unk_108[0] = 0;
    unk_108[1] = 0;
}

// FArray::AddZeroed (versus-array-add-zeroed)
INT FArray::AddZeroed(INT ElementSize, INT Count)
{
    INT Index = Add(Count, ElementSize);
    appMemzero((BYTE *)Data + Index * ElementSize, Count * ElementSize);
    return Index;
}

// Retail also calls these from objects built without link-time code generation, which holds them
// to the ordinary member convention. Taking their addresses has the same effect here.
INT (FArray::*GLodLinkAdd)(INT, INT) = &FArray::Add;
INT (FArray::*GLodLinkAddZeroed)(INT, INT) = &FArray::AddZeroed;
