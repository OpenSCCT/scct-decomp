// versus_corona_render.h -- the types the corona renderer uses (Versus)
//
// Member names of the script classes (AActor, ALight, UTexture, UFinalBlend) come from the retail
// script packages. The names of the native classes are ours unless another source of this folder
// gives them; members this code does not touch are named by offset.
#ifndef VERSUS_CORONA_RENDER_H
#define VERSUS_CORONA_RENDER_H

typedef unsigned char BYTE;
typedef unsigned short TCHAR;
typedef int INT;
typedef unsigned int size_t;
typedef unsigned long DWORD;
typedef DWORD UBOOL;
typedef DWORD BITFIELD;
typedef float FLOAT;
typedef double DOUBLE;
typedef unsigned __int64 QWORD;

enum { INDEX_NONE = -1 };

extern "C" double __cdecl sqrt(double);
extern "C" double __cdecl fabs(double);
#pragma intrinsic(sqrt, fabs)

#define SMALL_NUMBER 1.e-8f

template <class T> inline T Min(const T A, const T B) { return (A <= B) ? A : B; }
template <class T> inline T Clamp(const T X, const T Low, const T High)
{
    return X < Low ? Low : X < High ? X : High;
}
inline FLOAT appSqrt(FLOAT Value) { return (FLOAT)sqrt((double)Value); }
inline FLOAT appFabs(FLOAT Value) { return (FLOAT)fabs(Value); }
inline FLOAT Abs(FLOAT Value) { return appFabs(Value); }

template <class T, class U> inline T Lerp(const T &A, const T &B, const U Alpha)
{
    return A + (B - A) * Alpha;
}

struct FCoords;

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
    FVector operator+(const FVector &V) const { return FVector(X + V.X, Y + V.Y, Z + V.Z); }
    FVector operator-(const FVector &V) const { return FVector(X - V.X, Y - V.Y, Z - V.Z); }
    FVector operator*(FLOAT Scale) const { return FVector(X * Scale, Y * Scale, Z * Scale); }
    FVector operator*=(FLOAT Scale)
    {
        X *= Scale;
        Y *= Scale;
        Z *= Scale;
        return *this;
    }
    FLOAT Size() const { return appSqrt(X * X + (Y * Y + Z * Z)); }
    FLOAT SizeSquared() const { return X * X + Y * Y + Z * Z; }
    UBOOL Normalize()
    {
        FLOAT SquareSum = SizeSquared();
        if (SquareSum >= SMALL_NUMBER) {
            FLOAT Scale = 1.f / appSqrt(SquareSum);
            *this *= Scale;
            return 1;
        }
        return 0;
    }
    FVector RotateAngleAxis(const INT Angle, const FVector &Axis) const; // 0x40ba0
    FVector TransformVectorBy(const FCoords &Coords) const;
};

extern const FVector *GMath_UnitX;
extern const FVector *GMath_UnitY;
extern const FVector *GMath_Zero;
extern FVector *GHSVWhite;

struct FPlane : public FVector {
    FLOAT W;

    FPlane() {}
    FPlane(FLOAT InX, FLOAT InY, FLOAT InZ, FLOAT InW) : FVector(InX, InY, InZ), W(InW) {}
    FPlane(const FVector &V, FLOAT InW) : FVector(V), W(InW) {}
    FPlane operator*=(FLOAT Scale)
    {
        X *= Scale;
        Y *= Scale;
        Z *= Scale;
        W *= Scale;
        return *this;
    }
};

struct FSphere : public FPlane {
    FSphere(const FVector &V, FLOAT InW) : FPlane(V, InW) {}
};

struct FRotator {
    INT Pitch, Yaw, Roll;
};

struct FCoords {
    FVector Origin, XAxis, YAxis, ZAxis;

    FCoords() {}
    FCoords operator*(const FRotator &Rot) const; // 0x40f40
};

void ASMTransformVector(const FCoords &Coords, const FVector &InVector, FVector &OutVector);

