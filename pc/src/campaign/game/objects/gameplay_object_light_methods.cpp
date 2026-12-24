// gameplay_object_light_methods.cpp -- AEGameplayObjectLight: a lamp that can be shot or switched
#include "../../script/script_frame.h"
#include "../../actor/actor.h"
#include "../../object/object_enums.h"
#include "gameplay_object_light.h"

// AEGameplayObjectLight::execTurnLight: script native. Switches the light on or off.
void AEGameplayObjectLight::execTurnLight(FFrame &Stack, void *const Result)
{
    P_GET_UBOOL(bOn);
    P_GET_BYTE(evenType);
    P_FINISH;

    TurnLight(bOn, (AIEventType)evenType);
}
