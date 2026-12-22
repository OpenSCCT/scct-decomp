// versus_sprite_emitter.h -- the particle emitters that draw sprites and static meshes
//
// Offsets are read from the retail code of the emitter's render functions; members it never
// touches there are named by offset. UParticleMaterial's members are those of
// versus_d3d_material_types.h.
#ifndef VERSUS_SPRITE_EMITTER_H
#define VERSUS_SPRITE_EMITTER_H

#include "versus_build.h"
#include "unreal_types.h"

typedef unsigned __int64 QWORD;

// The engine packs its structures to four bytes.
#pragma pack(push, 4)

struct FVector {
    FLOAT X, Y, Z;

    FVector() {}
    FVector(FLOAT InX, FLOAT InY, FLOAT InZ) : X(InX), Y(InY), Z(InZ) {}
    FVector(const FVector &V) : X(V.X), Y(V.Y), Z(V.Z) {}
    FVector operator-() const { return FVector(-X, -Y, -Z); }
};
__declspec(dllimport) extern const FVector GMath_Zero;

struct FPlane : public FVector {
    FLOAT W;

    FPlane(const FVector &V, FLOAT InW) : FVector(V), W(InW) {}
};

struct FColor {
    DWORD DWColor;

    FColor() {}
    operator DWORD() const { return DWColor; }
};

struct FRotator {
    INT Pitch, Yaw, Roll;

    FRotator() {}
    FRotator(INT InPitch, INT InYaw, INT InRoll) : Pitch(InPitch), Yaw(InYaw), Roll(InRoll) {}
};

struct FMatrix {
    FLOAT M[4][4];

    FMatrix() {}
    FMatrix operator*(const FMatrix &Other) const;
};
extern FMatrix GIdentityMatrix;

struct FTranslationMatrix : public FMatrix {
    FTranslationMatrix(const FVector &Delta);
};

struct FScaleMatrix : public FMatrix {
    FScaleMatrix(const FVector &Scale);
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
    FArray() : Data(0), ArrayNum(0), ArrayMax(0) {}
    ~FArray()
    {
        if (Data) {
            GMalloc->Free(Data);
            Data = 0;
        }
        ArrayNum = ArrayMax = 0;
    }
    INT Add(INT Count, INT ElementSize);
    void Remove(INT Index, INT Count, INT ElementSize);
    INT Num() const { return ArrayNum; }

    void *Data;
    INT ArrayNum;
    INT ArrayMax;
};

template <class T> class TArray : public FArray {
public:
    TArray() {}
    ~TArray() { Remove(0, ArrayNum, sizeof(T)); }
    T &operator()(INT i) { return ((T *)Data)[i]; }
    INT AddItem(const T &Item)
    {
        INT Index = Add(1, sizeof(T));
        (*this)(Index) = Item;
        return Index;
    }
};

struct FRotationMatrix : public FMatrix {
    FRotationMatrix(const FRotator &Rot);
};

struct FSphere : public FPlane {
    FSphere(const FVector &V, FLOAT InW) : FPlane(V, InW) {}
    FSphere(const FVector *Points, INT Count);
};

struct FBox {
    FVector Min, Max;

    UBOOL IsEmpty() const { return Min.X - Max.X == 1.f; }
    FSphere GetSphere() const { return FSphere(&Min, 2); }
};

// The objects and materials, as far as the render functions look into them.
class UClass;

struct FName {
    INT Index;
    FName() : Index(0) {}
    FName(INT InIndex) : Index(InIndex) {}
};

class FOutputDevice;
extern FOutputDevice *GError;

class UObject {
public:
    virtual void VirtualSlot0();
    UBOOL IsA(UClass *SomeBase) const;
    static UObject *StaticAllocateObject(UClass *Class, UObject *Outer, FName Name, DWORD SetFlags,
                                         UObject *Template, FOutputDevice *Error, UObject *Owner,
                                         INT Unknown);

