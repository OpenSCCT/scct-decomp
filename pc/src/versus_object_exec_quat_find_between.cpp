// versus_object_exec_quat_find_between.cpp -- UObject::execQuatFindBetween, the script native
// Object.QuatFindBetween (Core)
//
// Versus RVA 0x47fa0. Built as its Core neighbours are (VC7.0 /GL, /LTCG).
#include "versus_build.h"
#include "unreal_types.h"
#include "versus_core_math.h"

#define RESULT_DECL void *const Result

extern "C" double __cdecl sqrt(double);
extern "C" double __cdecl cos(double);
extern "C" double __cdecl fabs(double);
extern "C" double __cdecl asin(double);
#pragma intrinsic(sqrt, cos, fabs, asin)

#define PI 3.1415926535897932f
#define KINDA_SMALL_NUMBER 1.e-4f

inline FLOAT appCos(FLOAT F) { return (FLOAT)cos(F); }
inline FLOAT appAsin(FLOAT F) { return (FLOAT)asin(F); }
inline INT appTrunc(FLOAT F) { return (INT)F; } // _ftol at 0x10b83aa0
inline FLOAT Abs(FLOAT A) { return (FLOAT)fabs(A); }

class UObject;
struct FFrame;

typedef void (UObject::*Native)(FFrame &Stack, RESULT_DECL);
extern Native GNatives[];

// Sine and cosine of an angle in radians; the sine comes from the cosine. The name is invented.
__forceinline void SinCosRadians(FLOAT A, FLOAT &S, FLOAT &C)
{
    FLOAT Wrapped = A - appTrunc(A * (1.f / (2.f * PI))) * (2.f * PI);
    C = appCos(A);
    FLOAT Sign;
    if (Abs(Wrapped) < PI)
        Sign = Wrapped < 0.f ? -1.f : (Wrapped > 0.f ? 1.f : 0.f);
    else
        Sign = -(Wrapped < 0.f ? -1.f : (Wrapped > 0.f ? 1.f : 0.f));
    S = appSqrt(1.f - C * C) * Sign;
}

class UObject {
public:
    void execQuatFindBetween(FFrame &Stack, RESULT_DECL);
};

struct FFrame {
    void *VfTable;
    void *Node;                 // +0x04
    UObject *Object;            // +0x08
    BYTE *Code;                 // +0x0c

    __forceinline void Step(UObject *Context, RESULT_DECL)
    {
        INT B = *Code++;
        (Context->*GNatives[B])(*this, Result);
    }
};

#define P_GET_VECTOR(Var) FVector Var; Stack.Step(Stack.Object, &Var)
#define P_FINISH Stack.Code++

// UObject::execQuatFindBetween (RVA 0x47fa0): the rotation that turns A towards B, about
// their cross product.
void UObject::execQuatFindBetween(FFrame &Stack, RESULT_DECL)
{
    P_GET_VECTOR(A);
    P_GET_VECTOR(B);
    P_FINISH;

    FVector Cross = A ^ B;
    FLOAT CrossMag = Cross.Size();

    if (CrossMag < KINDA_SMALL_NUMBER) {
        *(FQuat *)Result = FQuat(0.f, 0.f, 0.f, 1.f);
        return;
    }

    FLOAT Angle = appAsin(CrossMag);
    FLOAT Dot = A | B;
    if (Dot < 0.f)
        Angle = PI - Angle;

    FLOAT SinHalfAng, CosHalfAng;
    SinCosRadians(0.5f * Angle, SinHalfAng, CosHalfAng);
    FVector Axis = Cross / CrossMag;

    *(FQuat *)Result = FQuat(SinHalfAng * Axis.X, SinHalfAng * Axis.Y, SinHalfAng * Axis.Z,
                             CosHalfAng);
}

// Scaffolding for the link, not part of the unit: retail reaches the native through the
// native table, and GNatives has its address taken elsewhere.
void Escape(void *);
extern "C" void Driver_47fa0(Native *Out)
{
    *Out = &UObject::execQuatFindBetween;
    Escape(GNatives);
}
