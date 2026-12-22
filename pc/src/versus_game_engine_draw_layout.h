// versus_game_engine_draw_layout.h -- what UGameEngine::Draw touches of the viewport and renderer
#ifndef VERSUS_GAME_ENGINE_DRAW_LAYOUT_H
#define VERSUS_GAME_ENGINE_DRAW_LAYOUT_H

typedef unsigned char BYTE;
typedef unsigned short _WORD;
typedef unsigned short TCHAR;
typedef int INT;
typedef unsigned long DWORD;
typedef DWORD UBOOL;
typedef float FLOAT;
typedef double DOUBLE;
typedef unsigned int BITFIELD;

class UClass;
class UFunction;
class UViewport;
class FRenderTarget;
class FRenderInterface;
class UMaterial;

extern DWORD GIsRunning;
DOUBLE appSeconds();
inline void *operator new(unsigned int, void *Mem) { return Mem; }

class FMalloc {
public:
    virtual void *Malloc(DWORD Count, const TCHAR *Tag);
    virtual void *Realloc(void *Original, DWORD Count, const TCHAR *Tag);
    virtual void Free(void *Original);
};
extern FMalloc *GMalloc;
inline void appFree(void *Memory) { GMalloc->Free(Memory); }

// Hardcoded names, by their index in the name table.
enum EName {
#define REGISTER_NAME(Symbol, Index, Flags, Text) NAME_##Symbol = Index,
#include "versus_hardcoded_names.inl"
#undef REGISTER_NAME
};

class FName {
public:
    INT Index;

    FName(EName N) : Index(N) {}
};

class FArray {
public:
    void *Data;
    INT   ArrayNum;
    INT   ArrayMax;

    INT Add(INT Count, INT ElementSize);
};

template<class T> class TArray : public FArray {
public:
    T &operator()(INT Index) { return ((T *)Data)[Index]; }
    INT Num() const { return ArrayNum; }
    INT AddItem(const T &Item)
    {
        INT Index = Add(1, sizeof(T));
        (*this)(Index) = Item;
        return Index;
    }
    void Empty()
    {
        ArrayNum = 0;
        if (Data) {
            appFree(Data);
            Data = 0;
            ArrayMax = 0;
        }
    }
};

struct FVector {
    FLOAT X, Y, Z;

    FVector() {}
    FVector(FLOAT InX, FLOAT InY, FLOAT InZ) : X(InX), Y(InY), Z(InZ) {}
    FVector operator-() const { return FVector(-X, -Y, -Z); }
};

struct FPlane : public FVector {
    FLOAT W;

    FPlane() {}
    FPlane(const FVector &V, FLOAT InW)
    {
        X = V.X;
        Y = V.Y;
        Z = V.Z;
        W = InW;
    }
    FPlane(FLOAT InX, FLOAT InY, FLOAT InZ, FLOAT InW);
};

struct FRotator {
    INT Pitch, Yaw, Roll;
};

struct FMatrix {
    FLOAT M[4][4];

    FMatrix() {}
    FMatrix(const FPlane &InX, const FPlane &InY, const FPlane &InZ, const FPlane &InW);
    void operator*=(const FMatrix &Other);
};

struct FTranslationMatrix : public FMatrix {
    FTranslationMatrix(const FVector &Delta);
};

struct FInverseRotationMatrix : public FMatrix {
    FInverseRotationMatrix(const FRotator &Rotation);
};

struct FColor {
    BYTE B, G, R, A;

    FColor(BYTE InR, BYTE InG, BYTE InB, BYTE InA = 255) : B(InB), G(InG), R(InR), A(InA) {}
};

class FMemStack {
public:
    BYTE                 *Top;
    BYTE                 *End;
    INT                   DefaultChunkSize;
    struct FTaggedMemory *TopChunk;

    static struct FTaggedMemory *UnusedChunks;

