// hud_objective_marks.cpp -- the marks that the HUD draws over the objectives of a map

#include "hud_objective_marks_layout.h"
#include "hud_globals.h"
#include "../../math/core_math.h"

#include "../objects/interaction_event_parms.h"

// The macros below stand for text that retail repeats in full; their names are invented.

// How strong an objective is drawn, by its distance.
#define GET_DISTANCE_ALPHA(Distance) \
    (Distance < 450.f ? Max((Distance - 150.f) * 0.85f, 0.f) \
        : Clamp((2500.f - Distance) * 0.068f, 0.f, 135.f) + 120.f)

// An objective to print the distance to. Names invented.
struct FObjectiveDistance {
    INT    Index;
    FLOAT  Distance;
    INT    Progress;
    TCHAR *Text;
};

// The marks grow while the player stands still and shrink while he moves. Names invented.

#define ENTRY(i) ObjectivesAndTriggersList(i)
#define OBJECTIVE(i) ((ASObjective *)ObjectivesAndTriggersList(i).objactor)
#define TRIGGER(i) ((ASObjectiveTrigger *)ObjectivesAndTriggersList(i).objactor)
#define LAST_DISTANCE Distances.Last()

// Fades an objective in or out within a second.
#define UPDATE_VISIBILITY(State) \
    if (State.objtargetvisibility > State.objvisibility) { \
        INT Visibility = (INT)((GetLevel()->TimeSeconds - State.referencetime) * 255.f); \
        if (Visibility < 0) \
            Visibility = 0; \
        else if (Visibility >= 255) \
            Visibility = 255; \
        State.objvisibility = Visibility; \
    } else if (State.objtargetvisibility < State.objvisibility) { \
        INT Visibility = 255 - (INT)((GetLevel()->TimeSeconds - State.referencetime) * 255.f); \
        if (Visibility < 0) \
            Visibility = 0; \
        else if (Visibility >= 255) \
            Visibility = 255; \
        State.objvisibility = Visibility; \
    }

// Colors are kept apart from the canvas until the mark is known to be visible.
#define SET_COLOR(InR, InG, InB) \
    { \
        Color.R = InR; \
        Color.G = InG; \
        Color.B = InB; \
    }

#define USE_COLOR \
    Canvas->DrawColor.R = Color.R; \
    Canvas->DrawColor.G = Color.G; \
    Canvas->DrawColor.B = Color.B;

// Whether a point is behind the viewer or outside the canvas.
#define OFF_CANVAS(V) \
    (V.Z >= 1.f || V.X < 0.f || V.X > Canvas->SizeX || V.Y < 0.f || V.Y > Canvas->SizeY)

// Where a point of the level is on the canvas.
#define PROJECT(Location) \
    CanvasUtil->CanvasToScreen.TransformFVector(SceneNode.Project(Location))

// Whether an actor is on the floor above (1), below (-1) or on the player's own.
#define GET_HEIGHT(Actor) \
    INT Height = 0; \
    { \
        FLOAT DeltaZ = Actor->Location.Z - P->Location.Z; \
        if (DeltaZ > 200.f) \
            Height = 1; \
        else if (DeltaZ < -200.f) \
            Height = -1; \
    }

