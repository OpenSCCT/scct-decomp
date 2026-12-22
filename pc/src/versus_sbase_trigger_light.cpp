// versus_sbase_trigger_light.cpp -- the trigger light's tick and network relevance
#include "versus_sbase_devices_layout.h"

enum { LT_None = 0 };
enum { DT_None = 0, DT_StaticMesh = 8 };

// ASTriggerLight::Tick: follows a change of the light's type with the corona and the shadow
// actors.
UBOOL ASTriggerLight::Tick(FLOAT DeltaTime, ELevelTick TickType)
{
    if (!AActor::Tick(DeltaTime, TickType))
        return 0;
    if (CurrentLightType != LightType) {
        CurrentLightType = LightType;
        if (LightType == LT_None) {
            bCorona = 0;
            for (INT i = 0; i < AssociatedShadowActors.Num(); i++)
                AssociatedShadowActors(i)->SetDrawType(DT_None);
        } else {
            bCorona = bInitialCorona;
            for (INT i = 0; i < AssociatedShadowActors.Num(); i++)
                AssociatedShadowActors(i)->SetDrawType(DT_StaticMesh);
        }
    }
    return 1;
}

// ASTriggerLight::IsNetRelevantFor
UBOOL ASTriggerLight::IsNetRelevantFor(APlayerController *RealViewer, AActor *Viewer,
                                       const FVector &SrcLocation)
{
    if (bAlwaysRelevant || bNoDelete)
        return 1;
    if (bHidden && !AmbientSound)
        return 0;
    FVector Delta = Location - SrcLocation;
    FLOAT DistSquared = Delta.X * Delta.X + Delta.Y * Delta.Y + Delta.Z * Delta.Z;
    if (DistSquared < DistAlwaysVisibleIn * DistAlwaysVisibleIn)
        return 1;
    if (DistSquared >= DistNeverVisibleOut * DistNeverVisibleOut)
        return 0;
    return GetLevel()->Model->FastLineCheck(Location, SrcLocation) != 0;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_TriggerLight(ASTriggerLight *Light, FVector *V)
{
    Escape(GNatives);
    Light->ASTriggerLight::IsNetRelevantFor(0, 0, *V);
    Light->ASTriggerLight::Tick(0, LEVELTICK_All);
}
