// vector_natives.cpp -- vector, rotator and quaternion natives of Core.Object
#include "core_natives.h"

extern "C" double __cdecl cos(double X);
extern "C" double __cdecl fabs(double X);
extern "C" double __cdecl asin(double X);
#pragma intrinsic(cos, fabs, asin)

#define PI 3.1415926535897932f
#define KINDA_SMALL_NUMBER 1.e-4f

inline FLOAT appCos(FLOAT Angle) { return (FLOAT)cos(Angle); }
inline FLOAT appAsin(FLOAT Sine) { return (FLOAT)asin(Sine); }
inline INT appTrunc(FLOAT Value) { return (INT)Value; }
inline FLOAT Abs(FLOAT Value) { return (FLOAT)fabs(Value); }
template<class T> inline T Sign(const T A) { return A < (T)0 ? (T)-1 : A > (T)0 ? (T)1 : (T)0; }

// Sine and cosine of an angle in radians; the sine comes from the cosine. The name is invented.
__forceinline void SinCosRadians(FLOAT Angle, FLOAT &Sine, FLOAT &Cosine)
{
    FLOAT Wrapped = Angle - appTrunc(Angle * (1.f / (2.f * PI))) * (2.f * PI);
    Cosine = appCos(Angle);
    FLOAT SineSign;
    if (Abs(Wrapped) < PI)
        SineSign = Wrapped < 0.f ? -1.f : (Wrapped > 0.f ? 1.f : 0.f);
    else
        SineSign = -(Wrapped < 0.f ? -1.f : (Wrapped > 0.f ? 1.f : 0.f));
    Sine = appSqrt(1.f - Cosine * Cosine) * SineSign;
}

// UObject::execSubtract_VectorVector
void UObject::execSubtract_VectorVector(FFrame &Stack, RESULT_DECL)
{
    P_GET_VECTOR(A);
    P_GET_VECTOR(B);
    P_FINISH;
    *(FVector *)Result = A - B;
}

// UObject::execLessLess_VectorRotator
void UObject::execLessLess_VectorRotator(FFrame &Stack, RESULT_DECL)
{
    P_GET_VECTOR(A);
    P_GET_ROTATOR(B);
    P_FINISH;
    FCoords Coords = GMath.UnitCoords / B;
    *(FVector *)Result = A.TransformVectorBy(Coords);
}

// UObject::execGreaterGreater_VectorRotator
void UObject::execGreaterGreater_VectorRotator(FFrame &Stack, RESULT_DECL)
{
    P_GET_VECTOR(A);
    P_GET_ROTATOR(B);
    P_FINISH;
    FCoords Coords = GMath.UnitCoords * B;
    *(FVector *)Result = A.TransformVectorBy(Coords);
}

// UObject::execNotEqual_VectorVector
void UObject::execNotEqual_VectorVector(FFrame &Stack, RESULT_DECL)
{
    P_GET_VECTOR(A);
    P_GET_VECTOR(B);
    P_FINISH;
    *(UBOOL *)Result = A != B;
}

// UObject::execMultiplyEqual_VectorVector
void UObject::execMultiplyEqual_VectorVector(FFrame &Stack, RESULT_DECL)
{
    P_GET_STRUCT_REF(FVector, A);
    P_GET_VECTOR(B);
    P_FINISH;
    *(FVector *)Result = (*A *= B);
}

// UObject::execDivideEqual_VectorFloat
void UObject::execDivideEqual_VectorFloat(FFrame &Stack, RESULT_DECL)
{
    P_GET_STRUCT_REF(FVector, A);
    P_GET_FLOAT(B);
    P_FINISH;
    *(FVector *)Result = (*A /= B);
}

// UObject::execAddEqual_VectorVector
void UObject::execAddEqual_VectorVector(FFrame &Stack, RESULT_DECL)
{
    P_GET_STRUCT_REF(FVector, A);
    P_GET_VECTOR(B);
    P_FINISH;
    *(FVector *)Result = (*A += B);
}

