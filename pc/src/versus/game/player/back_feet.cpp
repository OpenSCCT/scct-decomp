// back_feet.cpp -- looks for a ledge behind the player's feet
#define VERSUS_COORDS_SUBTRACT_POINT_CALLED   // retail calls the copy out of line
#include "splayer_geometry.h"

// Notes the direction away from a ledge the back feet found. Name invented.
bool ASPlayerController::CheckBackFeetLedge(FGeometricElement *Element, const FVector &Center,
                                            FLOAT Radius)
{
    FVector Closest, Direction;
    Element->FindClosest(Closest, Direction, Center);
    FVector First, Second;
    Element->GetEnds(First, Second);

    FVector View = Pawn->Rotation.Vector();
    View = View.SafeNormal();
    FLOAT Along = Direction.X;
    Direction.X = Direction.Y;
    Direction.Y = -Along;
    if ((View | Direction) > 0.0f) {
        Direction = -Direction;
    }
    SBPawn->vBackFeetNormal = Direction;
    return true;
}

// SBase.SPlayerController.CheckBackFeetZone
void ASPlayerController::execCheckBackFeetZone(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    bool bFound = false;
    if (Pawn && SBPawn) {
        if (SBPawn->m_CurrentFeetRadius != 0.0f) {
            FRotator Facing = Pawn->Rotation;
            Facing.Roll = 0;
            Facing.Pitch = 0;
            FCoords Coords = GMath.UnitCoords * Pawn->Location * Facing;
            FVector Center = SBPawn->m_CurrentFeetZone;
            Center.X = -Center.X;
            Center = Center.TransformPointBy(Coords);
            if (SBPawn->ZoneConfig) {
                Center.Z -= SBPawn->ZCDecal[SBPawn->ZoneConfig * 4];
            }

            FLOAT Radius = SBPawn->m_CurrentFeetRadius;
            FLOAT NearestDistance = Radius;
            FLOAT SecondDistance = Radius;
            FGeometricElement *Nearest = 0;
            TArray<FGeometricElement *> &Elements = GetLevel()->GetElements(
                FVector(Center.X - Radius, Center.Y - Radius, Center.Z - Radius),
                FVector(Center.X + Radius, Center.Y + Radius, Center.Z + Radius), 500.0f);
            for (INT i = 0; i < Elements.Num(); i++) {
                FLOAT Distance = Elements(i)->Distance(Center);
                if (Distance < NearestDistance) {
                    SecondDistance = NearestDistance;
                    NearestDistance = Distance;
                    Nearest = Elements(i);
                } else if (Distance < SecondDistance) {
                    SecondDistance = Distance;
                }
            }
            if (Nearest) {
                if (Nearest->GetKind() == GE_Ledge) {
                    SBPawn->ZipP1 = ((FLedgeElement *)Nearest)->Start;
                    SBPawn->ZipP2 = ((FLedgeElement *)Nearest)->End;
                }
                if (Nearest->GetKind() == GE_Ledge) {
                    bFound = CheckBackFeetLedge(Nearest, Center, Radius);
                }
            }
        }
        *(UBOOL *)Result = bFound;
    }
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
typedef void (ASPlayerController::*PlayerNative)(FFrame &Stack, RESULT_DECL);
void EscapeNative(PlayerNative);
void Driver_back_feet(ASPlayerController *Controller, FFrame *Stack, void *Result)
{
    Escape(&GMath);
    EscapeNative(&ASPlayerController::execCheckBackFeetZone);
}
