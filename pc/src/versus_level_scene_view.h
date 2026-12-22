// versus_level_scene_view.h -- the level scene node and what its view tests read (Versus)
//
// Script class members (AActor, APlayerController, AZoneInfo, ALevelInfo) are named by the retail
// script packages. Scene node members follow versus_scene_base_node.h and versus_scene_node_types.h.
// Members this code does not touch are named by offset.
#ifndef VERSUS_LEVEL_SCENE_VIEW_H
#define VERSUS_LEVEL_SCENE_VIEW_H

typedef unsigned char BYTE;
typedef int INT;
typedef unsigned long DWORD;
typedef DWORD UBOOL;
typedef DWORD BITFIELD;
typedef float FLOAT;

enum { INDEX_NONE = -1 };

template <class T> inline T Max(const T A, const T B) { return (A >= B) ? A : B; }

struct FVector {
    FLOAT X, Y, Z;

    FVector() {}
    FVector(FLOAT InX, FLOAT InY, FLOAT InZ) : X(InX), Y(InY), Z(InZ) {}
    FVector(const FVector &V) : X(V.X), Y(V.Y), Z(V.Z) {}
    FLOAT operator|(const FVector &V) const { return X * V.X + Y * V.Y + Z * V.Z; }
    FVector operator^(const FVector &V) const
    {
        return FVector(Y * V.Z - Z * V.Y, Z * V.X - X * V.Z, X * V.Y - Y * V.X);
    }
    FVector operator+(const FVector &V) const { return FVector(X + V.X, Y + V.Y, Z + V.Z); }
    FVector operator-(const FVector &V) const { return FVector(X - V.X, Y - V.Y, Z - V.Z); }
    FVector operator*(FLOAT Scale) const { return FVector(X * Scale, Y * Scale, Z * Scale); }
    FVector SafeNormal() const; // 0x50d30
};

struct FPlane : public FVector {
    FLOAT W;

    FPlane() {}
    FPlane(FLOAT InX, FLOAT InY, FLOAT InZ, FLOAT InW) : FVector(InX, InY, InZ), W(InW) {}
    FPlane(const FVector &InBase, const FVector &InNormal)
        : FVector(InNormal), W(InBase | InNormal) {}
    FPlane(const FVector &A, const FVector &B, const FVector &C); // 0xc9c30
};

struct FMatrix {
    FLOAT M[4][4];

    FMatrix() {}
    FMatrix operator*(const FMatrix &Other) const;          // 0x7b110
    FPlane TransformFPlane(const FPlane &P) const;          // 0x4fe60
    FVector TransformFVector(const FVector &V) const
    {
        return TransformFPlane(FPlane(V.X, V.Y, V.Z, 1.f));
    }
    FPlane TransformNormal(const FVector &V) const
    {
        return TransformFPlane(FPlane(V.X, V.Y, V.Z, 0.f));
    }
    FLOAT Determinant() const;                              // 0x4ff90
    FMatrix Inverse() const;                                // 0x53af0
};
extern FMatrix GIdentityMatrix;

template <class T> class TArray {
public:
    T *Data;
    INT ArrayNum;
    INT ArrayMax;

    INT Num() const { return ArrayNum; }
    T &operator()(INT i) { return Data[i]; }
};

class UClass;

class UObject {
public:
    BYTE unk_00[0x24];
    UClass *Class;

    UBOOL IsA(const UClass *Base) const;
    UBOOL MightBeA(const UClass *Base) const;
};

class UClass : public UObject {
public:
    UClass *SuperField;
    BYTE unk_2c[0x10c - 0x2c];
    DWORD unk_10c;              // the class's own prime
    DWORD unk_110;              // the product of the primes of the class and its supers
};

inline UBOOL UObject::MightBeA(const UClass *Base) const
{
    if (!Base || Class == Base)
        return 1;
    return Class->unk_110 % Base->unk_10c == 0;
}

class UMesh : public UObject {
};

class USkeletalMesh : public UMesh {
public:
    static UClass PrivateStaticClass;
};

// 0x117c60
__declspec(noinline) USkeletalMesh *CastToSkeletalMesh(UObject *Object);

class ALevelInfo;

