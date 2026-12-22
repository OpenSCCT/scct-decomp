// versus_player_fade_native.cpp -- APlayerController::execStartFadeEffect
#include "versus_sbase_actor_layout.h"

// APlayerController::execStartFadeEffect: reads its parameter; this version shows no effect
void APlayerController::execStartFadeEffect(FFrame &Stack, RESULT_DECL)
{
    P_GET_UBOOL(bFadeOut);
    P_FINISH;
}
