// actor_move_natives.cpp -- AActor::execSetCollisionSize
#include "../script/script_frame_partial.h"
#include "actor_partial.h"

// AActor::execSetCollisionSize
void AActor::execSetCollisionSize(FFrame &Stack, RESULT_DECL)
{
    P_GET_FLOAT(NewRadius);
    P_GET_FLOAT(NewHeight);
    P_FINISH;
    SetCollisionSize(NewRadius, NewHeight, 0);
    *(DWORD *)Result = 1;
}
