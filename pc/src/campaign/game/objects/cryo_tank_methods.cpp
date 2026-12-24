// cryo_tank_methods.cpp -- AECryoTank: the tank in which the player mixes the antidote
#include "../../actor/volumes.h"
#include "../../core/platform_windows.h"
#include "../../level/level.h"
#include "../../object/class.h"
#include "../interactions/pickup_interaction.h"
#include "../mission/echelon_level_info.h"
#include "../player/echelon_player_controller.h"
#include "cryo_tank_side.h"
#include "../../core/compiled_out_check.h"
#include "cryo_tank.h"

// AECryoTank::GetRandomColor: one of the three colors that belong to a side.
eCryoColor AECryoTank::GetRandomColor(const eCryoSide &side) const
{
    return (eCryoColor)(BYTE)((INT)(appFrand() * 3) % 3 + side * 3 + 1);
}

// IsSameMixture: whether the mixture follows the recipe so far. The name is invented.
static UBOOL IsSameMixture(const TArray<FstRecipeSequence> &Mixture,
    const TArray<FstRecipeSequence> &Recipe)
{
    for (INT i = 0; i < Mixture.Num(); i++)
        if (Mixture(i).eColorA != Recipe(i).eColorA || Mixture(i).eColorB != Recipe(i).eColorB)
            return 0;
    return 1;
}

// AECryoTank::ResetAntidote: a mistake costs one chance. The last one ends the game, the others
// start the alarm and fill the tank again.
void AECryoTank::ResetAntidote()
{
    if (!CurrentRecipeInfo.iNbChances) {
        if (TankSideA && TankSideA->Interaction)
            TankSideA->Interaction->PostInteract(TankSideA->Mixer);
        if (TankSideB && TankSideB->Interaction)
            TankSideB->Interaction->PostInteract(TankSideB->Mixer);
        if (FailedPatternID != NAME_None && FailedLabel != NAME_None)
            Level->sendPatternEvent(FailedPatternID, FailedLabel);
        return;
    }
    CurrentRecipeInfo.iNbChances--;
    if (AIZone)
        AIZone->StartAlarm(0, 0, Location, 0, 0);
    bResetting = 1;
    fMixTimeStamp = 0;
    if (TankSideA) {
        TankSideA->iSelectedVial = -1;
        TankSideA->RefreshVials();
    }
    if (TankSideB) {
        TankSideB->iSelectedVial = -1;
        TankSideB->RefreshVials();
    }
    if (SteamClass)
        for (INT i = 0; i < SteamInfos.Num(); i++) {
            const FstSteamInfo &Steam = SteamInfos(i);
            XLevel->SpawnActor(SteamClass, NAME_None, Steam.SteamRelPos, Steam.SteamRelRot);
        }
}

// AECryoTank::MainReset: starts the mixture from the beginning.
void AECryoTank::MainReset()
{
    CurrentMixture.Empty();
    bResetting = 0;
    fResetLeftTime = fResetTime;
    if (TankSideA)
        TankSideA->InitAll();
    if (TankSideB)
        TankSideB->InitAll();
}

// AECryoTank::Tick: overrides the virtual function in slot 44. The second color must come in time.
// The test tubes run empty while the tank is reset.
UBOOL AECryoTank::Tick(FLOAT DeltaTime, ELevelTick TickType)
{
    if (!AEGameplayObject::Tick(DeltaTime, TickType))
        return 0;
    if (fMixTimeStamp == 0.0f && !bResetting)
        return 0;
    AECryoTankSide *Side = TankSideA ? TankSideA : TankSideB;
    if (!Side)
        return 0;
    AECryoTankSide *Other = Side != TankSideA ? TankSideA : TankSideB;
    if (fMixTimeStamp > 0.0f) {
        fMixTimeStamp -= DeltaTime;
        if (fMixTimeStamp <= 0.0f)
            ResetAntidote();
    }
    if (!bResetting)
        return 0;
    fResetLeftTime -= DeltaTime;
    AEGameplayObject *Tube = Side->TestTube.VialObject;
    FVector Scale = Tube->DrawScale3D;
    Scale.Z = Clamp(Scale.Z - DeltaTime / fLiquidRefillTime, 0.0f, 1.0f);
    Tube->SetDrawScale3D(Scale);
    if (Other)
        Other->TestTube.VialObject->SetDrawScale3D(Scale);
    if (fResetLeftTime <= 0.0f)
        MainReset();
    return 1;
}

