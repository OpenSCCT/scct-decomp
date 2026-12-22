// versus_esb_patch_render.h -- what drawing a soft body patch touches
//
// Actor members carry their script names. The render interface and the scene members have
// descriptive names. Members named unk_<offset> cover ranges the function does not touch.
#ifndef VERSUS_ESB_PATCH_RENDER_H
#define VERSUS_ESB_PATCH_RENDER_H

#include "versus_build.h"
#include "unreal_types.h"

typedef unsigned __int64 QWORD;

class FMalloc {
public:
    virtual void *Malloc(DWORD Count, const TCHAR *Tag);
    virtual void *Realloc(void *Original, DWORD Count, const TCHAR *Tag);
    virtual void Free(void *Original);
};
extern FMalloc *GMalloc;

union LARGE_INTEGER {
    struct {
        DWORD LowPart;
        INT HighPart;
    };
    __int64 QuadPart;
};
extern "C" __declspec(dllimport) INT __stdcall QueryPerformanceCounter(LARGE_INTEGER *Count);
extern DWORD GTimestamp;

// The processor's cycle counter, or the system's counter where that is in use.
inline DWORD appCycles()
{
    if (GTimestamp) {
        LARGE_INTEGER Cycles;
        QueryPerformanceCounter(&Cycles);
        return Cycles.LowPart;
    }
    __asm rdtsc
}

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
};
extern const FVector *GMath_Zero;

struct FPlane : public FVector {
    FLOAT W;

    FPlane() {}
    FPlane(const FVector &V, FLOAT InW) : FVector(V), W(InW) {}
};

struct FSphere : public FPlane {
    FSphere(const FVector &V, FLOAT InW) : FPlane(V, InW) {}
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

class FIndexBuffer {
public:
    virtual void VirtualSlot0();
};

class UMaterial;
struct FDynamicLight;
class FRenderInterface;

class FRenderInterfaceTarget {
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void SetLight(FRenderInterface *RI, INT Index, FDynamicLight *Light);
    virtual void SetAmbientLight(FRenderInterface *RI, FColor Color);
    virtual void EnableLighting(FRenderInterface *RI, UBOOL Dynamic, UBOOL Static, UBOOL Modulate,
                                UBOOL LightingOnly, FSphere LightSphere);
    virtual void VirtualSlot6();
    virtual void VirtualSlot7();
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
    virtual void SetCullMode(INT Mode);
    virtual void VirtualSlot8();
    virtual void VirtualSlot9();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void SetProjectorMaterial(UMaterial *Material, INT Flags);
    virtual void SetHeatMaterial(INT Flags, UBOOL bSideFade, FLOAT Intensity);
    virtual void SetHeatOpacity(FLOAT Opacity);
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void SetEMFMaterial(BYTE bIsOn, FLOAT Intensity, BYTE PawnState);
    virtual void SetEMFOpacity(BYTE bIsOn, FLOAT Opacity, BYTE PawnState);
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void SetIndexBuffer(FIndexBuffer *IndexBuffer, INT BaseVertexIndex);
    virtual INT SetDynamicIndexBuffer(FIndexBuffer *IndexBuffer, INT BaseVertexIndex);
    virtual void DrawPrimitive(INT Type, INT FirstIndex, INT NumPrimitives, INT MinIndex,
                               INT MaxIndex);
    virtual void VirtualSlot26();
    virtual void SetFillMode(INT Mode);

    BYTE unk_04[0x10 - 4];
    INT CurrentPass;
    FRenderInterfaceTarget *Target;

    void EnableLighting(UBOOL Dynamic, UBOOL Static = 1, UBOOL Modulate = 0, UBOOL LightingOnly = 0,
                        FSphere LightSphere = FSphere(*GMath_Zero, 0.f))
    {
        Target->EnableLighting(this, Dynamic, Static, Modulate, LightingOnly, LightSphere);
    }
    void SetLight(INT Index, FDynamicLight *Light) { Target->SetLight(this, Index, Light); }
    void SetAmbientLight(FColor Color) { Target->SetAmbientLight(this, Color); }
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

class UClass;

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
    virtual void VirtualSlot21();

    UBOOL IsA(UClass *Class) const;

