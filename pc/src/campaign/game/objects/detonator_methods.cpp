// detonator_methods.cpp -- AEDetonator: a bomb with four wires. The player cuts the wire that is
// hot at the moment.
#include <math.h>
#include "../../engine/engine.h"
#include "../../level/level.h"
#include "../../materials/material.h"
#include "../../math/app_math.h"
#include "../../object/class.h"
#include "../interactions/interact_object.h"
#include "../mission/echelon_level_info.h"
#include "../pawn/echelon_pawn.h"
#include "../player/echelon_player_controller.h"
#include "detonator.h"
#include "ir_sensor.h"

// AEDetonator::IsCutWire: whether a wire is the one that was cut.
UBOOL AEDetonator::IsCutWire(const INT &idx) const
{
    if (iCutWire == -1)
        return 0;
    return idx == iCutWire;
}

// AEDetonator::CollectTextures: overrides the virtual function in slot 142. Adds the textures of
// the two materials.
UBOOL AEDetonator::CollectTextures(TArray<UTexture *> &tex, const FZoneBits *_zonebits)
{
    if (AEGameplayObject::CollectTextures(tex, _zonebits)) {
        if (selMaterial)
            selMaterial->CollectStreamedTextures(tex);
        if (redLaserMaterial)
            redLaserMaterial->CollectStreamedTextures(tex);
        return 1;
    }
    return 0;
}

// AEDetonator::ShouldBeTraceBy: overrides the virtual function in slot 62. What belongs to the bomb
// goes through it.
UPrimitive *AEDetonator::ShouldBeTraceBy(AActor *SourceActor, DWORD TraceFlags, UBOOL &bProjHit)
{
    if (SourceActor && SourceActor->Owner == this)
        return 0;
    return AEGameplayObject::ShouldBeTraceBy(SourceActor, TraceFlags, bProjHit);
}

// AEDetonator::PostScriptDestroyed: overrides the virtual function in slot 61. Removes the parts.
void AEDetonator::PostScriptDestroyed()
{
    AEGameplayObject::PostScriptDestroyed();
    for (INT i = 0; i < Digits.Num(); i++) {
        if (Digits(i))
            XLevel->DestroyActor(Digits(i));
    }
    for (INT j = 0; j < Wires.Num(); j++) {
        if (Wires(j))
            XLevel->DestroyActor(Wires(j));
    }
    if (HighResLaser)
        XLevel->DestroyActor(HighResLaser);
}

// AEDetonator::RefreshAllParts: overrides the virtual function in slot 168. Fixes the sensor to the
// bomb.
void AEDetonator::RefreshAllParts()
{
    if (LinkedSensor) {
        LinkedSensor->SetBase(this);
        LinkedSensor->SetRelativeLocation(FVector(0, 0, -7.306971f));
        LinkedSensor->SetRelativeRotation(FRotator(0, 0, 0));
        LinkedSensor->bHidden = 1;
        LinkedSensor->VisualType = IRVT_Normal;
    }
}

// AEDetonator::UpdateDigits: shows the time that is left, seconds and hundredths, and beeps each
// second.
void AEDetonator::UpdateDigits()
{
    if (!LinkedHighRes)
        return;
    INT Seconds = fDetonateTimer;
    INT Tens = Seconds / 10;
    INT Units = Seconds % 10;
    if (Units != iLastSecond) {
        if (Units == 1 && Tens == 0)
            Defuser->Pawn->PlayActorSound(BeepLastSound, 3, 0, 0, 0, 0);
        else
            Defuser->Pawn->PlayActorSound(BeepSecSound, 3, 0, 0, 0, 0);
    }
    iLastSecond = Units;
    INT Hundredths = (fDetonateTimer - Seconds) * 100.0f;
    LinkedHighRes->Digits(eDIGIT_MinDecimal)->SetStaticMesh(
        HighResMeshes(eDETONATOR_Digit0 + Tens));
    LinkedHighRes->Digits(eDIGIT_MinUnit)->SetStaticMesh(HighResMeshes(eDETONATOR_Digit0 + Units));
    LinkedHighRes->Digits(eDIGIT_Column)->SetStaticMesh(HighResMeshes(eDETONATOR_DigitColumn));
    LinkedHighRes->Digits(eDIGIT_SecDecimal)->SetStaticMesh(
        HighResMeshes(eDETONATOR_Digit0 + Hundredths / 10));
    LinkedHighRes->Digits(eDIGIT_SecUnit)->SetStaticMesh(
        HighResMeshes(eDETONATOR_Digit0 + Hundredths % 10));
}

