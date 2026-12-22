// versus_shadow_bitmap_render.h -- what UShadowBitmapMaterial::Get draws a shadow with
//
// Script members carry their names from the packages. The names of the shadow render interface and
// of its state, and those of the render interface's slots, are invented from their roles.
#ifndef VERSUS_SHADOW_BITMAP_RENDER_H
#define VERSUS_SHADOW_BITMAP_RENDER_H

typedef unsigned char BYTE;
typedef unsigned short TCHAR;
typedef int INT;
typedef unsigned long DWORD;
typedef DWORD UBOOL;
typedef float FLOAT;
typedef double DOUBLE;
typedef unsigned __int64 QWORD;
typedef unsigned int BITFIELD;

#include "versus_texture_format.h"

extern "C" double __cdecl tan(double);
extern "C" double __cdecl pow(double, double);
#pragma intrinsic(tan, pow)

#define PI 3.1415926535897932f
#define TEXT(s) L##s

inline FLOAT appTan(FLOAT Value) { return (FLOAT)tan(Value); }
inline INT appTrunc(FLOAT Value) { return (INT)Value; }

DOUBLE Clamp(DOUBLE X, DOUBLE Min, DOUBLE Max);             // 0xe4750, name inferred

inline INT Clamp(INT X, INT Min, INT Max) { return X < Min ? Min : X < Max ? X : Max; }

class FMalloc {
public:
    virtual void *Malloc(DWORD Count, const TCHAR *Tag);
    virtual void *Realloc(void *Original, DWORD Count, const TCHAR *Tag);
    virtual void Free(void *Original);
};
extern FMalloc *GMalloc;

struct FRotator {
    INT Pitch, Yaw, Roll;
};

struct FVector {
    FLOAT X, Y, Z;

    FVector() {}
    FVector(FLOAT InX, FLOAT InY, FLOAT InZ) : X(InX), Y(InY), Z(InZ) {}
    FVector(const FVector &V) : X(V.X), Y(V.Y), Z(V.Z) {}

    FVector operator+(const FVector &V) const { return FVector(X + V.X, Y + V.Y, Z + V.Z); }
    FVector operator-(const FVector &V) const { return FVector(X - V.X, Y - V.Y, Z - V.Z); }
    FVector operator-() const { return FVector(-X, -Y, -Z); }
    FVector operator*(FLOAT Scale) const { return FVector(X * Scale, Y * Scale, Z * Scale); }

    FLOAT Size() const;                                     // 0x40750
    FRotator Rotation();                                    // 0x500c0
};
__declspec(dllimport) extern const FVector GMath_Zero;

struct FPlane : public FVector {
    FLOAT W;

    FPlane(const FVector &V, FLOAT InW) : FVector(V), W(InW) {}
};

struct FSphere : public FPlane {
    FSphere(const FVector &V, FLOAT InW) : FPlane(V, InW) {}
};

struct FCoords {
    FVector Origin, XAxis, YAxis, ZAxis;
};

struct FMatrix {
    FLOAT M[4][4];
};

struct FColor {
    BYTE B, G, R, A;

    FColor() {}
    FColor(BYTE InR, BYTE InG, BYTE InB, BYTE InA = 255) : B(InB), G(InG), R(InR), A(InA) {}
};

extern QWORD GCacheCounter;
enum ECacheIDBase { CID_RenderTexture = 0xe0, CID_RenderVertices = 0xe1 };
inline QWORD MakeCacheID(ECacheIDBase Base) { return GCacheCounter++ * 256 + Base; }

class FArray {
public:
    void *Data;
    INT ArrayNum;
    INT ArrayMax;

    INT Add(INT Count, INT ElementSize);
    void Remove(INT Index, INT Count, INT ElementSize);
    ~FArray()
    {
        if (Data)
            GMalloc->Free(Data);
        Data = 0;
        ArrayNum = ArrayMax = 0;
    }
};

template <class T> class TArray : public FArray {
public:
    T &operator()(INT Index) { return ((T *)Data)[Index]; }
    INT AddItem(const T &Item)
    {
        INT Index = Add(1, sizeof(T));
        (*this)(Index) = Item;
        return Index;
    }
    TArray()
    {
        Data = 0;
        ArrayNum = ArrayMax = 0;
    }
    ~TArray() { Remove(0, ArrayNum, sizeof(T)); }
    void Empty(INT Slack)
    {
        ArrayNum = 0;
        if (ArrayMax != Slack) {
            ArrayMax = Slack;
            if (!Data)
                Data = GMalloc->Malloc(ArrayMax * sizeof(T), TEXT("FArray::Empty"));
            else
                Data = GMalloc->Realloc(Data, ArrayMax * sizeof(T), TEXT("FArray"));
        }
    }
};

