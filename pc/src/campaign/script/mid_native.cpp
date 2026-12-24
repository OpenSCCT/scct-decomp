// mid_native.cpp -- slice a script string by starting index and optional length
#include "script_frame_partial.h"
#include "../core/containers_partial.h"

// UObject::execMid
void UObject::execMid(FFrame &Stack, RESULT_DECL)
{
    P_GET_STR(S);
    P_GET_INT(Start);
    P_GET_INT_OPTX(Count, MAXWORD);
    P_FINISH;
    *(FString *)Result = S.Mid(Start, Count);
}
