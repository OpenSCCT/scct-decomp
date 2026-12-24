// cast_natives.cpp -- functions at file offsets 0x3f2420 to 0x3f55b0.

#include "script_frame_partial.h"
#include "../../unreal_math.h"
#include "../core/containers_partial.h"

// UObject::execRotatorToBool
void UObject::execRotatorToBool(FFrame &Stack, RESULT_DECL)
{
    P_GET_ROTATOR_OPTX(A, FRotator(0, 0, 0));
    *(DWORD *)Result = !A.IsZero();
}

// UObject::execNameToString
void UObject::execNameToString(FFrame &Stack, RESULT_DECL)
{
    P_GET_NAME(A);
    *(FString *)Result = *A;
}

// UObject::execByteToString
void UObject::execByteToString(FFrame &Stack, RESULT_DECL)
{
    P_GET_BYTE(B);
    *(FString *)Result = FString::Printf(L"%i", B);
}

// UObject::execIntToString
void UObject::execIntToString(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(I);
    *(FString *)Result = FString::Printf(L"%i", I);
}