enum EName { NAME_None = 0 };

class FName {
public:
    INT Index;

    FName(EName N) : Index(N) {}
};

class FOutputDevice;
extern FOutputDevice *GError;

class UClass;
class UObject;
extern UObject *GObjTransientPkg;

#define SLOT(n) virtual void VirtualSlot##n();

class UObject {
public:
    SLOT(0) SLOT(1) SLOT(2) SLOT(3) SLOT(4) SLOT(5) SLOT(6) SLOT(7) SLOT(8) SLOT(9) SLOT(10)
    SLOT(11) SLOT(12) SLOT(13) SLOT(14) SLOT(15) SLOT(16) SLOT(17) SLOT(18) SLOT(19) SLOT(20)
    SLOT(21)

    BYTE unk_4[0x24 - 0x4];
    UClass *Class;                                          // 0x24

    UClass *GetClass() const { return Class; }
    static UObject *StaticAllocateObject(UClass *Class, UObject *InOuter, FName Name,
                                         DWORD SetFlags, UObject *Template, FOutputDevice *Error,
                                         UObject *Ptr, UObject *SubobjectRoot);
};

class UClass : public UObject {
public:
    UClass *SuperField;                                     // 0x28
    BYTE unk_2c[0x104 - 0x2c];
    void (*ClassConstructor)(void *);                       // 0x104
};

__forceinline UObject *StaticConstructObject(UClass *Class, UObject *InOuter, FName Name,
                                      DWORD SetFlags = 0, UObject *Template = 0,
                                      FOutputDevice *Error = GError, UObject *SubobjectRoot = 0)
{
    UObject *Result = UObject::StaticAllocateObject(Class, InOuter, Name, SetFlags, Template,
                                                    Error, 0, SubobjectRoot);
    if (Result)
        (*Class->ClassConstructor)(Result);
    return Result;
}

template <class T> T *Cast(UObject *Object)                 // 0xb0600 for skeletal instances
{
    if (Object) {
        for (UClass *Type = Object->GetClass(); Type; Type = Type->SuperField)
            if (Type == &T::PrivateStaticClass)
                return (T *)Object;
    }
    return 0;
}

template <class T>
__forceinline T *ConstructObject(UClass *Class, UObject *Outer, FName Name = NAME_None)
{
    return (T *)StaticConstructObject(Class, Outer, Name);
}

class UGlobalTempObjects : public UObject {
public:
    TArray<UObject **> GlobalObjectPtrs;                    // 0x28

    void AddReference(UObject **Reference);                 // 0x81a50
};
extern UGlobalTempObjects *GGlobalTempObjects;

class UViewport;
class AActor;
class UMaterial;
class FRenderInterface;
class FVertexStream;
class FIndexBuffer;

class FRenderResource {
public:
    virtual QWORD GetCacheId() = 0;
    virtual INT GetRevision() = 0;
};

class FBaseTexture : public FRenderResource {
public:
    SLOT(2) SLOT(3) SLOT(4) SLOT(5) SLOT(6)
    virtual INT GetWidth();                                 // 0x1c
    virtual INT GetHeight();
    virtual INT GetFirstMip();
    virtual INT GetNumMips();
    virtual ETextureFormat GetFormat();                     // 0x2c
    virtual ETexClampMode GetUClamp();
    virtual ETexClampMode GetVClamp();
};

class FRenderTarget : public FBaseTexture {
};

// A texture that a scene can be drawn into: 0x1c bytes.
#pragma pack(push, 4)
class FAuxRenderTarget : public FRenderTarget {
public:
    FAuxRenderTarget(INT InWidth, INT InHeight, ETextureFormat InFormat);   // 0x112a40

    virtual QWORD GetCacheId();
    virtual INT GetRevision();

    QWORD CacheId;                                          // 0x04
    INT Revision;                                           // 0x0c
    INT Width;                                              // 0x10
    INT Height;                                             // 0x14
    ETextureFormat Format;                                  // 0x18
};
#pragma pack(pop)

class UMaterial : public UObject {
public:
    SLOT(22) SLOT(23) SLOT(24) SLOT(25)
    BYTE unk_28[0x4c - 0x28];
};

class UBitmapMaterial : public UMaterial {
public:
    virtual UBitmapMaterial *Get(DOUBLE Time, UViewport *Viewport);

