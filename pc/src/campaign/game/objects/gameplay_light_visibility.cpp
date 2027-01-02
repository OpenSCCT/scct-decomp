// gameplay_light_visibility.cpp -- AEGameplayObjectLight::ValidToActor
// The name is that of the virtual function of AActor.

#include "echelon_light.h"
#include "gameplay_object_light.h"

// AEGameplayObjectLight::ValidToActor (0x2f3030) -- whether somebody notices that the light has been changed. The lights
// that it drives answer for it, one after the other: a light of the third effect takes five steps of the question, the
// first other one takes eight.
EValidToActorReturn AEGameplayObjectLight::ValidToActor(AActor *actor, INT currentStep, UBOOL bCheckLuminosity,
    INT *NextStep)
{
    if (!actor->bIsGamePlayObject
        && (ChangeType == 0x50 || ChangeType == 0x51 || ChangeType == 0x55 || ChangeType == 0x3c)) {
        INT Total = 0;
        UBOOL bFirst = 0;
        if (!LinkedLights.Num())
            return EVAR_False;
        for (INT i = 0; i < LinkedLights.Num(); i++) {
            AELight *Light = LinkedLights(i).Light;
            if (!Light)
                continue;
            INT Steps;
            if (Light->LightEffect == 3)
                Steps = 5;
            else if (!bFirst) {
                bFirst = 1;
                Steps = 8;
            } else
                continue;
            Total += Steps;
            if (Total <= currentStep)
                continue;
            EValidToActorReturn Result = Light->ValidToActor(actor, Steps - Total + currentStep, bCheckLuminosity, 0);
            if (Result == EVAR_True)
                return Result;
            if (Result == EVAR_False) {
                if (Light == LinkedLights(LinkedLights.Num() - 1).Light)
                    return EVAR_False;
                for (INT n = i + 1; n < LinkedLights.Num(); n++) {
                    if (LinkedLights(n).Light) {
                        if (LinkedLights(n).Light->LightEffect == 3) {
                            *NextStep = Total - 1;
                            return EVAR_Pending;
                        }
                        if (!bFirst) {
                            *NextStep = Total - 1;
                            return EVAR_Pending;
                        }
                    }
                }
                return EVAR_False;
            }
            return EVAR_Pending;
        }
    }
    return AEGameplayObject::ValidToActor(actor, currentStep, bCheckLuminosity, NextStep);
}
