// versus_skeletal_render_types.h -- what drawing a skeletal mesh touches
//
// Actor members carry their script names. Mesh, instance and scene member names are descriptive.
// Members named unk_<offset> cover ranges the drawing code does not touch.
#ifndef VERSUS_SKELETAL_RENDER_TYPES_H
#define VERSUS_SKELETAL_RENDER_TYPES_H

typedef unsigned char BYTE;
typedef unsigned short _WORD;
typedef unsigned short TCHAR;
typedef int INT;
typedef unsigned long DWORD;
typedef DWORD UBOOL;
typedef float FLOAT;
typedef double DOUBLE;
typedef __int64 SQWORD;
typedef unsigned __int64 QWORD;

extern "C" int __cdecl abs(int);
#pragma intrinsic(abs)

template <class T> inline T Max(const T A, const T B) { return A >= B ? A : B; }

struct FVector {
    FLOAT X, Y, Z;

    FVector() {}
    FVector(FLOAT InX, FLOAT InY, FLOAT InZ) : X(InX), Y(InY), Z(InZ) {}
    FVector(const FVector &V) : X(V.X), Y(V.Y), Z(V.Z) {}
    FVector operator+(const FVector &V) const { return FVector(X + V.X, Y + V.Y, Z + V.Z); }
    FVector operator*(FLOAT Scale) const { return FVector(X * Scale, Y * Scale, Z * Scale); }
    FLOAT operator|(const FVector &V) const { return X * V.X + Y * V.Y + Z * V.Z; }
    FVector operator-(const FVector &V) const;              // 0x405d0
};

struct FPlane : public FVector {
    FLOAT W;

    FPlane() {}
    FPlane(const FVector &V, FLOAT InW) : FVector(V), W(InW) {}
    FPlane(FLOAT InX, FLOAT InY, FLOAT InZ, FLOAT InW) : FVector(InX, InY, InZ), W(InW) {}
};

struct FSphere : public FPlane {
    FSphere() {}
    FSphere(const FVector &Center, FLOAT Radius) : FPlane(Center, Radius) {}
};

struct FMatrix {
    FLOAT M[4][4];

    FMatrix() {}
    FMatrix(const FPlane &InX, const FPlane &InY, const FPlane &InZ, const FPlane &InW)
    {
        M[0][0] = InX.X; M[0][1] = InX.Y; M[0][2] = InX.Z; M[0][3] = InX.W;
        M[1][0] = InY.X; M[1][1] = InY.Y; M[1][2] = InY.Z; M[1][3] = InY.W;
        M[2][0] = InZ.X; M[2][1] = InZ.Y; M[2][2] = InZ.Z; M[2][3] = InZ.W;
        M[3][0] = InW.X; M[3][1] = InW.Y; M[3][2] = InW.Z; M[3][3] = InW.W;
    }
    FMatrix operator*(const FMatrix &Other) const;          // 0x7b110
    FPlane TransformFPlane(const FPlane &P) const;          // 0x4fe60
    FVector TransformFVector(const FVector &V) const;       // 0x4ff40
};

struct FCoords {
    FVector Origin, XAxis, YAxis, ZAxis;
};

struct FColor {
    BYTE R, G, B, A;

    FColor() {}
    FColor(BYTE InR, BYTE InG, BYTE InB, BYTE InA) : R(InR), G(InG), B(InB), A(InA) {}
};

extern const FVector &GMath_Zero;

class FMalloc {
public:
    virtual void *Malloc(DWORD Count, const TCHAR *Tag) = 0;
    virtual void *Realloc(void *Original, DWORD Count, const TCHAR *Tag) = 0;
    virtual void Free(void *Original) = 0;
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
        if (Data)
            GMalloc->Free(Data);
        Data = 0;
        ArrayNum = ArrayMax = 0;
    }
    INT Add(INT Count, INT ElementSize);                    // 0x44e0
    void Remove(INT Index, INT Count, INT ElementSize);     // 0x119c0
};

template <class T> class TArray : public FArray {
public:
    TArray() {}
    ~TArray() { Remove(0, ArrayNum); }
    T &operator()(INT i) { return ((T *)Data)[i]; }
    INT Num() const { return ArrayNum; }
    INT Add(INT Count = 1) { return FArray::Add(Count, sizeof(T)); }
    void Remove(INT Index, INT Count = 1) { FArray::Remove(Index, Count, sizeof(T)); }
};

