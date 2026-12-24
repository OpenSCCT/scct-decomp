// shotgun_attach_methods.cpp -- AEShotgunAttach: the shotgun under the barrel
#include "../../actor/controllers.h"
#include "../../mesh/skeletal_mesh.h"
#include "../pawn/echelon_pawn.h"
#include "../player/echelon_player_controller.h"
#include "shotgun_attach.h"
#include "weapon.h"

// AEShotgunAttach::StepReload: overrides the function of AEWeaponAttachment. One step of loading:
// the hand goes to the tube, puts the shells in one after the other and goes back to the grip.
void AEShotgunAttach::StepReload(eReloadStep eStep)
{
    static FName s_Begin(L"ShoGStRlBg2", FNAME_Intrinsic);
    static FName s_Next(L"ShoGStRlNt2", FNAME_Intrinsic);
    static FName s_End(L"ShoGStRlEd2", FNAME_Intrinsic);
    static FName s_Selected(L"s_Selected", FNAME_Intrinsic);

    AEPlayerController *Controller = (AEPlayerController *)Weapon->Controller;
    AEPawn *EPawn = Controller->EPawn;

    switch (eStep) {
    case RS_Init:
        PlayActorSound(SoundReload[0], 0, 0, 0, 0, 0);
        Controller->eventNotifyReloading();
        EPawn->BlendAnimOverCurrent(s_Begin, 1.0f, EPawn->UpperBodyBoneName, 1.0f, 0.2f, 7, 0, 0.1f,
            0, -1.0f);
        ReloadStep = RS_Init;
        break;
    case RS_Ammo:
        if (ReloadStep != RS_End)
            PlayActorSound(SoundReload[1], 0, 0, 0, 0, 0);
        AmmoPool.ClipAmmo++;
        break;
    case RS_End:
        if (ReloadStep == RS_End) {
            Weapon->eventGotoStateSafe(s_Selected, NAME_None);
            return;
        }
        Controller->eventNotifyReloading();
        ((USkeletalMeshInstance *)EPawn->MeshInstance)->ApplyBlendParams(7, 1.0f, 0, 0,
            EPawn->UpperBodyBoneName);
        if (AmmoPool.ClipAmmo != AmmoPool.ClipCapacity - 1
                && AmmoPool.ClipAmmo != AmmoPool.TotalAmmo - 1
            && ((AEPlayerController *)Weapon->Controller)->bInteraction) {
            EPawn->PlayAnim(7, s_Next, 1.0f, 0.02f, 0, 0, 0, 0);
            ReloadStep = RS_Ammo;
        } else {
            EPawn->PlayAnim(7, s_End, 1.0f, 0.02f, 0, 0, 0, 0);
            PlayActorSound(SoundReload[2], 0, 0, 0, 0, 0);
            ReloadStep = RS_End;
        }
        break;
    }
}
