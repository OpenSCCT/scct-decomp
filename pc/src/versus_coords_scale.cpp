// versus_coords_scale.cpp -- applying a scale to a coordinate system
#include "versus_build.h"
#include "unreal_types.h"

struct FVector {
    FLOAT X, Y, Z;

    FVector() {}
    FVector(FLOAT InX, FLOAT InY, FLOAT InZ) : X(InX), Y(InY), Z(InZ) {}
    FVector(const FVector &V) { *this = V; }
    FVector &operator*=(const FVector &V) {
        X *= V.X;
        Y *= V.Y;
        Z *= V.Z;
        return *this;
    }
};

enum ESheerAxis {
    SHEER_None, SHEER_XY, SHEER_XZ, SHEER_YX, SHEER_YZ, SHEER_ZX, SHEER_ZY
};

struct FScale {
    FVector Scale;
    FLOAT SheerRate;
    BYTE SheerAxis;

    FScale(const FVector &InScale, FLOAT InSheerRate, ESheerAxis InSheerAxis)
        : Scale(InScale), SheerRate(InSheerRate), SheerAxis(InSheerAxis) {}
};

struct FCoords {
    FVector Origin;
    FVector XAxis;
    FVector YAxis;
    FVector ZAxis;

    FCoords() {}
    FCoords(const FVector &InOrigin, const FVector &InX, const FVector &InY, const FVector &InZ)
        : Origin(InOrigin), XAxis(InX), YAxis(InY), ZAxis(InZ) {}

    FCoords &operator*=(const FCoords &TransformCoords);
    FCoords &operator*=(const FScale &Scale);
};

struct FGlobalMath {
    FCoords UnitCoords;
    FScale UnitScale;
    FCoords ViewCoords;

    FGlobalMath();
};

extern FGlobalMath GMath;

FLOAT UnnamedDeadZone_86560(FLOAT Sheer);

// FCoords::operator*= (0x86410): shears the axes, then scales them and divides the origin.
FCoords &FCoords::operator*=(const FScale &Scale)
{
    // Apply sheering.
    FLOAT Sheer = UnnamedDeadZone_86560(Scale.SheerRate);
    FCoords TempCoords = GMath.UnitCoords;
    switch (Scale.SheerAxis) {
    case SHEER_XY: TempCoords.XAxis.Y = Sheer; break;
    case SHEER_XZ: TempCoords.XAxis.Z = Sheer; break;
    case SHEER_YX: TempCoords.YAxis.X = Sheer; break;
    case SHEER_YZ: TempCoords.YAxis.Z = Sheer; break;
    case SHEER_ZX: TempCoords.ZAxis.X = Sheer; break;
    case SHEER_ZY: TempCoords.ZAxis.Y = Sheer; break;
    default: break;
    }
    *this *= TempCoords;

    // Apply scaling.
    XAxis *= Scale.Scale;
    YAxis *= Scale.Scale;
    ZAxis *= Scale.Scale;
    Origin.X /= Scale.Scale.X;
    Origin.Y /= Scale.Scale.Y;
    Origin.Z /= Scale.Scale.Z;

    return *this;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_Scale(FCoords *C, const FScale *S) { Escape(&GMath); *C *= *S; }
