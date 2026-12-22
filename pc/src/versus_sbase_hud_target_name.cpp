// versus_sbase_hud_target_name.cpp -- ASHud::execDrawTargetName
#include "versus_sbase_hud_drawing_layout.h"

// ASHud::execDrawTargetName: names the pawn the laser of a defender points at
void ASHud::execDrawTargetName(FFrame &Stack, RESULT_DECL)
{
    P_GET_OBJECT(UCanvas, Canvas);
    P_FINISH;

    if (((ASPAWNDEFENSE *)P)->TorcheLaser->bInUse) {
        if (!MyTrackingVision) {
            MyTrackingVision = (AMotionTrackingVision *)XLevel->SpawnActor(
                ASMotionTrackingVision::StaticClass(), NAME_None, Location, Rotation, 0, 0, 0,
                this, Instigator);
            MyTrackingVision->PlayerOwner = PlayerOwner;
        }
        DrawTargetName(Canvas);
    }
    if (MyTrackingVision) {
        for (i = 0; i < MyTrackingVision->LockedObjects.Num(); i++) {
            if (Level->TimeSeconds > MyTrackingVision->LockedObjects(i).EndTime) {
                MyTrackingVision->LockedObjects.Remove(i);
                break;
            }
        }
    }
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_HudTargetName()
{
    void (ASHud::*Exec)(FFrame &, void *const) = &ASHud::execDrawTargetName;
    Escape(&Exec);
}
