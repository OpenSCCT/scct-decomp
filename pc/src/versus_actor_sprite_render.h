// versus_actor_sprite_render.h -- the types that drawing an actor as a sprite uses (Versus)
//
// Member names of the script classes (AActor, UTexture, UFinalBlend) come from the retail script
// packages. The names of the native classes are those other sources of this folder use for the same
// slots and offsets; members this code does not touch are named by offset.
#ifndef VERSUS_ACTOR_SPRITE_RENDER_H
#define VERSUS_ACTOR_SPRITE_RENDER_H

typedef unsigned char BYTE;
typedef int INT;
typedef unsigned long DWORD;
typedef DWORD UBOOL;
typedef DWORD BITFIELD;
typedef float FLOAT;
typedef unsigned __int64 QWORD;

enum { INDEX_NONE = -1 };

struct FVector {
    FLOAT X, Y, Z;

    FVector() {}
    FVector(FLOAT InX, FLOAT InY, FLOAT InZ) : X(InX), Y(InY), Z(InZ) {}
    FVector(const FVector &V) : X(V.X), Y(V.Y), Z(V.Z) {}
    FVector operator+(const FVector &V) const { return FVector(X + V.X, Y + V.Y, Z + V.Z); }
    FVector operator-(const FVector &V) const { return FVector(X - V.X, Y - V.Y, Z - V.Z); }
    FVector operator*(FLOAT Scale) const { return FVector(X * Scale, Y * Scale, Z * Scale); }
    FVector operator-() const { return FVector(-X, -Y, -Z); }
    FVector SafeNormal() const; // 0x50d30
};

extern const FVector &GMath_Zero;

struct FPlane : public FVector {
    FLOAT W;

    FPlane(FLOAT InX, FLOAT InY, FLOAT InZ, FLOAT InW) : FVector(InX, InY, InZ), W(InW) {}
    FPlane(const FVector &V, FLOAT InW) : FVector(V), W(InW) {}
};

struct FSphere : public FPlane {
    FSphere(const FVector &V, FLOAT InW) : FPlane(V, InW) {}
};

struct FMatrix {
    FLOAT M[4][4];
};
extern FMatrix GIdentityMatrix;

struct FColor {
    BYTE B, G, R, A;

    FColor() {}
    FColor(const FPlane &P); // 0xf8870
};

enum EName { NAME_None = 0 };

class FName {
public:
    INT Index;

    FName(EName Name) : Index(Name) {}
};

class UClass;
class FOutputDevice;

class UObject {
public:
    virtual void Slot00();

    BYTE unk_04[0x24 - 0x04];
    UClass *Class;

    static UObject *StaticAllocateObject(UClass *Class, UObject *Outer, FName Name, DWORD Flags,
                                         UObject *Template, FOutputDevice *Error, UObject *Ptr,
                                         UObject *SubobjectRoot);
};

class UClass : public UObject {
public:
    UClass *SuperField;
    BYTE unk_2c[0x104 - 0x2c];
    void (*ClassConstructor)(void *);
};

// Object, if it is of class T or of a class made from it.
template <class T> T *Cast(UObject *Object)
{
    if (Object) {
        for (UClass *Type = Object->Class; Type; Type = Type->SuperField) {
            if (Type == &T::PrivateStaticClass)
                return (T *)Object;
        }
    }
    return 0;
}

extern FOutputDevice *GError;
extern UObject *GObjTransientPkg;

// versus_construct_object.h declares the same helper force-inline.
__forceinline UObject *ConstructObject(UClass *Type, UObject *Outer, FName Name = NAME_None,
                                       DWORD Flags = 0, UObject *Template = 0,
                                       FOutputDevice *Error = GError,
                                       UObject *SubobjectRoot = 0)
{
    UObject *Object = UObject::StaticAllocateObject(Type, Outer, Name, Flags, Template, Error, 0,
                                                    SubobjectRoot);
    if (Object)
        Type->ClassConstructor(Object);
    return Object;
}

// Objects a function keeps in a static pointer.
class UGlobalTempObjects : public UObject {
public:
    void AddReference(UObject **Ref); // 0x81a50
};
extern UGlobalTempObjects *GGlobalTempObjects;