// UObject::execSubtractEqual_VectorVector
void UObject::execSubtractEqual_VectorVector(FFrame &Stack, RESULT_DECL)
{
    P_GET_STRUCT_REF(FVector, A);
    P_GET_VECTOR(B);
    P_FINISH;
    *(FVector *)Result = (*A -= B);
}

// UObject::execNormal
void UObject::execNormal(FFrame &Stack, RESULT_DECL)
{
    P_GET_VECTOR(A);
    P_FINISH;
    *(FVector *)Result = A.SafeNormal();
}

// UObject::execVRand
void UObject::execVRand(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    *(FVector *)Result = VRand();
}

// UObject::execMultiplyEqual_RotatorFloat
void UObject::execMultiplyEqual_RotatorFloat(FFrame &Stack, RESULT_DECL)
{
    P_GET_STRUCT_REF(FRotator, A);
    P_GET_FLOAT(B);
    P_FINISH;
    *(FRotator *)Result = (*A *= B);
}

// UObject::execDivideEqual_RotatorFloat
void UObject::execDivideEqual_RotatorFloat(FFrame &Stack, RESULT_DECL)
{
    P_GET_STRUCT_REF(FRotator, A);
    P_GET_FLOAT(B);
    P_FINISH;
    *(FRotator *)Result = (*A /= B);
}

// UObject::execAddEqual_RotatorRotator
void UObject::execAddEqual_RotatorRotator(FFrame &Stack, RESULT_DECL)
{
    P_GET_STRUCT_REF(FRotator, A);
    P_GET_ROTATOR(B);
    P_FINISH;
    *(FRotator *)Result = (*A += B);
}

// UObject::execSubtractEqual_RotatorRotator
void UObject::execSubtractEqual_RotatorRotator(FFrame &Stack, RESULT_DECL)
{
    P_GET_STRUCT_REF(FRotator, A);
    P_GET_ROTATOR(B);
    P_FINISH;
    *(FRotator *)Result = (*A -= B);
}

// UObject::execGetAxes
void UObject::execGetAxes(FFrame &Stack, RESULT_DECL)
{
    P_GET_ROTATOR(A);
    P_GET_STRUCT_REF(FVector, X);
    P_GET_STRUCT_REF(FVector, Y);
    P_GET_STRUCT_REF(FVector, Z);
    P_FINISH;

    FCoords Coords = GMath.UnitCoords / A;
    *X = Coords.XAxis;
    *Y = Coords.YAxis;
    *Z = Coords.ZAxis;
}

// UObject::execGetUnAxes
void UObject::execGetUnAxes(FFrame &Stack, RESULT_DECL)
{
    P_GET_ROTATOR(A);
    P_GET_STRUCT_REF(FVector, X);
    P_GET_STRUCT_REF(FVector, Y);
    P_GET_STRUCT_REF(FVector, Z);
    P_FINISH;

    FCoords Coords = GMath.UnitCoords * A;
    *X = Coords.XAxis;
    *Y = Coords.YAxis;
    *Z = Coords.ZAxis;
}

// UObject::execOrthoRotation: the rotation whose axes are the three vectors
void UObject::execOrthoRotation(FFrame &Stack, RESULT_DECL)
{
    P_GET_VECTOR(X);
    P_GET_VECTOR(Y);
    P_GET_VECTOR(Z);
    P_FINISH;
    FCoords Coords(GMath_Zero, X, Y, Z);
    *(FRotator *)Result = Coords.OrthoRotation();
}

// UObject::execQuatProduct
void UObject::execQuatProduct(FFrame &Stack, RESULT_DECL)
{
    P_GET_STRUCT(FQuat, A);
    P_GET_STRUCT(FQuat, B);
    P_FINISH;
    *(FQuat *)Result = A * B;
}

