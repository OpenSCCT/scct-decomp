// versus_static_mesh_collision_checks.h -- vectors, planes, boxes and the static mesh collision tree
// shared by the point, line and extent checks (Versus 0x146aa0-0x149aa8).
#ifndef VERSUS_STATIC_MESH_COLLISION_CHECKS_H
#define VERSUS_STATIC_MESH_COLLISION_CHECKS_H

typedef unsigned char BYTE;
typedef short SWORD;
typedef int INT;
typedef unsigned long DWORD;
typedef DWORD UBOOL;
typedef float FLOAT;
typedef double DOUBLE;

#define NULL 0
#define INDEX_NONE (-1)

extern "C" double __cdecl sqrt(double);
#pragma intrinsic(sqrt)
inline FLOAT appSqrt(FLOAT F) { return (FLOAT)sqrt(F); }

template<class T> inline T Abs(const T A) { return (A >= (T)0) ? A : -A; }
template<class T> inline T Square(const T A) { return A * A; }
template<class T> inline T Min(const T A, const T B) { return (A <= B) ? A : B; }
template<class T> inline T Max(const T A, const T B) { return (A >= B) ? A : B; }

struct FVector
{
    FLOAT X, Y, Z;

    FVector() {}
    FVector(FLOAT InX, FLOAT InY, FLOAT InZ) : X(InX), Y(InY), Z(InZ) {}
    FVector(const FVector &V) : X(V.X), Y(V.Y), Z(V.Z) {}

    friend FVector operator^(const FVector &A, const FVector &B)
    {
        return FVector(A.Y * B.Z - A.Z * B.Y, A.Z * B.X - A.X * B.Z, A.X * B.Y - A.Y * B.X);
    }
    FLOAT operator|(const FVector &V) const { return X * V.X + Y * V.Y + Z * V.Z; }
    FVector operator+(const FVector &V) const { return FVector(X + V.X, Y + V.Y, Z + V.Z); }
    FVector operator-(const FVector &V) const { return FVector(X - V.X, Y - V.Y, Z - V.Z); }
    FVector operator*(FLOAT Scale) const { return FVector(X * Scale, Y * Scale, Z * Scale); }
    FVector operator-() const { return FVector(-X, -Y, -Z); }

    FLOAT Component(INT Index) const { return (&X)[Index]; }
    FLOAT &operator[](INT Index) { return (&X)[Index]; }
    const FLOAT &operator[](INT Index) const { return (&X)[Index]; }
    FLOAT SizeSquared() const { return X * X + Y * Y + Z * Z; }
    FLOAT SizeSquared2D() const { return X * X + Y * Y; }
    UBOOL Normalize();
    FVector SafeNormal() const;
    // FAKEMATCH: the original is UnsafeNormal; this out-of-line twin marks the calls retail did not expand.
    FVector UnsafeNormalCall() const;
    FVector UnsafeNormal() const
    {
        FLOAT Scale = 1.f / appSqrt(X * X + Y * Y + Z * Z);
        return FVector(X * Scale, Y * Scale, Z * Scale);
    }
};

// FAKEMATCH: something the original FPlane(Base, Normal) constructor expands inline reaches a function
// this link cannot see, in a call that folds away. Callers therefore assume that the constructor may
// write any memory. Which expression it was is not known.
void FailCheck();
inline void PlaneCheck(UBOOL bValid)
{
    if (!bValid)
        FailCheck();
}

struct FPlane : public FVector
{
    FLOAT W;

    FPlane() {}
    FPlane(FLOAT InX, FLOAT InY, FLOAT InZ, FLOAT InW) : FVector(InX, InY, InZ), W(InW) {}
    FPlane(const FVector &InNormal, FLOAT InW) : FVector(InNormal), W(InW) {}
    // Defined inline by each source file: the order of the three products follows the compiler's
    // temporary numbering, which differs between the checks.
    FPlane(const FVector &InBase, const FVector &InNormal);
    FLOAT PlaneDot(const FVector &P) const { return X * P.X + Y * P.Y + Z * P.Z - W; }
    FPlane operator*(FLOAT Scale) const { return FPlane(X * Scale, Y * Scale, Z * Scale, W * Scale); }
    FPlane Flip() const { return FPlane(-X, -Y, -Z, -W); }
};

// The engine's constant vectors are reached through the pointers at 0x10ccacb8..0x10ccacc4.
extern const FVector &GMath_UnitY;
extern const FVector &GMath_UnitZ;
extern const FVector &GMath_Zero;
extern const FVector &GMath_UnitX;

struct FMatrix
{
    FLOAT M[4][4];

    FMatrix() {}
    FPlane TransformFPlane(const FPlane &P) const;          // 0x4fe60, inline assembly in retail
    FVector TransformFVector(const FVector &V) const        // 0x4ff40
    {
        return TransformFPlane(FPlane(V.X, V.Y, V.Z, 1.f));
    }
    // FAKEMATCH: the original is TransformFVector; this twin marks the calls retail did not expand.
    FVector TransformFVectorCall(const FVector &V) const;
    FPlane TransformNormal(const FVector &V) const;         // 0x9e330
};

