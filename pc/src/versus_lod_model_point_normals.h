// versus_lod_model_point_normals.h -- a skeletal detail level as its point normals are computed
//
// FStaticLODModel is a name from the shipped editor's class list. Member names are descriptive.
// Members named unk_<offset> hold data this code does not touch.
#ifndef VERSUS_LOD_MODEL_POINT_NORMALS_H
#define VERSUS_LOD_MODEL_POINT_NORMALS_H

#include "versus_build.h"
#include "unreal_types.h"

extern "C" DOUBLE __cdecl sqrt(DOUBLE X);
extern "C" __declspec(dllimport) DOUBLE __cdecl floor(DOUBLE X);
#pragma intrinsic(sqrt)

inline FLOAT appSqrt(FLOAT Value) { return ((FLOAT)sqrt(Value)); }
inline INT appTrunc(FLOAT Value) { return (INT)Value; }
inline INT appFloor(FLOAT Value) { return appTrunc(floor(Value)); }
inline INT appRound(FLOAT Value) { return appFloor(Value + 0.5f); }

class FMalloc {
public:
    virtual void *Malloc(DWORD Count, const TCHAR *Tag);
    virtual void *Realloc(void *Original, DWORD Count, const TCHAR *Tag);
    virtual void Free(void *Original);
};
extern FMalloc *GMalloc;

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

class FVector {
public:
    FLOAT X, Y, Z;

    FVector() {}
    FVector(FLOAT InX, FLOAT InY, FLOAT InZ) : X(InX), Y(InY), Z(InZ) {}
    FVector operator^(const FVector &V) const
    {
        return FVector(Y * V.Z - Z * V.Y, Z * V.X - X * V.Z, X * V.Y - Y * V.X);
    }
    FLOAT operator|(const FVector &V) const { return X * V.X + Y * V.Y + Z * V.Z; }
    FVector operator-(const FVector &V) const { return FVector(X - V.X, Y - V.Y, Z - V.Z); }
    FVector operator*(FLOAT Scale) const { return FVector(X * Scale, Y * Scale, Z * Scale); }
    FVector operator+=(const FVector &V)
    {
        X += V.X;
        Y += V.Y;
        Z += V.Z;
        return *this;
    }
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

struct FMeshFace {
    _WORD iWedge[3];
    _WORD MaterialIndex;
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