// AEDetonator::UpdateWireEffects: heats the chosen wire and cools it down again. The controller
// shakes when the player has that wire.
void AEDetonator::UpdateWireEffects()
{
    if (!Defuser)
        return;
    FLOAT Heat = 0;
    FLOAT Ramp = fWireActiveTime * 0.2f;
    switch (eState) {
    case DETSTATE_Emitting:
        if (fElapsedTime <= Ramp)
            Heat = fElapsedTime / Ramp;
        else if (fElapsedTime >= fWireActiveTime - Ramp)
            Heat = 1.0f - (fElapsedTime - (fWireActiveTime - Ramp)) / Ramp;
        else
            Heat = 1.0f;
        break;
    case DETSTATE_Pause:
        Heat = 0;
        break;
    }
    if (LinkedHighRes)
        LinkedHighRes->Wires(iChosenWire)->HeatIntensity = Heat;
    if (Defuser && iSelectedWire == iChosenWire && Heat != 0)
        Defuser->eventRumbleShake(0.1f, Heat, 0);
}

// AEDetonator::Detonate: the bomb goes off, the linked one too.
void AEDetonator::Detonate()
{
    if (eState == DETSTATE_Defused || eState == DETSTATE_Detonated)
        return;
    eState = DETSTATE_Detonated;
    AController *Player = Defuser ? Defuser : Instigator ? Instigator->Controller : 0;
    if (DetonatePatternID != NAME_None && DetonateJumpLabel != NAME_None)
        Level->sendPatternEvent(DetonatePatternID, DetonateJumpLabel, Player);
    if (LinkedSensor)
        LinkedSensor->Destructed();
    if (LinkedDetonator)
        LinkedDetonator->Detonate();
    if (Interaction) {
        if (Defuser)
            Interaction->PostInteract(Defuser);
        XLevel->DestroyActor(Interaction);
        Interaction = 0;
    }
}

// AEDetonator::CustomizeViewPosRot: overrides the virtual function in slot 178. The view when two
// players share the screen.
void AEDetonator::CustomizeViewPosRot(FVector &relPos, FRotator &relRot)
{
    if (XLevel->Engine->bMultiplayer && !XLevel->Engine->bOnline) {
        relPos = FVector(180.0f, 22.8f, 0);
        relRot = FRotator(600, 28500, 2000);
    }
}

// AEDetonator::Destructed: overrides the virtual function in slot 171.
void AEDetonator::Destructed()
{
    Detonate();
    AEGameplayObject::Destructed();
}

// AEDetonator::UpdatePart: makes a part when it is missing, gives it its mesh and fixes it to the
// bomb.
void AEDetonator::UpdatePart(AEGameplayObject **part, const BYTE &val)
{
    if (!*part)
        *part = Cast<AEGameplayObject>(XLevel->SpawnActor(AEGameplayObject::StaticClass(),
            NAME_None, Location,
            Rotation, 0, 0, 0, this));
    (*part)->SetCollision(0);
    (*part)->SetStaticMesh(HighResMeshes(val));
    (*part)->SetBase(this);
    (*part)->SetRelativeLocation(GDefaultVector);
    (*part)->SetRelativeRotation(FRotator(0, 0, 0));
    (*part)->bElectricObject = bElectricObject;
    (*part)->bEEVActive = bEEVActive;
    (*part)->bRenderAtEndOfFrame = bRenderAtEndOfFrame;
    (*part)->bRemote = Defuser->bRemote;
}

