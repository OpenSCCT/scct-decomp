// versus_render_level_scene_stencil.h -- types for drawing BSP sections with a dynamic light
#ifndef VERSUS_BSP_LIGHT_DRAW_LISTS_H
#define VERSUS_BSP_LIGHT_DRAW_LISTS_H

typedef unsigned char BYTE;
typedef unsigned short WORD;
typedef unsigned short TCHAR;
typedef int INT;
typedef unsigned long DWORD;
typedef DWORD UBOOL;
typedef DWORD BITFIELD;
typedef float FLOAT;
typedef unsigned __int64 QWORD;

#define NULL 0
enum { INDEX_NONE = -1 };

struct FVector {
    FLOAT X, Y, Z;

    FVector() {}
    FVector(const FVector &V) : X(V.X), Y(V.Y), Z(V.Z) {}
};

struct FPlane : public FVector {
    FLOAT W;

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

extern const FVector &GMath_Zero;
extern QWORD GCacheIdCounter;

// The low byte of a cache ID tells the kind of resource.
enum { CID_RenderTexture = 0xe0, CID_RenderVertices = 0xe1, CID_RenderIndices = 0xe2 };

inline QWORD MakeCacheID(INT Base) { return GCacheIdCounter++ * 256 + Base; }

class FArray {
public:
    void *Data;
    INT ArrayNum;
    INT ArrayMax;

    INT Add(INT Count, INT ElementSize);
};

template <class T> class TArray : public FArray {
public:
    T &operator()(INT Index) { return ((T *)Data)[Index]; }
    INT AddItem(const T &Item)
    {
        INT Index = Add(1, sizeof(T));
        ((T *)Data)[Index] = Item;
        return Index;
    }
};

class FOutputDevice;
class UClass;

struct FName {
    INT Index;

    FName(INT InIndex) : Index(InIndex) {}
};

class UObject {
public:
    virtual ~UObject();

    BYTE unk_4[0x24 - 0x4];
    UClass *Class; // 0x24

    static UObject *StaticAllocateObject(UClass *ObjectClass, UObject *Outer, FName Name,
                                         DWORD Flags, UObject *Template, FOutputDevice *Error,
                                         UObject *Ptr, UObject *SubobjectRoot);
    UBOOL IsA(UClass *SomeBase) const;
};

class UClass : public UObject {
public:
    UClass *SuperClass;           // 0x28
    BYTE unk_2c[0xac - 0x2c];
    TArray<BYTE> Defaults;        // 0xac
    BYTE unk_b8[0x104 - 0xb8];
    void (*ClassConstructor)(void *); // 0x104

    UObject *GetDefaultObject() { return (UObject *)&Defaults(0); }
};

inline UBOOL UObject::IsA(UClass *SomeBase) const
{
    for (UClass *TestClass = Class; TestClass; TestClass = TestClass->SuperClass) {
        if (TestClass == SomeBase)
            return 1;
    }
    return 0;
}

template <class T> inline T *Cast(UObject *Object)
{
    return Object && Object->IsA(&T::PrivateStaticClass) ? (T *)Object : NULL;
}

// FAKEMATCH: the original has one inline Cast. The retail link expands some uses and calls the
// out-of-line copy from the others; this twin stands for the called uses.
template <class T> __declspec(noinline) T *CastCalled(UObject *Object)
{
    return Object && Object->IsA(&T::PrivateStaticClass) ? (T *)Object : NULL;
}

template <class T> inline T *GetDefault()
{
    return CastCalled<T>(T::PrivateStaticClass.GetDefaultObject());
}

extern FOutputDevice *GError;
extern UObject *GObjTransientPkg;

__forceinline UObject *ConstructObject(UClass *Class, UObject *Outer, FName Name = 0,
                                DWORD Flags = 0, UObject *Template = NULL,
                                FOutputDevice *Error = GError, UObject *SubobjectRoot = NULL)
{
    UObject *Object = UObject::StaticAllocateObject(Class, Outer, Name, Flags, Template, Error,
                                                    NULL, SubobjectRoot);
    if (Object)
        Class->ClassConstructor(Object);
    return Object;
}

// Keeps the objects that global pointers hold.
class UGlobalTempObjects : public UObject {
public:
    TArray<UObject **> GlobalObjectPtrs; // 0x28

    void AddReference(UObject **Ref) { GlobalObjectPtrs.AddItem(Ref); }
    // FAKEMATCH: the original is AddReference, which the retail link calls out of line here,
    // 0x81a50.
    __declspec(noinline) void AddReferenceCalled(UObject **Ref) { GlobalObjectPtrs.AddItem(Ref); }
};

extern UGlobalTempObjects *GGlobalTempObjects;

class UMaterial : public UObject {
public:
    BYTE unk_28[0x40 - 0x28];
    UMaterial *DefaultMaterial; // 0x40
    BYTE unk_44[0x4c - 0x44];