    BYTE unk_04[0x28 - 4];
};

class UMaterial : public UObject {
};

class UClass : public UObject {
public:
    BYTE unk_28[0x100 - 0x28];
};

struct FMatrix {
    FLOAT M[4][4];
};

class AActor;

class ALevelInfo;
class FSceneNode;

// A projector as the renderer sees it.
class FProjectorRenderInfo {
public:
    UBOOL Render(DOUBLE CurrentTime);                           // 0x9e510
    UMaterial *GetMaterial(FSceneNode *SceneNode, UMaterial *BaseMaterial);    // 0xc5360

    void *Projector;
    INT ReferenceCount;
    DOUBLE LastRenderTime;
    DOUBLE Expires;
    INT unk_18[2];
    BYTE unk_20[4];
    FMatrix Matrix;
    BYTE unk_64[0x11c - 0x64];
    FMatrix WorldToTexture;
    DWORD ProjectorFlags;
};

class AActor : public UObject {
public:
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
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void VirtualSlot73();
    virtual void VirtualSlot74();
    virtual AActor *GetProjectorBase();     // the actor whose projectors count; 0x12a340

    // The first skin, or the texture where there is none.
    UMaterial *GetFirstSkin() { return Skins.Num() ? Skins(0) : Texture; }

    BYTE unk_028[0x170 - 0x28];
    FLOAT HeatOpacity;
    FLOAT HeatRadius;
    FLOAT HeatIntensity;
    FLOAT EMFIntensity;
    FLOAT EMFOpacity;
    BYTE unk_184[0x1a0 - 0x184];
    ALevelInfo *Level;
    BYTE unk_1a4[0x210 - 0x1a4];
    TArray<FProjectorRenderInfo *> Projectors;
    BYTE unk_21c[0x228 - 0x21c];
    UMaterial *Texture;
    BYTE unk_22c[0x240 - 0x22c];
    TArray<UMaterial *> Skins;
    BYTE unk_24c[0x2e8 - 0x24c];
    BITFIELD unk_2e8 : 10;
    BITFIELD bSideFadeEffect : 1;
    BITFIELD : 0;
    BITFIELD unk_2ec : 16;
    BITFIELD bEMFIsOn : 1;
    BITFIELD : 0;
    BYTE unk_2f0[4];
    BITFIELD unk_2f4 : 6;
    BITFIELD bSelected : 1;
    BITFIELD : 0;
};

class ALevelInfo : public AActor {
public:
    BYTE unk_2f8[0x3b0 - 0x2f8];
    FLOAT TimeSeconds;
};

enum ERendMap {
    REN_Wire = 0x23                 // guess: a view mode that draws without the actor's lights
};

class APlayerController : public AActor {
public:
    BYTE unk_2f8[0x4fc - 0x2f8];
    INT RendMap;
};

class UViewport : public UObject {
public:
    BYTE unk_28[0x30 - 0x28];
    APlayerController *Actor;
};

class FSceneNode {
public:
    virtual void VirtualSlot0();

    UViewport *Viewport;
};

struct FDynamicActor {
    AActor *Actor;
    BYTE unk_04[0xa8 - 4];
    FSphere BoundingSphere;
    FColor AmbientColor;
    UBOOL unk_bc;
};

// The vertices and the indices a patch is drawn from.
class FESBVertexStream : public FVertexStream {
public:
    TArray<BYTE> Vertices;          // the element is not known here
};
class FESBIndexBuffer : public FIndexBuffer {
public:
    TArray<unsigned short> Indices;
};

struct FESBParticle {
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

class UESBPatch : public UObject {
public:
    virtual void VirtualSlot22();
    virtual void Render(FESBVertexStream *Vertices, FESBIndexBuffer *Indices,
                        FDynamicActor *DynamicActor, FSceneNode *SceneNode,
                        TList<FDynamicLight *> *Lights,
                        TList<FProjectorRenderInfo *> *Projectors, FRenderInterface *RI);
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void BuildVertices();   // guess: fills the two buffers

    BYTE unk_28[0x54 - 0x28];
    AActor *Owner;
    BYTE unk_58[0x70 - 0x58];
    TArray<FESBParticle> Particles;
    TArray<FESBConstraint> Constraints;
};

#endif
