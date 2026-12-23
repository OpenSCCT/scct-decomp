// lod_model_point_normals.h -- a skeletal detail level as its point normals are computed
//
// FStaticLODModel is a name from the shipped editor's class list. Member names are descriptive.
// Members named unk_<offset> hold data this code does not touch.
#ifndef VERSUS_MESH_LOD_MODEL_POINT_NORMALS_H
#define VERSUS_MESH_LOD_MODEL_POINT_NORMALS_H

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/memory_allocator.h"
#include "../core/mesh_records.h"
#include "../math/core_math.h"

extern "C" DOUBLE __cdecl sqrt(DOUBLE X);
extern "C" __declspec(dllimport) DOUBLE __cdecl floor(DOUBLE X);
#pragma intrinsic(sqrt)

inline INT appTrunc(FLOAT Value) { return (INT)Value; }
inline INT appFloor(FLOAT Value) { return appTrunc(floor(Value)); }
inline INT appRound(FLOAT Value) { return appFloor(Value + 0.5f); }

class FArray {
public:
    void *Data;
    INT ArrayNum;
    INT ArrayMax;

    FArray() : Data(0), ArrayNum(0), ArrayMax(0) {}
    ~FArray()
    {
        if (Data) {
            GMalloc->Free(Data);
            Data = 0;
        }
        ArrayNum = ArrayMax = 0;
    }
    INT AddZeroed(INT ElementSize, INT Count);              // 0x15400
    void Remove(INT Index, INT Count, INT ElementSize);     // 0x119c0
};

template <class T> class TArray : public FArray {
public:
    ~TArray() { Remove(0, ArrayNum); }
    T &operator()(INT i) { return ((T *)Data)[i]; }
    INT Num() const { return ArrayNum; }
    INT AddZeroed(INT Count = 1) { return FArray::AddZeroed(sizeof(T), Count); }
    void Remove(INT Index, INT Count = 1) { FArray::Remove(Index, Count, sizeof(T)); }
};

// A unit vector in one word: ten bits for each component.
struct FPackedNormal {
    DWORD X : 10;
    DWORD Y : 10;
    DWORD Z : 10;
    DWORD unk_30 : 2;

    FPackedNormal(INT InX, INT InY, INT InZ)
    {
        X = InX;
        Y = InY;
        Z = InZ;
    }
};

#pragma pack(push, 4)

template <class T> class TLazyArray {
public:
    virtual void Load();

    DWORD unk_4, unk_8;
    TArray<T> Items;
};

struct FSkinPoint {
    FVector Point;
    FPackedNormal Normal;
};

struct FMeshWedge {
    _WORD iVertex;
    FLOAT U, V;
};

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
