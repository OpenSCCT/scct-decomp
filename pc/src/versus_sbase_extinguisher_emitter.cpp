// versus_sbase_extinguisher_emitter.cpp -- the spray of a fire extinguisher
#include "versus_sbase_damage_hud.h"

enum { TRACE_SprayBlocks = 0x86 };   // name invented
enum { SPAWNOFFENSE = 0, SPAWNDEFENSE = 1 };

// ASExtincteurEmitter::Tick: a defender who stands in the spray with nothing in between sees its
// effect on the screen.
UBOOL ASExtincteurEmitter::Tick(FLOAT DeltaTime, ELevelTick TickType)
{
    if (!AEmitter::Tick(DeltaTime, TickType))
        return 0;

    FCheckResult Hit(1.0f, 0);
    Level->FindLocalPlayerController();
    if (Level->LocalPlayerController
        && ((ASPlayerController *)Level->LocalPlayerController)->SPawnType == SPAWNDEFENSE
        && Level->LocalPlayerController->Pawn) {
        if ((Level->LocalPlayerController->Pawn->Location
             - (Location + Rotation.Vector() * 150.0f)).Size() < 130.0f) {
            XLevel->SingleLineCheck(Hit, this, Level->LocalPlayerController->Pawn->Location,
                                    Location + Rotation.Vector() * 180.0f, TRACE_SprayBlocks,
                                    GMath_Zero);
            if (Hit.Time == 1.0f)
                ((ASPlayerControllerDamageHud *)Level->LocalPlayerController)
                    ->ClientDamageHudEffect(7);
        }
    }
    return 1;
}