inline FVector FVector::TransformVectorBy(const FCoords &Coords) const
{
    FVector Temp;
    ASMTransformVector(Coords, *this, Temp);
    return Temp;
}

struct FGlobalMath {
    FCoords UnitCoords;
};
extern FGlobalMath GMath;

struct FMatrix {
    FLOAT M[4][4];

    FPlane TransformFPlane(const FPlane &P) const; // 0x4fe60
    FVector TransformFVector(const FVector &V) const
    {
        return TransformFPlane(FPlane(V.X, V.Y, V.Z, 1.f));
    }
};
extern FMatrix GIdentityMatrix;

struct FColor {
    BYTE B, G, R, A;

    FColor() {}
    FColor(DWORD InColor) { DWColor() = InColor; }
    FColor(const FPlane &P); // 0xf8870
    DWORD &DWColor() { return *(DWORD *)this; }
};

class FArray {
public:
    void *Data;
    INT ArrayNum;
    INT ArrayMax;

    INT Num() const { return ArrayNum; }
    INT Add(INT Count, INT ElementSize);
    void Remove(INT Index, INT Count, INT ElementSize);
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
    T Pop()
    {
        T Result = (*this)(ArrayNum - 1);
        Remove(ArrayNum - 1, 1, sizeof(T));
        return Result;
    }
};

class FName {
public:
    INT Index;

    FName(INT InIndex) : Index(InIndex) {}
};

class UClass;
class FOutputDevice;

class UObject {
public:
    BYTE unk_00[0x24];
    UClass *Class;

    UBOOL IsA(const UClass *Base) const;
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

inline UBOOL UObject::IsA(const UClass *Base) const
{
    for (UClass *TempClass = Class; TempClass; TempClass = TempClass->SuperField) {
        if (TempClass == Base)
            return 1;
    }
    return 0;
}

template <class T> inline T *Cast(UObject *Object)
{
    return Object && Object->IsA(&T::PrivateStaticClass) ? (T *)Object : 0;
}

extern FOutputDevice *GError;
extern UObject *GObjTransientPkg;

inline UObject *ConstructObject(UClass *Type, UObject *Outer, FName Name = 0, DWORD Flags = 0,
                                UObject *Template = 0, FOutputDevice *Error = GError,
                                UObject *SubobjectRoot = 0)
{
    UObject *Object = UObject::StaticAllocateObject(Type, Outer, Name, Flags, Template, Error, 0,
                                                    SubobjectRoot);
    if (Object)
        Type->ClassConstructor(Object);
    return Object;
}

class UGlobalTempObjects : public UObject {
public:
    TArray<UObject **> GlobalObjectPtrs;

    void AddReference(UObject **Object) { GlobalObjectPtrs.AddItem(Object); }
};
extern UGlobalTempObjects *GGlobalTempObjects;

class UMaterial : public UObject {
public:
    BYTE unk_28[0x4c - 0x28];
};

class UTexture : public UMaterial {
public:
    static UClass PrivateStaticClass;

    BYTE unk_4c[0xb4 - 0x4c];
    BITFIELD bMasked : 1;       // 0xb4
    BITFIELD bAlphaTexture : 1;
};

enum { FB_Translucent = 4 };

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

class ULevel;

class AActor : public UObject {
public:
    BYTE unk_28[0x80 - 0x28];
    FVector Location;           // 0x80
    BYTE unk_8c[0xb0 - 0x8c];
    FVector DrawScale3D;        // 0xb0
    BYTE unk_bc[0xe0 - 0xbc];
    FRotator Rotation;          // 0xe0
    BYTE unk_ec[0x1a4 - 0xec];
    ULevel *XLevel;             // 0x1a4
    BYTE unk_1a8[0x23c - 0x1a8];
    FLOAT DrawScale;            // 0x23c
    TArray<UMaterial *> Skins;  // 0x240
    BYTE unk_24c[0x258 - 0x24c];
    FLOAT unk_258;              // how fast the corona fades in and out
    BYTE unk_25c[0x2d3 - 0x25c];
    BYTE LightHue;              // 0x2d3
    BYTE LightSaturation;
    BYTE unk_2d5[0x2e8 - 0x2d5];
    BITFIELD unk_2e8_b0 : 15;   // 0x2e8
    BITFIELD bDeleteMe : 1;
    BITFIELD unk_2e8_b16 : 16;
    BYTE unk_2ec[0x2f8 - 0x2ec];