// AEDetonator::StopCountdown: the bomb is safe.
void AEDetonator::StopCountdown()
{
    bPendingCut = 0;
    bCountdownStarted = 0;
    eState = DETSTATE_Defused;
    Defuser->Pawn->PlayActorSound(BeepSecSound, 3, 0, 0, 0, 0);
    eventTrigger(this, Defuser->Pawn, NAME_None);
    if (LinkedSensor)
        LinkedSensor->Destructed();
    if (Interaction) {
        Interaction->PostInteract(Defuser);
        XLevel->DestroyActor(Interaction);
        Interaction = 0;
    }
    AddChangedActor(AI_CHANGED_DEVICE_OFF);
}

// AEDetonator::PostBeginPlay: overrides the function of AEGameplayObject. Makes the beam of the
// sensor red.
void AEDetonator::PostBeginPlay()
{
    AEGameplayObject::PostBeginPlay();
    if (LinkedSensor) {
        LinkedSensor->SetOwner(this);
        if (LinkedSensor->SensorType == IRT_Emitter) {
            LinkedSensor->CreateLaserBeam();
            LinkedSensor->Laser->Skins.AddItem(redLaserMaterial);
        }
    }
}

// AEDetonator::CreateDigits: makes the five parts of the display.
void AEDetonator::CreateDigits()
{
    UBOOL Exists = Digits.Num() > 0;
    for (INT i = 0; i < 5; i++) {
        FVector Offset = GDefaultVector;
        Offset.Y -= i * 20.0f;
        AEGameplayObject **Digit;
        if (Exists && Digits.Num() > i)
            Digit = &Digits(i);
        else {
            Digit = &Digits(Digits.AddZeroed());
            *Digit = Cast<AEGameplayObject>(XLevel->SpawnActor(AEGameplayObject::StaticClass(),
                NAME_None, Location,
                Rotation, 0, 0, 0, this));
        }
        (*Digit)->SetCollision(0);
        (*Digit)->SetBase(this);
        (*Digit)->SetStaticMesh(0);
        (*Digit)->SetRelativeLocation(Offset);
        (*Digit)->bRenderAtEndOfFrame = bRenderAtEndOfFrame;
        (*Digit)->HeatIntensity = HeatIntensity;
        (*Digit)->bSideFadeEffect = 0;
        (*Digit)->bRemote = Defuser->bRemote;
    }
}

// AEDetonator::RefreshWires: shows which wire is hot and which one the player has.
void AEDetonator::RefreshWires()
{
    for (INT i = 0; i < 4; i++) {
        AEGameplayObject *Wire = Wires(i);
        Wire->bSideFadeEffect = 0;
        Wire->HeatIntensity = i != LinkedLowRes->iChosenWire ? 0 : Wire->HeatIntensity;
        Wire->bElectricObject = i == LinkedLowRes->iChosenWire;
        Wire->StaticInvIntensity = Wire->HeatIntensity * 255.0f;
        if (i != LinkedLowRes->iSelectedWire)
            Wire->Skins.Empty(1);
        else
            Wire->Skins.AddItem(selMaterial);
    }
}

// AEDetonator::InitAll: makes all parts of the bomb that the player sees close up.
void AEDetonator::InitAll()
{
    CreateDigits();
    if (!HighResLaser)
        UpdatePart(&HighResLaser, eDETONATOR_Laser);
    HighResLaser->bHidden = bCountdownStarted || eState == DETSTATE_Defused;
    HighResLaser->HeatIntensity = 0.4f;
    if (!Wires.Num())
        Wires.AddZeroed(4);
    for (INT i = 0; i < Wires.Num(); i++)
        UpdatePart(&Wires(i), eDETONATOR_SolidWire1 + i);
    RefreshWires();
}

