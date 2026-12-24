// math_natives.cpp -- by content; UObject::execAbs.

#include "script_frame_partial.h"
#include "../../unreal_math.h"

// UObject::execAbs
void UObject::execAbs(FFrame &Stack, RESULT_DECL)
{
    P_GET_FLOAT(A);
    P_FINISH;
    *(FLOAT *)Result = A >= 0.0f ? A : -A;
}

DOUBLE Unk_10ccab70(DOUBLE Value);

// UObject::execAcos
void UObject::execAcos(FFrame &Stack, RESULT_DECL)
{
    P_GET_FLOAT(A);
    P_FINISH;
    A = Clamp(A, -1.0f, 1.0f);
    *(FLOAT *)Result = (FLOAT)Unk_10ccab70(A);
}

DOUBLE Unk_10ccabd0(DOUBLE X, DOUBLE Y);

// UObject::execPow
void UObject::execPow(FFrame &Stack, RESULT_DECL)
{
    P_GET_FLOAT(A);
    P_GET_FLOAT(B);
    P_FINISH;
    *(FLOAT *)Result = (FLOAT)Unk_10ccabd0(A, B);
}
