// versus_core_natives_quats.cpp -- the native of Core.Object that turns an axis and an angle into
// a quaternion
#include "versus_core_natives.h"

extern "C" double __cdecl cos(double X);
extern "C" double __cdecl sqrt(double X);
extern "C" double __cdecl fabs(double X);

#define PI 3.1415926535897932f

inline INT appTrunc(FLOAT F) { return (INT)F; }
inline FLOAT appCos(FLOAT Value) { return (FLOAT)cos(Value); }
inline FLOAT appSqrt(FLOAT Value) { return (FLOAT)sqrt(Value); }
inline FLOAT Abs(FLOAT Value) { return (FLOAT)fabs(Value); }
template <class T> inline T Sign(const T A)
{
    return A < (T)0 ? (T)-1 : A > (T)0 ? (T)1 : (T)0;
}

// UObject::execQuatFromAxisAndAngle
void UObject::execQuatFromAxisAndAngle(FFrame &Stack, RESULT_DECL)
{
    P_GET_VECTOR(Axis);
    P_GET_FLOAT(Angle);
    P_FINISH;

    FLOAT HalfAngle = 0.5f * Angle;
    FLOAT Reduced = HalfAngle - (2.0f * PI) * appTrunc(HalfAngle * (0.5f / PI));
    FLOAT CosA = appCos(HalfAngle);
    FLOAT SinSign = Abs(Reduced) < PI ? Sign(Reduced) : -Sign(Reduced);
    FLOAT SinA = SinSign * appSqrt(1.0f - CosA * CosA);
    FVector Unit = Axis.SafeNormal();
    *(FQuat *)Result = FQuat(Unit.X * SinA, Unit.Y * SinA, Unit.Z * SinA, CosA);
}

// Scaffolding for the link, not part of the unit.
void Driver_quats(Native *Out)
{
    Escape(GNatives);
    *Out++ = &UObject::execQuatFromAxisAndAngle;
}