// ASHud::UnkFunc_10af8c00: draws the objective being taken, or all objectives and their triggers
// with the state each is in, and then the distance and the progress of the two nearest ones
void ASHud::UnkFunc_10af8c00(UCanvas *Canvas, UBOOL unk_2)
{
    GHudMoving = P->Velocity.Size() > 0.f;
    if (GHudMoving != GHudWasMoving) {
        if (Level->TimeSeconds - GHudMoveChangeTime < 0.5f)
            GHudMoveChangeTime = Level->TimeSeconds * 2.f - GHudMoveChangeTime - 0.5f;
        else
            GHudMoveChangeTime = Level->TimeSeconds;
        GHudWasMoving = GHudMoving;
    }
    UBOOL bShowText = !GHudMoving;
    if (Level->TimeSeconds - GHudMoveChangeTime <= 0.495f) {
        bShowText = 1;
        if (!GHudMoving)
            GHudZoom = Clamp(Level->TimeSeconds - GHudMoveChangeTime, 0.f, 0.495f) * 2.f;
        else
            GHudZoom = 1.f - Clamp(Level->TimeSeconds - GHudMoveChangeTime, 0.f, 0.495f) * 2.f;
    } else {
        GHudZoom = GHudMoving ? 0.f : 0.99f;
    }

    TArray<FObjectiveDistance> Distances;
    FPointRegion &ViewRegion = P ? P->Region : Owner->Region;
    UViewport *Viewport = (UViewport *)PlayerOwner->Player;
    APlayerController *Actor = Viewport->Actor;
    AActor *ViewActor = 0;
    Actor->PlayerCalcView(ViewActor, Actor->Location, Actor->Rotation, 1);
    FActorSceneNode SceneNode(Viewport, &Viewport->RenderTarget, Actor, ViewActor,
                              Actor->FovAngle);
    FCanvasUtil *CanvasUtil = Canvas->pCanvasUtil;
    Canvas->Font = Canvas->TinyFont;
    FLOAT MoveAlpha = P->Velocity.Size() > 0.f ? 0.7f : 1.f;

    if (LockedObjective) {
        INT Progress = (INT)Clamp((FLOAT)LockedObjective->GetProgress(), 0.f, 99.f);
        FColor Color;
        if (LockedObjective->bTriggering)
            SET_COLOR(96, 20, 20)
        else if (LockedObjective->bLocked)
            SET_COLOR(96, 96, 0)
        else
            SET_COLOR(100, 123, 92)
        USE_COLOR
        FLOAT Distance = (LockedObjective->Location - P->Location).Size();
        FLOAT Alpha = GET_DISTANCE_ALPHA(Distance) / 255.f;
        Canvas->DrawColor.A = (BYTE)(Alpha * MoveAlpha * 255.f);
        FVector V = PROJECT(LockedObjective->Location);
        if (V.Z >= 1.f)
            return;
        Canvas->Style = 5;
        INT IconX = 0;
        INT IconY = 0;
        if (LockedObjective->IsKindOfClass(ASComputerObjectiveTrigger::StaticClass())) {
            IconX = 64;
            IconY = 96;
        } else if (LockedObjective->IsKindOfClass(ASFlag::StaticClass())) {
            IconX = 0;
            IconY = 96;
        } else if (LockedObjective->IsKindOfClass(ASFlagDropZone::StaticClass())) {
            IconX = 0;
            IconY = 96;
        } else if (LockedObjective->IsKindOfClass(ASBombTargetObjectiveTrigger::StaticClass())) {
            IconX = 32;
            IconY = 96;
        } else if (LockedObjective->IsKindOfClass(ASDisk::StaticClass())) {
            IconX = 224;
            IconY = 96;
        }
        GET_HEIGHT(LockedObjective)
        INT ShownDistance = (INT)Distance;
        DrawObjectiveMark(Canvas, V.X, V.Y, IconX, IconY, 1, ShownDistance, Height, GHudZoom);
        if (LockedObjective->IsKindOfClass(ASFlag::StaticClass()))
            DrawObjectiveText(Canvas, V.X, V.Y, -1, ShownDistance, GHudZoom,
                              LockedObjective->bTriggering ? (TCHAR *)*ObjectiveHackingSpy
                              : LockedObjective->bLocked ? (TCHAR *)*ObjectiveSecuredSpy : 0);
        else
            DrawObjectiveText(Canvas, V.X, V.Y, Progress, ShownDistance, GHudZoom,
                              LockedObjective->bTriggering ? (TCHAR *)*ObjectiveHackingSpy
                              : LockedObjective->bLocked ? (TCHAR *)*ObjectiveSecuredSpy : 0);
    } else {
        for (INT i = 0; i < ObjectivesAndTriggersList.Num(); i++) {
            if (ENTRY(i).objactor->IsKindOfClass(ASObjective::StaticClass())) {
                BYTE OldVisibility = ENTRY(i).objtargetvisibility;
                INT j;
                if (!OBJECTIVE(i)->ObjectiveTaken) {
                    ENTRY(i).objtargetvisibility = 255;
                    for (j = 0; j < OBJECTIVE(i)->TriggersERVisibilityZones.Num(); j++) {
                        if (OBJECTIVE(i)->TriggersERVisibilityZones(j) == ViewRegion.Zone) {
                            ENTRY(i).objtargetvisibility = 0;
                            break;
                        }
                    }
                    for (j = 0; j < OBJECTIVE(i)->Triggers.Num(); j++) {
                        if (ViewRegion.ZoneNumber
                            == OBJECTIVE(i)->Triggers(j)->Region.ZoneNumber) {
                            ENTRY(i).objtargetvisibility = 0;
                            break;
                        }
                    }
                    if (ViewRegion.ZoneNumber == ENTRY(i).objactor->Region.ZoneNumber)
                        ENTRY(i).objtargetvisibility = 0;
                } else {
                    ENTRY(i).objtargetvisibility = 0;
                }
                if (ENTRY(i).objtargetvisibility != OldVisibility)
                    ENTRY(i).referencetime = GetLevel()->TimeSeconds;

                INT Parent = i;
                INT BestProgress = -1;
                UBOOL bTriggering = 0;
                UBOOL bLocked = 0;
                for (j = 0; j < OBJECTIVE(i)->Triggers.Num(); j++) {
                    if (OBJECTIVE(i)->Triggers(j)) {
                        INT Progress = OBJECTIVE(i)->Triggers(j)->GetProgress();
                        if (BestProgress < Progress)
                            BestProgress = Progress;
                        if (OBJECTIVE(i)->Triggers(j)->bTriggering)
                            bTriggering = 1;
                    }
                }
                UBOOL bFlag = 0;
                for (j = 0; j < OBJECTIVE(Parent)->Triggers.Num(); j++) {
                    if (!OBJECTIVE(Parent)->Triggers(j))
                        continue;
                    i++;
                    UBOOL bBombTarget = ENTRY(i).objactor->IsKindOfClass(
                        ASBombTargetObjectiveTrigger::StaticClass());
                    bFlag = ENTRY(i).objactor->IsKindOfClass(ASFlag::StaticClass());
                    INT Progress;
                    if (!unk_2 && bBombTarget) {
                        Progress = BestProgress;
                    } else {
                        Progress = TRIGGER(i)->GetProgress();
                        if (BestProgress < Progress)
                            BestProgress = Progress;
                    }
                    FColor Color;
                    if ((ENTRY(i).objactor->IsKindOfClass(
                             ASBombTargetObjectiveTrigger::StaticClass())
                         && !unk_2 && bTriggering)
                        || TRIGGER(i)->bTriggering) {
                        SET_COLOR(96, 20, 20)
                        bTriggering = 1;
                    } else if (TRIGGER(i)->bLocked) {
                        SET_COLOR(96, 96, 0)
                        bLocked = 1;
                    } else {
                        SET_COLOR(100, 123, 92)
                    }
                    BYTE OldVisibility = ENTRY(i).objtargetvisibility;
                    if ((ENTRY(Parent).objtargetvisibility
                         && ViewRegion.ZoneNumber != ENTRY(i).objactor->Region.ZoneNumber)
                        || (!TRIGGER(i)->bActive && !TRIGGER(i)->bLocked))
                        ENTRY(i).objtargetvisibility = 0;
                    else
                        ENTRY(i).objtargetvisibility = 255;
                    if (ENTRY(i).objtargetvisibility != OldVisibility)
                        ENTRY(i).referencetime = GetLevel()->TimeSeconds;
                    UPDATE_VISIBILITY(ENTRY(i))
                    if (ENTRY(i).objvisibility > 0) {
                        USE_COLOR
                        FVector V = PROJECT(ENTRY(i).objactor->Location);
                        if (OFF_CANVAS(V))
                            continue;
                        FLOAT Distance = (ENTRY(i).objactor->Location - P->Location).Size();
                        if (bShowText && !bBombTarget) {
                            INT k;
                            for (k = 0; k < Distances.Num(); k++) {
                                if (Distances(k).Distance > Distance) {
                                    Distances.Insert(k, 1);
                                    Distances(k).Index = i;
                                    Distances(k).Distance = Distance;
                                    if (bFlag)
                                        Distances(k).Progress = -1;
                                    else
                                        Distances(k).Progress =
                                            (INT)Clamp((FLOAT)Progress, 0.f, 99.f);
                                    Distances(k).Text =
                                        TRIGGER(i)->bLocked ? (TCHAR *)*ObjectiveSecuredSpy : 0;
                                    break;
                                }
                            }
                            if (Distances.Num() < 2 && k == Distances.Num()) {
                                Distances.Insert(Distances.Num(), 1);
                                LAST_DISTANCE.Index = i;
                                LAST_DISTANCE.Distance = Distance;
                                if (bFlag)
                                    Distances(k).Progress = -1;
                                else
                                    LAST_DISTANCE.Progress =
                                        (INT)Clamp((FLOAT)Progress, 0.f, 99.f);
                                LAST_DISTANCE.Text =
                                    TRIGGER(i)->bLocked ? (TCHAR *)*ObjectiveSecuredSpy : 0;
                            }
                        }
                        FLOAT Alpha = GET_DISTANCE_ALPHA(Distance) / 255.f;
                        FLOAT Fade = Alpha * ENTRY(i).objvisibility;
                        Canvas->DrawColor.A = (BYTE)(Fade * MoveAlpha);
                        GET_HEIGHT(ENTRY(i).objactor)
                        if (bBombTarget && !TRIGGER(i)->bTriggering && bTriggering
                            && P->SPawnType != 1)
                            continue;
                        if (TRIGGER(i)->bTriggering
                            || (bBombTarget && !unk_2 && bTriggering)) {
                            if (P->SPawnType == 1)
                                Canvas->DrawColor.A = ENTRY(i).objvisibility;
                            DrawObjectiveMark(Canvas, V.X, V.Y, ENTRY(i).iconx,
                                              ENTRY(i).icony, 1, (INT)Distance, Height, 1.f);
                            if (!bBombTarget && !bFlag)
                                DrawObjectiveText(Canvas, V.X, V.Y, -1, -1,
                                                  P->SPawnType == 1 ? 1.f : GHudZoom,
                                                  (TCHAR *)*ObjectiveHackingSpy);
                        } else {
                            DrawObjectiveMark(Canvas, V.X, V.Y, ENTRY(i).iconx,
                                              ENTRY(i).icony, 1, (INT)Distance, Height, GHudZoom);
                        }
                    }
                }
                UPDATE_VISIBILITY(ENTRY(Parent))
                if (ENTRY(Parent).objvisibility > 0) {
                    FLOAT Distance = (ENTRY(Parent).objactor->Location - P->Location).Size();
                    FVector V = PROJECT(ENTRY(Parent).objactor->Location);
                    if (OFF_CANVAS(V))
                        continue;
                    if (bShowText) {
                        INT k;
                        for (k = 0; k < Distances.Num(); k++) {
                            if (Distances(k).Distance > Distance) {
                                Distances.Insert(k, 1);
                                Distances(k).Index = Parent;
                                Distances(k).Distance = Distance;
                                if (bFlag)
                                    Distances(k).Progress = -1;
                                else
                                    Distances(k).Progress =
                                        (INT)Clamp((FLOAT)BestProgress, 0.f, 99.f);
                                Distances(k).Text = bLocked ? (TCHAR *)*ObjectiveSecuredSpy : 0;
                                break;
                            }
                        }
                        if (Distances.Num() < 2 && k == Distances.Num()) {
                            Distances.Insert(Distances.Num(), 1);
                            LAST_DISTANCE.Index = Parent;
                            LAST_DISTANCE.Distance = Distance;
                            if (bFlag)
                                Distances(k).Progress = -1;
                            else
                                LAST_DISTANCE.Progress =
                                    (INT)Clamp((FLOAT)BestProgress, 0.f, 99.f);
                            LAST_DISTANCE.Text = bLocked ? (TCHAR *)*ObjectiveSecuredSpy : 0;
                        }
                    }
                    Canvas->Style = 5;
                    FColor Color;
                    if (bTriggering)
                        SET_COLOR(96, 20, 20)
                    else if (bLocked)
                        SET_COLOR(96, 96, 0)
                    else
                        SET_COLOR(100, 123, 92)
                    USE_COLOR
                    FLOAT Alpha = (Clamp((2500.f - Distance) * 0.068f, 0.f, 135.f) + 120.f) / 255.f;
                    FLOAT Fade = Alpha * ENTRY(Parent).objvisibility;
                    Canvas->DrawColor.A = (BYTE)(Fade * MoveAlpha);
                    GET_HEIGHT(ENTRY(Parent).objactor)
                    if (bTriggering) {
                        if (P->SPawnType == 1)
                            Canvas->DrawColor.A = ENTRY(Parent).objvisibility;
                        DrawObjectiveMark(Canvas, V.X, V.Y, ENTRY(Parent).iconx,
                                          ENTRY(Parent).icony, 0, (INT)Distance, Height, 1.f);
                        if (!bFlag)
                            DrawObjectiveText(Canvas, V.X, V.Y, -1, -1,
                                              P->SPawnType == 1 ? 1.f : GHudZoom,
                                              (TCHAR *)*ObjectiveHackingSpy);
                    } else {
                        DrawObjectiveMark(Canvas, V.X, V.Y, ENTRY(Parent).iconx,
                                          ENTRY(Parent).icony, 0, (INT)Distance, Height,
                                          GHudZoom);
                    }
                }
            } else if (ENTRY(i).objactor->IsKindOfClass(ASFlagDropZone::StaticClass())) {
                BYTE OldVisibility = ENTRY(i).objtargetvisibility;
                if (TRIGGER(i)->bTriggering)
                    ENTRY(i).objtargetvisibility = 255;
                else
                    ENTRY(i).objtargetvisibility = 0;
                if (ENTRY(i).objtargetvisibility != OldVisibility)
                    ENTRY(i).referencetime = GetLevel()->TimeSeconds;
                UPDATE_VISIBILITY(ENTRY(i))
                if (ENTRY(i).objvisibility > 0) {
                    FColor Color;
                    if (!P->SPawnType
                        && (!P->CarriedFlag
                            || !P->CarriedFlag->eventCheckDropZone(
                                   (ASFlagDropZone *)ENTRY(i).objactor)))
                        SET_COLOR(115, 50, 14)
                    else
                        SET_COLOR(96, 20, 20)
                    USE_COLOR
                    FLOAT Distance = (ENTRY(i).objactor->Location - P->Location).Size();
                    FLOAT Alpha;
                    if (TRIGGER(i)->bTriggering) {
                        Alpha = ENTRY(i).objvisibility;
                    } else {
                        Alpha = GET_DISTANCE_ALPHA(Distance) / 255.f;
                        Alpha = Alpha * ENTRY(i).objvisibility * MoveAlpha;
                    }
                    Canvas->DrawColor.A = (BYTE)Alpha;
                    FVector V = PROJECT(ENTRY(i).objactor->Location);
                    if (OFF_CANVAS(V))
                        continue;
                    GET_HEIGHT(ENTRY(i).objactor)
                    INT ShownDistance = (INT)Distance;
                    DrawObjectiveMark(Canvas, V.X, V.Y, ENTRY(i).iconx, ENTRY(i).icony, 1,
                                      ShownDistance, Height, 1.f);
                    DrawObjectiveText(Canvas, V.X, V.Y, -1, ShownDistance, GHudZoom, 0);
                }
            } else if (ENTRY(i).objactor->IsKindOfClass(ASDisk::StaticClass())) {
                if (PlayerOwner->GameReplicationInfo->GameMode == 4) {
                    FColor Color;
                    if (TRIGGER(i)->bTriggering)
                        SET_COLOR(96, 20, 20)
                    else if (TRIGGER(i)->bLocked)
                        SET_COLOR(96, 96, 0)
                    else
                        SET_COLOR(100, 123, 92)
                    FLOAT Distance = (ENTRY(i).objactor->Location - P->Location).Size();
                    BYTE OldVisibility = ENTRY(i).objtargetvisibility;
                    if ((TRIGGER(i)->bActive || TRIGGER(i)->bLocked) && Distance < 1500.f)
                        ENTRY(i).objtargetvisibility = 255;
                    else
                        ENTRY(i).objtargetvisibility = 0;
                    if (ENTRY(i).objtargetvisibility != OldVisibility)
                        ENTRY(i).referencetime = GetLevel()->TimeSeconds;
                    UPDATE_VISIBILITY(ENTRY(i))
                    if (ENTRY(i).objvisibility > 0) {
                        USE_COLOR
                        FVector V = PROJECT(ENTRY(i).objactor->Location);
                        if (OFF_CANVAS(V))
                            continue;
                        if (bShowText) {
                            INT k;
                            for (k = 0; k < Distances.Num(); k++) {
                                if (Distances(k).Distance > Distance) {
                                    Distances.Insert(k, 1);
                                    Distances(k).Index = i;
                                    Distances(k).Distance = Distance;
                                    Distances(k).Progress = -1;
                                    Distances(k).Text = TRIGGER(i)->bTriggering
                                        ? (TCHAR *)*ObjectiveHackingSpy
                                        : TRIGGER(i)->bLocked ? (TCHAR *)*ObjectiveSecuredSpy : 0;
                                    break;
                                }
                            }
                            if (Distances.Num() < 2 && k == Distances.Num()) {
                                Distances.Insert(Distances.Num(), 1);
                                LAST_DISTANCE.Index = i;
                                LAST_DISTANCE.Distance = Distance;
                                LAST_DISTANCE.Progress = -1;
                                LAST_DISTANCE.Text = TRIGGER(i)->bTriggering
                                    ? (TCHAR *)*ObjectiveHackingSpy
                                    : TRIGGER(i)->bLocked ? (TCHAR *)*ObjectiveSecuredSpy : 0;
                            }
                        }
                        FLOAT Alpha = GET_DISTANCE_ALPHA(Distance) / 255.f;
                        FLOAT Fade = Alpha * ENTRY(i).objvisibility;
                        Canvas->DrawColor.A = (BYTE)(Fade * MoveAlpha);
                        GET_HEIGHT(ENTRY(i).objactor)
                        DrawObjectiveMark(Canvas, V.X, V.Y, ENTRY(i).iconx, ENTRY(i).icony, 1,
                                          (INT)Distance, Height, GHudZoom);
                    }
                }
            } else {
                BYTE OldVisibility = ENTRY(i).objtargetvisibility;
                if (((ASBasicGamePlayObject *)ENTRY(i).objactor)->bSecondaryObjective
                    && ViewRegion.ZoneNumber == ENTRY(i).objactor->Region.ZoneNumber)
                    ENTRY(i).objtargetvisibility = 255;
                else
                    ENTRY(i).objtargetvisibility = 0;
                if (ENTRY(i).objtargetvisibility != OldVisibility)
                    ENTRY(i).referencetime = GetLevel()->TimeSeconds;
                UPDATE_VISIBILITY(ENTRY(i))
                if (ENTRY(i).objvisibility > 0) {
                    FLOAT Distance = (ENTRY(i).objactor->Location - P->Location).Size();
                    FVector V = PROJECT(ENTRY(i).objactor->Location);
                    if (OFF_CANVAS(V))
                        continue;
                    if (bShowText) {
                        INT k;
                        for (k = 0; k < Distances.Num(); k++) {
                            if (Distances(k).Distance > Distance) {
                                Distances.Insert(k, 1);
                                Distances(k).Index = i;
                                Distances(k).Distance = Distance;
                                Distances(k).Progress = -1;
                                Distances(k).Text = 0;
                                break;
                            }
                        }
                        if (Distances.Num() < 2 && k == Distances.Num()) {
                            Distances.Insert(Distances.Num(), 1);
                            LAST_DISTANCE.Index = i;
                            LAST_DISTANCE.Distance = Distance;
                            LAST_DISTANCE.Progress = -1;
                            LAST_DISTANCE.Text = 0;
                        }
                    }
                    Canvas->Style = 5;
                    FLOAT Alpha = GET_DISTANCE_ALPHA(Distance) / 255.f;
                    FLOAT Fade = Alpha * ENTRY(i).objvisibility;
                    FColor Color;
                    SET_COLOR(100, 123, 92)
                    USE_COLOR
                    Canvas->DrawColor.A = (BYTE)(Fade * MoveAlpha);
                    GET_HEIGHT(ENTRY(i).objactor)
                    DrawObjectiveMark(Canvas, V.X, V.Y, ENTRY(i).iconx, ENTRY(i).icony, 0,
                                      (INT)Distance, Height, GHudZoom);
                }
            }
        }
    }

    if (bShowText) {
        for (INT i = 0; i < Min(Distances.Num(), 2); i++) {
            FVector V = PROJECT(ENTRY(Distances(i).Index).objactor->Location);
            FLOAT Alpha = GET_DISTANCE_ALPHA(Distances(i).Distance) / 255.f;
            Canvas->DrawColor.A = (BYTE)(Alpha * MoveAlpha * 255.f);
            DrawObjectiveText(Canvas, V.X, V.Y, Distances(i).Progress,
                              (INT)Distances(i).Distance, GHudZoom, Distances(i).Text);
        }
    }
}

