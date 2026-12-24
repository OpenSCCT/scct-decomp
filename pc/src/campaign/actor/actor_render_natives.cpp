// actor_render_natives.cpp -- AActor::execSetDrawType
#include "../script/script_frame_partial.h"
#include "actor_partial.h"

// AActor::execSetDrawType
void AActor::execSetDrawType(FFrame &Stack, RESULT_DECL)
{
    P_GET_BYTE(NewDrawType);
    P_FINISH;
    SetDrawType(NewDrawType);
}
