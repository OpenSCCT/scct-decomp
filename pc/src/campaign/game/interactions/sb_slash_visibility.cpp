// sb_slash_visibility.cpp -- AESBSlashInteraction::ValidToActor
// The name is that of the virtual function of AActor.

#include "../../level/level.h"
#include "../../math/app_math.h"
#include "sb_slash_interaction.h"

// AESBSlashInteraction::ValidToActor (0x3054f0) -- whether somebody notices the slashed cloth. From further away than 3 m
// he needs light to see it.
EValidToActorReturn AESBSlashInteraction::ValidToActor(AActor *actor, INT currentStep, UBOOL bCheckLuminosity,
    INT *NextStep)
{
    if (actor->CheckVisibilityCone(Location)) {
        FLOAT Distance = (actor->Location - Location).Size();
        if (!bCheckLuminosity || Distance <= 300.0f || XLevel->GetLuminosity(Location, 0, 0) != 0.0f) {
            if (actor->SeePoint(Location, this))
                return EVAR_True;
        }
    }
    return EVAR_False;
}
