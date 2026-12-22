// versus_coords_transform_link.cpp -- coordinate system helpers, linked in as context
//
// Never a unit of its own. Callers pass these functions their arguments in the registers that
// link-time code generation chose. The bodies follow the recorded unit at 0x503c0 and the retail
// code at 0x50770; noinline stands for the callers this link does not have.
#include "versus_coords_transform.h"

extern "C" double __cdecl sqrt(double);
extern "C" double __cdecl atan2(double, double);
#pragma intrinsic(sqrt, atan2)

#define PI 3.1415926535897932f

inline FLOAT appSqrt(FLOAT Value) { return (FLOAT)sqrt(Value); }
inline FLOAT appAtan2(FLOAT Y, FLOAT X) { return (FLOAT)atan2(Y, X); }
inline FLOAT Square(FLOAT Value) { return Value * Value; }

// The copy of ASMTransformVector at 0x40ab0.
void TransformVectorOutOfLine(const FCoords &Coords, const FVector &InVector, FVector &OutVector);

inline FVector Transformed(const FVector &V, const FCoords &Coords)
{
    FVector Temp;
    TransformVectorOutOfLine(Coords, V, Temp);
    return Temp;
}

__declspec(noinline) FCoords FCoords::ApplyPivot(const FCoords &CoordsB) const
{
    FCoords Temp;
    Temp.Origin = CoordsB.Origin + Transformed(Origin, CoordsB);
    Temp.XAxis = Transformed(CoordsB.XAxis, *this);
    Temp.YAxis = Transformed(CoordsB.YAxis, *this);
    Temp.ZAxis = Transformed(CoordsB.ZAxis, *this);
    return Temp;
}

__declspec(noinline) FRotator FCoords::OrthoRotation() const
{
    FRotator R((INT)(appAtan2(XAxis.Z, appSqrt(Square(XAxis.X) + Square(XAxis.Y)))
                     * (32768.f / PI)),
               (INT)(appAtan2(XAxis.Y, XAxis.X) * (32768.f / PI)), 0);
    INT Pitch = R.Pitch, Yaw = R.Yaw;
    FCoords S = GMath.UnitCoords / R;
    FRotator Out(Pitch, Yaw,
                 (INT)(appAtan2(ZAxis | S.YAxis, YAxis | S.YAxis) * (32768.f / PI)));
    return Out;
}
