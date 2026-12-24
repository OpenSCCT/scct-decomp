// cruise_missile_methods.cpp -- AECruiseMissile: states of the missile
#include "../../script/script_frame.h"
#include "../../actor/controllers.h"
#include "../../actor/pawns.h"
#include "../../core/platform_windows.h"
#include "../../engine/engine.h"
#include "../../level/level.h"
#include "../../object/class.h"
#include "../../sound/audio_subsystem.h"
#include "../interactions/missile_interaction.h"
#include "../mission/echelon_level_info.h"
#include "../player/echelon_player_controller.h"
#include "cruise_missile_head.h"
#include "gameplay_object_pickup.h"
#include "key_pad.h"
#include "part_meshes.h"
#include "cruise_missile.h"

// AECruiseMissile::SwitchState: changes the state of the missile. The wires can be cut while the
// head is open.
void AECruiseMissile::SwitchState(eMissileState newState)
{
    if (eState == CMIS_Closed && newState == CMIS_Opening)
        PlayActorSound(OpeningSound, 0, 0, 0, 0, 0);
    eState = newState;
    switch (eState) {
    case CMIS_ExtractingTube:
        CurrentOffset = 0;
        SendPattern((eGOMsgEvent)0);
        break;
    case CMIS_Closing:
        if (MissileIntA)
            MissileIntA->SetCollision(0);
        if (MissileIntB)
            MissileIntB->SetCollision(0);
        break;
    case CMIS_Opened:
        if (MissileIntA)
            MissileIntA->SetCollision(1);
        if (MissileIntB)
            MissileIntB->SetCollision(1);
        break;
    }
}

// AECruiseMissile::GetChosenWire: the wire that disarms the missile on one side of the head.
INT AECruiseMissile::GetChosenWire(AECruiseMissileHead *missileHead)
{
    if (missileHead == MissileHeadA)
        return iChosenWireA;
    return iChosenWireB;
}

// AECruiseMissile::CollectStaticMeshes: overrides the virtual function in slot 143. Adds the meshes
// of the parts.
UBOOL AECruiseMissile::CollectStaticMeshes(TArray<UStaticMesh *> &sm, const FZoneBits *_zonebits)
{
    if (AEGameplayObject::CollectStaticMeshes(sm, _zonebits)) {
        AEGameplayObject::CollectStaticMeshes(HeadInfo, sm);
        AEGameplayObject::CollectStaticMeshes(TubeInfo, sm);
        return 1;
    }
    return 0;
}

// AECruiseMissile::Detonate: the missile explodes and lets go of the players that work on it.
void AECruiseMissile::Detonate()
{
    SwitchState(CMIS_Exploding);
    if (MissileIntA) {
        if (MissileIntA->MissileHead && MissileIntA->MissileHead->Defuser)
            MissileIntA->PostInteract(MissileIntA->MissileHead->Defuser);
        XLevel->DestroyActor(MissileIntA);
    }
    if (MissileIntB) {
        if (MissileIntB->MissileHead && MissileIntB->MissileHead->Defuser)
            MissileIntB->PostInteract(MissileIntB->MissileHead->Defuser);
        XLevel->DestroyActor(MissileIntB);
    }
    eventDestroyObject();
}

// AECruiseMissile::NotifyBump: overrides the virtual function in slot 64. Plays the sound of the
// bump once.
void AECruiseMissile::NotifyBump(AActor *Other, INT Pill)
{
    UAudioSubsystem *Audio = XLevel->Engine->Audio;
    if (Audio && !Audio->IsPlaying(this, BumpSound))
        PlayActorSound(BumpSound, 0, 0, 0, 0, 0);
    AEGameplayObject::NotifyBump(Other, Pill);
}