// Scaffolding for the link, not part of the unit: the compiler keeps the function for this caller.
void Driver_HudObjectives(ASHud *Hud, UCanvas *Canvas, UBOOL bAll)
{
    Hud->UnkFunc_10af8c00(Canvas, 1);
    Hud[1].UnkFunc_10af8c00(Canvas + 1, bAll);
}

// The link reads the functions below as context. Other sources record them.

class AViewpointActor : public AActor {
public:
    virtual void GetViewpoint(FVector *Location, FRotator *Rotation);
};
void PrepareLevel(ULevel *Level);
void SetUpActorScene(FSceneNode *Node);
struct USceneModel {
    BYTE unk_0[0xd8];
    INT  NodeCount;
    void Rebuild();
    FPointRegion PointRegion(AZoneInfo *DefaultZone, const FVector &Location) const;
};

// FAKEMATCH: the original is FSceneNode::FSceneNode, 0x115450
__declspec(noinline) FSceneNode::FSceneNode(UViewport *InViewport, FRenderTarget *InRenderTarget)
{
    Parent = 0;
    Viewport = InViewport;
    RenderTarget = InRenderTarget;
    Recursion = 0;
    Level = Viewport->Actor->XLevel;
    Model = Level->Model;
    ViewZone = -1;
    InvisibleZone = -1;
    ViewActor = 0;
    Flags = 0;
    if (!((USceneModel *)Model)->NodeCount)
        ((USceneModel *)Model)->Rebuild();
    if (!((INT *)Level)[0x4ae0 / 4])
        PrepareLevel(Level);
}

