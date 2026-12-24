// operator_natives.cpp -- functions at file offsets 0x3ef6a0 to 0x3f14c0.

#include "script_frame_partial.h"

// UObject::execXorXor_BoolBool
void UObject::execXorXor_BoolBool(FFrame &Stack, RESULT_DECL)
{
    P_GET_UBOOL(A);
    P_GET_UBOOL(B);
    P_FINISH;
    *(DWORD *)Result = !A ^ !B;
}

// UObject::execDivideEqual_IntFloat: A /= B, leaving A alone when B is zero
void UObject::execDivideEqual_IntFloat(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT_REF(A);
    P_GET_FLOAT(B);
    P_FINISH;
    if (B == 0.0f)
        *(INT *)Result = 0;
    else
        *(INT *)Result = (*A = (INT)(*A / B));
}

// UObject::execSubtract_PreFloat
void UObject::execSubtract_PreFloat(FFrame &Stack, RESULT_DECL)
{
    P_GET_FLOAT(A);
    P_FINISH;
    *(FLOAT *)Result = -A;
}

DOUBLE Unk_10ccabd0(DOUBLE X, DOUBLE Y);

// UObject::execMultiplyMultiply_FloatFloat
void UObject::execMultiplyMultiply_FloatFloat(FFrame &Stack, RESULT_DECL)
{
    P_GET_FLOAT(A);
    P_GET_FLOAT(B);
    P_FINISH;
    *(FLOAT *)Result = (FLOAT)Unk_10ccabd0(A, B);
}

// UObject::execDivide_FloatFloat
void UObject::execDivide_FloatFloat(FFrame &Stack, RESULT_DECL)
{
    P_GET_FLOAT(A);
    P_GET_FLOAT(B);
    P_FINISH;
    if (B == 0.0f)
        *(FLOAT *)Result = 0.0f;
    else
        *(FLOAT *)Result = A / B;
}

DOUBLE Unk_10ccab40(DOUBLE X, DOUBLE Y);

// UObject::execPercent_FloatFloat
void UObject::execPercent_FloatFloat(FFrame &Stack, RESULT_DECL)
{
    P_GET_FLOAT(A);
    P_GET_FLOAT(B);
    P_FINISH;
    *(FLOAT *)Result = (FLOAT)Unk_10ccab40(A, B);
}

// UObject::execEqualEqual_FloatFloat
void UObject::execEqualEqual_FloatFloat(FFrame &Stack, RESULT_DECL)
{
    P_GET_FLOAT(A);
    P_GET_FLOAT(B);
    P_FINISH;
    *(DWORD *)Result = A == B;
}

// UObject::execNotEqual_FloatFloat
void UObject::execNotEqual_FloatFloat(FFrame &Stack, RESULT_DECL)
{
    P_GET_FLOAT(A);
    P_GET_FLOAT(B);
    P_FINISH;
    *(DWORD *)Result = A != B;
}

// UObject::execComplementEqual_FloatFloat: whether A and B differ by less than 0.0001
void UObject::execComplementEqual_FloatFloat(FFrame &Stack, RESULT_DECL)
{
    P_GET_FLOAT(A);
    P_GET_FLOAT(B);
    P_FINISH;
    FLOAT Difference = A - B;
    *(DWORD *)Result = (Difference >= 0.0f ? Difference : -Difference) < 0.0001;
}

// UObject::execDivideEqual_FloatFloat: A /= B, leaving A alone when B is zero
void UObject::execDivideEqual_FloatFloat(FFrame &Stack, RESULT_DECL)
{
    P_GET_FLOAT_REF(A);
    P_GET_FLOAT(B);
    P_FINISH;
    if (B == 0.0f)
        *(FLOAT *)Result = 0.0f;
    else
        *(FLOAT *)Result = (*A /= B);
}
