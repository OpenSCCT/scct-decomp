// emergency_light_methods.cpp -- AEEmergencyLight: usual and emergency light
#include "../../script/script_frame.h"
#include "emergency_light.h"

// AEEmergencyLight::execEmergencyLighting: script native. Switches between the usual light and the
// emergency light.
void AEEmergencyLight::execEmergencyLighting(FFrame &Stack, void *const Result)
{
    P_GET_UBOOL(bOn);
    P_FINISH;
    EmergencyLighting(bOn);
}
