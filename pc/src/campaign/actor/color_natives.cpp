// color_natives.cpp -- script native AActor::execAdd_ColorColor.

#include "../script/script_frame_partial.h"
#include "actor_partial.h"

// AActor::execAdd_ColorColor
// The alpha of A passes through unchanged.
void AActor::execAdd_ColorColor(FFrame &Stack, RESULT_DECL)
{
    P_GET_STRUCT(FColor, A);
    P_GET_STRUCT(FColor, B);
    P_FINISH;
    A.R += B.R;
    A.G += B.G;
    A.B += B.B;
    *(FColor *)Result = A;
}

// AActor::execSubtract_ColorColor
// The alpha of A passes through unchanged.
void AActor::execSubtract_ColorColor(FFrame &Stack, RESULT_DECL)
{
    P_GET_STRUCT(FColor, A);
    P_GET_STRUCT(FColor, B);
    P_FINISH;
    A.R -= B.R;
    A.G -= B.G;
    A.B -= B.B;
    *(FColor *)Result = A;
}
