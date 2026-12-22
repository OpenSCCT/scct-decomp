// versus_splayercontroller_back_to_wall_eyes.cpp -- can the player look out past the wall's edge
#include "versus_splayer_geometry.h"

extern const FVector &GMath_UnitY;

// How far under a player's middle the floor may be. Name invented.
inline FLOAT FloorDepth(const APawn *Pawn)
{
    return Pawn->CollisionHeight + 36.0f;
}

// SBase.SPlayerController.CheckBTWEyes
// The result is 1 when there is a wall and a floor beside the player, -1 when the way is blocked or
// the floor is missing, and 0 when nothing is there.
void ASPlayerController::execCheckBTWEyes(FFrame &Stack, RESULT_DECL)
{
    P_GET_UBOOL(ToRight);
    P_FINISH;
    INT Eyes = 0;

    FCoords View = GMath.UnitCoords * Pawn->Rotation;
    FVector Side = FVector(-1.0f, 0.0f, 0.0f).TransformVectorBy(View);
    FVector Reach = Side * (Pawn->CollisionRadius * 2.0f);
    FVector Extent(5.0f, 5.0f, 5.0f);
    if (!ToRight) {
        Side = GMath_UnitY.TransformVectorBy(View);
    } else {
        Side = FVector(0.0f, -1.0f, 0.0f).TransformVectorBy(View);
    }

    // The wall, seen from beside the player at the height of the eyes.
    FVector Start;
    Start = Pawn->Location + Side * (Pawn->CollisionRadius - 1.0f + 5.0f);
    Start.Z += Pawn->CollisionHeight * 0.8f;
    FCheckResult Hit(1.0f);
    GetLevel()->SingleLineCheck(Hit, Pawn, Start + Reach, Start, TRACE_AllBlocking, Extent);
    if (Hit.Time < 1.0f) {
        Eyes = 1;

        // The floor, first under the player and then to the side.
        Start = Pawn->Location + Side * 5.0f;
        FVector End = Start;
        End.Z = Start.Z - FloorDepth(Pawn) + 5.0f;
        GetLevel()->SingleLineCheck(Hit, Pawn, End, Start, TRACE_AllBlocking, Extent);
        if (Hit.Time == 1.0f) {
            Start = Pawn->Location + Side * (Pawn->CollisionRadius - 1.0f + 5.0f);
            End = Start;
            End.Z -= FloorDepth(Pawn) - 5.0f;
            GetLevel()->SingleLineCheck(Hit, Pawn, End, Start, TRACE_AllBlocking, Extent);
            if (Hit.Time == 1.0f) {
                Eyes = -1;
            }
        } else {
            Start = Pawn->Location + Side * (Pawn->CollisionRadius - 1.0f + 5.0f);
            End = Start;
            End.Z = Hit.Location.Z - 31.0f;
            GetLevel()->SingleLineCheck(Hit, Pawn, End, Start, TRACE_AllBlocking, Extent);
            if (Hit.Time == 1.0f) {
                Eyes = -1;
            }
        }
    } else {
        // FAKEMATCH: the original has neither test. Each constant halves the weight the link gives
        // the constructor below, which the link of the whole program had lower than this one.
        if (1) {
            if (1) {
                FCheckResult SideHit(1.0f);
                GetLevel()->SingleLineCheck(SideHit, Pawn, Pawn->Location + Side * 100.0f,
                                            Pawn->Location, TRACE_AllBlocking,
                                            FVector(0.0f, 0.0f, 0.0f));
                if (SideHit.Time != 1.0f) {
                    Eyes = -1;
                }
            }
        }
    }
    *(INT *)Result = Eyes;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
typedef void (ASPlayerController::*PlayerNative)(FFrame &Stack, RESULT_DECL);
void EscapeNative(PlayerNative);
void Driver_btw_eyes()
{
    Escape(&GMath);
    EscapeNative(&ASPlayerController::execCheckBTWEyes);
}
