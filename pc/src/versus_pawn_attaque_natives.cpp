// versus_pawn_attaque_natives.cpp -- energy and glass effect of the spy pawn
#include "versus_sbase_items_helpers.h"

// ComputeEnergyLevel: the stealth suit uses energy; without it the energy fills up again.
void ASPawnAttaque::execComputeEnergyLevel(FFrame &Stack, RESULT_DECL)
{
    P_GET_FLOAT(DeltaTime);
    P_FINISH;

    if (!Controller || Controller->RemoteRole == ROLE_AutonomousProxy)
        return;
    if (Level->TimeSeconds - PerturbationStartTime > PerturbationDuration) {
        if (GlassEffect) {
            EnergyLevel -= DeltaTime * GlassEffectEnergyUsePerTick;
            if (EnergyLevel <= 0.0f) {
                EnergyLevel = 0.0f;
                eventSetDesiredGlassValue(0, 1.0f);
            }
        } else {
            FLOAT OldRefill = EnergyRefill;
            EnergyRefill += DeltaTime;
            if ((INT)EnergyRefill > (INT)OldRefill && EnergyLevelMax > EnergyLevel)
                EnergyLevel += EnergyRefillAmount;
        }
    }
}
