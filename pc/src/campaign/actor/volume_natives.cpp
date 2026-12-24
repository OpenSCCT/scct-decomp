// volume_natives.cpp -- AVolume::execEncompasses
#include "../script/script_frame.h"
#include "actor.h"
#include "../engine/engine.h"
#include "../level/level.h"
#include "volumes.h"

// AVolume::execEncompasses: whether Other's location is inside the volume
void AVolume::execEncompasses(FFrame &Stack, RESULT_DECL)
{
    P_GET_OBJECT(AActor, Other);
    P_FINISH;
    *(DWORD *)Result = Encompasses(Other->Location);
}