    BYTE unk_4[0x24 - 0x4];
    UClass *Class;
};
extern UObject *GObjTransientPkg;

class UClass : public UObject {
public:
    UClass *SuperClass;
    BYTE unk_2c[0x104 - 0x2c];
    void (*ClassConstructor)(void *);
};

inline UBOOL UObject::IsA(UClass *SomeBase) const
{
    for (UClass *TempClass = Class; TempClass; TempClass = TempClass->SuperClass) {
        if (TempClass == SomeBase)
            return 1;
    }
    return 0;
}

template <class T> inline T *Cast(UObject *Src)
{
    return Src && Src->IsA(T::StaticClass()) ? (T *)Src : 0;
}

template <class T> inline T *ConstructObject(UClass *Class, UObject *Outer)
{
    UObject *Result = UObject::StaticAllocateObject(Class, Outer, FName(0), 0, 0, GError, 0, 0);
    if (Result)
        (*Class->ClassConstructor)(Result);
    return (T *)Result;
}

class UMaterial;
class FDynamicLight;

template <class T> class TList {
public:
    T Element;
    TList<T> *Next;
};

class APawnController {
public:
    BYTE unk_0[0x4fc];
    INT RendMap;
};

class UViewport {
public:
    // Whether the player looks at the scene in the lit mode.
    UBOOL IsLit() const { return Actor && Actor->RendMap == 5; }

    BYTE unk_0[0x30];
    APawnController *Actor;
};

class FSceneNode {
public:
    virtual void VirtualSlot0();
    UViewport *Viewport;
};

class FDynamicActor {
public:
    BYTE unk_0[0xb8];
    FColor AmbientColor;
};

class FRenderInterface;
class FVertexStream;
class FIndexBuffer;

class FRenderTransformTarget {
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void SetLight(FRenderInterface *RI, INT LightIndex, FDynamicLight *Light);
    virtual void SetAmbientLight(FRenderInterface *RI, FColor Color);
    virtual void EnableLighting(FRenderInterface *RI, INT Dynamic, INT Static, INT Modulate,
                                INT LightingOnly, FSphere LightSphere);
    virtual void SetTransform(FRenderInterface *RI, INT Type, const FMatrix &Matrix);
    virtual void SetVertexStreams(FRenderInterface *RI, INT Shader, FVertexStream **Streams,
                                  INT NumStreams);
    virtual INT SetDynamicStream(FRenderInterface *RI, INT Index, FVertexStream *Stream);
    virtual void SetMaterial(FRenderInterface *RI, UMaterial *Material, INT Flags);
};

class FRenderInterface {
public:
    virtual void PushState();
    virtual void PopState();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual void VirtualSlot7();
    virtual void VirtualSlot8(INT Red, INT Green, INT Blue, INT Alpha);
    virtual void VirtualSlot9();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12(FColor Color);
    virtual void VirtualSlot13();
    virtual void VirtualSlot14(INT Mode, INT Flag, INT Value);
    virtual void VirtualSlot15(INT Value);
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18(BYTE Flag, INT Value, INT Extra);
    virtual void VirtualSlot19(BYTE Flag, INT Value, INT Extra);
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void SetIndexBuffer(FIndexBuffer *IndexBuffer, INT BaseVertexIndex);
    virtual INT SetDynamicIndexBuffer(FIndexBuffer *IndexBuffer, INT BaseVertexIndex);
    virtual void DrawPrimitive(INT Type, INT FirstIndex, INT NumPrimitives, INT MinIndex,
                               INT MaxIndex);

