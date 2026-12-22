// versus_model_attach_projector.h -- the classes used when a projector marks a node of the BSP
//
// Script class members are named from the retail packages. The rest is inferred from the code: the
// names of the array members, of FStaticProjectorPoint and of FProjectorUV are invented.
#ifndef VERSUS_MODEL_ATTACH_PROJECTOR_H
#define VERSUS_MODEL_ATTACH_PROJECTOR_H

#include "versus_build.h"
#include "unreal_types.h"
#include "versus_malloc.h"

#define NULL 0

template <class T> inline T Max(const T A, const T B) { return (A >= B) ? A : B; }
template <class T> inline T Clamp(const T X, const T Min, const T Max)
{
    return X < Min ? Min : X < Max ? X : Max;
}

inline void *operator new(unsigned int Size, const TCHAR *Tag)
{
    return GMalloc->Malloc(Size, Tag);
}
inline void operator delete(void *Ptr) { GMalloc->Free(Ptr); }

struct FVector {
    FLOAT X, Y, Z;

    FVector(FLOAT InX = 0.0f, FLOAT InY = 0.0f, FLOAT InZ = 0.0f) : X(InX), Y(InY), Z(InZ) {}
    FVector(const FVector &V) { *this = V; }
    FVector operator+(const FVector &V) const { return FVector(X + V.X, Y + V.Y, Z + V.Z); }
    FVector operator-(const FVector &V) const { return FVector(X - V.X, Y - V.Y, Z - V.Z); }
    FVector operator-() const { return FVector(-X, -Y, -Z); }
    FVector operator*(FLOAT Scale) const { return FVector(X * Scale, Y * Scale, Z * Scale); }
    FLOAT operator|(const FVector &V) const { return X * V.X + Y * V.Y + Z * V.Z; }
};

struct FPlane : public FVector {
    FLOAT W;

    FPlane() {}
    FLOAT PlaneDot(const FVector &P) const { return X * P.X + Y * P.Y + Z * P.Z - W; }
};

struct FMatrix {
    FLOAT M[4][4];
};

struct FRotator {
    INT Pitch, Yaw, Roll;

    FVector Vector() const;
};

struct FCoords {
    FVector Origin, XAxis, YAxis, ZAxis;

    FCoords operator/(const FRotator &Rotation) const;
};

struct FGlobalMath {
    FCoords UnitCoords;
};
extern FGlobalMath GMath;

inline FVector FRotator::Vector() const { return (GMath.UnitCoords / *this).XAxis; }

extern "C" __declspec(dllimport) void *__cdecl memmove(void *Dest, const void *Src,
                                                       unsigned int Count);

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
    INT Num() const { return ArrayNum; }
    void Realloc(INT ElementSize)
    {
        Data = GMalloc->Realloc(Data, ArrayMax * ElementSize, L"FArray");
    }
    INT Add(INT Count, INT ElementSize)
    {
        INT Index = ArrayNum;
        if ((ArrayNum += Count) > ArrayMax) {
            ArrayMax = ArrayNum + 3 * ArrayNum / 8 + 32;
            if (Data == 0)
                Data = GMalloc->Malloc(ArrayMax * ElementSize, L"FArray::Add");
            else
                Realloc(ElementSize);
        }
        return Index;
    }
    void Insert(INT Index, INT Count, INT ElementSize)
    {
        INT OldNum = ArrayNum;
        if ((ArrayNum += Count) > ArrayMax) {
            ArrayMax = ArrayNum + 3 * ArrayNum / 8 + 32;
            if (!Data)
                Data = GMalloc->Malloc(ArrayMax * ElementSize, L"FArray::Insert");
            else
                Realloc(ElementSize);
        }
        memmove((BYTE *)Data + (Index + Count) * ElementSize, (BYTE *)Data + Index * ElementSize,
                (OldNum - Index) * ElementSize);
    }
    void Remove(INT Index, INT Count, INT ElementSize);
    void Empty(INT ElementSize, INT Slack)
    {
        ArrayNum = 0;
        if (Slack) {
            if (ArrayMax != Slack) {
                ArrayMax = Slack;
                if (!Data)
                    Data = GMalloc->Malloc(ElementSize * Slack, L"FArray::Empty");
                else
                    Realloc(ElementSize);
            }
        } else if (Data) {
            GMalloc->Free(Data);
            Data = 0;
            ArrayMax = 0;
        }
    }
};

template <class T> class TArray : public FArray {
public:
    ~TArray() { Remove(0, ArrayNum); }
    T &operator()(INT i) { return ((T *)Data)[i]; }
    INT Add(INT Count = 1) { return FArray::Add(Count, sizeof(T)); }
    INT AddItem(const T &Item)
    {
        INT Index = Add();
        (*this)(Index) = Item;
        return Index;
    }
    INT AddUniqueItem(const T &Item);
    void Insert(INT Index, INT Count = 1) { FArray::Insert(Index, Count, sizeof(T)); }
    void Remove(INT Index, INT Count = 1) { FArray::Remove(Index, Count, sizeof(T)); }
    void Empty(INT Slack)
    {
        for (INT i = 0; i < ArrayNum; i++)
            (&(*this)(i))->~T();
        FArray::Empty(sizeof(T), Slack);
    }
};

// An array that also records the object it belongs to.
template <class T> class TTransArray : public TArray<T> {
public:
    class UObject *Owner;
};