// UObject::execQuatRotateVector
void UObject::execQuatRotateVector(FFrame &Stack, RESULT_DECL)
{
    P_GET_STRUCT(FQuat, A);
    P_GET_VECTOR(B);
    P_FINISH;
    *(FVector *)Result = A.RotateVector(B);
}

// UObject::execAdd_VectorVector
void UObject::execAdd_VectorVector(FFrame &Stack, RESULT_DECL)
{
    P_GET_VECTOR(A);
    P_GET_VECTOR(B);
    P_FINISH;
    *(FVector *)Result = A + B;
}

// UObject::execSubtract_PreVector
void UObject::execSubtract_PreVector(FFrame &Stack, RESULT_DECL)
{
    P_GET_VECTOR(A);
    P_FINISH;
    *(FVector *)Result = -A;
}

// UObject::execMultiply_VectorFloat
void UObject::execMultiply_VectorFloat(FFrame &Stack, RESULT_DECL)
{
    P_GET_VECTOR(A);
    P_GET_FLOAT(B);
    P_FINISH;
    *(FVector *)Result = A * B;
}

// UObject::execMultiply_FloatVector
void UObject::execMultiply_FloatVector(FFrame &Stack, RESULT_DECL)
{
    P_GET_FLOAT(A);
    P_GET_VECTOR(B);
    P_FINISH;
    *(FVector *)Result = A * B;
}

// UObject::execMultiply_VectorVector
void UObject::execMultiply_VectorVector(FFrame &Stack, RESULT_DECL)
{
    P_GET_VECTOR(A);
    P_GET_VECTOR(B);
    P_FINISH;
    *(FVector *)Result = A * B;
}

// UObject::execDivide_VectorFloat
void UObject::execDivide_VectorFloat(FFrame &Stack, RESULT_DECL)
{
    P_GET_VECTOR(A);
    P_GET_FLOAT(B);
    P_FINISH;
    *(FVector *)Result = A / B;
}

// UObject::execCross_VectorVector
void UObject::execCross_VectorVector(FFrame &Stack, RESULT_DECL)
{
    P_GET_VECTOR(A);
    P_GET_VECTOR(B);
    P_FINISH;
    *(FVector *)Result = A ^ B;
}

// UObject::execQuatInvert
void UObject::execQuatInvert(FFrame &Stack, RESULT_DECL)
{
    P_GET_STRUCT(FQuat, A);
    P_FINISH;
    *(FQuat *)Result = FQuat(-A.X, -A.Y, -A.Z, A.W);
}

// UObject::execMultiplyEqual_VectorFloat
void UObject::execMultiplyEqual_VectorFloat(FFrame &Stack, RESULT_DECL)
{
    P_GET_STRUCT_REF(FVector, A);
    P_GET_FLOAT(B);
    P_FINISH;
    *(FVector *)Result = (*A *= B);
}

// UObject::execMirrorVectorByNormal
void UObject::execMirrorVectorByNormal(FFrame &Stack, RESULT_DECL)
{
    P_GET_VECTOR(V);
    P_GET_VECTOR(N);
    P_FINISH;
    N = N.SafeNormal();
    *(FVector *)Result = V - N * 2.f * (N | V);
}

// UObject::execInvert: inverts the coordinate system that the three axes span
void UObject::execInvert(FFrame &Stack, RESULT_DECL)
{
    P_GET_STRUCT_REF(FVector, X);
    P_GET_STRUCT_REF(FVector, Y);
    P_GET_STRUCT_REF(FVector, Z);
    P_FINISH;

    FCoords Temp = FCoords(GMath_Zero, *X, *Y, *Z).Inverse();
    *X = Temp.XAxis;
    *Y = Temp.YAxis;
    *Z = Temp.ZAxis;
}

