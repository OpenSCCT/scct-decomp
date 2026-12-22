// versus_projector_primitive_point_check.cpp -- UProjectorPrimitive: whether a box touches the
// volume a projector lights (Versus)
typedef unsigned char BYTE;
typedef int INT;
typedef unsigned long DWORD;
typedef unsigned long UBOOL;
typedef float FLOAT;

struct FVector {
    FLOAT X, Y, Z;

    FVector() {}
    FVector(const FVector &V) : X(V.X), Y(V.Y), Z(V.Z) {}
    FVector(FLOAT InX, FLOAT InY, FLOAT InZ) : X(InX), Y(InY), Z(InZ) {}
    FVector operator+(const FVector &V) const { return FVector(X + V.X, Y + V.Y, Z + V.Z); }
    FVector operator-(const FVector &V) const { return FVector(X - V.X, Y - V.Y, Z - V.Z); }
};

struct FPlane : public FVector {
    FLOAT W;

    FPlane(const FVector &V, FLOAT InW) : FVector(V), W(InW) {}
    FLOAT PlaneDot(const FVector &P) const { return X * P.X + Y * P.Y + Z * P.Z - W; }
};

struct FBox {
    FVector Min;
    FVector Max;
};

struct FRotator {
    INT Pitch, Yaw, Roll;

    FVector Vector() const;
};

struct FCoords {
    FVector Origin;
    FVector XAxis;
    FVector YAxis;
    FVector ZAxis;

    FCoords operator/(const FRotator &Rot) const;
};

struct FGlobalMath {
    FCoords UnitCoords;
};

extern FGlobalMath GMath;
extern const FVector &GMath_UnitX;
extern const FVector &GMath_UnitY;
extern const FVector &GMath_UnitZ;

// The direction a rotation faces.
inline FVector FRotator::Vector() const { return (GMath.UnitCoords / *this).XAxis; }

// How far a box of the given half size reaches along a plane's normal.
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

class AActor {
public:
    BYTE unk_00[0xe0];
    FRotator Rotation;          // 0xe0
    BYTE unk_ec[0x2f8 - 0xec];
};

class AProjector : public AActor {
public:
    FPlane FrustumPlanes[6];    // 0x2f8
    BYTE unk_358[0x444 - 0x358];
    FBox Box;                   // 0x444
};

struct FCheckResult {
    FCheckResult *Next;
    AActor *Actor;
    FVector Location;
    FVector Normal;
};

// Only the one method. UPrimitive's vtable has it in slot 22.
class UProjectorPrimitive {
public:
    virtual UBOOL PointCheck(FCheckResult &Result, AActor *Owner, const FVector &Location,
                             const FVector &Extent, DWORD ExtraNodeFlags);
};

// UProjectorPrimitive::PointCheck: returns 0 when Location lies inside the frustum planes and the
// bounding box of the projector, both grown by Extent.
UBOOL UProjectorPrimitive::PointCheck(FCheckResult &Result, AActor *Owner, const FVector &Location,
                                      const FVector &Extent, DWORD ExtraNodeFlags)
{
    AProjector *Projector = (AProjector *)Owner;

    for (INT PlaneIndex = 0; PlaneIndex < 6; PlaneIndex++) {
        FLOAT Distance = Projector->FrustumPlanes[PlaneIndex].PlaneDot(Location);
        FLOAT PushOut = FBoxPushOut(Projector->FrustumPlanes[PlaneIndex], Extent);
        if (Distance < -PushOut)
            return 1;
    }

    FVector Min = Projector->Box.Min - Extent;
    FVector Max = Projector->Box.Max + Extent;
    FVector Axes[3] = { GMath_UnitX, GMath_UnitY, GMath_UnitZ };
    for (INT Axis = 0; Axis < 3; Axis++) {
        FPlane Plane(Axes[Axis], (&Min.X)[Axis]);
        if (Plane.PlaneDot(Location) < 0.f)
            return 1;
        (&Plane.X)[Axis] = -(&Plane.X)[Axis];
        Plane.W = -(&Max.X)[Axis];
        if (Plane.PlaneDot(Location) < 0.f)
            return 1;
    }

    Result.Actor = Owner;
    Result.Normal = Owner->Rotation.Vector();
    Result.Location = Location;
    return 0;
}