// An empty box has Min.X = 1 and Max.X = 0; there is no validity flag.
struct FBox
{
    FVector Min, Max;

    FBox() {}
    FBox(INT) { Min.X = 1.f; Max.X = 0.f; }
    FBox(const FVector &InMin, const FVector &InMax) : Min(InMin), Max(InMax)
    {
        Min = GMath_UnitX;
        Max = GMath_Zero;
        *this += InMin;
        *this += InMax;
    }
    FBox &operator+=(const FVector &Other);
    UBOOL IsInside(const FVector &P) const
    {
        return P.X >= Min.X && P.X <= Max.X && P.Y >= Min.Y && P.Y <= Max.Y
            && P.Z >= Min.Z && P.Z <= Max.Z;
    }
    FVector GetCenter() const { return (Min + Max) * 0.5f; }
};

class UMaterial;

class UEngine
{
public:
    BYTE unk_00[0x40];
    UMaterial *DefaultMaterial;                 // +0x40
};
extern UEngine *GEngine;                        // 0x10cc28ac

class AActor
{
public:
    virtual void VirtualSlot00(); virtual void VirtualSlot01(); virtual void VirtualSlot02();
    virtual void VirtualSlot03(); virtual void VirtualSlot04(); virtual void VirtualSlot05();
    virtual void VirtualSlot06(); virtual void VirtualSlot07(); virtual void VirtualSlot08();
    virtual void VirtualSlot09(); virtual void VirtualSlot10(); virtual void VirtualSlot11();
    virtual void VirtualSlot12(); virtual void VirtualSlot13(); virtual void VirtualSlot14();
    virtual void VirtualSlot15(); virtual void VirtualSlot16(); virtual void VirtualSlot17();
    virtual void VirtualSlot18(); virtual void VirtualSlot19(); virtual void VirtualSlot20();
    virtual void VirtualSlot21(); virtual void VirtualSlot22(); virtual void VirtualSlot23();
    virtual void VirtualSlot24(); virtual void VirtualSlot25(); virtual void VirtualSlot26();
    virtual void VirtualSlot27(); virtual void VirtualSlot28(); virtual void VirtualSlot29();
    virtual void VirtualSlot30(); virtual void VirtualSlot31(); virtual void VirtualSlot32();
    virtual void VirtualSlot33(); virtual void VirtualSlot34(); virtual void VirtualSlot35();
    virtual void VirtualSlot36(); virtual void VirtualSlot37();
    virtual UMaterial *GetSkin(INT Index);      // +0x98
};

struct FStaticMeshMaterial
{
    UMaterial *Material;                        // +0x00
    BYTE unk_04[0x08];
};

template<class T> class TArray
{
public:
    void *Data;
    INT ArrayNum;
    INT ArrayMax;

    T &operator()(INT Index) { return ((T *)Data)[Index]; }
};

class UStaticMesh
{
public:
    BYTE unk_00[0xdc];
    TArray<FStaticMeshMaterial> Materials;      // +0xdc

    // FAKEMATCH: the original is a plain inline member; retail's inliner expanded it in the point
    // check, where this link would call it.
    __forceinline UMaterial *GetSkin(AActor *Owner, INT Index)
    {
        UMaterial *Skin = Owner->GetSkin(Index);
        if (Skin)
            return Skin;
        else if (Materials(Index).Material)
            return Materials(Index).Material;
        else
            return GEngine->DefaultMaterial;
    }
};

struct FCheckResult
{
    FCheckResult *Next;                         // +0x00
    AActor *Actor;                              // +0x04
    FVector Location;                           // +0x08
    FVector Normal;                             // +0x14
    UStaticMesh *Primitive;                     // +0x20
    FLOAT Time;                                 // +0x24
    INT Item;                                   // +0x28
    UMaterial *Material;                        // +0x2c
    INT MaterialIndex;                          // +0x30
};

struct FStaticMeshCollisionNode
{
    SWORD TriangleIndex;                        // +0x00
    SWORD CoplanarNode;                         // +0x02
    SWORD Children[2];                          // +0x04, behind and in front of the plane
    DWORD PackedBox;                            // +0x08
};

struct FStaticMeshCollisionTriangle
{
    SWORD VertexIndices[3];                     // +0x00
    SWORD MaterialIndex;                        // +0x06
};

struct FStaticMeshVertex
{
    FVector Position;                           // +0x00
    FVector Normal;                             // +0x0c
};

extern INT GCollisionCheckTag;                  // 0x10c92294
extern INT GTriangleCheckTags[];                // 0x10c8bc10

struct FStaticMeshCollisionCheck
{
    FCheckResult *Result;                       // +0x00
    AActor *Owner;                              // +0x04
    UStaticMesh *StaticMesh;                    // +0x08
    FStaticMeshCollisionNode *Nodes;            // +0x0c
    FPlane *Planes;                             // +0x10
    FStaticMeshCollisionTriangle *Triangles;    // +0x14
    FStaticMeshVertex *Vertices;                // +0x18
};

