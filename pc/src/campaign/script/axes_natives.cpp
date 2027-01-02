// axes_natives.cpp -- script natives: vectors, rotations and axes
#include "script_frame.h"
#include "../math/core_math.h"

// UObject::execLessLess_VectorRotator: a vector as the rotated axes see it
void UObject::execLessLess_VectorRotator(FFrame &Stack, RESULT_DECL)
{
    P_GET_VECTOR(A);
    P_GET_ROTATOR(B);
    P_FINISH;
    *(FVector *)Result = A.TransformVectorBy(GMath.UnitCoords / B);
}

// UObject::execGreaterGreater_VectorRotator: a vector turned by the rotation
void UObject::execGreaterGreater_VectorRotator(FFrame &Stack, RESULT_DECL)
{
    P_GET_VECTOR(A);
    P_GET_ROTATOR(B);
    P_FINISH;
    *(FVector *)Result = A.TransformVectorBy(GMath.UnitCoords * B);
}

// UObject::execInvert: turns three axes into those of the inverse
void UObject::execInvert(FFrame &Stack, RESULT_DECL)
{
    P_GET_VECTOR_REF(X);
    P_GET_VECTOR_REF(Y);
    P_GET_VECTOR_REF(Z);
    P_FINISH;
    FCoords Temp = FCoords(GDefaultVector, *X, *Y, *Z).Inverse();
    *X = Temp.XAxis;
    *Y = Temp.YAxis;
    *Z = Temp.ZAxis;
}

// UObject::execGetAxes: the three axes of a rotation
void UObject::execGetAxes(FFrame &Stack, RESULT_DECL)
{
    P_GET_ROTATOR(A);
    P_GET_VECTOR_REF(X);
    P_GET_VECTOR_REF(Y);
    P_GET_VECTOR_REF(Z);
    P_FINISH;
    FCoords Coords = GMath.UnitCoords / A;
    *X = Coords.XAxis;
    *Y = Coords.YAxis;
    *Z = Coords.ZAxis;
}

// UObject::execGetUnAxes: the three axes of the opposite rotation
void UObject::execGetUnAxes(FFrame &Stack, RESULT_DECL)
{
    P_GET_ROTATOR(A);
    P_GET_VECTOR_REF(X);
    P_GET_VECTOR_REF(Y);
    P_GET_VECTOR_REF(Z);
    P_FINISH;
    FCoords Coords = GMath.UnitCoords * A;
    *X = Coords.XAxis;
    *Y = Coords.YAxis;
    *Z = Coords.ZAxis;
}

// UObject::execOrthoRotation: the rotation that three axes stand for
void UObject::execOrthoRotation(FFrame &Stack, RESULT_DECL)
{
    P_GET_VECTOR(X);
    P_GET_VECTOR(Y);
    P_GET_VECTOR(Z);
    P_FINISH;
    FCoords Coords(GDefaultVector, X, Y, Z);
    *(FRotator *)Result = Coords.OrthoRotation();
}

// UObject::execNormalize: each angle in -32768..32767
void UObject::execNormalize(FFrame &Stack, RESULT_DECL)
{
    P_GET_ROTATOR(Rot);
    P_FINISH;
    Rot.Pitch = Rot.Pitch & 0xffff;
    if (Rot.Pitch > 32767)
        Rot.Pitch -= 0x10000;
    Rot.Roll = Rot.Roll & 0xffff;
    if (Rot.Roll > 32767)
        Rot.Roll -= 0x10000;
    Rot.Yaw = Rot.Yaw & 0xffff;
    if (Rot.Yaw > 32767)
        Rot.Yaw -= 0x10000;
    *(FRotator *)Result = Rot;
}
