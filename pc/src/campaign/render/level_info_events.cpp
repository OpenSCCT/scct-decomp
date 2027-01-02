// level_info_events.cpp -- ALevelInfo: loading, edits in the editor, the actors that move by a dynamic event.

#include "level_info_views.h"
#include "render_interface.h"
#include "../actor/controllers.h"
#include "../actor/info_points.h"
#include "../actor/pawns.h"
#include "../engine/editor_globals.h"
#include "../engine/client.h"
#include "../engine/engine.h"
#include "../engine/game_info_class.h"
#include "../engine/streamer.h"
#include "../engine/viewport.h"
#include "../level/level.h"
#include "../level/primitive.h"

// The copy of this element type stands elsewhere (0xc7390).
template<> void TArray<FsDynamicEvent>::Remove(INT Index, INT Count);

// 0x3ff090: the rotation between two others
FRotator InterpolateRotator(FLOAT Alpha, FRotator &From, FRotator &To);

// ALevelInfo::TriggerDynamicEvent: starts the dynamic event of a name on the navigation mesh that it changes.
void ALevelInfo::TriggerDynamicEvent(FName &DynamicEventName, UBOOL bOnDestroy)
{
    for (INT i = 0; i < DynamicEvents.Num(); i++) {
        if (DynamicEvents(i).ID == DynamicEventName) {
            DynamicEvents(i).AffectedNavMeshActor->NavMesh->ApplyDynamicEvent(&DynamicEvents(i), bOnDestroy);
            return;
        }
    }
}

// ALevelInfo::PostEditChange
void ALevelInfo::PostEditChange()
{
    AZoneInfo::PostEditChange();
    if (Streamer)
        Streamer->Forget(XLevel);
    if (Weather && !((UWeatherOfLevel *)Weather)->IsEditorOnly())
        ((UWeatherOfLevel *)Weather)->Start(this, 1);
    ForceMaterState();
}

// ALevelInfo::Tick: moves the actors that a dynamic event sends from one place to another.
UBOOL ALevelInfo::Tick(FLOAT DeltaTime, ELevelTick TickType)
{
    if (DynLinear.Num() > 0)
        for (INT i = 0; i < DynLinear.Num(); i++) {
            DynLinear(i).CurrentDelta += DeltaTime;
            FLOAT Alpha = DynLinear(i).CurrentDelta / DynLinear(i).TargetDelta;
            Alpha = Min(Alpha, 1.0f);
            FRotator NewRotation;
            FVector NewLocation;
            NewRotation = InterpolateRotator(1.0f - Alpha, DynLinear(i).SourceRot, DynLinear(i).TargetRot);
            NewLocation = DynLinear(i).SourceLoc * (1.0f - Alpha) + DynLinear(i).TargetLoc * Alpha;
            DynLinear(i).DynActor->SetLocation(NewLocation);
            DynLinear(i).DynActor->SetRotation(NewRotation);
            if (Alpha >= 1.0f) {
                UBOOL bTouches = 0;
                for (INT j = 0; j < Game->pPlayerList.Num(); j++) {
                    if (Game->pPlayerList(j) && Game->pPlayerList(j)->Pawn) {
                        APawn *Player = Game->pPlayerList(j)->Pawn;
                        FCheckResult Hit(1.0f);
                        if (!DynLinear(i).DynActor->GetPrimitive()->PointCheck(Hit, DynLinear(i).DynActor, Player->Location,
                                                                              Player->GetCylinderExtent(), 0)) {
                            bTouches = 1;
                            break;
                        }
                    }
                }
                if (!bTouches) {
                    DynLinear(i).DynActor->ColFlagNPC = 4;
                    DynLinear(i).DynActor->ColFlagPlayer = 4;
                    DynLinear.Remove(i);
                    i--;
                }
            }
        }
    return 1;
}

// ALevelInfo::PostLoad
void ALevelInfo::PostLoad()
{
    for (INT i = 0; i < DynamicEvents.Num(); i++) {
        if (!DynamicEvents(i).AffectedNavMeshActor) {
            DynamicEvents.Remove(i);
            i--;
        }
    }
    ForceMaterState();
    if (GIsEditor) {
        for (INT i = 0; i < Patrols.Num(); i++) {
            for (INT j = 0; j < Patrols(i).Info.Num(); j++) {
                UEPatrolInfo *Info = Patrols(i).Info(j);
                for (INT k = 0; k < 3; k++) {
                    if (Info->SubPaths[k].ControlPoints.Num() > 2) {
                        FBSplineCurve Spline;
                        Spline.Init(Info->SubPaths[k].n, Info->SubPaths[k].t, Info->SubPaths[k].ControlPoints, 100);
                        FVector Last;
                        Spline.GetPoint(0, Last);
                        FLOAT Length = 0.0f;
                        for (INT l = 1; l < 100; l++) {
                            FVector Point;
                            Spline.GetPoint(l, Point);
                            Length += (Point - Last).Size();
                            Last = Point;
                        }
                        Info->SubPaths[k].Resolution = (INT)(Length * 0.2f);
                    }
                }
            }
        }
    }
    AZoneInfo::PostLoad();
}
