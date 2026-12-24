// line_of_sight_trigger.cpp -- the trigger that fires when a player looks at an actor

#include "../../actor/actor_tick_layout.h"

#define TRACE_Sight 0x286       // name invented

// The cosine of the angle between two unit vectors. Name and form inferred: retail builds the
// first vector in place, as it does for a parameter passed by value.
inline FLOAT CosAngle(FVector A, const FVector &B)
{
    return A | B;
}

// ALineOfSightTrigger::TickAuthoritative, 0x12f990
void ALineOfSightTrigger::TickAuthoritative(FLOAT DeltaTime)
{
    AActor::TickAuthoritative(DeltaTime);

    // Only when the actor was drawn since the last look.
    if (bEnabled && !bTriggered && SeenActor && SeenActor->LastRenderTime >= OldTickTime) {
        for (AController *C = Level->ControllerList; C; C = C->nextController) {
            if (C->IsLocalPlayerController()) {
                APlayerController *Player = Cast<APlayerController>(C);
                if ((Player->GetViewTarget()->Location - Location).SizeSquared()
                        < MaxViewDist * MaxViewDist) {
                    if (CosAngle((SeenActor->Location
                                  - Player->ViewTarget->Location).SafeNormal(),
                                 Player->Rotation.Vector()) > RequiredViewDir) {
                        FCheckResult Hit(1.f);
                        XLevel->SingleLineCheck(Hit, this, SeenActor->Location,
                                                Player->ViewTarget->Location, TRACE_Sight,
                                                GMath_Zero);
                        if (!Hit.Actor)
                            eventPlayerSeesMe(Player);
                    }
                    break;
                }
            }
        }
    }
    OldTickTime = Level->TimeSeconds;
}

// Scaffolding for the link, not part of the unit.
void Driver_12f990(ALineOfSightTrigger *Trigger, FLOAT DeltaTime)
{
    Trigger->ALineOfSightTrigger::TickAuthoritative(DeltaTime);
}

// Linked beside game/objects/line_of_sight_trigger.cpp. The body is retail's.

// The link reads the functions below as context. Other sources record them.

struct ALineOfSightTrigger_eventPlayerSeesMe_Parms {
    APlayerController *Player;
};

// ALineOfSightTrigger::eventPlayerSeesMe, 0x131350
void ALineOfSightTrigger::eventPlayerSeesMe(APlayerController *Player)
{
    ALineOfSightTrigger_eventPlayerSeesMe_Parms Parms;
    Parms.Player = Player;
    ProcessEvent(FindFunctionChecked(NAME_PlayerSeesMe, 0), &Parms, 0);
}

// Scaffolding for the link, not part of the unit.
void Driver_PlayerSeesMe(ALineOfSightTrigger *A, ALineOfSightTrigger *B, APlayerController *Player)
{
    A->eventPlayerSeesMe(Player);
    B->eventPlayerSeesMe(Player);
}
