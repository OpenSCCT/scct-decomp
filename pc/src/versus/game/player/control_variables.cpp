// control_variables.cpp -- where the player wants to go, as script flags

#include "player_control_layout.h"
#include "../../math/core_math.h"

extern "C" int __cdecl abs(int);
#pragma intrinsic(abs)

// The flags of iMove. Names invented.
enum {
    MOVE_Left       = 0x1,
    MOVE_Right      = 0x2,
    MOVE_Forward    = 0x4,
    MOVE_Backward   = 0x8,
    MOVE_Up         = 0x10,
    MOVE_Down       = 0x20
};

// The direction of a vector on the ground. Name invented.
__forceinline FVector GroundDirection(const FVector &V)
{
    FVector Flat = V;
    Flat.Z = 0.0f;
    return Flat / appSqrt(Flat.SizeSquared());
}

// SBase.SPlayerController.NativeComputeControlVariables
void ASPlayerController::execNativeComputeControlVariables(FFrame &Stack, RESULT_DECL)
{
    P_GET_FLOAT(dt);
    P_FINISH;

    if (bUsing)
        BT_UseJusteAppuye = !bUse_OldTrame;
    else
        BT_UseJusteAppuye = 0;
    bUse_OldTrame = bUsing > 0;

    if (iDontUpdatePadInput == 0) {
        ReadAxes(dt);
    } else {
        aForward = 0.0f;
        aStrafe = 0.0f;
        aLookUp = 0.0f;
        aTurn = 0.0f;
        fLookUpValue = 0.0f;
        fTurnValue = 0.0f;
        fNormePadCam = 0.0f;
        fNormePadCamSmoothee = 0.0f;
        bPressedJump = 0;
        bHoldBreath = 0;
        bFireMode = 0;
        bUsing = 0;
        bUseGadget = 0;
        bUnCrouchAndUnDraw = 0;
        bUseBackToWall = 0;
    }

    INT OldMove = iMove;
    iMove = 0;
    if (!SBPawn || !Pawn)
        return;

    // One vector for several uses, as in the original: they share a stack slot, and the order of
    // the terms in the products follows from that.
    FVector V;
    FCoords Coords = GMath.UnitCoords / Rotation;
    if (Pawn->Physics != PHYS_OnVerticalPlane && Pawn->Physics != PHYS_Ledge) {
        if (Pawn->Physics != PHYS_Walking && Pawn->Physics != PHYS_Falling
            && SPawnType != SPAWNDEFENSE) {
            FLOAT Slope = Coords.XAxis | FVector(0.0f, 0.0f, 1.0f);
            Slope = abs((INT)Slope) * Slope;
            FVector Point = Location + Coords.XAxis;
            FCoords PawnCoords = GMath.UnitCoords / Pawn->Rotation;
            V = PawnCoords.XAxis;
            Point += V;
            V = WorldToScreen(Point, Location, Rotation);
            UCanvas *Canvas = Cast<UViewport>(Player)->Canvas;
            FVector Way;
            Way.X = V.X - Canvas->ClipX * 0.5f;
            Way.Y = V.Y - Canvas->ClipY * 0.5f;
            Way.Z = 0.0f;
            Way.Normalize();
            FVector Seen = -Way * Slope + FVector(0.0f, -1.0f, 0.0f) * (1.0 - abs((INT)Slope));
            Seen.Normalize();
            V.X = aStrafe;
            V.Y = -aForward;
            V.Z = 0.01f;
            V.Normalize();
            FLOAT Along = Seen | V;
            if (Along > 0.45)
                iMove += MOVE_Up;
            if (Along < -0.45)
                iMove += MOVE_Down;
        } else {
            if (aForward > 3000.0f)
                iMove += MOVE_Up;
            else if (aForward < -3000.0f)
                iMove += MOVE_Down;
        }

        FVector Wanted = GroundDirection(Coords.XAxis) * aForward
            + GroundDirection(Coords.YAxis) * aStrafe;
        V = Pawn->Rotation.Vector();
        FLOAT Side = Wanted | (V ^ FVector(0.0f, 0.0f, 1.0f));
        V.Z = 0.0f;
        FLOAT Front = (Wanted | V) / V.Size();
        if (Side < -2100.0)
            iMove += MOVE_Right;
        if (Side > 2100.0)
            iMove += MOVE_Left;
        FLOAT Factor = 1.5f;
        if ((OldMove & MOVE_Forward) > 0)
            Factor = 1.0f;
        if (Front > 3000.0f * Factor)
            iMove += MOVE_Forward;
        if (Front < -4500.0f)
            iMove += MOVE_Backward;
    } else {
        if (aForward > 2100.0f)
            iMove += MOVE_Forward;
        else if (aForward < -2100.0f)
            iMove += MOVE_Backward;
        if (aStrafe > 2100.0f)
            iMove += MOVE_Right;
        else if (aStrafe < -2100.0f)
            iMove += MOVE_Left;
    }
}

// Scaffolding for the link, not part of the unit.
typedef void (ASPlayerController::*PlayerNative)(FFrame &Stack, RESULT_DECL);
void EscapeNative(PlayerNative);
void Driver_ControlVariables()
{
    EscapeNative(&ASPlayerController::execNativeComputeControlVariables);
}

// Link context, not a unit: game/player/control_math_users.cpp holds both functions to
// their ordinary conventions.

// The link reads the functions below as context. Other sources record them.

// FVector::Normalize (recorded elsewhere)
__declspec(noinline) UBOOL FVector::Normalize()
{
    FLOAT SquareSum = X * X + Y * Y + Z * Z;
    if (SquareSum >= 1.e-8f) {
        FLOAT Scale = 1.f / (FLOAT)sqrt(SquareSum);
        X *= Scale;
        Y *= Scale;
        Z *= Scale;
        return 1;
    }
    return 0;
}