// FVector::RotateAngleAxis turns the vector about an axis; the angle is in the units of a
// rotator.
FVector FVector::RotateAngleAxis(const INT Angle, const FVector &Axis) const
{
    FLOAT Sine, Cosine;
    GMath.SinCos(Angle, &Sine, &Cosine);

    const FLOAT XS = Axis.X * Sine;
    const FLOAT YS = Axis.Y * Sine;
    const FLOAT ZS = Axis.Z * Sine;

    const FLOAT OneMinusCosine = 1.f - Cosine;

    const FLOAT XY = (Axis.Y * Axis.X) * OneMinusCosine;
    const FLOAT YZ = (Axis.Z * Axis.Y) * OneMinusCosine;
    const FLOAT ZX = (Axis.Z * Axis.X) * OneMinusCosine;

    return FVector(
        ((Axis.X * Axis.X) * OneMinusCosine + Cosine) * X + (XY - ZS) * Y + (ZX + YS) * Z,
        (XY + ZS) * X + ((Axis.Y * Axis.Y) * OneMinusCosine + Cosine) * Y + (YZ - XS) * Z,
        (ZX - YS) * X + (YZ + XS) * Y + ((Axis.Z * Axis.Z) * OneMinusCosine + Cosine) * Z);
}

// UObject::execTurnAroundAxis
void UObject::execTurnAroundAxis(FFrame &Stack, RESULT_DECL)
{
    P_GET_VECTOR(V);
    P_GET_VECTOR(Axis);
    P_GET_FLOAT(Angle);
    P_FINISH;
    *(FVector *)Result = V.RotateAngleAxis((INT)Angle, Axis);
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

// UObject::execQuatFindBetween: the rotation that turns A towards B, about their cross product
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

// Scaffolding for the link, not part of the unit.
void Driver_vectors(Native *Out)
{
    Escape(&GPropObject);
    Escape(&GProperty);
    Escape(GNatives);
    *Out++ = &UObject::execSubtract_VectorVector;
    *Out++ = &UObject::execLessLess_VectorRotator;
    *Out++ = &UObject::execGreaterGreater_VectorRotator;
    *Out++ = &UObject::execNotEqual_VectorVector;
    *Out++ = &UObject::execMultiplyEqual_VectorVector;
    *Out++ = &UObject::execDivideEqual_VectorFloat;
    *Out++ = &UObject::execAddEqual_VectorVector;
    *Out++ = &UObject::execSubtractEqual_VectorVector;
    *Out++ = &UObject::execNormal;
    *Out++ = &UObject::execVRand;
    *Out++ = &UObject::execMultiplyEqual_RotatorFloat;
    *Out++ = &UObject::execDivideEqual_RotatorFloat;
    *Out++ = &UObject::execAddEqual_RotatorRotator;
    *Out++ = &UObject::execSubtractEqual_RotatorRotator;
    *Out++ = &UObject::execGetAxes;
    *Out++ = &UObject::execGetUnAxes;
    *Out++ = &UObject::execOrthoRotation;
    *Out++ = &UObject::execQuatProduct;
    *Out++ = &UObject::execQuatRotateVector;
    *Out++ = &UObject::execAdd_VectorVector;
    *Out++ = &UObject::execSubtract_PreVector;
    *Out++ = &UObject::execMultiply_VectorFloat;
    *Out++ = &UObject::execMultiply_FloatVector;
    *Out++ = &UObject::execMultiply_VectorVector;
    *Out++ = &UObject::execDivide_VectorFloat;
    *Out++ = &UObject::execCross_VectorVector;
    *Out++ = &UObject::execQuatInvert;
    *Out++ = &UObject::execMultiplyEqual_VectorFloat;
    *Out++ = &UObject::execMirrorVectorByNormal;
    *Out++ = &UObject::execInvert;
    *Out++ = &UObject::execTurnAroundAxis;
    *Out++ = &UObject::execQuatFromAxisAndAngle;
    *Out++ = &UObject::execQuatFindBetween;
}
