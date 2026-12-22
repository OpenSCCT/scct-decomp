// versus_level_scene_node.h -- the level's scene node with the fog, canvas and memory it draws with
//
// Members of script classes carry the names of the retail script packages. The other names follow
// their role or the recorded sources of the same class; bytes nothing here touches are named by
// offset.
#ifndef VERSUS_LEVEL_SCENE_NODE_H
#define VERSUS_LEVEL_SCENE_NODE_H

typedef unsigned char BYTE;
typedef int INT;
typedef unsigned long DWORD;
typedef DWORD UBOOL;
typedef DWORD BITFIELD;
typedef float FLOAT;
typedef unsigned __int64 QWORD;

class FArray {
public:
    void *Data;
    INT ArrayNum;
    INT ArrayMax;

    INT Num() const { return ArrayNum; }
    INT Add(INT Count, INT ElementSize);
};

template <class T> class TArray : public FArray {
public:
    T &operator()(INT i) { return ((T *)Data)[i]; }
    INT AddItem(const T &Item)
    {
        INT Index = Add(1, sizeof(T));
        (*this)(Index) = Item;
        return Index;
    }
};

class FMemStack {
public:
    struct FTaggedMemory {
        FTaggedMemory *Next;
        INT DataSize;
        BYTE Data[1];
    };

    BYTE *Top;
    BYTE *End;
    INT DefaultChunkSize;
    FTaggedMemory *TopChunk;

    void FreeChunks(FTaggedMemory *NewTopChunk);
};
extern FMemStack GSceneMem;

// Remembers where a memory stack stood and takes it back there.
class FMemMark {
public:
    FMemMark(FMemStack &InMem) : Mem(&InMem), Top(InMem.Top), SavedChunk(InMem.TopChunk) {}
    void Pop()
    {
        if (SavedChunk != Mem->TopChunk)
            Mem->FreeChunks(SavedChunk);
        Mem->Top = Top;
    }

private:
    FMemStack *Mem;
    BYTE *Top;
    FMemStack::FTaggedMemory *SavedChunk;
};

class FVector {
public:
    FLOAT X, Y, Z;

    FVector() {}
    FVector(FLOAT InX, FLOAT InY, FLOAT InZ) : X(InX), Y(InY), Z(InZ) {}
    FVector operator-(const FVector &V) const;
    FLOAT GetAbsMax() const;
};

struct FMatrix {
    FLOAT M[4][4];
};

struct FColor {
    BYTE B, G, R, A;

    FColor() {}
    FColor(BYTE InR, BYTE InG, BYTE InB, BYTE InA = 255) : B(InB), G(InG), R(InR), A(InA) {}
};

// Blends two bytes, 0xfbf20.
INT LerpByte(const BYTE &A, const BYTE &B, FLOAT Alpha);

enum EName { NAME_None = 0 };

class FName {
public:
    INT Index;

    FName(EName Name) : Index(Name) {}
};

class UClass;
class FOutputDevice;
extern FOutputDevice *GError;

class UObject {
public:
    static UObject *StaticAllocateObject(UClass *Class, UObject *Outer, FName Name, DWORD Flags,
                                         UObject *Template, FOutputDevice *Error, UObject *Place,
                                         UObject *SubobjectRoot);

    BYTE unk_00[0x2c];
};
extern UObject *GObjTransientPkg;

class UClass : public UObject {
public:
    BYTE unk_2c[0x104 - 0x2c];
    void (*ClassConstructor)(void *);
};

inline UObject *ConstructObject(UClass *Type, UObject *Outer, FName Name = NAME_None,
                                DWORD Flags = 0, UObject *Template = 0,
                                FOutputDevice *Error = GError, UObject *SubobjectRoot = 0)
{
    UObject *Object = UObject::StaticAllocateObject(Type, Outer, Name, Flags, Template, Error, 0,
                                                    SubobjectRoot);
    if (Object)
        Type->ClassConstructor(Object);
    return Object;
}

// Objects a function keeps in a static pointer; the pointers are cleared with the level.
class UGlobalTempObjects {
public:
    BYTE unk_00[0x28];
    TArray<UObject **> GlobalObjectPtrs;

    void AddReference(UObject **Ref) { GlobalObjectPtrs.AddItem(Ref); }
};
extern UGlobalTempObjects *GGlobalTempObjects;

class FTexture {
public:
    virtual QWORD GetCacheId();
};

// A one-texel texture of a solid colour, constructor at 0x1129b0.
#pragma pack(push, 4)
class FSolidColorTexture : public FTexture {
public:
    FColor Color;
    INT Revision;
    QWORD CacheId;

    FSolidColorTexture(FColor InColor);
};
#pragma pack(pop)

class UMaterial : public UObject {
public:
    BYTE unk_2c[0x4c - 0x2c];
};

class UProxyBitmapMaterial : public UMaterial {
public:
    static UClass PrivateStaticClass;

    void SetTextureInterface(FTexture *Texture); // 0xe4780
};

enum { FB_Invisible = 7 };

class UFinalBlend : public UMaterial {
public:
    static UClass PrivateStaticClass;

    UMaterial *Material;      // 0x4c
    BYTE FrameBufferBlending; // 0x50
    BITFIELD ZWrite : 1;      // 0x54
    BITFIELD ZTest : 1;
    BITFIELD AlphaTest : 1;
    BITFIELD TwoSided : 1;
};

