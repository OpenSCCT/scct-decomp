// med_kit_availability.cpp -- AEMedKitInteraction: when the cabinet can be used
#include "../../actor/level_infos.h"
#include "../../core/app_text.h"
#include "../../level/level.h"
#include "../../object/class.h"
#include "../mission/echelon_level_info.h"
#include "../objects/med_kit.h"
#include "../player/echelon_player_controller.h"
#include "../pawn/echelon_pawn.h"
#include "med_kit_interaction.h"

// AEMedKitInteraction::IsAvailable: overrides the function of AEInteractObject. Something is left in the cabinet,
// and nothing stands before it.
UBOOL AEMedKitInteraction::IsAvailable()
{
    if (!MedKit)
        MedKit = Cast<AEMedKit>(Owner);
    if (!MedKit->Shots)
        return 0;
    if (((AEchelonLevelInfo *)Level)->bMultiplayerMap
        && !InteractionPlayerController->Pawn->FastPointCheck(ToWorld(FVector(36.0f, 0.0f, 0.0f)),
                                                              FVector(32.0f, 32.0f, 20.0f), ETT_AsPlayer, 0))
        return 0;
    FVector HitLocation, HitNormal;
    AActor *Hit = TraceCheck(HitLocation, HitNormal, InteractionPlayerController->Pawn->Location,
                             ToWorld(FVector(50.0f, 0.0f, 0.0f)), GDefaultVector, 0, ETT_AsProj, 1, 0, 0);
    if (Hit && Hit != InteractionPlayerController->Pawn)
        return 0;
    return 1;
}