struct FStaticMeshPointCheck : public FStaticMeshCollisionCheck
{
    FVector LocalLocation;                      // +0x1c
    FVector LocalExtent;                        // +0x28
    FMatrix LocalToWorld;                       // +0x34
    FLOAT BestDepth;                            // +0x74

    UBOOL CheckNode(INT NodeIndex, const FBox *Box);
};

struct FStaticMeshLineCheck : public FStaticMeshCollisionCheck
{
    FVector LocalStart;                         // +0x1c
    FVector LocalEnd;                           // +0x28
    FVector LocalDir;                           // +0x34
    FVector LocalOneOverDir;                    // +0x40
    FMatrix LocalToWorld;                       // +0x4c

    UBOOL CheckNode(INT NodeIndex, const FBox *Box);
};

struct FStaticMeshExtentLineCheck : public FStaticMeshCollisionCheck
{
    FVector LocalStart;                         // +0x1c
    FVector LocalEnd;                           // +0x28
    FVector LocalDir;                           // +0x34
    FVector LocalOneOverDir;                    // +0x40
    FVector LocalExtent;                        // +0x4c
    FVector Start;                              // +0x58
    FVector Extent;                             // +0x64
    FVector Delta;                              // +0x70
    FMatrix LocalToWorld;                       // +0x7c

    UBOOL CheckNode(INT NodeIndex, const FBox *Box);
};

// BoxPushOut -- half size of a box along a plane normal; Abs() clears the sign bit.
inline FLOAT BoxPushOut(const FVector &Normal, const FVector &Size)
{
    FLOAT PX = Normal.X * Size.X;
    FLOAT PY = Normal.Y * Size.Y;
    FLOAT PZ = Normal.Z * Size.Z;
    *(DWORD *)&PX &= 0x7fffffff;
    *(DWORD *)&PY &= 0x7fffffff;
    *(DWORD *)&PZ &= 0x7fffffff;
    return PX + PY + PZ;
}

// FCylinderPushOut (0x14a0b0).
inline FLOAT FCylinderPushOut(const FVector &Normal, FLOAT Radius, FLOAT HalfHeight)
{
    FLOAT Z = Normal.Z;
    FLOAT Y2 = Square(Normal.Y);
    FLOAT X2 = Square(Normal.X);
    if (Square(Z) + X2 + Y2 < 0.001f)
        return 0.f;

    if (Abs(Normal.Z) <= 0.99999f)
    {
        FLOAT RadialX2 = X2;
        FLOAT RadialY2 = Y2;
        FLOAT Scale = (1.f / (FLOAT)sqrt(RadialX2 + RadialY2)) * Radius;
        return (FLOAT)((Scale * RadialY2) + (Scale * RadialX2) + Abs(Normal.Z) * HalfHeight);
    }
    return HalfHeight;
}

// ExpandPlaneByCylinder (0x146a50).
inline FPlane ExpandPlaneByCylinder(const FPlane &Plane, const FVector &Extent)
{
    FLOAT PushOut = FCylinderPushOut(Plane, Extent.X, Extent.Z);
    FPlane Result;
    Result.X = Plane.X;
    Result.Y = Plane.Y;
    Result.Z = Plane.Z;
    Result.W = Plane.W + PushOut;
    return Result;
}

FVector FLinePlaneIntersection(const FVector &Point1, const FVector &Point2, const FPlane &Plane);
void DecompressBoundingBox(const FBox &Parent, DWORD Packed, FBox &OutBox);
void FindMinMax(FLOAT X0, FLOAT X1, FLOAT X2, FLOAT &OutMin, FLOAT &OutMax);
UBOOL FLineBoxIntersection(
    const FBox &Box,
    const FVector &Start,
    const FVector &End,
    const FVector &Direction,
    const FVector &OneOverDirection);
UBOOL TestSeparatingPlane(
    const FPlane &Plane,
    const FVector &Start,
    const FVector &Delta,
    const FVector &Extent,
    FLOAT &T0,
    FLOAT &T1,
    FVector &HitNormal,
    UBOOL &bHit);
UBOOL TestBoxAxes(
    const FBox &Box,
    const FVector &Start,
    const FVector &Delta,
    const FVector &Extent,
    const FVector &StartToCenter,
    FLOAT &T0,
    FLOAT &T1,
    FVector &HitNormal,
    UBOOL &bHit);
UBOOL PointTriangleCheck(
    const FVector &V0,
    const FVector &V1,
    const FVector &V2,
    const FVector &Center,
    const FVector &Extent);
UBOOL ExtentLineTriangleCheck(
    const FVector &Start,
    const FVector &Extent,
    const FVector &Delta,
    FLOAT &T0,
    FLOAT &T1,
    FVector &HitNormal,
    const FVector &V0,
    const FVector &V1,
    const FVector &V2);

#endif
