// gameplay_object_seen.cpp -- AEGameplayObject::ValidToActor: whether somebody notices a changed object
// The name is that of the virtual function of AActor.

#include "../../actor/controllers.h"
#include "../../actor/level_infos.h"
#include "../../actor/pawns.h"
#include "../../engine/game_info_class.h"
#include "../ai/ai_controller.h"
#include "gameplay_object.h"

// AEGameplayObject::ValidToActor (0x2eb1a0) -- an actor notices the object when it is in his cone, near enough for what
// has changed, in enough light and not hidden.
EValidToActorReturn AEGameplayObject::ValidToActor(AActor *actor, INT currentStep, UBOOL bCheckLuminosity,
    INT *NextStep)
{
    FVector Point = GetVisualLocation();
    if (actor->CheckVisibilityCone(Point)) {
        UBOOL bVisible = 1;
        if (bCheckLuminosity) {
            FLOAT DistanceFactor = 1.0f;
            FLOAT FogFactor = 1.0f;
            FLOAT Luminosity = GetPointLuminosity(Point);
            FLOAT Distance = (actor->Location - Point).Size();
            if (ChangeType == AI_CHANGED_FLYING_OBJECT && Distance > 500.0f)
                return EVAR_False;
            if (ChangeType == AI_CHANGED_DEVICE_HACKED && Distance > 300.0f)
                return EVAR_False;
            if (!((ChangeType == AI_CHANGED_DEVICE_OFF || ChangeType == AI_CHANGED_DEVICE_ON) && Distance <= 300.0f)) {
                if (actor->bIsNPCPawn) {
                    AEAIController *AI = (AEAIController *)((APawn *)actor)->Controller;
                    if (AI) {
                        DistanceFactor = AI->GetDistanceFactor(Luminosity, Distance, 2100.0f);
                        FogFactor = AI->GetFogFactor(Distance);
                    }
                } else if (Distance > 1050.0f) {
                    FLOAT Share = (2100.0f - Distance) / 1050.0f;
                    DistanceFactor = Share * (Luminosity / 255.0f);
                }
                Luminosity *= DistanceFactor;
                bVisible = Luminosity * FogFactor > Level->Game->VisPartiallyThreshold ? true : false;
            }
        }
        if (bVisible && actor->SeePoint(Point, this))
            return EVAR_True;
    }
    return EVAR_False;
}
