// look_at_object_turn.cpp -- AELookAtObject::Tick
// The name is that of the virtual function of AActor.

#include "../../engine/client.h"
#include "../../engine/engine.h"
#include "../../engine/viewport.h"
#include "../../level/level.h"
#include "look_at_object.h"

// VIEW: part of UViewport, to be joined with engine/viewport.h. The name is invented.
class UViewportView : public UViewport {
public:
    UBOOL IsGameView();  // 0x1f01c0
};

// AELookAtObject::Tick (0x2eb510) -- turns the object to its actor, or to the player of the present game view. Each angle
// has its share and its limits.
UBOOL AELookAtObject::Tick(FLOAT DeltaTime, ELevelTick TickType)
{
    AActor *Target = lookAtActor;
    if (!Target) {
        UClient *Client = XLevel->Engine->Client;
        INT i = 0;
        INT Count = Client->Viewports.Num();
        if (i < Count) {
            UViewport **View = &Client->Viewports(0);
            do {
                UViewport *Viewport = *View;
                if (Viewport && ((UViewportView *)Viewport)->IsGameView() && Viewport->bCurrent) {
                    Target = (AActor *)Viewport->Actor;
                    break;
                }
                i++;
                View++;
            } while (i < Count);
        }
    }
    if (Target) {
        FRotator Turn = (Target->Location - Location).Rotation();
        Turn.Pitch = (INT)(Turn.Pitch * scaleAngle.X);
        Turn.Roll = (INT)(Turn.Roll * scaleAngle.Y);
        Turn.Yaw = (INT)(Turn.Yaw * scaleAngle.Z);
        Turn.Pitch = Clamp(Turn.Pitch, (INT)clampAngle.X.Min, (INT)clampAngle.X.Max);
        Turn.Roll = Clamp(Turn.Roll, (INT)clampAngle.Y.Min, (INT)clampAngle.Y.Max);
        Turn.Yaw = Clamp(Turn.Yaw, (INT)clampAngle.Z.Min, (INT)clampAngle.Z.Max);
        SetRotation(Turn);
    }
    return AEGameplayObject::Tick(DeltaTime, TickType);
}
