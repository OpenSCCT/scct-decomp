// versus_splayercontroller_client_move_link.cpp -- what SPlayerController.MyReplicateMove calls
// beside SendMove, linked in as context
//
// MoveOnServer takes the time before the button here, against versus_splayer_moves.h: only then does
// its caller read the button before it pushes the time, as retail does.
//
// The bodies are those of 0x1ac370, 0x40570, 0x405a0, 0x40600 and 0x40630. Never a unit.
#define VERSUS_SCALE_VECTOR_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_DIVIDE_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_PLUS_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_TIMES_CALLED   // retail calls the copy out of line
#include "versus_core_math.h"

#include "versus_client_move_layout.h"

// Moves the pawn for one step of the client's movement, then rounds its acceleration the way the
// network does. Name invented.
void ASPlayerController::MoveOnServer(FLOAT DeltaTime, BYTE bNewJump, FVector NewAccel)
{
    bPressedJump = bNewJump;
    eventScriptMyProcessMove(DeltaTime, NewAccel);
    if (Pawn) {
        Pawn->Acceleration.X = (INT)Pawn->Acceleration.X * 10 * .1f;
        Pawn->Acceleration.Y = (INT)Pawn->Acceleration.Y * 10 * .1f;
        Pawn->Acceleration.Z = (INT)Pawn->Acceleration.Z * 10 * .1f;
        if (Pawn->Physics != PHYS_None)
            Pawn->performPhysics(DeltaTime);
    }
}

// FVector's operators, called out of line. The noinline marks are inferred: retail calls
// these copies where the link would expand them.
FVector operator*(FLOAT Scale, const FVector &V)
{
    return FVector(V.X * Scale, V.Y * Scale, V.Z * Scale);
}

FVector FVector::operator+(const FVector &V) const
{
    return FVector(X + V.X, Y + V.Y, Z + V.Z);
}

inline __declspec(noinline) FVector FVector::operator*(FLOAT Scale) const
{
    return FVector(X * Scale, Y * Scale, Z * Scale);
}

__declspec(noinline) FVector FVector::operator/(FLOAT Scale) const
{
    FLOAT RScale = 1.f / Scale;
    return FVector(X * RScale, Y * RScale, Z * RScale);
}

// Keeps a copy of the inline operator in this object. The link takes the first copy it meets.
void ScaleElsewhere(FVector (FVector::*)(FLOAT) const);
void KeepVectorScale()
{
    ScaleElsewhere(&FVector::operator*);
}