// AEDetonator::SelectWire: goes to the next wire or the one before.
void AEDetonator::SelectWire(const UBOOL &bNext)
{
    iSelectedWire += bNext ? 1 : -1;
    if (iSelectedWire < 0)
        iSelectedWire = 3;
    else if (iSelectedWire >= 4)
        iSelectedWire = 0;
    if (Defuser)
        Defuser->eventAltComCancel(1);
    if (LinkedHighRes)
        LinkedHighRes->RefreshWires();
}

// AEDetonator::PickRandomWire: chooses the wire that gets hot next.
void AEDetonator::PickRandomWire()
{
    INT OldWire = iChosenWire;
    do {
        iChosenWire = (INT)(appFrand() * 4.0f) % 4;
    } while (IsCutWire(iChosenWire));
    if (Defuser && iChosenWire != OldWire)
        Defuser->eventAltComCancel(1);
    if (LinkedHighRes)
        LinkedHighRes->RefreshWires();
}

// AEDetonator::CutWire: cuts the wire the player has. The first cut starts the time, the second one
// stops it. Both bombs must be cut within a short time. A wire that is not hot sets the bomb off.
void AEDetonator::CutWire()
{
    if (eState > DETSTATE_Pause || IsCutWire(iSelectedWire))
        return;
    if (iSelectedWire == iChosenWire) {
        Defuser->Pawn->PlayActorSound(CutWireSound, 3, 0, 0, 0, 0);
        Defuser->eventAltComCancel(0);
        if (bCountdownStarted) {
            if (!LinkedDetonator->bPendingCut) {
                if (bPendingCut)
                    Detonate();
                else
                    PendingCut();
            } else {
                StopCountdown();
                if (LinkedDetonator)
                    LinkedDetonator->StopCountdown();
            }
        } else {
            if (!LinkedDetonator->bPendingCut) {
                if (bPendingCut)
                    Detonate();
                else
                    PendingCut();
            } else {
                StartCountdown();
                if (LinkedDetonator)
                    LinkedDetonator->StartCountdown();
                if (LinkedSensor && Defuser) {
                    static FName Deactivate(L"Deactivate", FNAME_Intrinsic);
                    LinkedSensor->eventTrigger(this, Defuser->Pawn, Deactivate);
                }
                iCutWire = iSelectedWire;
            }
        }
        if (LinkedHighRes)
            LinkedHighRes->Wires(iSelectedWire)->SetStaticMesh(
                HighResMeshes(eDETONATOR_CutWire1 + iSelectedWire));
        PickRandomWire();
    } else
        Detonate();
}

// AEDetonator::Tick: overrides the virtual function in slot 44. The wires get hot in turn and the
// time runs.
UBOOL AEDetonator::Tick(FLOAT DeltaTime, ELevelTick TickType)
{
    if (AEGameplayObject::Tick(DeltaTime, TickType) && !bHighRes && eState != DETSTATE_Defused
            && eState != DETSTATE_Detonated) {
        fElapsedTime += DeltaTime;
        switch (eState) {
        case DETSTATE_Emitting:
            if (fElapsedTime >= fWireActiveTime) {
                eState = DETSTATE_Pause;
                fElapsedTime -= fWireActiveTime;
            }
            break;
        case DETSTATE_Pause:
            if (fElapsedTime >= fWirePauseTime) {
                eState = DETSTATE_Emitting;
                PickRandomWire();
                fElapsedTime -= fWirePauseTime;
            }
            break;
        }
        UpdateWireEffects();
        if (bPendingCut) {
            fCutTimer -= DeltaTime;
            if (fCutTimer <= 0) {
                Detonate();
                return 1;
            }
        }
        if (bCountdownStarted) {
            fDetonateTimer -= DeltaTime;
            if (fDetonateTimer <= 0) {
                Detonate();
                return 1;
            }
            UpdateDigits();
        }
        if (Defuser)
            GetName();  // the name for a message that was compiled out
        return 1;
    }
    return 0;
}
