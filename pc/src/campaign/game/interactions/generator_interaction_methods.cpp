// generator_interaction_methods.cpp -- AEGeneratorInteraction: the player switches a generator or
// pierces its tank
#include "../../actor/pawns.h"
#include "../../core/app_text.h"
#include "../../level/level.h"
#include "../objects/generator.h"
#include "../objects/knife.h"
#include "../pawn/echelon_pawn.h"
#include "../player/echelon_player_controller.h"
#include "generator_interaction.h"

// AEGeneratorInteraction::PostInteract: overrides the function of AEInteractObject. A generator is
// pierced once only.
void AEGeneratorInteraction::PostInteract(AController *instigator)
{
    AEInteractObject::PostInteract(instigator);
    instigator->Interaction = 0;
    if (MyActionType == 1)
        XLevel->DestroyActor(this);
}

// AEGeneratorInteraction::IsAvailable: overrides the function of AEInteractObject. The player does
// not stand in front.
UBOOL AEGeneratorInteraction::IsAvailable()
{
    FCoords Coords = GMath.UnitCoords / Owner->Rotation;
    FVector PlayerLocation = InteractionPlayerController->Pawn->Location;
    PlayerLocation.Z = Owner->Location.Z;
    FVector Direction = (PlayerLocation - Owner->Location).SafeNormal();
    if ((-Coords.YAxis | Direction) < -0.2f)
        return 0;
    return AEInteractObject::IsAvailable();
}

// AEGeneratorInteraction::InitInteract: overrides the function of AEInteractObject.
void AEGeneratorInteraction::InitInteract(AController *instigator, BYTE actionIdx)
{
    AEPlayerController *EPC = (AEPlayerController *)instigator;
    AEInteractObject::InitInteract(EPC, actionIdx);
    EPC->Interaction = this;
    MyActionType = actionIdx;
    if (!actionIdx) {
        EPC->eventNotifySwitchObject(this);
        Interact(EPC);
    } else {
        static FName s_PierceObject(L"s_PierceObject", FNAME_Intrinsic);
        eventActorGotoState(EPC, s_PierceObject, NAME_None);
    }
}

// AEGeneratorInteraction::Interact: overrides the function of AEInteractObject. The knife goes into
// the tank.
void AEGeneratorInteraction::Interact(AController *instigator)
{
    AEPlayerController *EPC = (AEPlayerController *)instigator;
    AEInteractObject::Interact(EPC);
    if (!MyActionType) {
        static FName s_Toggle(L"Toggle", FNAME_Intrinsic);
        MyGenerator->eventTrigger(this, EPC->Pawn, s_Toggle);
    } else if (MyActionType == 1) {
        AEKnife *Knife = EPC->Knife;
        FVector HitLocation, HitNormal;
        FName HitBone;
        FVector TraceEnd = Knife->ToWorld(FVector(-10.0f, 0, 0));
        FVector TraceStart = Knife->ToWorld(FVector(30.0f, 0, 0));
        EPC->Pawn->TraceBoneCheck(HitBone, HitLocation, HitNormal, TraceStart, TraceEnd, 0, 0, 0);
        MyGenerator->eventTakeDamage(0, EPC->Pawn, HitLocation, HitNormal, GDefaultVector, DM_Knife,
            0);
    }
    PostInteract(EPC);
}

// AEGeneratorInteraction::GetDescription: overrides the function of AEInteractObject.
void AEGeneratorInteraction::GetDescription(TArray<FstInteractionInfo> &actions,
    APlayerController *epc)
{
    AddAction(actions, Localize(L"Interaction", L"GeneratorSwitch", L"Localization\\HUD", 0, 0, 1),
        0);
    AddAction(actions, Localize(L"Interaction", L"GeneratorPierce", L"Localization\\HUD", 0, 0, 1),
        1);
}