template <class T> INT TArray<T>::AddUniqueItem(const T &Item)
{
    INT Index;
    for (Index = 0; Index < Num(); Index++)
        if ((*this)(Index) == Item)
            return Index;
    Index = Add();
    (*this)(Index) = Item;
    return Index;
}

class UClass;

class UObject {
public:
    virtual void VirtualSlot0(); virtual void VirtualSlot1(); virtual void VirtualSlot2();
    virtual void VirtualSlot3(); virtual void VirtualSlot4(); virtual void VirtualSlot5();
    virtual void VirtualSlot6(); virtual void VirtualSlot7(); virtual void VirtualSlot8();
    virtual void VirtualSlot9(); virtual void VirtualSlot10(); virtual void VirtualSlot11();
    virtual void VirtualSlot12(); virtual void VirtualSlot13(); virtual void VirtualSlot14();
    virtual void VirtualSlot15(); virtual void VirtualSlot16(); virtual void VirtualSlot17();
    virtual void VirtualSlot18(); virtual void VirtualSlot19(); virtual void VirtualSlot20();
    virtual void VirtualSlot21();

    INT Index;
    BYTE unk_8[0x24 - 0x8];
    UClass *Class;

    UBOOL IsA(const UClass *Base) const;
};

class UClass : public UObject {
public:
    UClass *SuperField;
};

inline UBOOL UObject::IsA(const UClass *Base) const
{
    const UClass *Wanted = Base;    // the shipped editor's code has this copy as well
    for (const UClass *TempClass = Class; TempClass; TempClass = TempClass->SuperField)
        if (TempClass == Wanted)
            return 1;
    return 0;
}

class UMaterial : public UObject {
public:
    virtual void VirtualSlot22(); virtual void VirtualSlot23(); virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual INT MaterialUSize();
    virtual INT MaterialVSize();
};

class UShader : public UMaterial {
public:
    static UClass PrivateStaticClass;

    BYTE unk_28[0x50 - 0x28];
    UMaterial *Opacity;
    BYTE unk_54[0x70 - 0x54];
    BITFIELD TwoSided : 1;
};

class ULitSpecularMaterial : public UMaterial {
public:
    static UClass PrivateStaticClass;

    BYTE unk_28[0x60 - 0x28];
    BITFIELD TwoSided : 1;
};

class UTexture : public UMaterial {
public:
    static UClass PrivateStaticClass;

    BYTE unk_28[0xb4 - 0x28];
    BITFIELD bMasked : 1;
    BITFIELD bAlphaTexture : 1;
};

enum EFrameBufferBlending {
    FB_AlphaBlend = 2
};

class UFinalBlend : public UMaterial {
public:
    static UClass PrivateStaticClass;

    BYTE unk_28[0x50 - 0x28];
    BYTE FrameBufferBlending;
    BITFIELD ZWrite : 1;
    BITFIELD ZTest : 1;
    BITFIELD AlphaTest : 1;
    BITFIELD TwoSided : 1;
};

struct FStaticProjectorInfo;

class ULevel {
public:
    BYTE unk_00[0x4abc];
    TArray<TArray<FStaticProjectorInfo *> *> StaticProjectors;
};

class ALevelInfo {
public:
    BYTE unk_00[0x3b0];
    FLOAT TimeSeconds;
};

class AProjector : public UObject {
public:
    BYTE unk_28[0x80 - 0x28];
    FVector Location;
    BYTE unk_8c[0xe0 - 0x8c];
    FRotator Rotation;
    BYTE unk_ec[0x1a0 - 0xec];
    ALevelInfo *Level;
    ULevel *XLevel;
    BYTE unk_1a8[0x45c - 0x1a8];
    INT FOV;
    INT MaxTraceDistance;
};

#include "versus_projector_render_info.h"

struct FStaticProjectorPoint {
    FVector Position;
    FLOAT Alpha;
};

struct FProjectorUV {
    FLOAT U, V;
};

// The piece of a surface that a projector lights.
struct FStaticProjectorInfo {
    FProjectorRenderInfo *RenderInfo;
    UMaterial *BaseMaterial;
    TArray<FStaticProjectorPoint> Vertices;
    TArray<FProjectorUV> BaseUVs;
    TArray<_WORD> Indices;
    UBOOL bTwoSided;
};

struct FBspNode {
    FPlane Plane;
    BYTE unk_10[0x28 - 0x10];
    INT iVertPool;
    INT iSurf;
    BYTE unk_30[0x40 - 0x30];
    TArray<FStaticProjectorInfo *> StaticProjectors;
    BYTE unk_4c[0x5a - 0x4c];
    BYTE NumVertices;
    BYTE NodeFlags;
};

struct FBspSurf {
    BYTE unk_0[0x10];
    UMaterial *Material;
    DWORD PolyFlags;
    _WORD pBase;
    _WORD vNormal;
    _WORD vTextureU;
    _WORD vTextureV;
    BYTE unk_20[0x2c - 0x20];
};

struct FVert {
    short pVertex;
};

class UModel : public UObject {
public:
    BYTE unk_28[0x54 - 0x28];
    TTransArray<FBspNode> Nodes;
    TTransArray<FVert> Verts;
    TTransArray<FVector> Vectors;
    TTransArray<FVector> Points;
    TTransArray<FBspSurf> Surfs;

    void AttachProjector(INT iNode, FProjectorRenderInfo *RenderInfo, FPlane *FrustumPlanes);
};

#endif
