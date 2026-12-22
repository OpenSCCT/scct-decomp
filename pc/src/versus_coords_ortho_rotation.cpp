// versus_coords_ortho_rotation.cpp -- FCoords::OrthoRotation (0x50770), linked in as context
//
// Never a unit of its own: the body differs from the executable in one store. Its callers take the
// register convention the link gives it. The script package names the native OrthoRotation, which
// does the same; the names of the math types and helpers are not in the executable.

typedef int INT;
typedef float FLOAT;

extern "C" double __cdecl sqrt(double);
extern "C" double __cdecl atan2(double, double);
#pragma intrinsic(sqrt, atan2)

#define PI (3.1415926535897932f)

inline FLOAT appSqrt(FLOAT F) { return (FLOAT)sqrt(F); }
inline FLOAT appAtan2(FLOAT Y, FLOAT X) { return (FLOAT)atan2(Y, X); }
inline FLOAT Square(FLOAT F) { return F * F; }

struct FCoords;

struct FVector
{
    FLOAT X, Y, Z;
    FVector() {}
    FVector(FLOAT InX, FLOAT InY, FLOAT InZ) : X(InX), Y(InY), Z(InZ) {}
    FVector(const FVector &V) : X(V.X), Y(V.Y), Z(V.Z) {}

    FLOAT operator|(const FVector &V) const { return X * V.X + Y * V.Y + Z * V.Z; }
    FVector TransformVectorBy(const FCoords &Coords) const;
};

struct FRotator
{
    INT Pitch, Yaw, Roll;
    FRotator() {}
    FRotator(INT InPitch, INT InYaw, INT InRoll) : Pitch(InPitch), Yaw(InYaw), Roll(InRoll) {}
};

struct FCoords
{
    FVector Origin;
    FVector XAxis;
    FVector YAxis;
    FVector ZAxis;
    FCoords() {}
    FCoords(const FVector &InOrigin, const FVector &InX, const FVector &InY, const FVector &InZ)
        : Origin(InOrigin), XAxis(InX), YAxis(InY), ZAxis(InZ) {}
    FCoords operator/(const FRotator &Rot) const;
    FRotator OrthoRotation() const;
};

// Global math table (GMath at 0x10ccac00); UnitCoords is its first member.
struct FGlobalMath
{
    FCoords UnitCoords;
};
extern FGlobalMath GMath;

// RVA 0x40ab0 (item 0154).
void TransformVector_40ab0(const FCoords &Coords, const FVector &V, FVector &Result);

// RVA 0x40b60 (item 0154); retail inlines it under LTCG.
FVector FVector::TransformVectorBy(const FCoords &Coords) const
{
    FVector Result;
    TransformVector_40ab0(Coords, *this, Result);
    return Result;
}

// FCoords::OrthoRotation (0x50770): the pitch and yaw of the X axis, then the roll that is left
// between the other two axes and those of the turned coordinates.
// FAKEMATCH: the original is 0x50770; this body differs from it in one store.
__declspec(noinline) FRotator FCoords::OrthoRotation() const
{
    FRotator R((INT)(appAtan2(XAxis.Z, appSqrt((Square(XAxis.X)) + Square(XAxis.Y)))
                     * (32768.f / PI)),
               (INT)(appAtan2(XAxis.Y, XAxis.X) * (32768.f / PI)), 0);
    INT Pitch = R.Pitch, Yaw = R.Yaw;
    FCoords S = GMath.UnitCoords / R;
    FRotator Out(Pitch, Yaw,
                 (INT)(appAtan2(ZAxis | S.YAxis, YAxis | S.YAxis) * (32768.f / PI)));
    return Out;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_50770(FRotator *Out, const FCoords *C) { Escape(&GMath); *Out = C->OrthoRotation(); }
