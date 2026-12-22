// versus_rain_volume_render.h -- types for drawing the rain inside a rain volume (Versus)
//
// Member names of AERainVolume come from its script class. Members the code here does not touch
// are named by offset.
#ifndef VERSUS_RAIN_VOLUME_RENDER_H
#define VERSUS_RAIN_VOLUME_RENDER_H

#include "versus_build.h"
#include "unreal_types.h"

typedef unsigned __int64 QWORD;

extern "C" DOUBLE __cdecl fabs(DOUBLE X);
#pragma intrinsic(fabs)

// The engine packs its structures to four bytes.
#pragma pack(push, 4)

template <class T> inline T Min(const T A, const T B) { return (A <= B) ? A : B; }
template <class T> inline T Max(const T A, const T B) { return (A >= B) ? A : B; }
template <class T> inline T Clamp(const T X, const T Min, const T Max)
{
    return X < Min ? Min : X < Max ? X : Max;
}

class FVector {
public:
    FLOAT X, Y, Z;

    FVector() {}
    FVector(FLOAT InX, FLOAT InY, FLOAT InZ) : X(InX), Y(InY), Z(InZ) {}
    FVector(const FVector &V) : X(V.X), Y(V.Y), Z(V.Z) {}
};
extern const FVector &GMath_Zero;
__declspec(dllimport) extern const FVector GMath_UnitX;

class FPlane : public FVector {
public:
    FLOAT W;

    FPlane() {}
    FPlane(const FVector &V, FLOAT InW) : FVector(V), W(InW) {}
    FPlane(FLOAT InX, FLOAT InY, FLOAT InZ, FLOAT InW) : FVector(InX, InY, InZ), W(InW) {}
};

struct FSphere : public FPlane {
    FSphere(FVector V, FLOAT InW) : FPlane(V, InW) {}
};

struct FColor {
    BYTE B, G, R, A;

    FColor() {}
    FColor(BYTE InR, BYTE InG, BYTE InB, BYTE InA = 255) : B(InB), G(InG), R(InR), A(InA) {}
};

struct FRotator {
    INT Pitch, Yaw, Roll;
};

struct FMatrix {
    FLOAT M[4][4];

    FMatrix() {}
    FMatrix(const FPlane &InX, const FPlane &InY, const FPlane &InZ, const FPlane &InW);
    FMatrix operator*(const FMatrix &Other) const;
    FMatrix Inverse() const;
    FLOAT Determinant() const;
    FPlane TransformFPlane(const FPlane &P) const;
    FPlane TransformNormal(const FVector &V) const
    {
        return TransformFPlane(FPlane(V.X, V.Y, V.Z, 0.f));
    }
    FVector TransformFVector(const FVector &V) const;
};
extern FMatrix GIdentityMatrix;

struct FTranslationMatrix : public FMatrix {
    FTranslationMatrix(const FVector &Delta);
};

struct FRotationMatrix : public FMatrix {
    FRotationMatrix(const FRotator &Rot);
};

// An empty box has Min.X - Max.X == 1.
struct FBox {
    FVector Min, Max;

    FBox() {}
    FBox(const FVector &InMin, const FVector &InMax);
    FBox &operator+=(const FVector &Other);
};

class FMalloc {
public:
    virtual void *Malloc(DWORD Count, const TCHAR *Tag);
    virtual void *Realloc(void *Original, DWORD Count, const TCHAR *Tag);
    virtual void Free(void *Original);
};
extern FMalloc *GMalloc;

class FArray {
public:
    INT Add(INT Count, INT ElementSize);
    INT AddZeroed(INT Count, INT ElementSize);

    void *Data;
    INT ArrayNum;
    INT ArrayMax;
};

template <class T> class TArray : public FArray {
public:
    T *GetData() { return (T *)Data; }
    T &operator()(INT i) { return GetData()[i]; }
    INT AddZeroed(INT Count = 1) { return FArray::AddZeroed(sizeof(T), Count); }
    void Empty()
    {
        ArrayNum = 0;
        if (Data) {
            GMalloc->Free(Data);
            Data = 0;
            ArrayMax = 0;
        }
    }
};

class UMaterial;
class UViewport;
class FRenderTarget;
class FIndexBuffer;
class FRenderInterface;

struct FRainVertex {
    FVector Position;
    FColor Color;
    FLOAT U, V;
};

class FVertexStream {
public:
    virtual void VirtualSlot0();
};