    void Exit();
    void Init(INT InDefaultChunkSize)
    {
        DefaultChunkSize = InDefaultChunkSize;
        TopChunk = 0;
        End = 0;
        Top = 0;
    }
};
extern FMemStack GSceneMem;

#define SLOT(n) virtual void VirtualSlot##n();

class UObject {
public:
    SLOT(0) SLOT(1) SLOT(2) SLOT(3)
    virtual void ProcessEvent(UFunction *Function, void *Parms, void *Result);
    SLOT(5) SLOT(6) SLOT(7) SLOT(8) SLOT(9) SLOT(10) SLOT(11) SLOT(12) SLOT(13) SLOT(14) SLOT(15)
    SLOT(16) SLOT(17) SLOT(18) SLOT(19) SLOT(20) SLOT(21)

    UFunction *FindFunctionChecked(FName Name, UBOOL Global);

    BYTE unk_4[0x28 - 0x4];
};

class FVertexStream {
public:
    virtual void VirtualSlot0();
};

struct FStaticMeshVertexStream : public FVertexStream {
    BYTE unk_4[0x8 - 0x4];
    INT  Num;                               // +0x08
    BYTE unk_c[0x1c - 0xc];
};

struct FStaticMeshUVStream : public FVertexStream {
    BYTE unk_4[0x20 - 0x4];
};

class FIndexBuffer {
public:
    virtual void VirtualSlot0();

    BYTE unk_4[0x1c - 0x4];
};

struct FStaticMeshMaterial {
    UMaterial *Material;
    BYTE       unk_4[0xc - 0x4];
};

class UStaticMesh : public UObject {
public:
    BYTE                        unk_28[0x5c - 0x28];
    FStaticMeshVertexStream     VertexStream;       // +0x5c
    FStaticMeshVertexStream     ColorStream;        // +0x78, role inferred
    FStaticMeshVertexStream     AlphaStream;        // +0x94, role inferred
    TArray<FStaticMeshUVStream> UVStreams;          // +0xb0
    BYTE                        unk_bc[0xc0 - 0xbc];
    FIndexBuffer                IndexBuffer;        // +0xc0
    TArray<FStaticMeshMaterial> Materials;          // +0xdc
    BYTE                        unk_e8[0x148 - 0xe8];
    INT                         unk_148;            // +0x148: chooses between the two streams
};

// The shading half of the renderer: it takes the streams and materials.
class FRenderTransformTarget {
public:
    SLOT(0) SLOT(1) SLOT(2) SLOT(3) SLOT(4) SLOT(5) SLOT(6)
    virtual void SetVertexStreams(FRenderInterface *RI, INT Shader, FVertexStream **Streams,
                                  INT NumStreams);
    virtual INT SetDynamicStream(FRenderInterface *RI, INT Index, FVertexStream *Stream);
    virtual void SetMaterial(FRenderInterface *RI, UMaterial *Material, INT Flags);
};

class FRenderInterface {
public:
    SLOT(0) SLOT(1) SLOT(2) SLOT(3)
    virtual void Clear(UBOOL UseColor, FColor Color, UBOOL UseDepth, FLOAT Depth, UBOOL UseStencil,
                       DWORD Stencil);
    SLOT(5) SLOT(6) SLOT(7) SLOT(8) SLOT(9) SLOT(10) SLOT(11) SLOT(12) SLOT(13) SLOT(14) SLOT(15)
    SLOT(16) SLOT(17) SLOT(18) SLOT(19) SLOT(20)
    virtual void VirtualSlot21(UBOOL unk_1);        // called before a loading pass with its number
    SLOT(22)
    virtual INT SetIndexBuffer(FIndexBuffer *IndexBuffer, INT BaseVertexIndex);

    void SetVertexStreams(INT Shader, FVertexStream **Streams, INT NumStreams)
    {
        TransformTarget->SetVertexStreams(this, Shader, Streams, NumStreams);
    }
    void SetMaterial(UMaterial *Material, INT Flags = 0)
    {
        TransformTarget->SetMaterial(this, Material, Flags);
    }

