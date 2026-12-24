// cryo_tank_side_methods.cpp -- AECryoTankSide: one side of the cryogenic tank with its vials
#include "../../engine/engine.h"
#include "../../level/level.h"
#include "../../materials/material.h"
#include "../../object/class.h"
#include "../player/echelon_player_controller.h"
#include "cryo_tank.h"
#include "cryo_tank_side.h"

// AECryoTankSide::CollectTextures: overrides the virtual function in slot 142. Adds the mark of a
// chosen vial.
UBOOL AECryoTankSide::CollectTextures(TArray<UTexture *> &tex, const FZoneBits *_zonebits)
{
    if (AEGameplayObject::CollectTextures(tex, _zonebits)) {
        if (selMaterial)
            selMaterial->CollectStreamedTextures(tex);
        return 1;
    }
    return 0;
}

// AECryoTankSide::Tick: overrides the virtual function in slot 44. The vials fill again while the
// tank is reset.
UBOOL AECryoTankSide::Tick(FLOAT DeltaTime, ELevelTick TickType)
{
    if (!AEGameplayObject::Tick(DeltaTime, TickType))
        return 0;
    if (!MainCryoTank)
        return 0;
    if (!MainCryoTank->bResetting)
        return 0;
    for (INT i = 0; i < VialInfos.Num(); i++) {
        const FstVialInfo &Info = VialInfos(i);
        AEGameplayObject *Vial = Info.VialObject;
        if (Vial->DrawScale3D.Z != 1.0f) {
            FVector Scale = Vial->DrawScale3D;
            Scale.Z = Clamp(DeltaTime / MainCryoTank->fLiquidRefillTime + Scale.Z, 0.0f, 1.0f);
            Info.VialObject->SetDrawScale3D(Scale);
        }
    }
    return 1;
}

// AECryoTankSide::MixVial: takes one part out of the chosen vial and adds its color to the mixture.
void AECryoTankSide::MixVial()
{
    FstVialInfo &Info = VialInfos(iSelectedVial);
    if (Info.iRemainingShots) {
        Info.iRemainingShots--;
        FVector Scale = Info.VialObject->DrawScale3D;
        Scale.Z -= 1.0f / MainCryoTank->CurrentRecipeInfo.iVialShots;
        Info.VialObject->SetDrawScale3D(Scale);
        Mixer->PlayActorSound(MainCryoTank->FillSound, 3, 0, 0, 0, 0);
        MainCryoTank->MainMixVial((eCryoColor)Info.eVialColor);
    }
}

// AECryoTankSide::MixAntidote: the liquid in the test tube rises.
void AECryoTankSide::MixAntidote()
{
    if (Mixer)
        Mixer->eventAltComCancel(0);
    FVector Scale = TestTube.VialObject->DrawScale3D;
    Scale.Z += 0.5f / MainCryoTank->CurrentRecipeInfo.iRecipeMixShot;
    TestTube.VialObject->SetDrawScale3D(Scale);
}

// AECryoTankSide::CustomizeViewPosRot: overrides the virtual function in slot 178. Where the camera
// looks at the tank on a split screen.
void AECryoTankSide::CustomizeViewPosRot(FVector &relPos, FRotator &relRot)
{
    if (XLevel->Engine->bMultiplayer && !XLevel->Engine->bOnline) {
        relPos = FVector(360.0f, 0, -64.0f);
        relRot = FRotator(0, 14500, 0);
    }
}

// AECryoTankSide::CreatePart: puts a full vial in its place and makes it when it is missing.
void AECryoTankSide::CreatePart(FstVialInfo *info)
{
    if (!info->VialObject)
        info->VialObject = Cast<AEGameplayObject>(XLevel->SpawnActor(
            AEGameplayObject::StaticClass(), NAME_None, GDefaultVector, FRotator(0, 0, 0)));
    info->VialObject->SetCollision(0);
    info->VialObject->SetBase(this);
    info->VialObject->SetRelativeLocation(info->VialRelPos);
    info->VialObject->SetRelativeRotation(FRotator(0, 0, 0));
    info->VialObject->bRenderAtEndOfFrame = bRenderAtEndOfFrame;
    info->VialObject->HeatIntensity = HeatIntensity;
    info->VialObject->bSideFadeEffect = 0;
    info->VialObject->bRemote = bRemote;
    info->VialObject->SetStaticMesh(VialLiquidMesh);
    info->VialObject->SetDrawScale3D(FVector(1.0f, 1.0f, 1.0f));
    info->iRemainingShots = MainCryoTank->CurrentRecipeInfo.iVialShots;
}

// AECryoTankSide::RefreshVials: marks the chosen vial.
void AECryoTankSide::RefreshVials()
{
    for (INT i = 0; i < VialInfos.Num(); i++) {
        FstVialInfo &Info = VialInfos(i);
        Info.VialObject->bSideFadeEffect = 0;
        Info.VialObject->HeatIntensity = i != iSelectedVial ? 0.0f : 1.0f;
        if (i != iSelectedVial)
            Info.VialObject->Skins.Empty(1);
        else
            Info.VialObject->Skins.AddItem(selMaterial);
    }
}

// AECryoTankSide::InitAll: fills the vials, empties the test tube and chooses the first vial.
void AECryoTankSide::InitAll()
{
    for (INT i = 0; i < VialInfos.Num(); i++)
        CreatePart(&VialInfos(i));
    CreatePart(&TestTube);
    TestTube.VialObject->SetStaticMesh(TestTubeLiquidMesh);
    TestTube.VialObject->SetDrawScale3D(FVector(1.0f, 1.0f, 0));
    iSelMin = this == MainCryoTank->TankSideA ? MainCryoTank->ColorsSideA(0) - 1
        : MainCryoTank->ColorsSideB(0) - 1;
    iSelMax = this == MainCryoTank->TankSideA
        ? MainCryoTank->ColorsSideA(MainCryoTank->ColorsSideA.Num() - 1) - 1
                                              : MainCryoTank->ColorsSideB(
                                                  MainCryoTank->ColorsSideB.Num() - 1) - 1;
    iSelectedVial = MainCryoTank->bResetting ? -1 : iSelMin;
    RefreshVials();
}

// AECryoTankSide::SelectVial: chooses the next vial or the one before it.
void AECryoTankSide::SelectVial(const UBOOL &bNext)
{
    iSelectedVial += bNext ? 1 : -1;
    if (iSelectedVial < iSelMin)
        iSelectedVial = iSelMax;
    else if (iSelectedVial > iSelMax)
        iSelectedVial = iSelMin;
    if (Mixer)
        Mixer->eventAltComCancel(1);
    RefreshVials();
}