    static UClass PrivateStaticClass;
};

// Engine.FinalBlend.EFrameBufferBlending
enum EFrameBufferBlending {
    FB_Overwrite = 0,
    FB_AlphaBlend = 2,
    FB_Translucent = 4,
    FB_Brighten = 6
};

class UFinalBlend : public UMaterial {
public:
    UMaterial *Material;      // 0x4c
    BYTE FrameBufferBlending; // 0x50
    BITFIELD ZWrite : 1;      // 0x54
    BITFIELD ZTest : 1;
    BITFIELD AlphaTest : 1;
    BITFIELD TwoSided : 1;
    BYTE AlphaRef;            // 0x58

    static UClass PrivateStaticClass;
};

class UCombiner : public UMaterial {
public:
    BYTE CombineOperation; // 0x4c
    BYTE AlphaOperation;   // 0x4d
    UMaterial *Material1;  // 0x50
    UMaterial *Material2;  // 0x54
    UMaterial *Mask;       // 0x58

    static UClass PrivateStaticClass;
};

// Engine.Shader.EOutputBlending
enum EOutputBlending { OB_Normal = 0, OB_Masked = 1 };

class UShader : public UMaterial {
public:
    UMaterial *Diffuse;  // 0x4c
    UMaterial *Opacity;  // 0x50
    BYTE unk_54[0x6c - 0x54];
    BYTE OutputBlending; // 0x6c

    static UClass PrivateStaticClass;
};

class ULitSpecularMaterial : public UMaterial {
public:
    static UClass PrivateStaticClass;
};

class UTexture : public UMaterial {
public:
    BYTE unk_4c[0xb4 - 0x4c];
    BITFIELD bMasked : 1;       // 0xb4
    BITFIELD bAlphaTexture : 1;

    static UClass PrivateStaticClass;
};

class FTexture {
public:
    virtual QWORD GetCacheId();
    virtual INT GetRevision();
    virtual FTexture *VirtualSlot2();
    virtual void *VirtualSlot3();
    virtual void *VirtualSlot4();
    virtual void *VirtualSlot5();
    virtual void *VirtualSlot6();
    virtual INT GetWidth();
    virtual INT GetHeight();
    virtual INT VirtualSlot9();
    virtual INT VirtualSlot10();
    virtual BYTE GetFormat();
    virtual BYTE GetUClamp();
    virtual BYTE GetVClamp();
};

#pragma pack(push, 4)

class FSolidColorTexture : public FTexture {
public:
    FColor Color;
    INT Revision;
    QWORD CacheId;

    FSolidColorTexture(FColor InColor) throw();
    virtual QWORD GetCacheId();
};

// The square light map of a point light. Vtable 0x10c03348.
class UnnamedLightMap_10c03348 : public FTexture {
public:
    QWORD CacheId;
    INT Size;

    UnnamedLightMap_10c03348() : CacheId(MakeCacheID(CID_RenderTexture)), Size(64) {}
    virtual QWORD GetCacheId();
};

// The light map of a spot light. Vtable 0x10c033e0.
class UnnamedLightMap_10c033e0 : public FTexture {
public:
    QWORD CacheId;
    INT Size;

    UnnamedLightMap_10c033e0() : CacheId(MakeCacheID(CID_RenderTexture)), Size(64) {}
    virtual QWORD GetCacheId();
};

#pragma pack(pop)

class UProxyBitmapMaterial : public UMaterial {
public:
    INT USize, VSize;   // 0x4c
    INT UClamp, VClamp; // 0x54
    BYTE Format, UClampMode, VClampMode;
    BYTE UBits, VBits;
    FTexture *TextureInterface; // 0x64

    void Init(FTexture *Texture);