// AECryoTank::GenerateAntidote: draws the blood type and the recipe.
void AECryoTank::GenerateAntidote()
{
    eAntidoteBlood = (INT)(appFrand() * 3) % 3;
    AntidoteRecipe.Empty();
    check(CurrentRecipeInfo.iRecipeMixShot > 0);
    for (INT i = 0; i < CurrentRecipeInfo.iRecipeMixShot; i++) {
        FstRecipeSequence &Step = AntidoteRecipe(AntidoteRecipe.AddZeroed());
        Step.eColorA = GetRandomColor(eCRYOSIDE_A);
        Step.eColorB = GetRandomColor(eCRYOSIDE_B);
    }
}

// AECryoTank::MainMixVial: adds a color to the mixture and compares the mixture with the recipe.
void AECryoTank::MainMixVial(const eCryoColor &color)
{
    if (TankSideA)
        TankSideA->MixAntidote();
    if (TankSideB)
        TankSideB->MixAntidote();
    eCryoSide Side = GetColorSide(color);
    FstRecipeSequence *Last;
    UBOOL bNew = 1;
    if (CurrentMixture.Num()) {
        Last = &CurrentMixture(CurrentMixture.Num() - 1);
        if (Side == eCRYOSIDE_A && Last->eColorA && !Last->eColorB) {
            ResetAntidote();
            return;
        }
        if (Side == eCRYOSIDE_B && Last->eColorB && !Last->eColorA) {
            ResetAntidote();
            return;
        }
        if (!Last->eColorA || !Last->eColorB)
            bNew = 0;
    }
    check(!bNew || CurrentMixture.Num() < CurrentRecipeInfo.iRecipeMixShot);
    if (bNew)
        Last = &CurrentMixture(CurrentMixture.AddZeroed());
    if (Side == eCRYOSIDE_A)
        Last->eColorA = color;
    else
        Last->eColorB = color;
    if (Last->eColorA && Last->eColorB)
        fMixTimeStamp = 0;
    else
        fMixTimeStamp = fMixAllowedDelay;
    // FAKEMATCH: the original wrote the mixture to a log that this build compiles out. Only the
    // loop is left.
    for (INT i = 0; i < CurrentMixture.Num(); i++) {
    }
    if (Last->eColorA && Last->eColorB) {
        if (IsSameMixture(CurrentMixture, AntidoteRecipe)) {
            if (CurrentMixture.Num() >= CurrentRecipeInfo.iRecipeMixShot) {
                bMixCompleted = 1;
                if (TankSideA && TankSideA->Interaction)
                    TankSideA->Interaction->Interact(TankSideA->Mixer);
                if (TankSideB && TankSideB->Interaction)
                    TankSideB->Interaction->Interact(TankSideB->Mixer);
                SendPattern((eGOMsgEvent)0);
                if (TankSideA && TankSideA->Mixer)
                    TankSideA->Mixer->PlayActorSound(FinalSound, 3, 0, 0, 0, 0);
                else if (TankSideB && TankSideB->Mixer)
                    TankSideB->Mixer->PlayActorSound(FinalSound, 3, 0, 0, 0, 0);
                if (TestTube) {
                    if (TestTube->Interaction)
                        XLevel->DestroyActor(TestTube->Interaction);
                    TestTube->InteractionClass = AEPickupInteraction::StaticClass();
                    TestTube->Interaction =
                        (AEInteractObject *)XLevel->SpawnActor(TestTube->InteractionClass,
                        NAME_None,
                        TestTube->Location, TestTube->Rotation, 0, 0, 0, TestTube);
                }
            }
        } else
            ResetAntidote();
    }
}

// AECryoTank::PostBeginPlay: overrides the virtual function in slot 81. The recipe depends on the
// difficulty.
void AECryoTank::PostBeginPlay()
{
    AEGameplayObject::PostBeginPlay();
    eCryoTankDiffLevel = ((AEchelonLevelInfo *)Level)->m_eMissionDifficulty - 1;
    CurrentRecipeInfo = RecipeDifficultyInfos(eCryoTankDiffLevel);
    MainReset();
    GenerateAntidote();
}
