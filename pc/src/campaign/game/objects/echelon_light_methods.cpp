// echelon_light_methods.cpp -- AELight: switching and flickering
#include "../../script/script_frame.h"
#include "echelon_light.h"

// AELight::execProcessTurn: script native. Switches the light on or off.
void AELight::execProcessTurn(FFrame &Stack, void *const Result)
{
    P_GET_UBOOL(bOn);
    P_GET_BYTE(Unused);
    P_FINISH;

    LightType = bOn ? LT_Steady : LT_None;
}

// AELight::execFlicker: script native. Lets the light flicker or stops it.
void AELight::execFlicker(FFrame &Stack, void *const Result)
{
    P_GET_UBOOL(bOn);
    P_FINISH;

    if (!bDeadLight) {
        bFlickers = bOn;
        LightType = IsFlickering() ? LT_Flicker : LT_Steady;
    }
}
