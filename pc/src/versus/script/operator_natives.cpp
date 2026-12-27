// operator_natives.cpp -- byte, int and float operator natives of Core.Object
#include "core_natives.h"

// UObject::execAddEqual_ByteByte
void UObject::execAddEqual_ByteByte(FFrame &Stack, RESULT_DECL)
{
    P_GET_BYTE_REF(A);
    P_GET_BYTE(B);
    P_FINISH;
    *(BYTE *)Result = (*A += B);
}

// UObject::execSubtractEqual_ByteByte
void UObject::execSubtractEqual_ByteByte(FFrame &Stack, RESULT_DECL)
{
    P_GET_BYTE_REF(A);
    P_GET_BYTE(B);
    P_FINISH;
    *(BYTE *)Result = (*A -= B);
}

// UObject::execMultiplyEqual_IntFloat
void UObject::execMultiplyEqual_IntFloat(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT_REF(A);
    P_GET_FLOAT(B);
    P_FINISH;
    *(INT *)Result = *A = (INT)(*A * B);
}

// UObject::execDivideEqual_IntFloat
void UObject::execDivideEqual_IntFloat(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT_REF(A);
    P_GET_FLOAT(B);
    P_FINISH;
    *(INT *)Result = *A = (INT)(B != 0.0f ? *A / B : 0.0f);
}

// UObject::execSubtractEqual_IntInt
void UObject::execSubtractEqual_IntInt(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT_REF(A);
    P_GET_INT(B);
    P_FINISH;
    *(INT *)Result = (*A -= B);
}

// UObject::execMultiplyEqual_FloatFloat
void UObject::execMultiplyEqual_FloatFloat(FFrame &Stack, RESULT_DECL)
{
    P_GET_FLOAT_REF(A);
    P_GET_FLOAT(B);
    P_FINISH;
    *(FLOAT *)Result = (*A *= B);
}

// UObject::execDivideEqual_FloatFloat
void UObject::execDivideEqual_FloatFloat(FFrame &Stack, RESULT_DECL)
{
    P_GET_FLOAT_REF(A);
    P_GET_FLOAT(B);
    P_FINISH;
    *(FLOAT *)Result = (*A /= B);
}

// UObject::execSubtractEqual_FloatFloat
void UObject::execSubtractEqual_FloatFloat(FFrame &Stack, RESULT_DECL)
{
    P_GET_FLOAT_REF(A);
    P_GET_FLOAT(B);
    P_FINISH;
    *(FLOAT *)Result = (*A -= B);
}

// UObject::execAbs
void UObject::execAbs(FFrame &Stack, RESULT_DECL)
{
    P_GET_FLOAT(A);
    P_FINISH;
    *(FLOAT *)Result = Abs(A);
}

// UObject::execFMin
void UObject::execFMin(FFrame &Stack, RESULT_DECL)
{
    P_GET_FLOAT(A);
    P_GET_FLOAT(B);
    P_FINISH;
    *(FLOAT *)Result = Min(A, B);
}

// UObject::execPackW: two 16-bit values in one int
void UObject::execPackW(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(Low);
    P_GET_INT(High);
    P_FINISH;
    *(INT *)Result = (High << 16) | (Low & 0xffff);
}

// UObject::execAddEqual_IntInt
void UObject::execAddEqual_IntInt(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT_REF(A);
    P_GET_INT(B);
    P_FINISH;
    *(INT *)Result = (*A += B);
}

// UObject::execAddEqual_FloatFloat
void UObject::execAddEqual_FloatFloat(FFrame &Stack, RESULT_DECL)
{
    P_GET_FLOAT_REF(A);
    P_GET_FLOAT(B);
    P_FINISH;
    *(FLOAT *)Result = (*A += B);
}

// Scaffolding for the link, not part of the unit.
void Driver_operators(Native *Out)
{
    Escape(&GPropObject);
    Escape(&GProperty);
    Escape(GNatives);
    *Out++ = &UObject::execAddEqual_ByteByte;
    *Out++ = &UObject::execSubtractEqual_ByteByte;
    *Out++ = &UObject::execMultiplyEqual_IntFloat;
    *Out++ = &UObject::execDivideEqual_IntFloat;
    *Out++ = &UObject::execSubtractEqual_IntInt;
    *Out++ = &UObject::execMultiplyEqual_FloatFloat;
    *Out++ = &UObject::execDivideEqual_FloatFloat;
    *Out++ = &UObject::execSubtractEqual_FloatFloat;
    *Out++ = &UObject::execAbs;
    *Out++ = &UObject::execFMin;
    *Out++ = &UObject::execPackW;
    *Out++ = &UObject::execAddEqual_IntInt;
    *Out++ = &UObject::execAddEqual_FloatFloat;
}