    BYTE                    unk_4[0x14 - 0x4];
    FRenderTransformTarget *TransformTarget;        // +0x14
};

class AActor;
class ULevel;
class UModel;

class FSceneNode {
public:
    virtual ~FSceneNode() {}
    SLOT(1)
    virtual void Render(FRenderInterface *RI, UBOOL Clear) = 0;

    FSceneNode(UViewport *InViewport, FRenderTarget *InTarget)
        : Viewport(InViewport), RenderTarget(InTarget), Parent(0), Recursion(0)
    {
    }

    UViewport     *Viewport;
    FRenderTarget *RenderTarget;
    FSceneNode    *Parent;
    INT            Recursion;
    BYTE           unk_14[0x194 - 0x14];
    FVector        ViewOrigin;              // +0x194
    BYTE           unk_1a0[0x1bc - 0x1a0];
};

class FLevelSceneNode : public FSceneNode {
public:
    FLevelSceneNode(UViewport *InViewport, FRenderTarget *InTarget);
    virtual void Render(FRenderInterface *RI, UBOOL Clear);

    ULevel *Level;                          // +0x1bc
    UModel *Model;
    AActor *ViewActor;
    INT     ViewZone;
    INT     InvisibleZone;
    DWORD   StencilRef;
    void   *RenderState;
};

class FCameraSceneNode : public FLevelSceneNode {
public:
    FCameraSceneNode(UViewport *InViewport, FRenderTarget *InRenderTarget, AActor *InViewActor,
                     AActor *CameraActor, FLOAT InFovAngle);
    virtual void Render(FRenderInterface *RI, UBOOL Clear);
    void __stdcall UpdateMatrices();

    FRotator ViewRotation;                  // +0x1d8
    FLOAT    FovAngle;                      // +0x1e4
};

class FPlayerSceneNode : public FCameraSceneNode {
public:
    FPlayerSceneNode(UViewport *InViewport, FRenderTarget *InRenderTarget, AActor *InViewActor,
                     AActor *CameraActor, FLOAT InFovAngle)
        : FCameraSceneNode(InViewport, InRenderTarget, InViewActor, CameraActor, InFovAngle)
    {
    }
    virtual void Render(FRenderInterface *RI, UBOOL Clear);
};

enum { LEVACT_Precaching = 4 };             // name inferred

class ULevel;
class ALevelInfo;

class AActor : public UObject {
public:
    virtual void GetViewpoint(FVector &Location, FRotator &Rotation);       // +0x58

    BYTE        unk_28[0x80 - 0x28];
    FVector     Location;                   // +0x80
    BYTE        unk_8c[0xe0 - 0x8c];
    FRotator    Rotation;                   // +0xe0
    BYTE        unk_ec[0x1a0 - 0xec];
    ALevelInfo *Level;                      // +0x1a0
    ULevel     *XLevel;                     // +0x1a4
    BYTE        unk_1a8[0x2f8 - 0x1a8];
};

class ALevelInfo : public AActor {
public:
    void eventFillPrecacheMaterialsArray()
    {
        ProcessEvent(FindFunctionChecked(NAME_FillPrecacheMaterialsArray, 0), 0, 0);
    }
    void eventFillPrecacheStaticMeshesArray()
    {
        ProcessEvent(FindFunctionChecked(NAME_FillPrecacheStaticMeshesArray, 0), 0, 0);
    }

    BYTE                  unk_2f8[0x4a0 - 0x2f8];
    BYTE                  LevelAction;              // +0x4a0
    BYTE                  unk_4a1[0x534 - 0x4a1];
    TArray<UMaterial *>   PrecacheMaterials;        // +0x534
    TArray<UStaticMesh *> PrecacheStaticMeshes;     // +0x540
};

// Values of APlayerController::RendMap that a goggle mode sets; names inferred.
enum { REN_Thermal = 0x24, REN_Emf = 0x26 };