template <class T> struct TList {
    T Element;
    TList *Next;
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

    BYTE unk_4[0x24 - 0x4];
    UClass *Class;                                          // 0x24

    // Named for its address: the projector link file has another IsA under the same name.
    inline UBOOL IsA_92b40(UClass *SomeBase) const;         // 0x92b40
};

// A class is identified by a prime. Its product covers the primes of its super classes.
class UClass : public UObject {
public:
    BYTE unk_28[0x10c - 0x28];
    DWORD ClassPrime;                                       // 0x10c
    DWORD ClassProduct;                                     // 0x110
};

inline UBOOL UObject::IsA_92b40(UClass *SomeBase) const
{
    if (!SomeBase || Class == SomeBase)
        return 1;
    return Class->ClassProduct % SomeBase->ClassPrime == 0;
}

class UMaterial : public UObject {
public:
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual UBOOL VirtualSlot28();                          // +0x70
};

class FVertexStream {
public:
    virtual QWORD GetCacheId();
    virtual INT GetRevision();
    virtual INT GetStride();
    virtual INT GetSize();
};

// A dynamic vertex buffer that streams share from frame to frame.
#pragma pack(push, 4)
class FVertexPool : public FVertexStream {
public:
    QWORD CacheId;                                          // 0x04
    INT Size;                                               // 0x0c
    INT Revision;                                           // 0x10
    INT NumStreams;                                         // 0x14
    FVertexStream *Stream;                                  // 0x18
    FVertexPool *NextPool;                                  // 0x1c
    INT UnusedFrames;                                       // 0x20

    void SetStream(FVertexStream *InStream)
    {
        if (Stream != InStream) {
            Stream = InStream;
            if (InStream)
                Revision = ++NumStreams;
        }
        UnusedFrames = 500;
    }
};
#pragma pack(pop)
FVertexPool *GetVertexPool(FVertexStream *Stream);          // 0x146750

class FIndexBuffer {
public:
    virtual void VirtualSlot0();

    BYTE unk_4[0x18 - 0x4];
    INT Revision;                                           // 0x18
};

class FRenderInterface;
class FLevelSceneNode;
struct FDynamicLight;

class FRenderInterfaceTarget {
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void SetLight(FRenderInterface *RI, INT Index, FDynamicLight *Light);
    virtual void SetAmbientLight(FRenderInterface *RI, FColor Color);
    virtual void EnableLighting(FRenderInterface *RI, UBOOL Dynamic, UBOOL Static, UBOOL Modulate,
                                UBOOL LightingOnly, FSphere LightSphere);
    virtual void SetTransform(FRenderInterface *RI, INT Type, const FMatrix &Matrix);
    virtual void SetVertexStreams(FRenderInterface *RI, INT Shader, FVertexStream **Streams,
                                  INT NumStreams);
    virtual void VirtualSlot8();
    virtual void SetMaterial(FRenderInterface *RI, UMaterial *Material, INT Flags);
};

class FRenderInterface {
public:
    virtual void PushState();                               // +0x00
    virtual void PopState();                                // +0x04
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
    virtual void SetProjectorMaterial(UMaterial *Material, INT Flags); // +0x34
    virtual void SetHeatMaterial(INT Flags, UBOOL bSideFade, FLOAT Intensity); // +0x38
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void SetEMFMaterial(BYTE bIsOn, FLOAT Intensity, BYTE PawnState); // +0x48
    virtual void SetEMFOpacity(BYTE bIsOn, FLOAT Opacity, BYTE PawnState);    // +0x4c
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void SetZBias(INT ZBias);                       // +0x58
    virtual void SetIndexBuffer(FIndexBuffer *IndexBuffer, INT BaseVertexIndex); // +0x5c
    virtual void VirtualSlot24();
    virtual void DrawPrimitive(INT Type, INT FirstIndex, INT NumPrimitives, INT MinIndex,
                               INT MaxIndex);               // +0x64

    BYTE unk_4[0x10 - 0x4];
    INT CurrentPass;                                        // 0x10
    FRenderInterfaceTarget *Target;                         // 0x14

