// versus_model_hull_check.h -- BSP model collision against the convex hulls of the nodes (Versus)
//
// Types used by the UModel point and line checks at 0x140e80-0x142fff. The names here are not
// evidence: no string, script package or symbol list shows ChildOutside, FBoxPushOut,
// TransformByUsingAdjointT or TransposeAdjoint, and where they were taken from is not recorded.
// IsDividing, the node flags and the hull constants are invented from what the code does with them,
// as are the check classes and their members in versus_model_hull_check.cpp.
#ifndef VERSUS_MODEL_HULL_CHECK_H
#define VERSUS_MODEL_HULL_CHECK_H

typedef unsigned char BYTE;
typedef signed short SWORD;
typedef int INT;
typedef unsigned long DWORD;
typedef float FLOAT;
typedef double DOUBLE;
typedef DWORD UBOOL;

#define INDEX_NONE (-1)
#define ARRAY_COUNT(Array) (sizeof(Array) / sizeof((Array)[0]))

extern "C" DOUBLE __cdecl sqrt(DOUBLE X);
#pragma intrinsic(sqrt)

struct FVector {
    FLOAT X, Y, Z;

    FVector() {}
    FVector(FLOAT InX, FLOAT InY, FLOAT InZ) : X(InX), Y(InY), Z(InZ) {}
    FVector(const FVector &V) : X(V.X), Y(V.Y), Z(V.Z) {}

    FVector operator+(const FVector &V) const { return FVector(X + V.X, Y + V.Y, Z + V.Z); }
    FVector operator-(const FVector &V) const { return FVector(X - V.X, Y - V.Y, Z - V.Z); }
    FVector operator*(FLOAT Scale) const { return FVector(X * Scale, Y * Scale, Z * Scale); }
    FLOAT operator|(const FVector &V) const { return X * V.X + Y * V.Y + Z * V.Z; }
    FVector operator^(const FVector &V) const
    {
        return FVector(Y * V.Z - Z * V.Y, Z * V.X - X * V.Z, X * V.Y - Y * V.X);
    }
    UBOOL operator==(const FVector &V) const { return X == V.X && Y == V.Y && Z == V.Z; }
    FVector operator*=(FLOAT Scale)
    {
        X *= Scale;
        Y *= Scale;
        Z *= Scale;
        return *this;
    }
    FVector SafeNormal() const;
};

inline FVector operator*(FLOAT Scale, const FVector &V)
{
    return FVector(Scale * V.X, Scale * V.Y, Scale * V.Z);
}

__declspec(dllimport) extern const FVector GMath_Zero;  // through the pointer at 0x10ccacc0
__declspec(dllimport) extern const FVector GMath_UnitX; // through the pointer at 0x10ccacc4

struct FMatrix;

struct FPlane : public FVector {
    FLOAT W;

    FPlane() {}
    FPlane(FLOAT InX, FLOAT InY, FLOAT InZ, FLOAT InW) : FVector(InX, InY, InZ), W(InW) {}
    FPlane(const FVector &V, FLOAT InW) : FVector(V), W(InW) {}
    FPlane(const FVector &Base, const FVector &Normal) : FVector(Normal), W(Base | Normal) {}

    FLOAT PlaneDot(const FVector &P) const { return X * P.X + Y * P.Y + Z * P.Z - W; }
    FPlane Flip() const { return FPlane(-X, -Y, -Z, -W); }
    FPlane TransformByUsingAdjointT(const FMatrix &M, const FMatrix &TA) const;
};

struct FMatrix {
    FLOAT M[4][4];

    FMatrix() {}
    FPlane TransformFPlane(const FPlane &P) const;
    FVector TransformFVector(const FVector &V) const { return TransformFPlane(FPlane(V, 1.f)); }
    FPlane TransformNormal(const FVector &V) const { return TransformFPlane(FPlane(V, 0.f)); }
    FLOAT Determinant() const;
    FMatrix TransposeAdjoint() const;
};

extern FMatrix GIdentityMatrix;