// AECruiseMissile::Tick: overrides the virtual function in slot 44. Opens the head, pushes out the
// tube and waits for the wires.
UBOOL AECruiseMissile::Tick(FLOAT DeltaTime, ELevelTick TickType)
{
    if (!AEGameplayObject::Tick(DeltaTime, TickType))
        return 0;
    if (bPendingCut) {
        fCutTimer -= DeltaTime;
        if (fCutTimer < 0.0f) {
            Detonate();
            return 1;
        }
    }
    switch (eState) {
    case CMIS_Opening:
    case CMIS_Closing:
        if (!Head)
            return 0;
        if (eState == CMIS_Opening)
            CurrentOffset += DeltaTime;
        else
            CurrentOffset -= DeltaTime;
        Head->SetRelativeLocation(HeadInfo.PartTranslation + FVector(1.0f, 0, 0) * CurrentOffset
            * CapOpenedOffset);
        if (eState == CMIS_Opening && CurrentOffset > 1.0f)
            SwitchState(CMIS_Opened);
        else if (eState == CMIS_Closing && CurrentOffset < 0.0f)
            SwitchState(CMIS_Closed);
        break;
    case CMIS_ExtractingTube:
        if (!Tube)
            return 0;
        CurrentOffset += DeltaTime;
        Tube->SetRelativeLocation(TubeInfo.PartTranslation + FVector(0, 0, 1.0f) * CurrentOffset
            * TubeExtractedOffset);
        if (CurrentOffset > 1.0f) {
            Tube->bPickable = 1;
            Tube->eventStoppedMoving();
            SwitchState(CMIS_Opened);
        }
        break;
    }
    if (MissileHeadA && MissileHeadA->Defuser && MissileHeadA->iSelectedWire == iChosenWireA)
        MissileHeadA->Defuser->eventRumbleShake(0.1f, 1.0f, 0);
    if (MissileHeadB && MissileHeadB->Defuser && MissileHeadB->iSelectedWire == iChosenWireB)
        MissileHeadB->Defuser->eventRumbleShake(0.1f, 1.0f, 0);
    return 1;
}

// AECruiseMissile::UpdatePart: puts one part in its place and makes it when it is missing.
void AECruiseMissile::UpdatePart(AEGameplayObject **part, UClass *objClass, const FsPartInfo &info,
    AEGameplayObject *objBase)
{
    if (!*part)
        *part = Cast<AEGameplayObject>(XLevel->SpawnActor(objClass, NAME_None, GDefaultVector,
            FRotator(0, 0, 0)));
    (*part)->SetOwner(this);
    (*part)->SetCollisionSize(1.0f, 1.0f, 0);
    (*part)->bUseSimpleCol = 0;
    (*part)->SetStaticMesh(info.PartMesh);
    (*part)->SetBase(objBase);
    (*part)->SetRelativeLocation(info.PartTranslation);
    (*part)->SetRelativeRotation(FRotator(0, 0, 0));
    (*part)->bDamageable = 0;
}

// AECruiseMissile::SetInteraction: makes the interaction with one side of the head and puts it
// there.
void AECruiseMissile::SetInteraction(AEMissileInteraction **missileInt, UBOOL bInverted)
{
    if (!*missileInt)
        *missileInt = Cast<AEMissileInteraction>(XLevel->SpawnActor(
            AEMissileInteraction::StaticClass(), NAME_None, GDefaultVector, FRotator(0, 0, 0)));
    (*missileInt)->SetCollision(0);
    (*missileInt)->SetCollisionSize(100.0f, (*missileInt)->CollisionHeight, 0);
    (*missileInt)->Missile = this;
    (*missileInt)->SetOwner(Head);
    (*missileInt)->SetBase(Head);
    (*missileInt)->SetRelativeLocation(GDefaultVector);
    FLOAT Side = bInverted ? 1 : -1;
    (*missileInt)->SetRelativeRotation(FRotator(0.0f * Side, 16383.0f * Side, 0.0f * Side));
    (*missileInt)->bInverted = bInverted;
}

