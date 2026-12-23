// esb_chain_render.h -- what drawing a soft body chain touches
//
// Members of the actors carry their script names. The render interface and the soft body members
// are named after what the code does with them. Members named unk_<offset> cover ranges the
// function does not touch.
#ifndef VERSUS_SOFTBODY_ESB_CHAIN_RENDER_H
#define VERSUS_SOFTBODY_ESB_CHAIN_RENDER_H

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/memory_allocator.h"
#include "../render/scene_list.h"
#include "../object/object.h"
#include "../math/core_math.h"
#include "../core/containers.h"
#include "../core/array_free.h"
#include "../core/array_add_item.h"
#include "../core/array_remove.h"
#include "soft_body_records.h"
#include "../actor/draw_type.h"

typedef unsigned __int64 QWORD;

extern "C" double __cdecl sqrt(double);
#pragma intrinsic(sqrt)
template<class T> inline T Abs(const T A) { return A >= (T)0 ? A : -A; }

#define SMALL_NUMBER (1.e-8f)

template<class T> __declspec(noinline) TArray<T>::~TArray() { Remove(0, ArrayNum); }

template<class T> inline void *operator new(unsigned int, TArray<T> &Array)
{
    INT Index = Array.FArray::Add(1, sizeof(T));
    return &Array(Index);
}

inline UBOOL FVector::Normalize()
{
    FLOAT SquareSum = X * X + Y * Y + Z * Z;
    if (SquareSum >= SMALL_NUMBER) {
        FLOAT Scale = 1.0f / appSqrt(SquareSum);
        X *= Scale;
        Y *= Scale;
        Z *= Scale;
        return 1;
    }
    return 0;
}

inline FVector FVector::UnsafeNormal() const
{
    FLOAT Scale = 1.0f / appSqrt(X * X + Y * Y + Z * Z);
    return FVector(X * Scale, Y * Scale, Z * Scale);
}

__declspec(noinline) inline FCoords::FCoords(const FVector &InOrigin)
    : Origin(InOrigin), XAxis(GMath_UnitX), YAxis(GMath_UnitY), ZAxis(GMath_UnitZ) {}

class FVertexStream {
public:
    virtual void VirtualSlot0();
};

class FIndexBuffer;
class UMaterial;
class FRenderInterface;

class FRenderInterfaceTarget {
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void EnableLighting(FRenderInterface *RI, UBOOL Dynamic, UBOOL Static, UBOOL Modulate,
                                UBOOL LightingOnly, FSphere LightSphere);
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
    virtual void SetIndexBuffer(FIndexBuffer *IndexBuffer, INT BaseVertexIndex);
    virtual void VirtualSlot24();
    virtual void DrawPrimitive(INT Type, INT FirstIndex, INT NumPrimitives, INT MinIndex,
                               INT MaxIndex);
    virtual void VirtualSlot26();
    virtual void SetFillMode(INT Mode);

    BYTE unk_04[0x10 - 4];
    INT FillMode;
    FRenderInterfaceTarget *Target;

    void EnableLighting(UBOOL Dynamic, UBOOL Static, UBOOL Modulate, UBOOL LightingOnly,
                        FSphere LightSphere)
    {
        Target->EnableLighting(this, Dynamic, Static, Modulate, LightingOnly, LightSphere);
    }
    void SetTransform(INT Type, const FMatrix &Matrix) { Target->SetTransform(this, Type, Matrix); }
    INT SetDynamicStream(INT Index, FVertexStream *Stream)
    {
        return Target->SetDynamicStream(this, Index, Stream);
    }
    void SetMaterial(UMaterial *Material, INT Flags = 0)
    {
        Target->SetMaterial(this, Material, Flags);
    }
};

struct FLineVertex {
    FVector Position;
    FColor Color;

    FLineVertex(FVector InPosition, FColor InColor) { Position = InPosition; Color = InColor; }
};

// Collects lines and draws them together.
class FLineBatcher : public FVertexStream {
public:
    FLineBatcher(FRenderInterface *InRI, UBOOL InZTest);    // 0x1116c0
    virtual void VirtualSlot0();
    ~FLineBatcher() { Flush(); }
    void DrawLine(FVector Start, FVector End, FColor Color);    // 0x1119a0
    void Flush(DWORD PolyFlags = 0);                            // 0x111790

    TArray<FLineVertex> Vertices;
    QWORD CacheId;
    UBOOL ZTest;
    FRenderInterface *RI;
};

class UStaticMesh;

class AActor : public UObject {
public:
    FMatrix &LocalToWorld(FMatrix &Result) const;           // 0x9e5b0

    BYTE unk_028[0x100 - 0x28];
    UStaticMesh *StaticMesh;
    BYTE unk_104[0x2d9 - 0x104];
    BYTE DrawType;
    BYTE unk_2da[0x2f4 - 0x2da];
    BITFIELD unk_2f4 : 6;
    BITFIELD bSelected : 1;
    BITFIELD : 0;
};

class AESBChainActor : public AActor {
public:
    BYTE unk_2f8[0x3b8 - 0x2f8];
    UStaticMesh *LinkMesh;
};

class FSceneNode {
public:
    virtual void VirtualSlot0();
};

class FLevelSceneNode : public FSceneNode {
};

struct FDynamicActorNode;
struct FDynamicLightList;
class FProjectorRenderInfo;

struct FDynamicActor {
    // 0x114fe0
    void Render(FSceneNode *SceneNode, void *Lights, void *Projectors, FRenderInterface *RI,
                INT Pass, FDynamicActorNode **PostActors);

    AActor *Actor;
    BYTE unk_04[0x10 - 4];
    FMatrix LocalToWorld;
};

// Holds two particles at their distance.
struct FESBConstraint {
    INT ParticleA;
    INT ParticleB;
    FLOAT unk_08;
};

class UESoftBody : public UObject {
public:
    virtual void Render(FDynamicActor *DynamicActor, FLevelSceneNode *SceneNode,
                        FDynamicLightList *Lights, TList<FProjectorRenderInfo *> *Projectors,
                        FRenderInterface *RI);              // 0x99ce0

    BYTE unk_28[0x54 - 0x28];
    AESBChainActor *Owner;
    BYTE unk_58[0x70 - 0x58];
    TArray<FESBParticle> Particles;
    TArray<FESBConstraint> Constraints;
};

class UESBChain : public UESoftBody {
public:
    virtual void Render(FDynamicActor *DynamicActor, FLevelSceneNode *SceneNode,
                        FDynamicLightList *Lights, TList<FProjectorRenderInfo *> *Projectors,
                        FRenderInterface *RI);
};

#endif
