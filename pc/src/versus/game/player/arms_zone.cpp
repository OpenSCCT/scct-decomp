// arms_zone.cpp -- what the player's arms can take hold of
#define VERSUS_VECTOR_IS_ZERO_CALLED   // retail calls the copy out of line
#include "../gadgets/launchers_layout.h"
#include "../../object/uclass_defaults.h"

// SBase.SPlayerController.CheckArmsZone: finds the element in reach of the arms, gives its ends
// to the pawn and tries the move that goes with its kind
void ASPlayerController::execCheckArmsZone(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;

    FGeometricElement *Current = 0;
    FGeometricElement *Next = 0;
    if (Pawn && SBPawn) {
        SBPawn->FindClimbables(Current, Next);
        if (Current) {
            switch (Current->GetKind()) {
            case GE_HandOverHand:
            case GE_Ledge:
            case GE_ZipLine:
                SBPawn->ZipP1 = ((FLedgeElement *)Current)->Start;
                SBPawn->ZipP2 = ((FLedgeElement *)Current)->End;
                break;
            case GE_Ladder:
            case GE_Pipe:
                SBPawn->ZipP1 = ((FLedgeElement *)Current)->Start;
                SBPawn->ZipP2 = ((FLedgeElement *)Current)->End;
                break;
            }

            FLOAT Radius = SBPawn->m_CurrentArmsRadius;
            FVector Zone = SBPawn->m_CurrentArmsZone;
            Zone += Pawn->PrePivot - Pawn->Class->GetDefaultActor()->PrePivot;
            FCoords ToWorld = Pawn->LocalToWorld();
            FVector Center = Zone.TransformPointBy(ToWorld);
            switch (Current->GetKind()) {
            case GE_Ledge:
                CheckLedge(Current, Next);
                break;
            case GE_HandOverHand:
                CheckHandOverHand(Current, Next, Center, Radius);
                break;
            case GE_Ladder:
                CheckNarrowLadder(Current, Next, Center, Radius);
                break;
            case GE_Pipe:
                CheckPipe(Current, Next, Center, Radius);
                break;
            case GE_ZipLine:
                CheckZipLine(Current, Next, Center, Radius);
                break;
            }
        }
    }
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
typedef void (ASPlayerController::*PlayerNative)(FFrame &Stack, RESULT_DECL);
void EscapeNative(PlayerNative);
void Driver_ArmsZone()
{
    Escape(&GMath);
    EscapeNative(&ASPlayerController::execCheckArmsZone);
}
