// versus_core_natives_vectors.cpp -- vector, rotator and quaternion natives of Core.Object
#include "versus_core_natives.h"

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
}
