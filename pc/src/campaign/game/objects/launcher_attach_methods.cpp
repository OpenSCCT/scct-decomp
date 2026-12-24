// launcher_attach_methods.cpp -- AELauncherAttach: the launcher under the barrel
#include "../../actor/controllers.h"
#include "../../mesh/skeletal_mesh.h"
#include "../pawn/echelon_pawn.h"
#include "../player/echelon_player_controller.h"
#include "launcher_attach.h"
#include "weapon.h"

// AELauncherAttach::StepReload: overrides the function of AEWeaponAttachment. One step of loading:
// the hand goes to the tube, puts the round in and goes back to the grip.
void AELauncherAttach::StepReload(eReloadStep eStep)
{
    static FName s_Begin(L"ShoGStRlBg2", FNAME_Intrinsic);
    static FName s_End(L"ShoGStRlEd2", FNAME_Intrinsic);
    static FName s_Selected(L"s_Selected", FNAME_Intrinsic);

    APlayerController *Controller = (APlayerController *)Weapon->Controller;
    AEPawn *EPawn = (AEPawn *)Controller->Pawn;

    switch (eStep) {
    case RS_Init:
        PlayActorSound(SoundReload[0], 0, 0, 0, 0, 0);
        Controller->eventNotifyReloading();
        EPawn->BlendAnimOverCurrent(s_Begin, 1.0f, EPawn->UpperBodyBoneName, 1.0f, 0.2f, 7, 0, 0.1f,
            0, -1.0f);
        ReloadStep = RS_Ammo;
        break;
    case RS_End:
        if (ReloadStep == RS_End) {
            bReady = 1;
            PlayActorSound(SoundReload[2], 0, 0, 0, 0, 0);
            Weapon->eventGotoStateSafe(s_Selected, NAME_None);
            return;
        }
        Controller->eventNotifyReloading();
        ((USkeletalMeshInstance *)EPawn->MeshInstance)->ApplyBlendParams(7, 1.0f, 0, 0,
            EPawn->UpperBodyBoneName);
        EPawn->PlayAnim(7, s_End, 1.0f, 0.02f, 0, 0, 0, 0);
        PlayActorSound(SoundReload[1], 0, 0, 0, 0, 0);
        ReloadStep = RS_End;
        break;
    }
}