class AActor : public UObject {
public:
    BYTE unk_28[0x104 - 0x28];
    AActor *Owner;              // 0x104
    AActor *Base;               // 0x108
    BYTE unk_10c[0x1a0 - 0x10c];
    ALevelInfo *Level;          // 0x1a0
    BYTE unk_1a4[0x1bc - 0x1a4];
    UMesh *Mesh;                // 0x1bc
    BYTE unk_1c0[0x2b8 - 0x1c0];
    INT AttachmentBone;         // 0x2b8
    BYTE unk_2bc[0x2d9 - 0x2bc];
    BYTE DrawType;              // 0x2d9
    BYTE unk_2da[0x2e8 - 0x2da];
    BITFIELD unk_2e8_b0 : 4;    // 0x2e8
    BITFIELD bCorona : 1;
    BITFIELD unk_2e8_b5 : 7;
    BITFIELD bHidden : 1;
    BITFIELD unk_2e8_b13 : 6;
    BITFIELD bOnlyOwnerSee : 1;
    BITFIELD bHighDetail : 1;
    BITFIELD bSuperHighDetail : 1;
    BITFIELD bOnlyDrawIfAttached : 1;
    BITFIELD unk_2e8_b23 : 9;
    BITFIELD unk_2ec_b0 : 17;   // 0x2ec
    BITFIELD UsesLightBeam : 1;
    BITFIELD unk_2ec_b18 : 14;
    BITFIELD unk_2f0_b0 : 8;    // 0x2f0
    BITFIELD bOwnerNoSee : 1;
    BITFIELD unk_2f0_b9 : 23;
    DWORD unk_2f4;

    UBOOL IsOwnedBy(const AActor *TestOwner) const
    {
        for (const AActor *Test = this; Test; Test = Test->Owner)
            if (Test == TestOwner)
                return 1;
        return 0;
    }
};

class ABlockingVolume : public AActor {
public:
    static UClass PrivateStaticClass;
};

enum { DM_Low = 0, DM_SuperHigh = 2 };

class AZoneInfo : public AActor {
public:
    BYTE unk_2f8[0x310 - 0x2f8];
    BITFIELD bDistanceFog : 1;  // 0x310
    BYTE unk_314[0x324 - 0x314];
    FLOAT DistanceFogEnd;       // 0x324
};

class ALevelInfo : public AZoneInfo {
public:
    BYTE unk_328[0x438 - 0x328];
    BYTE DetailMode;            // 0x438
};

class APlayerController : public AActor {
public:
    BYTE unk_2f8[0x434 - 0x2f8];
    FLOAT CurrentDistanceFogEnd; // 0x434
    BYTE unk_438[0x4fc - 0x438];
    INT RendMap;                // 0x4fc
    BYTE unk_500[0x5f0 - 0x500];
    BITFIELD bBehindView : 1;   // 0x5f0
};

class UViewport {
public:
    BYTE unk_00[0x30];
    APlayerController *Actor;   // 0x30
    BYTE unk_34[0xa0 - 0x34];
    INT SizeX;                  // 0xa0
    INT SizeY;
    BYTE unk_a8[0x148 - 0xa8];
    BYTE NextStencilBit;        // 0x148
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
    TArray<AActor *> Actors;    // 0x2c
    BYTE unk_38[0x13c - 0x38];
    UModel *Model;              // 0x13c

    ALevelInfo *GetLevelInfo() { return (ALevelInfo *)Actors(0); }
    AZoneInfo *GetZoneActor(INT Zone)
    {
        if (Zone < Model->Zones.Num() && Model->Zones(Zone).ZoneActor)
            return Model->Zones(Zone).ZoneActor;
        return GetLevelInfo();
    }
};

extern FLOAT NEAR_CLIPPING_PLANE;
extern FLOAT WorldFogDistance;

struct FConvexVolume {
    FPlane BoundingPlanes[32];
    INT NumPlanes;

    FConvexVolume() {}
};

class FRenderInterface;
class FRenderTarget;
class FLevelSceneNode;

class FSceneNode {
public:
    virtual ~FSceneNode() {}
    virtual FSceneNode *AsSceneNode();
    virtual void Render(FRenderInterface *RI, UBOOL Clear);
    virtual FLevelSceneNode *AsLevelSceneNode();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual void VirtualSlot7();
    virtual void VirtualSlot8();

    FSceneNode(FSceneNode *InParent);
    FVector Deproject(const FPlane &Screen) const
    {
        return ScreenToWorld.TransformFPlane(
            FPlane(Screen.X * Screen.W, Screen.Y * Screen.W, Screen.Z * Screen.W, Screen.W));
    }

    UViewport *Viewport;
    FRenderTarget *RenderTarget;
    FSceneNode *Parent;
    INT Recursion;
    FMatrix WorldToCamera;
    FMatrix CameraToWorld;
    FMatrix CameraToScreen;
    FMatrix ScreenToCamera;
    FMatrix WorldToScreen;
    FMatrix ScreenToWorld;
    FVector ViewOrigin;
    FVector CameraX;
    FVector CameraY;
    FLOAT Determinant;
};

class FLevelSceneNode : public FSceneNode {
public:
    FLevelSceneNode(FLevelSceneNode *InParent, INT InViewZone, FMatrix LocalToParent); // 0x115530
    virtual FConvexVolume GetViewFrustum();                 // 0x115780
    virtual UBOOL FilterActor(AActor *Actor);               // 0x115be0
    virtual UBOOL VirtualSlot11(void *Object);
    virtual UBOOL FilterAttachment(AActor *Actor);          // 0x115d00

    ULevel *Level;
    UModel *Model;
    AActor *ViewActor;
    INT ViewZone;
    INT InvisibleZone;
    DWORD StencilRef;
};

#endif
