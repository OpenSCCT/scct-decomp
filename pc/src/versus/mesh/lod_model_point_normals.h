// lod_model_point_normals.h -- a skeletal detail level as its point normals are computed
// FStaticLODModel is a name from the shipped editor's class list. Member names are descriptive.
// Members named unk_<offset> hold data this code does not touch.
#ifndef VERSUS_MESH_LOD_MODEL_POINT_NORMALS_H
#define VERSUS_MESH_LOD_MODEL_POINT_NORMALS_H

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/memory_allocator.h"
#include "../core/mesh_records.h"
#include "../math/core_math.h"
#include "../core/containers.h"
#include "../core/array_free.h"
#include "../core/array_destroy.h"
#include "../core/array_remove.h"
#include "../core/lazy_array.h"
#include "skeletal_mesh_records.h"
#include "lod_mesh_records.h"

extern "C" DOUBLE __cdecl sqrt(DOUBLE X);
extern "C" __declspec(dllimport) DOUBLE __cdecl floor(DOUBLE X);
#pragma intrinsic(sqrt)

inline INT appTrunc(FLOAT Value) { return (INT)Value; }
inline INT appFloor(FLOAT Value) { return appTrunc(floor(Value)); }
inline INT appRound(FLOAT Value) { return appFloor(Value + 0.5f); }

#pragma pack(push, 4)

struct FStaticLODModel {
    BYTE unk_0[0xc];
    TArray<FSkinPoint> SkinPoints;                          // +0x0c
    BYTE unk_18[0xb0 - 0x18];
    TLazyArray<FMeshWedge> Wedges;                          // +0xb0
    TLazyArray<FMeshFace> Faces;                            // +0xc8
    BYTE unk_e0[0x110 - 0xe0];
};

#pragma pack(pop)

typedef char FStaticLODModel_size[sizeof(FStaticLODModel) == 0x110 ? 1 : -1];

#endif
