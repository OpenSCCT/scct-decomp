// hud_reticule_spot.cpp -- ASHud::DrawReticuleSpot
#define VERSUS_MATRIX_TRANSFORM_VECTOR_CALLED   // retail calls the copy out of line
#include "hud_drawing_scene.h"

// ASHud::DrawReticuleSpot (name invented): fades the reticule, names the pawn in the laser and finds
// the spot of the screen the weapon points at
void ASHud::DrawReticuleSpot(UCanvas *Canvas)
{
    if (!P->MyWeapon)
        return;

    if (bReticuleFlash) {
        FLOAT Alpha = Level->TimeSeconds - ReticuleFlashTime;
        if (Alpha > ReticuleFlashOn)
            Alpha = (Alpha - ReticuleFlashOn) / ReticuleFlashOff;
        else
            Alpha = 1.0f - Alpha / ReticuleFlashOn;
        ReticuleFlashAlpha = Clamp(Alpha, 0.0f, 1.0f);
        if (Level->TimeSeconds - ReticuleFlashTime > ReticuleFlashOn + ReticuleFlashOff)
            ReticuleFlashTime = ReticuleFlashTime + ReticuleFlashOn + ReticuleFlashOff;
    } else {
        ReticuleFlashAlpha = 1.0f;
    }
    if (bReticuleOff || !P->WeaponLoaded || !PlayerOwner)
        return;

    ASPlayerController *Controller = (ASPlayerController *)PlayerOwner;
    if (((ASPAWNDEFENSE *)P)->TorcheLaser) {
        BYTE bLaser = ((ASPAWNDEFENSE *)P)->TorcheLaser->bInUse;
        if (bLaser) {
            if (!MyTrackingVision) {
                MyTrackingVision = (AMotionTrackingVision *)GetLevel()->SpawnActor(
                    ASMotionTrackingVision::StaticClass(), NAME_None, Location, Rotation, 0, 0, 0,
                    this, Instigator);
                MyTrackingVision->PlayerOwner = PlayerOwner;
            }
            DrawTargetName(Canvas);
        }
    }
    if (MyTrackingVision) {
        for (i = 0; i < MyTrackingVision->LockedObjects.Num(); i++) {
            if (Level->TimeSeconds > MyTrackingVision->LockedObjects(i).EndTime) {
                MyTrackingVision->LockedObjects.Remove(i);
                break;
            }
        }
    }

    FCoords Aim = GMath.UnitCoords / Controller->MyDesiredRotation;
    FVector End = P->WalkBob + P->Location + Aim.XAxis * 15000.0f;
    End.Z += P->EyeHeight;
    {
        UViewport *Viewport = (UViewport *)PlayerOwner->Player;
        AActor *ViewActor = 0;
        FVector ViewLocation = PlayerOwner->Location;
        FRotator ViewRotation = PlayerOwner->Rotation;
        Controller->PlayerCalcView(ViewActor, ViewLocation, ViewRotation, 1);
        FActorSceneNode SceneNode(Viewport, &Viewport->RenderTarget, PlayerOwner, ViewActor,
                                  PlayerOwner->FovAngle);
        SpotReticule = ((FCanvasUtil *)Canvas->pCanvasUtil)
                           ->CanvasToScreen.TransformFVector(SceneNode.Project(End));
    }
    SpotReticule.Z = 0.0f;
}

// Scaffolding for the link, not part of the unit.
void Driver_HudReticuleSpot(ASHud *Hud, UCanvas *Canvas)
{
    Hud->DrawReticuleSpot(Canvas);
    Hud[1].DrawReticuleSpot(Canvas + 1);
}