    void EnableLighting(INT Dynamic, INT Static, INT Modulate, INT LightingOnly,
                        FSphere LightSphere)
    {
        TransformTarget->EnableLighting(this, Dynamic, Static, Modulate, LightingOnly, LightSphere);
    }
    void SetLight(INT LightIndex, FDynamicLight *Light)
    {
        TransformTarget->SetLight(this, LightIndex, Light);
    }
    void SetAmbientLight(FColor Color) { TransformTarget->SetAmbientLight(this, Color); }
    void SetVertexStreams(INT Shader, FVertexStream **Streams, INT NumStreams)
    {
        TransformTarget->SetVertexStreams(this, Shader, Streams, NumStreams);
    }
    void SetTransform(INT Type, const FMatrix &Matrix)
    {
        TransformTarget->SetTransform(this, Type, Matrix);
    }
    void SetMaterial(UMaterial *Material, INT Flags)
    {
        TransformTarget->SetMaterial(this, Material, Flags);
    }
    INT SetDynamicStream(INT Index, FVertexStream *Stream)
    {
        return TransformTarget->SetDynamicStream(this, Index, Stream);
    }

    BYTE unk_4[0x10 - 0x4];
    INT CurrentPass;
    FRenderTransformTarget *TransformTarget;
};

class UMaterial : public UObject {
public:
    BYTE unk_28[0x4c - 0x28];
};

class UBitmapMaterial : public UMaterial {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

class UColorModifier : public UMaterial {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    UMaterial *Material;
};

class UEngine {
public:
    BYTE unk_0[0x40];
    UMaterial *DefaultMaterial;
};
extern UEngine *GEngine;

class UGlobalTempObjects {
public:
    BYTE unk_0[0x28];
    TArray<UObject **> GlobalObjectPtrs;
};
extern UGlobalTempObjects *GGlobalTempObjects;

class UParticleMaterial : public UMaterial {
public:
    INT ParticleBlending;
    UBOOL BlendBetweenSubdivisions;
    UBOOL RenderTwoSided;
    UBOOL UseTFactor;
    UBitmapMaterial *BitmapMaterial;
    UBOOL AlphaTest;
    INT AlphaRef;
    UBOOL ZTest;
    UBOOL ZWrite;
    UBOOL Wireframe;
    DWORD AcceptsProjectors : 1;
};

class AEmitter {
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual void VirtualSlot7();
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
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual UMaterial *GetSkin(INT Index);

    // The emitter's rotation and position, without its scale.
    FMatrix ParticleToWorld() const
    {
        return FRotationMatrix(Rotation) * FTranslationMatrix(Location);
    }

    BYTE unk_4[0x80 - 0x4];
    FVector Location;
    BYTE unk_8c[0xbc - 0x8c];
    FVector PrePivot;
    BYTE unk_c8[0xe0 - 0xc8];
    FRotator Rotation;
    BYTE unk_ec[0x170 - 0xec];
    INT unk_170;
    INT unk_174;
    INT unk_178;
    INT unk_17c;
    INT unk_180;
    BYTE unk_184[0x2e8 - 0x184];
    DWORD unk_2e8_0 : 10;
    DWORD unk_2e8_10 : 1;
    DWORD unk_2e8_11 : 21;
    DWORD unk_2ec_0 : 16;
    DWORD unk_2ec_16 : 1;
    DWORD unk_2ec_17 : 7;
    DWORD unk_2ec_24 : 1;
    BYTE unk_2f0[0x35c - 0x2f0];
    UParticleMaterial *ParticleMaterial;
};

struct FParticle {
    FVector Location;
    BYTE unk_c[0x30 - 0xc];
    FVector SpinsPerSecond;
    FVector StartSpin;
    BYTE unk_48[0x6c - 0x48];
    FVector Size;
    BYTE unk_78[0xa8 - 0x78];
    FColor Color;
    FLOAT Time;
    BYTE unk_b0[0xbc - 0xb0];
    DWORD Flags;
    BYTE unk_c0[0xc8 - 0xc0];
};

enum EParticleCoordinateSystem { PTCS_Independent, PTCS_Relative, PTCS_Absolute };

class UParticleEmitter {
public:
    virtual void VirtualSlot0();