    INT USize, VSize;                                       // 0x4c
    INT UClamp, VClamp;
    BYTE Format, UClampMode, VClampMode;                    // 0x5c
    BYTE UBits, VBits;
};

class UProxyBitmapMaterial : public UBitmapMaterial {
public:
    FBaseTexture *TextureInterface;                         // 0x64

    void SetTextureInterface(FBaseTexture *InTextureInterface);     // 0xe4780
    static UClass PrivateStaticClass;
};

class UConstantColor : public UMaterial {
public:
    FColor Color;                                           // 0x4c

    static UClass PrivateStaticClass;
};

class UShader : public UMaterial {
public:
    UMaterial *Diffuse;                                     // 0x4c
    UMaterial *Opacity;                                     // 0x50

    static UClass PrivateStaticClass;
};

enum EFrameBufferBlending { FB_Brighten = 6 };

class UFinalBlend : public UMaterial {
public:
    UMaterial *Material;                                    // 0x4c
    BYTE FrameBufferBlending;                               // 0x50
    BITFIELD ZWrite : 1;                                    // 0x54
    BITFIELD ZTest : 1;
    BITFIELD AlphaTest : 1;
    BITFIELD TwoSided : 1;
    BYTE AlphaRef;                                          // 0x58

    static UClass PrivateStaticClass;
};

// The state a render interface draws with.
class FRenderState {
public:
    SLOT(0) SLOT(1) SLOT(2) SLOT(3) SLOT(4)
    virtual void EnableLighting(FRenderInterface *RI, UBOOL Dynamic, UBOOL Static, UBOOL Modulate,
                                UBOOL LightingOnly, FSphere LightSphere);
    virtual void SetTransform(FRenderInterface *RI, INT Type, const FMatrix &Matrix);
    virtual void SetVertexStreams(FRenderInterface *RI, INT Shader, FVertexStream **Streams,
                                  INT NumStreams);
    virtual INT SetDynamicStream(FRenderInterface *RI, INT Index, FVertexStream *Stream);
    virtual void SetMaterial(FRenderInterface *RI, UMaterial *Material, INT Flags);
};

class FRenderInterface {
public:
    virtual void PushState();                               // 0x00
    virtual void PopState();
    virtual UBOOL SetRenderTarget(FRenderTarget *RenderTarget);
    virtual void SetViewport(INT X, INT Y, INT Width, INT Height);
    virtual void Clear(UBOOL UseColor, FColor Color, UBOOL UseDepth, FLOAT Depth,
                       UBOOL UseStencil, DWORD Stencil);    // 0x10
    virtual void PushHit(const BYTE *Data, INT Count);
    virtual void PopHit(INT Count, UBOOL Force);
    virtual void SetCullMode(INT Mode);                     // 0x1c
    SLOT(8)
    virtual void EnableFog(UBOOL bEnable, INT Start, INT End, FColor Color);    // 0x24
    SLOT(10) SLOT(11) SLOT(12) SLOT(13) SLOT(14) SLOT(15) SLOT(16) SLOT(17) SLOT(18) SLOT(19)
    SLOT(20)
    virtual void VirtualSlot21(UBOOL unk_1);
    virtual void SetZBias(INT ZBias);
    virtual INT SetIndexBuffer(FIndexBuffer *IndexBuffer, INT BaseVertexIndex); // 0x5c
    virtual INT SetDynamicIndexBuffer(FIndexBuffer *IndexBuffer, INT BaseVertexIndex);
    virtual void DrawPrimitive(INT Type, INT FirstIndex, INT NumPrimitives, INT MinIndex,
                               INT MaxIndex);               // 0x64
    SLOT(26)
    virtual void SetFillMode(INT Mode);                     // 0x6c

    INT Fading;                                             // 0x04
    INT Flashing;                                           // 0x08
    BYTE unk_c[4];
    INT FillMode;                                           // 0x10
    FRenderState *State;                                    // 0x14
    BYTE unk_18[4];
    INT unk_1c;                                             // 0x1c
    BYTE unk_20[8];

    FRenderInterface() : Fading(0), Flashing(0), unk_1c(0) {}

    void EnableLighting(UBOOL Dynamic, UBOOL Static, UBOOL Unused, UBOOL Modulate,
                        UBOOL LightingOnly, FSphere LightSphere);       // 0x68e00
    void SetTransform(INT Type, const FMatrix &Matrix) { State->SetTransform(this, Type, Matrix); }
    void SetVertexStreams(INT Shader, FVertexStream **Streams, INT NumStreams)
    {
        State->SetVertexStreams(this, Shader, Streams, NumStreams);
    }
    INT SetDynamicStream(INT Index, FVertexStream *Stream)
    {
        return State->SetDynamicStream(this, Index, Stream);
    }
    void SetMaterial(UMaterial *Material, INT Flags = 0)
    {
        State->SetMaterial(this, Material, Flags);
    }
};