class UMaterial : public UObject {
public:
    virtual void Slot04();
    virtual void Slot08();
    virtual void Slot0c();
    virtual void Slot10();
    virtual void Slot14();
    virtual void Slot18();
    virtual void Slot1c();
    virtual void Slot20();
    virtual void Slot24();
    virtual void Slot28();
    virtual void Slot2c();
    virtual void Slot30();
    virtual void Slot34();
    virtual void Slot38();
    virtual void Slot3c();
    virtual void Slot40();
    virtual void Slot44();
    virtual void Slot48();
    virtual void Slot4c();
    virtual void Slot50();
    virtual void Slot54();
    virtual void Slot58();
    virtual void Slot5c();
    virtual void Slot60();
    virtual void Slot64();
    virtual INT MaterialUSize(); // 0x68

    BYTE unk_28[0x4c - 0x28];
};

class UTexture : public UMaterial {
public:
    static UClass PrivateStaticClass;

    BYTE unk_4c[0xb4 - 0x4c];
    BITFIELD bMasked : 1;       // 0xb4
    BITFIELD bAlphaTexture : 1;
};

enum EFrameBufferBlending {
    FB_Overwrite = 0,
    FB_Modulate = 1,
    FB_AlphaBlend = 2,
    FB_Translucent = 4,
    FB_Darken = 5,
    FB_Brighten = 6
};

class UFinalBlend : public UMaterial {
public:
    static UClass PrivateStaticClass;

    UMaterial *Material;        // 0x4c
    BYTE FrameBufferBlending;   // 0x50
    BITFIELD ZWrite : 1;        // 0x54
    BITFIELD ZTest : 1;
    BITFIELD AlphaTest : 1;
    BITFIELD TwoSided : 1;
    BYTE AlphaRef;              // 0x58
};

enum ERenderStyle {
    STY_Masked = 2,
    STY_Translucent = 3,
    STY_Modulated = 4,
    STY_Additive = 6,
    STY_Subtractive = 7
};

class AActor : public UObject {
public:
    BYTE unk_28[0x80 - 0x28];
    FVector Location;           // 0x80
    BYTE unk_8c[0xb0 - 0x8c];
    FVector DrawScale3D;        // 0xb0
    BYTE unk_bc[0x178 - 0xbc];
    FLOAT HeatIntensity;        // 0x178
    FLOAT EMFIntensity;
    FLOAT EMFOpacity;           // 0x180
    BYTE unk_184[0x228 - 0x184];
    UMaterial *Texture;         // 0x228
    BYTE unk_22c[0x23c - 0x22c];
    FLOAT DrawScale;            // 0x23c
    BYTE unk_240[0x2e2 - 0x240];
    BYTE Style;                 // 0x2e2
    BYTE unk_2e3[0x2e8 - 0x2e3];
    BITFIELD unk_2e8_b0 : 10;   // 0x2e8
    BITFIELD bSideFadeEffect : 1;
    BITFIELD unk_2e8_b11 : 21;
    BITFIELD unk_2ec_b0 : 16;   // 0x2ec
    BITFIELD bEMFIsOn : 1;
    BITFIELD unk_2ec_b17 : 15;
};

// What the player sees. The name of the mode is not known.
enum { REN_23 = 0x23 };

class APlayerController : public AActor {
public:
    BYTE unk_2f0[0x4fc - 0x2f0];
    INT RendMap;                // 0x4fc
};

struct FVertexComponent;

class FVertexStream {
public:
    virtual QWORD GetCacheId();
    virtual INT GetRevision();
    virtual INT GetStride();
    virtual INT GetSize();
    virtual INT HintDynamic();
    virtual INT UseNPatches();
    virtual INT GetComponents(FVertexComponent *Components);
    virtual void GetStreamData(void *Dest);
    virtual void GetRawStreamData(void **Dest, INT FirstVertex);
};

class FIndexBuffer;
class FRenderInterface;

