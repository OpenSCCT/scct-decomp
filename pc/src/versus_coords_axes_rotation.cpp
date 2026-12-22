// versus_coords_axes_rotation.cpp -- FCoords::OrthoRotation: the rotation a set of axes stands for

typedef int INT;
typedef float FLOAT;

extern "C" double __cdecl sqrt(double);
extern "C" double __cdecl atan2(double, double);
#pragma intrinsic(sqrt, atan2)

#define PI (3.1415926535897932f)

inline FLOAT appSqrt(FLOAT F) { return (FLOAT)sqrt(F); }
inline FLOAT appAtan2(FLOAT Y, FLOAT X) { return (FLOAT)atan2(Y, X); }
inline FLOAT Square(FLOAT F) { return F * F; }

struct FVector {
    FLOAT X, Y, Z;

    FVector() {}
    FVector(const FVector &V) : X(V.X), Y(V.Y), Z(V.Z) {}
    FLOAT operator|(const FVector &V) const { return X * V.X + Y * V.Y + Z * V.Z; }
};

// Angles in units of 1/65536 of a turn.
struct FRotator {
    INT Pitch, Yaw, Roll;

    FRotator() {}
    FRotator(INT InPitch, INT InYaw, INT InRoll) : Pitch(InPitch), Yaw(InYaw), Roll(InRoll) {}
};

struct FCoords {
    FVector Origin;
    FVector XAxis;
    FVector YAxis;
    FVector ZAxis;

    FCoords() {}
    FCoords operator/(const FRotator &Rot) const;
    FRotator OrthoRotation() const;
};

// Global math table; the unit coordinates are its first member.
struct FGlobalMath {
    FCoords UnitCoords;
};
extern FGlobalMath GMath;

// FCoords::OrthoRotation: the pitch and yaw of the X axis, then the roll left between the other two
// axes and those of the unit coordinates turned by that pitch and yaw.
__declspec(noinline) FRotator FCoords::OrthoRotation() const
{
    FRotator R((INT)(appAtan2(XAxis.Z, appSqrt((Square(XAxis.X)) + Square(XAxis.Y)))
                     * (32768.f / PI)),
               (INT)(appAtan2(XAxis.Y, XAxis.X) * (32768.f / PI)), 0);
    FCoords S = GMath.UnitCoords / R;
    R.Roll = (INT)(appAtan2(ZAxis | S.YAxis, YAxis | S.YAxis) * (32768.f / PI));
    return R;
}

// Scaffolding for the link, not part of the unit.
void Driver_OrthoRotation(FRotator *Out, const FCoords *C)
{
    Out[0] = C[0].OrthoRotation();
    Out[1] = C[1].OrthoRotation();
}