class FShadowRenderState : public FRenderState {
public:
    BYTE Darkness;                                          // 0x04

    virtual void SetTransform(FRenderInterface *RI, INT Type, const FMatrix &Matrix);
    virtual void SetVertexStreams(FRenderInterface *RI, INT Shader, FVertexStream **Streams,
                                  INT NumStreams);
    virtual INT SetDynamicStream(FRenderInterface *RI, INT Index, FVertexStream *Stream);
    virtual void SetMaterial(FRenderInterface *RI, UMaterial *Material, INT Flags);
};

// The render interface a shadow's scene is drawn through.
class FShadowRenderInterface : public FRenderInterface {
public:
    FShadowRenderState ShadowState;                         // 0x28
    FRenderInterface *RI;                                   // 0x30

    FShadowRenderInterface(FRenderInterface *InRI, BYTE InDarkness);    // 0xe3950
    ~FShadowRenderInterface() { RI->PopState(); }

    virtual void PushState();
    virtual void PopState();
    virtual UBOOL SetRenderTarget(FRenderTarget *RenderTarget);
    virtual void SetViewport(INT X, INT Y, INT Width, INT Height);
    virtual void Clear(UBOOL UseColor, FColor Color, UBOOL UseDepth, FLOAT Depth,
                       UBOOL UseStencil, DWORD Stencil);
    virtual void PushHit(const BYTE *Data, INT Count);
    virtual void PopHit(INT Count, UBOOL Force);
    SLOT(20)
    virtual void VirtualSlot21(UBOOL unk_1);
    virtual void SetZBias(INT ZBias);
    virtual INT SetIndexBuffer(FIndexBuffer *IndexBuffer, INT BaseVertexIndex);
    virtual INT SetDynamicIndexBuffer(FIndexBuffer *IndexBuffer, INT BaseVertexIndex);
    virtual void DrawPrimitive(INT Type, INT FirstIndex, INT NumPrimitives, INT MinIndex,
                               INT MaxIndex);
};

class ULevel;
class UModel;

class FSceneNode {
public:
    UViewport *Viewport;                                    // 0x04
    BYTE unk_8[0x1bc - 0x8];

    virtual ~FSceneNode() {}
    SLOT(1)
    virtual void Render(FRenderInterface *RI, UBOOL Clear) = 0;
};

class FLevelSceneNode : public FSceneNode {
public:
    BYTE unk_1bc[0x1d8 - 0x1bc];
};

class FCameraSceneNode : public FLevelSceneNode {
public:
    FRotator ViewRotation;                                  // 0x1d8
    FLOAT FovAngle;                                         // 0x1e4
};

class FActorSceneNode : public FCameraSceneNode {
public:
    AActor *Actor;                                          // 0x1e8

    FActorSceneNode(UViewport *InViewport, FRenderTarget *InRenderTarget, AActor *InActor,
                    AActor *InCameraActor, FVector InCameraLocation, FRotator InCameraRotation,
                    FLOAT InCameraFOV);                     // 0xe3c80
    virtual void Render(FRenderInterface *RI, UBOOL Clear); // 0xe3cb0
};

class FVertexStream {
public:
    virtual QWORD GetCacheId();
};

struct FCanvasVertex {
    FVector Point;
    FColor Color;
    FLOAT U, V;
};

#pragma pack(push, 4)
class FCanvasUtil : public FVertexStream {
public:
    INT PrimitiveType;                                      // 0x04
    UMaterial *Material;
    INT NumPrimitives;
    FRenderInterface *RI;
    FMatrix ScreenToCanvas;                                 // 0x14
    FMatrix CanvasToScreen;                                 // 0x54
    TArray<FCanvasVertex> Vertices;                         // 0x94
    QWORD CacheId;                                          // 0xa0

    FCanvasUtil(FRenderTarget *RenderTarget, FRenderInterface *InRI);   // 0x111ad0
    ~FCanvasUtil() { Flush(); }
    void Flush();                                           // 0x111c60
    void SetTransforms(FRenderInterface *InRI, FLOAT SizeX, FLOAT SizeY) throw();   // 0x103f00
    void DrawTile(FLOAT X1, FLOAT Y1, FLOAT X2, FLOAT Y2, FLOAT U1, FLOAT V1, FLOAT U2, FLOAT V2,
                  FLOAT Z, UMaterial *InMaterial, FColor Color);        // 0x111f50
};
#pragma pack(pop)