class FRainVertexStream : public FVertexStream {
public:
    TArray<FRainVertex> Vertices;
    QWORD CacheId;
    INT Revision;
};

class UERainPrimitive {
public:
    BYTE unk_0[0x54];
    FRainVertexStream VertexStream;
    BYTE unk_70[0x78 - 0x70];
    INT unk_78;
    BYTE unk_7c[0x8c - 0x7c];
    INT unk_8c;
};

class AActor {
public:
    BYTE unk_0[0x80];
    FVector Location;               // 0x80
    BYTE unk_8c[0xb0 - 0x8c];
    FVector DrawScale3D;            // 0xb0
    BYTE unk_bc[0xe0 - 0xbc];
    FRotator Rotation;              // 0xe0
    BYTE unk_ec[0x23c - 0xec];
    FLOAT DrawScale;                // 0x23c
    BYTE unk_240[0x2f8 - 0x240];
};

struct FRainWeatherProp {
    FLOAT m_RainThickness;
    UMaterial *m_RainMaterial;
    FLOAT m_RainMatScale;
};

class AERainVolume : public AActor {
public:
    FVector m_RainSize;             // 0x2f8
    FLOAT m_RainFalloff;
    FLOAT m_RainFadeScale;
    FLOAT m_DistanceToCamera;       // 0x30c
    FLOAT m_maxDistFromCamera;
    FRainWeatherProp m_weatherProperties; // 0x314
    BITFIELD m_clampOutsidePlanes : 1;    // 0x320
    BITFIELD m_dbgDrawRainX : 1;
    BITFIELD m_dbgDrawRainY : 1;
    BITFIELD m_dbgDisplayPlanes : 1;
    UERainPrimitive *m_pPrimitive;  // 0x324
    FBox m_RainVolume;              // 0x328
};

// The random texture offsets of the rain planes, filled in by the constructor of AERainVolume.
extern FLOAT AERainVolume_RandomTable[16];

class FSceneNode {
public:
    virtual void VirtualSlot0();

    UViewport *Viewport;
    FRenderTarget *RenderTarget;
    FSceneNode *Parent;
    INT Recursion;
    FMatrix WorldToCamera;
    FMatrix CameraToWorld;
};
class FLevelSceneNode : public FSceneNode {
};

class FRenderTransformTarget {
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void EnableLighting(FRenderInterface *RI, INT Dynamic, INT Static, INT Modulate,
                                INT LightingOnly, FSphere LightSphere);
    virtual void SetTransform(FRenderInterface *RI, INT Type, const FMatrix &Matrix);
    virtual void VirtualSlot7();
    virtual INT SetDynamicStream(FRenderInterface *RI, INT Index, FVertexStream *Stream);
    virtual void SetMaterial(FRenderInterface *RI, UMaterial *Material, INT Flags);
};

class FRenderInterface {
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual void SetCullMode(INT Mode);
    virtual void VirtualSlot8();
    virtual void VirtualSlot9();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual INT SetIndexBuffer(FIndexBuffer *IndexBuffer, INT BaseVertexIndex);
    virtual INT SetDynamicIndexBuffer(FIndexBuffer *IndexBuffer, INT BaseVertexIndex);
    virtual void DrawPrimitive(INT Type, INT FirstIndex, INT NumPrimitives, INT MinIndex,
                               INT MaxIndex);

    void EnableLighting(INT Dynamic, INT Static, INT Modulate, INT LightingOnly,
                        FSphere LightSphere)
    {
        TransformTarget->EnableLighting(this, Dynamic, Static, Modulate, LightingOnly, LightSphere);
    }
    void SetTransform(INT Type, const FMatrix &Matrix)
    {
        TransformTarget->SetTransform(this, Type, Matrix);
    }
    INT SetDynamicStream(INT Index, FVertexStream *Stream)
    {
        return TransformTarget->SetDynamicStream(this, Index, Stream);
    }
    void SetMaterial(UMaterial *Material, INT Flags = 0)
    {
        TransformTarget->SetMaterial(this, Material, Flags);
    }

    INT unk_4;
    INT unk_8;
    INT unk_c;
    INT CurrentPass;
    FRenderTransformTarget *TransformTarget;
};

#pragma pack(pop)

void __stdcall RenderRainVolume(AERainVolume *Volume, FLevelSceneNode *SceneNode,
                                FRenderInterface *RI);

#endif
