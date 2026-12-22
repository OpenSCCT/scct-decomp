// versus_actor_check_noise_link.cpp -- AController::eventHearNoise, linked in as context
//
// The body follows the retail function at 0xf2150. Never a unit.
#define CONTROLLER_MEMBERS                                                                  \
    UBOOL IsProbing(FName ProbeName);                                                       \
    void eventHearNoise(FLOAT Loudness, AActor *NoiseMaker);
#include "versus_controller_layout.h"

struct AController_eventHearNoise_Parms {
    FLOAT   Loudness;
    AActor *NoiseMaker;
};

void AController::eventHearNoise(FLOAT Loudness, AActor *NoiseMaker)
{
    if (IsProbing(NAME_HearNoise)) {
        AController_eventHearNoise_Parms Parms;
        Parms.Loudness = Loudness;
        Parms.NoiseMaker = NoiseMaker;
        ProcessEvent(FindFunctionChecked(NAME_HearNoise, 0), &Parms, 0);
    }
}
