// coords_scale.cpp -- applying a scale to a coordinate system
#include "../build.h"
#include "../../unreal_types.h"
#include "core_math.h"

FLOAT UnnamedDeadZone_86560(FLOAT Sheer);

// FCoords::operator*= (0x86410): shears the axes, then scales them and divides the origin.
FCoords &FCoords::operator*=(const FScale &Scale)
{
    // Apply sheering.
    FLOAT Sheer = (UnnamedDeadZone_86560(Scale.SheerRate));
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