class APlayerController : public AActor {
public:
    SLOT(23) SLOT(24) SLOT(25) SLOT(26) SLOT(27) SLOT(28) SLOT(29) SLOT(30) SLOT(31)
    SLOT(32) SLOT(33) SLOT(34) SLOT(35) SLOT(36) SLOT(37) SLOT(38) SLOT(39) SLOT(40) SLOT(41)
    SLOT(42) SLOT(43) SLOT(44) SLOT(45) SLOT(46) SLOT(47) SLOT(48) SLOT(49) SLOT(50) SLOT(51)
    SLOT(52) SLOT(53) SLOT(54) SLOT(55) SLOT(56) SLOT(57) SLOT(58) SLOT(59) SLOT(60) SLOT(61)
    SLOT(62) SLOT(63) SLOT(64) SLOT(65) SLOT(66) SLOT(67) SLOT(68) SLOT(69) SLOT(70) SLOT(71)
    SLOT(72) SLOT(73) SLOT(74) SLOT(75) SLOT(76) SLOT(77) SLOT(78) SLOT(79) SLOT(80) SLOT(81)
    SLOT(82)
    virtual void PlayerCalcView(AActor *&ViewActor, FVector &CameraLocation,
                                FRotator &CameraRotation, UBOOL unk_4);     // +0x14c

    BYTE     unk_2f8[0x308 - 0x2f8];
    FLOAT    FovAngle;                      // +0x308
    BYTE     unk_30c[0x3c4 - 0x30c];
    FMatrix  RenderWorldToCamera;           // +0x3c4
    FVector  FixedLocation;                 // +0x404
    BYTE     unk_410[0x498 - 0x410];
    FRotator FixedRotation;                 // +0x498
    BYTE     unk_4a4[0x4fc - 0x4a4];
    INT      RendMap;                       // +0x4fc
    BYTE     unk_500[0x5f0 - 0x500];
    BITFIELD unk_5f0_0 : 9;                 // +0x5f0
    BITFIELD bFixedCamera : 1;
};

class FCanvasUtil {
public:
    void Flush();

    void *unk_0;
};

class UCanvas : public UObject {
public:
    void Update();

    BYTE         unk_28[0x7c - 0x28];
    FCanvasUtil *pCanvasUtil;               // +0x7c
};

class UInteractionMaster : public UObject {
public:
    void MasterProcessPreRender(UCanvas *Canvas);
    void MasterProcessPostRender(UCanvas *Canvas);
};

class UClient : public UObject {
public:
    BYTE  unk_28[0x50 - 0x28];
    UBOOL bPrecache;                        // +0x50, name inferred: load everything at the next draw
};

class FRenderTarget {
public:
    BYTE unk_0[0x140 - 0xe4];
};

class UViewport : public UObject {
public:
    SLOT(22) SLOT(23) SLOT(24) SLOT(25) SLOT(26) SLOT(27) SLOT(28) SLOT(29) SLOT(30) SLOT(31)
    SLOT(32) SLOT(33)
    virtual UBOOL Lock(BYTE *HitData, INT *HitSize);    // +0x88
    virtual void Unlock();                              // +0x8c
    virtual void Present();                             // +0x90

    void UpdateScreenEffects();

    BYTE                unk_28[0x30 - 0x28];
    APlayerController  *Actor;              // +0x30
    BYTE                unk_34[0x54 - 0x34];
    UInteractionMaster *InteractionMaster;  // +0x54
    BYTE                unk_58[0x68 - 0x58];
    UCanvas            *Canvas;             // +0x68
    BYTE                unk_6c[0x70 - 0x6c];
    UClient            *Client;             // +0x70, type inferred
    BYTE                unk_74[0xa8 - 0x74];
    FLOAT               unk_a8;             // +0xa8
    FLOAT               AspectRatio;        // +0xac
    BYTE                unk_b0[0xe4 - 0xb0];
    FRenderTarget       RenderTarget;       // +0xe4
    FRenderInterface   *RI;                 // +0x140
    FSceneNode         *SceneNode;          // +0x144
    BYTE                unk_148[0x14c - 0x148];
    UBOOL               Precaching;         // +0x14c
    UBOOL               PendingPresent;     // +0x150
};