    BYTE unk_4[0xc0 - 0x4];
    FBox BoundingBox;
    BYTE CoordinateSystem;
    BYTE unk_d9[0xde - 0xd9];
    BYTE DrawStyle;
    BYTE unk_df[0x1e0 - 0xdf];
    DWORD unk_1e0_0 : 17;
    DWORD AlphaTest : 1;
    DWORD AcceptsProjectors : 1;
    DWORD ZTest : 1;
    DWORD ZWrite : 1;
    DWORD unk_1e0_21 : 2;
    DWORD SpinParticles : 1;
    DWORD unk_1e0_24 : 5;
    DWORD BlendBetweenSubdivisions : 1;
    DWORD UseSubdivisionScale : 1;
    DWORD UseRandomSubdivision : 1;
    DWORD unk_1e4_0 : 3;
    DWORD AllParticlesDead : 1;
    BYTE unk_1e8[0x1f0 - 0x1e8];
    INT AlphaRef;
    BYTE unk_1f4[0x2e0 - 0x1f4];
    UBitmapMaterial *Texture;
    BYTE unk_2e4[0x39c - 0x2e4];
    AEmitter *Owner;
    INT unk_3a0;
    FParticle *Particles;
    BYTE unk_3a8[0x3b0 - 0x3a8];
    INT ActiveParticles;
    BYTE unk_3b4[0x3e8 - 0x3b4];
};

class USpriteEmitter : public UParticleEmitter {
public:
    INT RenderParticles(FDynamicActor *DynamicActor, FSceneNode *SceneNode,
                        TList<FDynamicLight *> *Lights, FRenderInterface *RI);
};

struct FStaticMeshSection {
    INT unk_0;
    UBOOL IsStrip;
    _WORD FirstIndex;
    _WORD MinIndex;
    _WORD MaxIndex;
    _WORD unk_e;
    _WORD NumPrimitives;
    _WORD unk_12;
};

struct FStaticMeshMaterial {
    UMaterial *Material;
    BYTE unk_4[0xc - 0x4];
};

class FVertexStream {
public:
    virtual void VirtualSlot0();
};

class FIndexBuffer {
public:
    virtual void VirtualSlot0();
};

class FStaticMeshVertexStream : public FVertexStream {
public:
    BYTE unk_4[0xb0 - 0x60];
};

class FStaticMeshUVStream : public FVertexStream {
public:
    BYTE unk_4[0x20 - 0x4];
};

class FRawIndexBuffer : public FIndexBuffer {
public:
    BYTE unk_4[0xdc - 0xc4];
};

class UStaticMesh {
public:
    BYTE unk_0[0x50];
    TArray<FStaticMeshSection> Sections;
    FStaticMeshVertexStream VertexStream;
    TArray<FStaticMeshUVStream> UVStreams;
    BYTE unk_bc[0xc0 - 0xbc];
    FRawIndexBuffer IndexBuffer;
    TArray<FStaticMeshMaterial> Materials;

    // The actor's skin for a section, or the mesh's own material.
    UMaterial *GetSkin(AEmitter *Actor, INT Index)
    {
        UMaterial *Material = Actor->GetSkin(Index);
        if (!Material)
            Material = Materials(Index).Material;
        if (!Material)
            Material = GEngine->DefaultMaterial;
        return Material;
    }
};

class UMeshEmitter : public UParticleEmitter {
public:
    INT RenderParticles(FDynamicActor *DynamicActor, FSceneNode *SceneNode,
                        TList<FDynamicLight *> *Lights, FRenderInterface *RI);

    BYTE unk_3e8[0x3f4 - 0x3e8];
    UStaticMesh *StaticMesh;
    DWORD UseMeshBlendMode : 1;
    DWORD RenderTwoSided : 1;
    DWORD UseParticleColor : 1;
};

struct FSpriteParticleVertex {
    FVector Position;
    DWORD Diffuse;
    FLOAT U, V;
    FLOAT U2, V2;
};

#pragma pack(pop)

#endif