class FRenderInterfaceTarget {
public:
    virtual void Slot00();
    virtual void Slot04();
    virtual void Slot08();
    virtual void Slot0c();
    virtual void Slot10();
    virtual void EnableLighting(FRenderInterface *RI, UBOOL Dynamic, UBOOL Static, UBOOL Modulate,
                                UBOOL LightingOnly, FSphere LightSphere);
    virtual void SetTransform(FRenderInterface *RI, INT Type, const FMatrix &Matrix);
    virtual void Slot1c();
    virtual INT SetDynamicStream(FRenderInterface *RI, INT Shader, FVertexStream *Stream);
    virtual void SetMaterial(FRenderInterface *RI, UMaterial *Material, INT Flags);
};

enum { TT_LocalToWorld = 0 };
enum { PT_TriangleFan = 2 };

class FRenderInterface {
public:
    virtual void Slot00();
    virtual void Slot04();
    virtual void Slot08();
    virtual void Slot0c();
    virtual void Slot10();
    virtual void Slot14();
    virtual void Slot18();
    virtual void Slot1c();
    virtual void Slot20();
    virtual void Slot24();
    virtual void Slot28();
    virtual void Slot2c();
    virtual void Slot30();
    virtual void Slot34();
    virtual void SetHeatMaterial(INT Flags, UBOOL bSideFade, FLOAT Intensity); // 0x38
    virtual void Slot3c();
    virtual void Slot40();
    virtual void Slot44();
    virtual void SetEMFMaterial(BYTE bIsOn, FLOAT Intensity, BYTE PawnState);  // 0x48
    virtual void SetEMFOpacity(BYTE bIsOn, FLOAT Opacity, BYTE PawnState);     // 0x4c
    virtual void Slot50();
    virtual void Slot54();
    virtual void Slot58();
    virtual INT SetIndexBuffer(FIndexBuffer *IndexBuffer, INT BaseVertexIndex);
    virtual void Slot60();
    virtual void DrawPrimitive(INT Type, INT FirstIndex, INT NumPrimitives,
                               INT MinIndex = INDEX_NONE, INT MaxIndex = INDEX_NONE);

    BYTE unk_04[0x10 - 0x04];
    INT CurrentPass;                // 0x10
    FRenderInterfaceTarget *Target; // 0x14

    void EnableLighting(UBOOL Dynamic, UBOOL Static, UBOOL Unused, UBOOL Modulate,
                        UBOOL LightingOnly, FSphere LightSphere); // 0x68e00
    void SetTransform(INT Type, const FMatrix &Matrix) { Target->SetTransform(this, Type, Matrix); }
    INT SetDynamicStream(INT Shader, FVertexStream *Stream)
    {
        return Target->SetDynamicStream(this, Shader, Stream);
    }
    void SetMaterial(UMaterial *Material, INT Flags = 0)
    {
        Target->SetMaterial(this, Material, Flags);
    }
};

class UViewport {
public:
    BYTE unk_00[0x30];
    APlayerController *Actor;   // 0x30
};

class FSceneNode {
public:
    virtual void Slot00();

    UViewport *Viewport;
    BYTE unk_08[0x1a0 - 0x08];
    FVector CameraX;            // 0x1a0
    FVector CameraY;            // 0x1ac
};

struct FSpriteVertex {
    FVector Position;
    FColor Color;
    FLOAT U, V;
};

extern QWORD GCacheIdCounter;

inline QWORD MakeCacheID(INT Base) { return GCacheIdCounter++ * 256 + Base; }

// The engine packs its structures to four bytes.
#pragma pack(push, 4)

// The four corners of one sprite. Vtable 0x10c03560.
class FCoronaVertexStream : public FVertexStream {
public:
    FSpriteVertex Vertices[4];
    QWORD CacheId;              // 0x64

    FCoronaVertexStream(); // 0x117f30
    virtual QWORD GetCacheId();
    virtual INT GetStride();
    virtual INT GetSize();
    virtual INT GetComponents(FVertexComponent *Components);
    virtual void GetStreamData(void *Dest);
    virtual void GetRawStreamData(void **Dest, INT FirstVertex);
};

#pragma pack(pop)

#endif // VERSUS_ACTOR_SPRITE_RENDER_H