class UMeshInstance : public UObject {
};

class USkeletalMeshInstance : public UMeshInstance {
public:
    static UClass PrivateStaticClass;
    FCoords GetBoneCoords(DWORD BoneIndex, UBOOL bForce = 0);           // 0xb7b50
};

class UMesh : public UObject {
public:
    UMeshInstance *MeshGetInstance(const AActor *Owner);    // 0xdf4e0
};

class UEngine : public UObject {
public:
    BYTE unk_28[0x64 - 0x28];
    INT unk_64;                                             // 0x64
};

class ULevel : public UObject {
public:
    BYTE unk_28[0xf0 - 0x28];
    UEngine *Engine;                                        // 0xf0
};

enum { DT_Mesh = 2 };

class AActor : public UObject {
public:
    SLOT(22) SLOT(23) SLOT(24) SLOT(25) SLOT(26) SLOT(27) SLOT(28) SLOT(29) SLOT(30) SLOT(31)
    SLOT(32) SLOT(33) SLOT(34) SLOT(35) SLOT(36) SLOT(37) SLOT(38) SLOT(39) SLOT(40) SLOT(41)
    SLOT(42) SLOT(43) SLOT(44) SLOT(45) SLOT(46) SLOT(47) SLOT(48) SLOT(49) SLOT(50) SLOT(51)
    SLOT(52) SLOT(53) SLOT(54) SLOT(55) SLOT(56) SLOT(57) SLOT(58) SLOT(59) SLOT(60) SLOT(61)
    SLOT(62) SLOT(63) SLOT(64) SLOT(65) SLOT(66) SLOT(67) SLOT(68) SLOT(69) SLOT(70) SLOT(71)
    SLOT(72) SLOT(73) SLOT(74) SLOT(75) SLOT(76) SLOT(77)

    BYTE unk_28[0x80 - 0x28];
    FVector Location;                                       // 0x80
    BYTE unk_8c[0xe0 - 0x8c];
    FRotator Rotation;                                      // 0xe0
    BYTE unk_ec[0x1a4 - 0xec];
    ULevel *XLevel;                                         // 0x1a4
    BYTE unk_1a8[0x1bc - 0x1a8];
    UMesh *Mesh;                                            // 0x1bc
    INT unk_1c0;                                            // 0x1c0
    BYTE unk_1c4[0x2d9 - 0x1c4];
    BYTE DrawType;                                          // 0x2d9
    BYTE unk_2da[0x2f8 - 0x2da];

    ULevel *GetLevel() const { return XLevel; }
};

class APlayerController : public AActor {
public:
    SLOT(78) SLOT(79) SLOT(80) SLOT(81) SLOT(82)
    virtual void PlayerCalcView(AActor *&ViewActor, FVector &CameraLocation,
                                FRotator &CameraRotation, UBOOL unk_4);         // 0x14c

    BYTE unk_2f8[0x308 - 0x2f8];
    FLOAT FovAngle;                                         // 0x308
    BYTE unk_30c[0x4f0 - 0x30c];
    INT ShowFlags;                                          // 0x4f0
};

class UViewport : public UObject {
public:
    BYTE unk_28[0x30 - 0x28];
    APlayerController *Actor;                               // 0x30
    BYTE unk_34[0xa0 - 0x34];
    INT SizeX, SizeY;                                       // 0xa0
    FLOAT unk_a8;
    FLOAT AspectRatio;                                      // 0xac
    BYTE unk_b0[0x114 - 0xb0];
    UBOOL bLetterBox;                                       // 0x114
    BYTE unk_118[0x140 - 0x118];
    FRenderInterface *RI;                                   // 0x140
};

class UShadowBitmapMaterial : public UBitmapMaterial {
public:
    virtual UBitmapMaterial *Get(DOUBLE Time, UViewport *Viewport);

    FAuxRenderTarget *TextureInterfaces[2];                 // 0x64
    AActor *ShadowActor;                                    // 0x6c
    FVector LightDirection;                                 // 0x70
    FLOAT LightDistance;                                    // 0x7c
    FLOAT LightFOV;                                         // 0x80
    BITFIELD Dirty : 1;                                     // 0x84
    BITFIELD Invalid : 1;
    BITFIELD bBlobShadow : 1;
    FLOAT CullDistance;                                     // 0x88
    BYTE ShadowDarkness;                                    // 0x8c
    UBitmapMaterial *BlobShadow;                            // 0x90
};
#undef SLOT

#endif