    ULevel *GetLevel() { return XLevel; }
    UMaterial *GetSkin(INT Index) { return Skins(Index); }
    UBOOL IsPendingKill() { return bDeleteMe; }
};

class ALight : public AActor {
public:
    static UClass PrivateStaticClass;

    FLOAT MinCoronaSize;        // 0x2f8
    FLOAT MaxCoronaSize;
    FLOAT CoronaRotation;       // 0x300
    FLOAT CoronaRotationOffset;
    BITFIELD UseOwnFinalBlend : 1; // 0x308
};

class ULevel : public UObject {
public:
    BYTE unk_28[0x2c - 0x28];
    TArray<AActor *> Actors;    // 0x2c
};

// What the hit test draws: the actor behind a pixel.
struct HHitProxy {
    INT Size;
    HHitProxy *Parent;

    HHitProxy() {}
    virtual const TCHAR *GetName() const;
    virtual UBOOL IsA(const TCHAR *Str) const;
    virtual void Click(const struct FHitCause &Cause);
    virtual AActor *GetActor();
};

struct HActor : public HHitProxy {
    AActor *Actor;

    HActor(AActor *InActor) : Actor(InActor) {}
    virtual const TCHAR *GetName() const;
    virtual UBOOL IsA(const TCHAR *Str) const; // 0x117ef0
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

class FRenderTransformTarget {
public:
    virtual void Slot00();
    virtual void Slot04();
    virtual void Slot08();
    virtual void Slot0c();
    virtual void Slot10();
    virtual void EnableLighting(FRenderInterface *RI, INT Dynamic, INT Static, INT Modulate,
                                INT LightingOnly, FSphere LightSphere);
    virtual void SetTransform(FRenderInterface *RI, INT Type, const FMatrix &Matrix);
    virtual void Slot1c();
    virtual INT SetDynamicStream(FRenderInterface *RI, INT Shader, FVertexStream *Stream);
    virtual void SetMaterial(FRenderInterface *RI, UMaterial *Material, INT Flags);
};

enum { TT_LocalToWorld = 0 };
enum { PT_TriangleFan = 2 };

class FRenderInterface {
public:
    virtual void PushState();
    virtual void PopState();
    virtual void Slot08();
    virtual void Slot0c();
    virtual void Slot10();
    virtual void PushHit(const BYTE *Data, INT Count);
    virtual void PopHit(INT Count, UBOOL bForce);
    virtual void Slot1c();
    virtual void Slot20();
    virtual void SetDistanceFog(UBOOL Enable, FLOAT FogStart, FLOAT FogEnd, FColor Color);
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
    virtual INT SetIndexBuffer(FIndexBuffer *IndexBuffer, INT BaseVertexIndex);
    virtual INT SetDynamicIndexBuffer(FIndexBuffer *IndexBuffer, INT BaseVertexIndex);
    virtual void DrawPrimitive(INT Type, INT FirstIndex, INT NumPrimitives,
                               INT MinIndex = INDEX_NONE, INT MaxIndex = INDEX_NONE);

    void EnableLighting(INT Dynamic, INT Static, INT Modulate, INT LightingOnly,
                        FSphere LightSphere)
    {
        TransformTarget->EnableLighting(this, Dynamic, Static, Modulate, LightingOnly, LightSphere);
    }
    void SetTransform(INT Type, const FMatrix &Matrix)
    {
        TransformTarget->SetTransform(this, Type, Matrix);
    }
    INT SetDynamicStream(INT Shader, FVertexStream *Stream)
    {
        return TransformTarget->SetDynamicStream(this, Shader, Stream);
    }
    void SetMaterial(UMaterial *Material, INT Flags = 0)
    {
        TransformTarget->SetMaterial(this, Material, Flags);
    }