// FAKEMATCH: the original is FActorSceneNode::FActorSceneNode, 0x1165a0
FActorSceneNode::FActorSceneNode(UViewport *InViewport, FRenderTarget *InRenderTarget,
                                 AActor *InViewActor, AActor *InCameraActor, FLOAT InFovAngle)
    : FSceneNode(InViewport, InRenderTarget)
{
    ((AViewpointActor *)InViewActor)->GetViewpoint(&ViewOrigin, &ViewRotation);
    ((USceneModel *)Model)->PointRegion((AZoneInfo *)InCameraActor->Level, ViewOrigin);
    ViewActor = InCameraActor;
    ViewZone = ((INT *)Viewport)[0x14c / 4]
        ? 0 : ((USceneModel *)Model)
                  ->PointRegion((AZoneInfo *)InCameraActor->Level, ViewOrigin).ZoneNumber;
    FovAngle = InFovAngle;
    SetUpActorScene(this);
}

// FSceneNode::Project (0x112d60): from the level to the screen, with the depth
FPlane FSceneNode::Project(const FVector &Point)
{
    FPlane Result = WorldToScreen.TransformFPlane(FPlane(Point, 1.0f));
    FLOAT RHW = 1.0f / Result.W;
    return FPlane(Result.X * RHW, Result.Y * RHW, Result.Z * RHW, Result.W);
}

// ASFlag::eventCheckDropZone (0x1b97b0): runs the script event
UBOOL ASFlag::eventCheckDropZone(ASFlagDropZone *Zone)
{
    ASFlag_eventCheckDropZone_Parms Parms;
    Parms.A = Zone;
    Parms.ReturnValue = 0;
    ProcessEvent(FindFunctionChecked(NAME_CheckDropZone, 0), &Parms, 0);
    return Parms.ReturnValue;
}
