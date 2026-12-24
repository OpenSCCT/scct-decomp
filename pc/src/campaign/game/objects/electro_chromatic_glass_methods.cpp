// electro_chromatic_glass_methods.cpp -- AEElectroChromaticGlass: glass that changes
#include "../../script/script_frame.h"
#include "electro_chromatic_glass.h"

// AEElectroChromaticGlass::execSwitchState: script native. Latent: waits until the glass has
// become clear or opaque.
void AEElectroChromaticGlass::execSwitchState(FFrame &Stack, void *const Result)
{
    P_FINISH;
    GetStateFrame()->LatentAction = 1044;
    LatentFloat = TransitionTime;
}