    void EnableLighting(UBOOL Dynamic, UBOOL Static, UBOOL Unused, UBOOL Modulate,
                        UBOOL LightingOnly, FSphere LightSphere); // 0x68e00
    void SetLight(INT Index, FDynamicLight *Light) { Target->SetLight(this, Index, Light); }
    void SetAmbientLight(FColor Color) { Target->SetAmbientLight(this, Color); }
    void SetTransform(INT Type, const FMatrix &Matrix) { Target->SetTransform(this, Type, Matrix); }
    void SetVertexStreams(INT Shader, FVertexStream **Streams, INT NumStreams)
    {
        Target->SetVertexStreams(this, Shader, Streams, NumStreams);
    }
    void SetMaterial(UMaterial *Material, INT Flags = 0)
    {
        Target->SetMaterial(this, Material, Flags);
    }
};

// FAKEMATCH: the original has callers this link lacks, so Render (0x9e510) stays a call there.
#define Render __declspec(noinline) Render
#include "versus_projector_render_info.h"
#undef Render

class ALevelInfo;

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
    virtual AActor *GetProjectorBase();                     // +0x12c

    BYTE unk_28[0x80 - 0x28];
    FVector Location;                                       // 0x80
    BYTE unk_8c[0xb0 - 0x8c];
    FVector DrawScale3D;                                    // 0xb0
    BYTE unk_bc[0x108 - 0xbc];
    AActor *Base;                                           // 0x108
    BYTE unk_10c[0x178 - 0x10c];
    FLOAT HeatIntensity;                                    // 0x178
    FLOAT EMFIntensity;                                     // 0x17c
    FLOAT EMFOpacity;                                       // 0x180
    BYTE unk_184[0x1a0 - 0x184];
    ALevelInfo *Level;                                      // 0x1a0
    BYTE unk_1a4[0x1d8 - 0x1a4];
    FLOAT LODBias;                                          // 0x1d8
    BYTE unk_1dc[0x210 - 0x1dc];
    TArray<FProjectorRenderInfo *> Projectors;              // 0x210
    BYTE unk_21c[0x23c - 0x21c];
    FLOAT DrawScale;                                        // 0x23c
    BYTE unk_240[0x2e1 - 0x240];
    BYTE MaxLights;                                         // 0x2e1
    BYTE unk_2e2[0x2e8 - 0x2e2];
    DWORD unk_2e8_0 : 10;                                   // 0x2e8
    DWORD bSideFadeEffect : 1;
    DWORD unk_2e8_11 : 21;
    DWORD unk_2ec_0 : 16;                                   // 0x2ec
    DWORD bEMFIsOn : 1;
    DWORD unk_2ec_17 : 7;
    DWORD bUnlit : 1;
    DWORD unk_2ec_25 : 3;
    DWORD bUseLightingFromBase : 1;

    AActor *GetLightingActor();                             // 0x86200
};

class ALevelInfo : public AActor {
public:
    BYTE unk_2f0[0x3b0 - 0x2f0];
    FLOAT TimeSeconds;                                      // 0x3b0
};

class APawn : public AActor {
public:
    static UClass PrivateStaticClass;                       // 0x10cc1568

    BYTE unk_2f0[0x4a0 - 0x2f0];
    BYTE unk_4a0;
};

class APlayerController : public AActor {
public:
    BYTE unk_2f0[0x308 - 0x2f0];
    FLOAT FovAngle;                                         // 0x308
    BYTE unk_30c[0x4fc - 0x30c];
    INT RendMap;                                            // 0x4fc
};

class UViewport : public UObject {
public:
    UBOOL IsLit() { return Actor && Actor->RendMap == 5; }
    BYTE unk_28[0x30 - 0x28];
    APlayerController *Actor;                               // 0x30
};

class FRenderTarget {
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual INT GetWidth();                                 // +0x1c
};

class FSceneNode {
public:
    virtual void VirtualSlot0();
    virtual FSceneNode *AsSceneNode();                      // +0x04

    UViewport *Viewport;                                    // 0x04
    FRenderTarget *RenderTarget;                            // 0x08

    FPlane Project(const FVector &Point);                   // 0x112d60
};

class FLevelSceneNode : public FSceneNode {
public:
    UMaterial *GetProjectorMaterial(FProjectorRenderInfo *Info, UMaterial *BaseMaterial); // 0xc5360
};

struct FDynamicActor {
    AActor *Actor;                                          // 0x00
    INT Revision;                                           // 0x04
    FLOAT Determinant;                                      // 0x08
    BYTE unk_c[0xa8 - 0xc];
    FSphere BoundingSphere;                                 // 0xa8
    FColor AmbientColor;                                    // 0xb8
};

