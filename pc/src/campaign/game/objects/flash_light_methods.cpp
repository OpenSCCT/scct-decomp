// flash_light_methods.cpp -- AEFlashLight: the lamp on a weapon
#include "../../script/script_frame.h"
#include "../../actor/lights.h"
#include "dynamic_light.h"
#include "flash_light.h"

// AEFlashLight::IsOn: whether the light burns. The C++ block of the script class declares it.
UBOOL AEFlashLight::IsOn()
{
    bool bOn = Light->LightType == LT_Steady;
    return bOn;
}

// AEFlashLight::execIsLightOn: script native. Whether the light burns.
void AEFlashLight::execIsLightOn(FFrame &Stack, void *const Result)
{
    P_FINISH;

    *(UBOOL *)Result = IsOn();
}