struct FBox {
    FVector Min, Max;

    FBox() : Min(GMath_UnitX), Max(GMath_Zero) {}
    FBox(const FVector &A, const FVector &B)
    {
        Min = GMath_UnitX;
        Max = GMath_Zero;
        *this += A;
        *this += B;
    }
    FBox &operator+=(const FVector &Other);
};

class AActor {
public:
    FMatrix &LocalToWorld(FMatrix &Result) const;
};

template <class T> class TArray {
public:
    T *Data;
    INT ArrayNum;
    INT ArrayMax;

    INT Num() const { return ArrayNum; }
    T &operator()(INT i) { return Data[i]; }
    const T &operator()(INT i) const { return Data[i]; }
};

class UMaterial;

struct FBspSurf {
    FPlane Plane;            // 0x00
    UMaterial *Material;     // 0x10
    BYTE unk_14[0x18];       // 0x14
};

// Bits of NodeFlags that keep a node from dividing solid from empty space. Their own meaning is
// open.
enum {
    NODEFLAG_Unk01 = 0x01,
    NODEFLAG_Unk20 = 0x20
};

struct FBspNode {
    FPlane Plane;            // 0x00
    BYTE unk_10[0x18];       // 0x10
    INT iVertPool;           // 0x28
    INT iSurf;               // 0x2c
    INT iChild[2];           // 0x30, back then front
    INT iPlane;              // 0x38
    BYTE unk_3c[0x18];       // 0x3c
    SWORD iCollisionBound;   // 0x54
    BYTE unk_56[4];          // 0x56
    BYTE NumVertices;        // 0x5a
    BYTE NodeFlags;          // 0x5b

    UBOOL IsDividing(DWORD ExtraFlags = 0) const
    {
        return NumVertices > 0 && !(NodeFlags & (NODEFLAG_Unk20 | NODEFLAG_Unk01 | ExtraFlags));
    }
    UBOOL ChildOutside(INT Child, UBOOL Outside, DWORD ExtraFlags = 0) const
    {
        return Child ? (Outside || IsDividing(ExtraFlags)) : (Outside && !IsDividing(ExtraFlags));
    }
};

class UPrimitive {
public:
    BYTE unk_00[0x54];
};

struct FCheckResult {
    FCheckResult *Next;      // 0x00
    AActor *Actor;           // 0x04
    FVector Location;        // 0x08
    FVector Normal;          // 0x14
    UPrimitive *Primitive;   // 0x20
    FLOAT Time;              // 0x24
    INT Item;                // 0x28
    UMaterial *Material;     // 0x2c
};

class UModel : public UPrimitive {
public:
    TArray<FBspNode> Nodes;      // 0x54
    BYTE unk_60[4];              // 0x60
    TArray<SWORD> Verts;         // 0x64
    BYTE unk_70[0x14];           // 0x70
    TArray<FVector> Points;      // 0x84
    BYTE unk_90[4];              // 0x90
    TArray<FBspSurf> Surfs;      // 0x94
    BYTE unk_a0[0x10];           // 0xa0
    TArray<INT> LeafHulls;       // 0xb0
    BYTE unk_bc[0x48];           // 0xbc
    UBOOL RootOutside;           // 0x104

    UBOOL PointCheck(FCheckResult &Result, AActor *Owner, const FVector &Location,
                     const FVector &Extent, DWORD ExtraNodeFlags);
};

inline FLOAT FBoxPushOut(const FVector &Normal, const FVector &Size)
{
    FLOAT X = Normal.X * Size.X;
    FLOAT Y = Normal.Y * Size.Y;
    FLOAT Z = Normal.Z * Size.Z;
    *(DWORD *)&X &= 0x7fffffff;
    *(DWORD *)&Y &= 0x7fffffff;
    *(DWORD *)&Z &= 0x7fffffff;
    return X + Y + Z;
}

enum { MAX_HULL_PLANES = 64, HULL_FLIPPED = 0x40000000 };

#endif
