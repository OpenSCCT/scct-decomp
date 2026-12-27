// go_in_pipe.cpp -- can the player turn from the bar into the pipe
#define VERSUS_COORDS_SUBTRACT_POINT_CALLED   // retail calls the copy out of line
#include "splayer_geometry.h"

// SBase.SPlayerController.bCanGoInPipe4
void ASPlayerController::execbCanGoInPipe4(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;

    UBOOL bCanGo = 0;
    FVector View = Pawn->Rotation.Vector();
    const FVector &Second = SBPawn->ZipP2;
    const FVector &First = SBPawn->ZipP1;
    FVector Nearest;
    PointDistToLine(Nearest, SBPawn->m_HandOverHandArmsZone + Pawn->Location + View * 95.0f,
                    Second, First);
    if (((Nearest - First) | View) * ((Nearest - Second) | View) < 0.0f) {
        bCanGo = 1;
        FCheckResult Hit(1.0f);
        GetLevel()->SingleLineCheck(Hit, Pawn, Pawn->Location + View * 70.0f, Pawn->Location,
                                    0x2df, FVector(35.0f, 35.0f, 87.5f));
        if (Hit.Time < 1.0f) {
            bCanGo = 0;
        }
    }
    *(UBOOL *)Result = bCanGo;
}

// Scaffolding for the link, not part of the units.
void Escape(void *);

typedef void (ASPlayerController::*PlayerNative)(FFrame &Stack, RESULT_DECL);
void EscapeNative(PlayerNative);
void Driver_go_in_pipe()
{
    Escape(&GMath);
    EscapeNative(&ASPlayerController::execbCanGoInPipe4);
}