    static UClass PrivateStaticClass;
};

// Engine.Actor.ELightEffect
enum ELightEffect {
    LE_None = 0,
    LE_Spotlight = 12,
    LE_NonIncidence = 13,
    LE_QuadraticNonIncidence = 20,
    LE_PointAmbient = 21
};

class AActor : public UObject {
public:
    BYTE unk_28[0x2d2 - 0x28];
    BYTE LightEffect; // 0x2d2
};

struct FDynamicLight {
    AActor *Actor;
};

enum EPrimitiveType { PT_TriangleList = 0 };
enum EVertexShader { VS_FixedFunction = 0 };

class FVertexStream {
public:
    virtual QWORD GetCacheId();
};

class FIndexBuffer {
public:
    virtual QWORD GetCacheId();
};

class FRenderInterface;

// Takes the lighting, the material and the vertex streams of a draw call.
class FRenderPipeline {
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void EnableLighting(FRenderInterface *RI, UBOOL UseDynamic, UBOOL UseStatic,
                                FTexture *LightMap, UBOOL Modulate2X, FSphere LitSphere);
    virtual void VirtualSlot6();
    virtual void SetVertexStreams(FRenderInterface *RI, EVertexShader Shader,
                                  FVertexStream **Streams, INT NumStreams);
    virtual INT SetDynamicStream(FRenderInterface *RI, EVertexShader Shader,
                                 FVertexStream *Stream);
    virtual void SetMaterial(FRenderInterface *RI, UMaterial *Material, void *ErrorString);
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
    virtual void SetStencilOp(INT Test, DWORD Reference, DWORD Mask, INT FailOp, INT ZFailOp,
                              INT PassOp, DWORD WriteMask);
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void SetIndexBuffer(FIndexBuffer *IndexBuffer, INT BaseVertexIndex);
    virtual INT SetDynamicIndexBuffer(FIndexBuffer *IndexBuffer, INT BaseVertexIndex);
    virtual void DrawPrimitive(EPrimitiveType Type, INT FirstIndex, INT NumPrimitives,
                               INT MinIndex, INT MaxIndex);
    virtual void VirtualSlot26();
    virtual void SetRenderPass(INT Pass);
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
    virtual void SetCurrentLight(FDynamicLight *Light);

    void EnableLighting(UBOOL UseDynamic, UBOOL UseStatic, FTexture *LightMap, UBOOL Modulate2X,
                        FSphere LitSphere)
    {
        Pipeline->EnableLighting(this, UseDynamic, UseStatic, LightMap, Modulate2X, LitSphere);
    }
    void SetVertexStreams(EVertexShader Shader, FVertexStream **Streams, INT NumStreams)
    {
        Pipeline->SetVertexStreams(this, Shader, Streams, NumStreams);
    }
    INT SetDynamicStream(EVertexShader Shader, FVertexStream *Stream)
    {
        return Pipeline->SetDynamicStream(this, Shader, Stream);
    }
    void SetMaterial(UMaterial *Material) { Pipeline->SetMaterial(this, Material, NULL); }

    BYTE unk_4[0x10 - 0x4];
    INT CurrentPass;           // 0x10
    FRenderPipeline *Pipeline; // 0x14
};

class FLevelSceneNode {
public:
    BYTE unk_0[0x1d0];
    DWORD StencilRef; // 0x1d0
};

struct FBspVertexStream : public FVertexStream {
    BYTE unk_4[0x20 - 0x4];
};

struct FBspSection {
    FBspVertexStream Vertices;
    UMaterial *Material;       // 0x20
    BYTE unk_24[0x38 - 0x24];
};

class UModel {
public:
    BYTE unk_0[0xd4];
    TArray<FBspSection> Sections; // 0xd4
};

// The nodes of one section that a dynamic light reaches.
struct FBspProjectorDrawList {
    UModel *Model;
    INT SectionIndex;
    INT NumNodes;
    INT NumTriangles;
    INT *Nodes;
    FDynamicLight *Light;

    void Render(FLevelSceneNode *SceneNode, FRenderInterface *RI);
};

// The nodes of one section that set the stencil.
class FBspStencilDrawList {
public:
    void Render(FLevelSceneNode *SceneNode, FRenderInterface *RI);

    UModel *Model;
    INT SectionIndex;
    INT NumNodes;
    INT NumTriangles;
    INT *Nodes;
    DWORD StencilMask;
};

#pragma pack(push, 4)

class FBspLightVertexStream : public FVertexStream {
public:
    FBspLightVertexStream(FBspProjectorDrawList *InSection, FDynamicLight *InLight);
    virtual QWORD GetCacheId();

    QWORD CacheId;
    FBspProjectorDrawList *Section;
    FDynamicLight *Light;
};

class UnnamedBspSpotlightStream_14ff00 : public FVertexStream {
public:
    UnnamedBspSpotlightStream_14ff00(FBspProjectorDrawList *InSection, FDynamicLight *InLight);
    virtual QWORD GetCacheId();

    QWORD CacheId;
    FBspProjectorDrawList *Section;
    FDynamicLight *Light;
};

// Vtable 0x10c03398.
class FIndexBuffer_14f4a0 : public FIndexBuffer {
public:
    FIndexBuffer_14f4a0(void *InDrawList);
    virtual QWORD GetCacheId();

    void *DrawList;
    QWORD CacheId;
    WORD MinIndex;
    WORD MaxIndex;
};

#pragma pack(pop)

#endif