class UAudioSubsystem : public UObject {
public:
    SLOT(22) SLOT(23) SLOT(24)
    virtual void Update(FSceneNode *SceneNode);     // +0x64
};

class UEngine : public UObject {
public:
    BYTE             unk_28[0x34 - 0x28];
    UAudioSubsystem *Audio;                 // +0x34
    BYTE             unk_38[0x130 - 0x38];
};

class UGameEngine : public UEngine {
public:
    SLOT(22)
    virtual void Draw(UViewport *Viewport, UBOOL bPresent, BYTE *HitData, INT *HitSize);  // +0x5c
    SLOT(24) SLOT(25) SLOT(26) SLOT(27) SLOT(28) SLOT(29) SLOT(30) SLOT(31) SLOT(32) SLOT(33)
    SLOT(34) SLOT(35) SLOT(36) SLOT(37) SLOT(38) SLOT(39) SLOT(40) SLOT(41) SLOT(42) SLOT(43)
    SLOT(44) SLOT(45) SLOT(46) SLOT(47) SLOT(48) SLOT(49) SLOT(50) SLOT(51) SLOT(52) SLOT(53)

    ULevel *GLevel;                         // +0x130
};
#undef SLOT

enum { MAX_STATIC_MESH_STREAMS = 9 };

// Draws nothing with each mesh the level lists, so that the card has it, and adds the materials of
// the mesh to the level's list. Name invented.
// FAKEMATCH: the original is code the compiler put into UGameEngine::Draw twice without being told
// to, 0xEBB20.
__forceinline void PrecacheStaticMeshes(UViewport *Viewport)
{
    FVertexStream *Streams[MAX_STATIC_MESH_STREAMS];
    for (INT i = 0; i < Viewport->Actor->Level->PrecacheStaticMeshes.Num(); i++) {
        UStaticMesh *Mesh = Viewport->Actor->Level->PrecacheStaticMeshes(i);
        if (Mesh) {
            Streams[0] = &Mesh->VertexStream;
            for (INT s = 1; s < MAX_STATIC_MESH_STREAMS; s++)
                Streams[s] = 0;
            INT NumStreams = 1;
            if (Mesh->VertexStream.Num) {
                if (Mesh->unk_148) {
                    if (Mesh->ColorStream.Num)
                        Streams[NumStreams++] = &Mesh->ColorStream;
                } else if (Mesh->AlphaStream.Num)
                    Streams[NumStreams++] = &Mesh->AlphaStream;
                for (INT j = 0; j < Mesh->UVStreams.Num(); j++)
                    Streams[NumStreams++] = &Mesh->UVStreams(j);
                Viewport->RI->SetVertexStreams(0, Streams, NumStreams);
                Viewport->RI->SetIndexBuffer(&Mesh->IndexBuffer, 0);
                for (INT k = 0; k < Mesh->Materials.Num(); k++)
                    Viewport->Actor->Level->PrecacheMaterials.AddItem(Mesh->Materials(k).Material);
            }
        }
    }
    Viewport->Actor->Level->PrecacheStaticMeshes.Empty();
}

// Hands the card every material the level lists. Name invented.
// FAKEMATCH: the original is code the compiler put into UGameEngine::Draw twice without being told
// to, 0xEBB20.
__forceinline void PrecacheMaterials(UViewport *Viewport)
{
    for (INT i = 0; i < Viewport->Actor->Level->PrecacheMaterials.Num(); i++)
        Viewport->RI->SetMaterial(Viewport->Actor->Level->PrecacheMaterials(i));
    Viewport->Actor->Level->PrecacheMaterials.Empty();
}

#endif
