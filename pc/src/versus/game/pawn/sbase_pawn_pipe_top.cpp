// sbase_pawn_pipe_top.cpp -- whether an SBasePawn can climb off the top of a pipe
#define VERSUS_VECTOR_IS_ZERO_CALLED   // retail calls the copy out of line
#include "sbase_pawn_moves.h"

// ASBasePawn::CheckPipeTop (name invented): whether the pawn has room to stand, or to crouch, on
// what a pipe leads up to: a little back from the pipe, up, and forward over the edge.
BYTE ASBasePawn::CheckPipeTop(UBOOL bUnused, FLOAT Up, BYTE bCrouched)
{
    FCheckResult Hit;
    Hit.Time = 1.f;
    FVector Start, End, Extent;
    FLOAT Forward, Height;
    Extent = FVector(35.f, 35.f, 87.5f);
    if (bCrouched) {
        Extent.Z = CrouchHeight;
        Forward = 92.7f;
        Height = 156.9f;
    } else {
        Forward = 79.4f;
        Height = 191.5f;
    }
    Start = Location;
    Start.Z += Up;
    FCoords Coords = GMath.UnitCoords / Rotation;
    BYTE Result = 0;
    End = Start
        + FVector(Coords.YAxis.X * 30.f, Coords.YAxis.Y * 30.f, Coords.YAxis.Z * 30.f);
    XLevel->SingleLineCheck(Hit, this, End, Start, 0x2df, Extent);
    if (Hit.Time == 1.f) {
        Start = End;
        Start.Z += Height;
        XLevel->SingleLineCheck(Hit, this, Start, End, 0x2df, Extent);
        if (Hit.Time == 1.f) {
            End = Start + Coords.YAxis * 15.f;
            XLevel->SingleLineCheck(Hit, this, End, Start, 0x2df, Extent);
            if (Hit.Time == 1.f) {
                Start = End + Coords.XAxis * Forward;
                XLevel->SingleLineCheck(Hit, this, Start, End, 0x2df, Extent);
                if (Hit.Time == 1.f)
                    Result = 1;
            }
        }
    }
    return Result;
}

// Scaffolding for the link, not part of the unit.
INT Driver_CheckPipeTop(ASBasePawn *A, FLOAT Up)
{
    if (!A->CheckPipeTop(1, Up, 0))
        return A->CheckPipeTop(2, Up, 1);
    return 0;
}
