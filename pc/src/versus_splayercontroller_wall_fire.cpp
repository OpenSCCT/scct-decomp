// versus_splayercontroller_wall_fire.cpp -- can the player lean out from the wall and fire
#include "versus_sbase_devices_layout.h"

enum { TRACE_WallFire = 0x2df };        // the flags of the traces, name invented

// SBase.SPlayerController.bTestCanFireInBTW
void ASPlayerController::execbTestCanFireInBTW(FFrame &Stack, RESULT_DECL)
{
    P_GET_UBOOL(bIsLeft);
    P_FINISH;
    *(UBOOL *)Result = 0;

    FCoords View = GMath.UnitCoords * Pawn->Rotation;
    FVector Extent(20.0f, 20.0f, 20.0f);
    INT Side = bIsLeft ? 60 : -60;
    FVector Start = Pawn->Location;
    Start.Z += 30.0f;
    FVector End = Start + View.YAxis * Side;
    FCheckResult Hit;
    Hit.Time = 1.0f;
    GetLevel()->SingleLineCheck(Hit, Pawn, End, Start, TRACE_WallFire, Extent);
    if (Hit.Time == 1.0f) {
        Start = End - View.XAxis * 100.0f;
        GetLevel()->SingleLineCheck(Hit, Pawn, Start, End, TRACE_WallFire, Extent);
        if (Hit.Time == 1.0f)
            *(UBOOL *)Result = 1;
    }
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_WallFire(Native *Natives)
{
    Escape(GNatives);
    Escape(&GMath);
    Natives[0] = (Native)&ASPlayerController::execbTestCanFireInBTW;
}
