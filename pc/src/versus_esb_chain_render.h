// versus_esb_chain_render.h -- what drawing a soft body chain touches
//
// Members of the actors carry their script names. The render interface and the soft body members
// are named after what the code does with them. Members named unk_<offset> cover ranges the
// function does not touch.
#ifndef VERSUS_ESB_CHAIN_RENDER_H
#define VERSUS_ESB_CHAIN_RENDER_H

#include "versus_build.h"
#include "unreal_types.h"

typedef unsigned __int64 QWORD;

extern "C" double __cdecl sqrt(double);
#pragma intrinsic(sqrt)
inline FLOAT appSqrt(FLOAT Value) { return (FLOAT)sqrt(Value); }
template<class T> inline T Abs(const T A) { return A >= (T)0 ? A : -A; }

#define SMALL_NUMBER (1.e-8f)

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
    INT Num() const { return ArrayNum; }
    INT Add(INT Count, INT ElementSize);
    void Remove(INT Index, INT Count, INT ElementSize);

    void *Data;
    INT ArrayNum;
    INT ArrayMax;
};

template<class T> class TArray : public FArray {
public:
    TArray() {}
    __declspec(noinline) ~TArray() { Remove(0, ArrayNum); }
    T &operator()(INT Index) { return ((T *)Data)[Index]; }
    INT Add(INT Count = 1) { return FArray::Add(Count, sizeof(T)); }
    INT AddItem(const T &Item)
    {
        INT Index = Add();
        (*this)(Index) = Item;
        return Index;
    }
    void Remove(INT Index, INT Count = 1)
    {
        for (INT i = Index; i < Index + Count; i++)
            (&(*this)(i))->~T();
        FArray::Remove(Index, Count, sizeof(T));
    }
};
template<class T> inline void *operator new(unsigned int, TArray<T> &Array)
{
    INT Index = Array.FArray::Add(1, sizeof(T));
    return &Array(Index);
}

template<class T> struct TList {
    T Element;
    TList *Next;
};

struct FVector {
    FLOAT X, Y, Z;

    FVector() {}
    FVector(FLOAT InX, FLOAT InY, FLOAT InZ) : X(InX), Y(InY), Z(InZ) {}
    FVector(const FVector &V) : X(V.X), Y(V.Y), Z(V.Z) {}
    FVector operator^(const FVector &V) const
    {
        return FVector(Y * V.Z - Z * V.Y, Z * V.X - X * V.Z, X * V.Y - Y * V.X);
    }
    FLOAT operator|(const FVector &V) const { return X * V.X + Y * V.Y + Z * V.Z; }
    FVector operator-(const FVector &V) const { return FVector(X - V.X, Y - V.Y, Z - V.Z); }
    FVector operator-() const { return FVector(-X, -Y, -Z); }
    UBOOL IsZero() const { return X == 0.0f && Y == 0.0f && Z == 0.0f; }
    UBOOL Normalize()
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
    FVector UnsafeNormal() const
    {
        FLOAT Scale = 1.0f / appSqrt(X * X + Y * Y + Z * Z);
        return FVector(X * Scale, Y * Scale, Z * Scale);
    }
};
extern const FVector &GMath_Zero;
extern const FVector &GMath_UnitX;
extern const FVector &GMath_UnitY;
extern const FVector &GMath_UnitZ;

struct FPlane : public FVector {
    FLOAT W;

    FPlane() {}
    FPlane(const FVector &V, FLOAT InW) : FVector(V), W(InW) {}
};

struct FSphere : public FPlane {
    FSphere(const FVector &V, FLOAT InW) : FPlane(V, InW) {}
};

struct FMatrix {
    FLOAT M[4][4];

    FMatrix() {}
    FMatrix operator*(const FMatrix &Other) const;          // 0x7b110
};

class FCoords {
public:
    FVector Origin;
    FVector XAxis;
    FVector YAxis;
    FVector ZAxis;

    FCoords() {}
    // Axes along the world's; 0x1fecf0, which the program calls out of line
    __declspec(noinline) FCoords(const FVector &InOrigin)
        : Origin(InOrigin), XAxis(GMath_UnitX), YAxis(GMath_UnitY), ZAxis(GMath_UnitZ) {}
    FCoords Transpose() const;                              // 0x92c40
    FMatrix Matrix() const;                                 // 0x50830
};

struct FColor {
    BYTE B, G, R, A;

    FColor() {}
    FColor(BYTE InR, BYTE InG, BYTE InB, BYTE InA = 255) : B(InB), G(InG), R(InR), A(InA) {}
};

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

class UObject {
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

    BYTE unk_04[0x28 - 4];
};

class UStaticMesh;

enum EDrawType {
    DT_StaticMesh = 8,
    DT_SoftBody = 13                // guess: how a soft body's own actor is drawn
};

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

struct FESBParticle {               // 0x48 bytes
    BYTE unk_00[4];
    FVector Location;
    BYTE unk_10[0x48 - 0x10];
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