// AECruiseMissile::RefreshAllParts: overrides the virtual function in slot 168. Makes the key pad,
// the head and the tube.
void AECruiseMissile::RefreshAllParts()
{
    AEGameplayObject::RefreshAllParts();
    if (!KeyPad)
        KeyPad = Cast<AEKeyPad>(
            XLevel->SpawnActor(AEKeyPad::StaticClass(), NAME_None, GDefaultVector,
                FRotator(0, 0, 0)));
    KeyPad->SetBase(0);
    KeyPad->SetBase(this);
    KeyPad->SetRelativeLocation(FVector(19.0f, -14.5f, 0));
    KeyPad->SetRelativeRotation(FRotator(0, -16383, 0));
    UpdatePart(&Head, AEGameplayObject::StaticClass(), HeadInfo, this);
    UpdatePart((AEGameplayObject **)&Tube, AEGameplayObjectPickup::StaticClass(), TubeInfo, Head);
}

// AECruiseMissile::CutSuccess: shows the green light on the head.
void AECruiseMissile::CutSuccess(AActor *missileHead)
{
    if (missileHead)
        missileHead->Skins.AddItem(((AEchelonLevelInfo *)Level)->Led_Green_ON);
}

// AECruiseMissile::Defuse: somebody cut a wire. The second right wire disarms the missile, a wrong
// one sets it off.
void AECruiseMissile::Defuse(AECruiseMissileHead *head)
{
    if (head->iSelectedWire == GetChosenWire(head)) {
        if (head->Defuser && head->Defuser->Pawn)
            head->Defuser->Pawn->PlayActorSound(CutWireSound, 3, 0, 0, 0, 0);
        if (bPendingCut) {
            bPendingCut = 0;
            bDefused = 1;
            SwitchState(CMIS_ExtractingTube);
            if (Head)
                Head->Skins.AddItem(((AEchelonLevelInfo *)Level)->Led_Green_ON);
            head->Skins.AddItem(((AEchelonLevelInfo *)Level)->Led_Green_ON);
            if (MissileIntA) {
                if (MissileIntA->MissileHead && MissileIntA->MissileHead->Defuser)
                    MissileIntA->PostInteract(MissileIntA->MissileHead->Defuser);
                XLevel->DestroyActor(MissileIntA);
            }
            if (MissileIntB) {
                if (MissileIntB->MissileHead && MissileIntB->MissileHead->Defuser)
                    MissileIntB->PostInteract(MissileIntB->MissileHead->Defuser);
                XLevel->DestroyActor(MissileIntB);
            }
        } else {
            bPendingCut = 1;
            head->Skins.AddItem(((AEchelonLevelInfo *)Level)->Led_Green_ON);
        }
    } else
        Detonate();
}

// AECruiseMissile::execSwitchState: script native. Changes the state of the missile.
void AECruiseMissile::execSwitchState(FFrame &Stack, void *const Result)
{
    P_GET_BYTE(NewState);
    P_FINISH;
    SwitchState((eMissileState)NewState);
}

// AECruiseMissile::PostBeginPlay: overrides the virtual function in slot 81. Chooses the wires, tells the key pad and
// makes the interactions.
void AECruiseMissile::PostBeginPlay()
{
    AEGameplayObject::PostBeginPlay();
    StaticLoadClass(AEInteractObject::StaticClass(), 0, L"EchelonIngredient.EMissileInteraction", 0, 1, 0);
    iChosenWireA = (INT)(appFrand() * 4) % 4;
    iChosenWireB = (INT)(appFrand() * 4) % 4;
    if (KeyPad) {
        TArray<AActor *> &Objects = KeyPad->TriggeredObjects;
        if (Objects.FindItemIndex(this) == -1)
            Objects(Objects.AddZeroed()) = this;
    }
    SetInteraction(&MissileIntA, 0);
    SetInteraction(&MissileIntB, 1);
    SwitchState(CMIS_Closed);
}
