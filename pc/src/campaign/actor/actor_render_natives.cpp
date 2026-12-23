// actor_render_natives.cpp -- AActor::execSetDrawType
#include "../script/script_frame.h"
#include "actor.h"

// AActor::execSetDrawType
void AActor::execSetDrawType(FFrame &Stack, RESULT_DECL)
{
    P_GET_BYTE(NewDrawType);
    P_FINISH;
    SetDrawType(NewDrawType);
}