// A run of triangles with one material and, in a rigid model, one bone: 0x14 bytes.
struct FSkelMeshSection {
    _WORD MaterialIndex;
    _WORD MinStreamIndex;
    _WORD MinIndex;
    _WORD MaxIndex;
    _WORD unk_8;
    _WORD unk_a;
    _WORD BoneIndex;
    _WORD unk_e;
    _WORD unk_10;
    _WORD TotalFaces;
};

struct FMeshMaterial {
    DWORD PolyFlags;
    INT TextureIndex;
};

// One level of detail: 0x110 bytes.
class FStaticLODModel {
public:
    BYTE unk_0[0x18];
    INT NumVertices;                                        // 0x18
    TArray<FSkelMeshSection> SmoothSections;                // 0x1c
    TArray<FSkelMeshSection> RigidSections;                 // 0x28
    FIndexBuffer SmoothIndexBuffer;                         // 0x34
    FIndexBuffer RigidIndexBuffer;                          // 0x50
    FVertexStream RigidVertices;                            // 0x6c
    BYTE unk_70[0xf8 - 0x70];
    FLOAT DisplayFactor;                                    // 0xf8
    FLOAT Hysteresis;                                       // 0xfc
    BYTE unk_100[0x110 - 0x100];
};

class UMesh : public UObject {
public:
    BYTE unk_28[0xc8 - 0x28];
};

class USkeletalMesh : public UMesh {
public:
    TArray<FMeshMaterial> Materials;                        // 0xc8
    FLOAT LODStrength;                                      // 0xd4
    FLOAT LODDistanceScale;                                 // 0xd8
    BYTE unk_dc[0xe4 - 0xdc];
    FLOAT LODZDisplace;                                     // 0xe4
    BYTE unk_e8[0x1ac - 0xe8];
    TArray<FStaticLODModel> LODModels;                      // 0x1ac
    BYTE unk_1b8[0x2b8 - 0x1b8];
    TArray<FCoords> RefBasesInverse;                        // 0x2b8
};

// The counter that dates the frame a level of detail was chosen in.
extern SQWORD GFrameCounter;

class UMeshInstance : public UObject {
public:
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual AActor *GetActor();
    virtual void VirtualSlot31();
    virtual UMesh *GetMesh();                               // +0x80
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
    virtual UMaterial *GetMaterial(INT Index, AActor *Owner); // +0x104
    virtual void GetFrame(AActor *Owner, FLevelSceneNode *SceneNode, void *Vertices, INT Stride,
                          INT &VertexCount, INT Task);      // +0x108
    virtual FMatrix MeshToWorld();                          // +0x10c
    virtual void Render(FDynamicActor *DynamicActor, FLevelSceneNode *SceneNode,
                        TList<FDynamicLight *> *Lights,
                        TList<FProjectorRenderInfo *> *ProjectorList, FRenderInterface *RI);
};

class USkeletalMeshInstance;

// Hands the skinned vertices of an instance to the renderer.
class FSkinVertexStream : public FVertexStream {
public:
    INT unk_4;
    USkeletalMeshInstance *Instance;                        // 0x08
    BYTE unk_c[0x1c - 0xc];
    INT bDirty;                                             // 0x1c
};

#pragma pack(push, 4)
class USkeletalMeshInstance : public UMeshInstance {
public:
    virtual void Render(FDynamicActor *DynamicActor, FLevelSceneNode *SceneNode,
                        TList<FDynamicLight *> *Lights,
                        TList<FProjectorRenderInfo *> *ProjectorList, FRenderInterface *RI);

    BYTE unk_28[0x7c - 0x28];
    FSkinVertexStream SmoothVertexStream;                   // 0x7c
    BYTE unk_9c[0xb4 - 0x9c];
    TArray<FCoords> CachedCoords;                           // 0xb4
    FCoords MeshCoords;                                     // 0xc0
    INT CurrentLODLevel;                                    // 0xf0
    FLOAT CurrentLODQuality;                                // 0xf4
    SQWORD LastLODFrame;                                    // 0xf8
};
#pragma pack(pop)

typedef char AActor_size[sizeof(AActor) == 0x2f0 ? 1 : -1];
typedef char FStaticLODModel_size[sizeof(FStaticLODModel) == 0x110 ? 1 : -1];
typedef char USkeletalMesh_size[sizeof(USkeletalMesh) == 0x2c4 ? 1 : -1];
typedef char USkeletalMeshInstance_size[sizeof(USkeletalMeshInstance) == 0x100 ? 1 : -1];

#endif
