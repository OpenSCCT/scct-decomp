// gameplay_object_light_links.cpp -- AEGameplayObjectLight: the lights that belong to an object, and its power
// The names are those of the virtual functions of AActor and AEGameplayObject that these methods replace.

#include "../../object/object_globals.h"
#include "echelon_light.h"
#include "gameplay_object_light.h"

// AEGameplayObjectLight::LinkedChangedActor (0x2f2910) -- the owner knows what else has changed with this object.
void AEGameplayObjectLight::LinkedChangedActor(TArray<AActor *> &LinkedChangedActor, UBOOL bRemovingFromList)
{
    if (Owner)
        Owner->LinkedChangedActor(LinkedChangedActor, bRemovingFromList);
}

// AEGameplayObjectLight::PreBuild (0x2f2b10) -- makes this object the controller of its lights.
void AEGameplayObjectLight::PreBuild()
{
    for (INT i = 0; i < LinkedLights.Num(); i++) {
        if (LinkedLights(i).Light)
            LinkedLights(i).Light->SetController(this, LinkedLights(i).LType == LLT_Normal);
    }
}

// AEGameplayObjectLight::PostBeginPlay (0x2f2bc0) -- keeps the heat of the object, hangs the beam on it and turns the
// light on.
void AEGameplayObjectLight::PostBeginPlay()
{
    AEGameplayObject::PostBeginPlay();
    InitialHeatIntensity = DefaultHeatIntensity = HeatIntensity;
    if (LightBeam)
        LightBeam->SetBase(this);
    eventTurnOn(0, 0);
}

// AEGameplayObjectLight::PostPropEditChange (0x2f2c60) -- in the editor: hangs the lights on the object, or takes them
// off, as their new setting says.
void AEGameplayObjectLight::PostPropEditChange(FName ChangedProp)
{
    AActor::PostPropEditChange(ChangedProp);
    static FName s_MakeBase(L"MakeBase", FNAME_Intrinsic);
    if (ChangedProp == s_MakeBase) {
        for (INT i = 0; i < LinkedLights.Num(); i++) {
            FsLinkedLight &Linked = LinkedLights(i);
            if (Linked.Light) {
                if (Linked.MakeBase && !Linked.Light->Base) {
                    Linked.Light->bMovable = 1;
                    Linked.Light->SetBase(0);
                    Linked.Light->SetBase(this);
                } else if (!Linked.MakeBase && Linked.Light->Base == this)
                    Linked.Light->SetBase(0);
            }
        }
    }
}

// AEGameplayObjectLight::Tick (0x2f2de0) -- brings the heat of the object to its normal value bit by bit.
UBOOL AEGameplayObjectLight::Tick(FLOAT DeltaTime, ELevelTick TickType)
{
    if (!AEGameplayObject::Tick(DeltaTime, TickType))
        return 0;

    if (HeatIntensity != DefaultHeatIntensity) {
        if (HeatIntensity > DefaultHeatIntensity)
            HeatIntensity = Max(DefaultHeatIntensity, HeatIntensity - DeltaTime);
        else
            HeatIntensity = Min(DefaultHeatIntensity, HeatIntensity + DeltaTime);
        for (INT i = 0; i < LinkedLights.Num(); i++) {
            FsLinkedLight &Linked = LinkedLights(i);
            if (Linked.Light)
                Linked.Light->CalculateBrightness();
        }
    }
    return 1;
}

// AEGameplayObjectLight::SetMalfunctionning (0x2f2fe0) -- a broken object flickers.
void AEGameplayObjectLight::SetMalfunctionning(UBOOL bOn)
{
    AEGameplayObject::SetMalfunctionning(bOn);
    MakeFlicker(bOn);
    eventTurnOn(0, 0);
}

// AEGameplayObjectLight::SelectLinked (0x2f33b0) -- in the editor: selects the lights together with the object.
void AEGameplayObjectLight::SelectLinked(TArray<AActor *> &LinkedActors)
{
    AEGameplayObject::SelectLinked(LinkedActors);
    for (INT i = 0; i < LinkedLights.Num(); i++)
        LinkedActors.AddUniqueItem(LinkedLights(i).Light);
}