    BYTE unk_04[0x14 - 0x04];
    FRenderTransformTarget *TransformTarget; // 0x14
};

// The engine packs its structures to four bytes.
#pragma pack(push, 4)

class UViewport {
public:
    BYTE unk_00[0x30];
    AActor *Actor;              // 0x30, the player controller
    BYTE unk_34[0x130 - 0x34];
    DOUBLE CurrentTime;         // 0x130
    BYTE unk_138[0x140 - 0x138];
    FRenderInterface *RI;       // 0x140
    BYTE unk_144[0x154 - 0x144];
    UBOOL bHitTesting;          // 0x154
    BYTE unk_158[0x168 - 0x158];
    TArray<INT> HitSizes;       // 0x168

    ULevel *GetLevel() { return Actor->GetLevel(); }
    UBOOL HitTesting() { return bHitTesting; }
    void PushHit(const HHitProxy &Hit, INT Size)
    {
        ((HHitProxy &)Hit).Size = Size;
        HitSizes.AddItem(Size);
        RI->PushHit((const BYTE *)&Hit, Size);
    }
    void PopHit(UBOOL bForce)
    {
        INT Size = HitSizes.Pop();
        RI->PopHit(Size, bForce);
    }
};

class FSceneNode {
public:
    virtual void VirtualSlot0();

    UViewport *Viewport;
    BYTE unk_08[0x154 - 0x08];
    FMatrix ScreenToWorld;      // 0x154
    FVector ViewOrigin;         // 0x194

    ULevel *GetLevel() { return Viewport->GetLevel(); }
};

struct FCoronaVertex {
    FVector Position;
    FColor Color;
    FLOAT U, V;

    FCoronaVertex() {}
    void Set(const FVector &InPosition, const FColor &InColor, const FLOAT InU, const FLOAT InV)
    {
        Position = InPosition;
        U = InU;
        V = InV;
        Color = InColor;
    }
};

extern QWORD GCacheIdCounter;

inline QWORD MakeCacheID(INT Base) { return GCacheIdCounter++ * 256 + Base; }

// The four corners of one corona. Vtable 0x10c03560.
class FCoronaVertexStream : public FVertexStream {
public:
    FCoronaVertex Vertices[4];
    QWORD CacheId;              // 0x64

    FCoronaVertexStream() { CacheId = MakeCacheID(0xe1); }
    virtual QWORD GetCacheId();
    virtual INT GetStride();
    virtual INT GetSize();
    virtual INT GetComponents(FVertexComponent *Components);
    virtual void GetStreamData(void *Dest);
    virtual void GetRawStreamData(void **Dest, INT FirstVertex);
};

struct FCoronaEntry {
    AActor *Actor;
    INT ActorIndex;
    FLOAT Brightness;
    DOUBLE LastTraceTime;
    UBOOL bVisible;
};

// The coronas on screen and how bright each one is. Vtable 0x10c03724.
class FCoronaRenderer {
public:
    FCoronaEntry Entries[64];
    AActor *Lights[64];         // 0x604
    DOUBLE LastRenderTime;      // 0x704
    FLOAT FadeRate;             // 0x70c
    INT FirstFreeEntry;         // 0x710
    INT NumLights;              // 0x714

    virtual UBOOL IsHidden(FSceneNode *SceneNode, AActor *Actor);                 // 0x112f60
    virtual void AddLight(AActor *Actor);                                          // 0x112ef0
    virtual void UpdateLight(FSceneNode *SceneNode, AActor *Actor, FLOAT Rate);    // 0x113200
    virtual void Render(FSceneNode *SceneNode, FRenderInterface *RI);              // 0x1133e0

    FCoronaEntry &GetEntry(INT Index) { return Entries[Index]; }
};

#pragma pack(pop)

#endif