class FRenderInterface {
public:
    virtual void PushState();                                      // 0x00
    virtual void PopState();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();                                   // 0x10
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual void VirtualSlot7();
    virtual void VirtualSlot8();                                   // 0x20
    virtual void SetDistanceFog(UBOOL Enable, FLOAT FogStart, FLOAT FogEnd, FColor Color);
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();                                  // 0x30
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();                                  // 0x40
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void SetStencilOp(INT Test, DWORD Reference, DWORD Mask, INT FailOp, INT ZFailOp,
                              INT PassOp, DWORD WriteMask);        // 0x50
};

class FRenderTarget {
public:
    virtual void VirtualSlot0();
};

class FVertexStream {
public:
    virtual QWORD GetCacheId();
};

struct FCanvasVertex {
    FLOAT X, Y, Z;
    DWORD Color;
    FLOAT U, V;
};

// A batch of tiles in canvas coordinates.
class FCanvasUtil : public FVertexStream {
public:
    INT PrimitiveType;
    UMaterial *Material;
    INT NumPrimitives;
    FRenderInterface *RI;
    FMatrix CanvasToScreen;
    FMatrix ScreenToClip;
    TArray<FCanvasVertex> Vertices;
    QWORD CacheId;

    FCanvasUtil(FRenderTarget *RenderTarget, FRenderInterface *InRI);
    ~FCanvasUtil();
    void Flush();
    void DrawTile(FLOAT X1, FLOAT Y1, FLOAT X2, FLOAT Y2, FLOAT U1, FLOAT V1, FLOAT U2, FLOAT V2,
                  FLOAT Z, UMaterial *InMaterial, FColor Color);
};

class AActor {
public:
    BYTE unk_00[0x2f8];
};

class AZoneInfo : public AActor {
public:
    BYTE unk_2f8[0x310 - 0x2f8];
    BITFIELD bDistanceFog : 1;     // 0x310
    BITFIELD bClearToFogColor : 1;
    BYTE unk_314[0x31c - 0x314];
    FColor DistanceFogColor;       // 0x31c
    FLOAT DistanceFogStart;
    FLOAT DistanceFogEnd;
    FLOAT DistanceFogBlendTime;    // 0x328
};

// The vision modes: heat and electromagnetic fields. What mode 0x23 shows is not established.
enum { REN_23 = 0x23, REN_Heat = 0x24, REN_EMF = 0x26 };

class APlayerController : public AActor {
public:
    BYTE unk_2f8[0x428 - 0x2f8];
    FColor LastDistanceFogColor;   // 0x428
    FLOAT LastDistanceFogStart;
    FLOAT LastDistanceFogEnd;
    FLOAT CurrentDistanceFogEnd;
    FLOAT TimeSinceLastFogChange;  // 0x438
    INT LastZone;
    FVector LastViewOrigin;        // 0x440
    BYTE unk_44c[0x4fc - 0x44c];
    INT RendMap;                   // 0x4fc
};

struct FZoneProperties {
    AZoneInfo *ZoneActor;
    BYTE unk_04[0x10 - 0x04];
};

class UModel {
public:
    BYTE unk_00[0x114];
    TArray<FZoneProperties> Zones; // 0x114
};

class ULevel {
public:
    BYTE unk_00[0x2c];
    TArray<AActor *> Actors;       // 0x2c
    BYTE unk_38[0x13c - 0x38];
    UModel *Model;                 // 0x13c

    AZoneInfo *GetZoneActor(INT iZone); // 0x92850
};

class URenderDevice {
public:
    BYTE unk_00[0x5c];
    UBOOL unk_5c;
};

class UViewport {
public:
    BYTE unk_00[0x30];
    APlayerController *Actor;      // 0x30
    BYTE unk_34[0x70 - 0x34];
    URenderDevice *RenDev;         // 0x70
    BYTE unk_74[0xa0 - 0x74];
    INT SizeX, SizeY;              // 0xa0
    BYTE unk_a8[0xe4 - 0xa8];
    FRenderTarget RenderTarget;    // 0xe4
};

// The statistics graph over the viewport, drawn by 0x135050.
class FStatGraph {
public:
    UBOOL bHideGraph;

    void Render(UViewport *Viewport, FRenderInterface *RI);
};
extern FStatGraph *GStatGraph;

class FSceneNode {
public:
    virtual ~FSceneNode();
    virtual FSceneNode *AsSceneNode();
    virtual void Render(FRenderInterface *RI, UBOOL Nested) = 0;

    UViewport *Viewport;
    FRenderTarget *RenderTarget;
    FSceneNode *Parent;
    INT Recursion;
    FMatrix WorldToCamera;         // 0x14
    FMatrix CameraToWorld;
    FMatrix CameraToScreen;
    FMatrix ScreenToCamera;
    FMatrix WorldToScreen;
    FMatrix ScreenToWorld;
    FVector ViewOrigin;            // 0x194
    FVector CameraX;
    FVector CameraY;
    FLOAT Determinant;             // 0x1b8
};

class FLevelSceneNode : public FSceneNode {
public:
    virtual void Render(FRenderInterface *RI, UBOOL Nested);

    ULevel *Level;                 // 0x1bc
    UModel *Model;
    AActor *ViewActor;
    INT ViewZone;                  // 0x1c8
    INT InvisibleZone;
    DWORD StencilRef;              // 0x1d0
};

// Draws the level through one scene node, 0x13d3b0.
void RenderLevelScene(FLevelSceneNode *SceneNode, FRenderInterface *RI);

#endif // VERSUS_LEVEL_SCENE_NODE_H
