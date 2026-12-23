// versus_splayercontroller_arms_ledge.cpp -- the ledge the player's arms can grab
#include "versus_splayer_ledge_layout.h"

// The arms found a ledge. Traces show whether there is room for the pawn above it, then the script
// is told: AutoFeetLedge for a running player at a low ledge, WaistLedge for one within its reach,
// Ledge for one to hang from. Name invented. Second is passed and never read.
UBOOL ASPlayerController::CheckLedge(FGeometricElement *Element, FGeometricElement *Second)
{
    UBOOL bFound = 0;
    UBOOL bInAir = Pawn->Physics != PHYS_Walking;
    FVector Arms = Pawn->Location;
    Arms.Z += SBPawn->m_LedgeGrabArmsZone.Z;
    FVector Closest, Direction;
    Element->FindClosest(Closest, Direction, Arms);
    FVector First, Last;
    Element->GetEnds(First, Last);

    FVector View = Pawn->Rotation.Vector();
    View = View.SafeNormal();
    FVector ToLedge = Closest - Pawn->Location;
    if (!((View | ToLedge.SafeNormal()) > 0.0 && Pawn && SBPawn
          && (!Pawn->bIsCrouched || Pawn->Physics != PHYS_Walking))) {
        return 0;
    }
    FLOAT Along = Direction.X;
    Direction.X = Direction.Y;
    Direction.Y = -Along;
    if ((View | Direction) > 0.0f) {
        Direction = -Direction;
    }
    if (Pawn->Physics == PHYS_Walking) {
        FVector Edge = Closest + Direction * (Pawn->CollisionRadius + 2.0f);
        Edge.Z += Pawn->CollisionHeight;
        FVector Feet = Pawn->Location;
        FCoords Local = Pawn->ToLocal();
        FVector LocalVelocity = Pawn->Velocity.TransformVectorBy(Local);
        FVector ToEdge = Edge - Pawn->Location;
        if ((View | Direction) < -0.7 && Edge.Z - 64.0f < Feet.Z && Edge.Z - 40.0f > Feet.Z
            && LocalVelocity.X > 300.0f
            && ToEdge.SizeSquared2D() < (Edge.Z - Feet.Z) * (Edge.Z - Feet.Z) * 0.35f) {
            FCheckResult Hit(1.0f);
            FVector Above = Feet;
            Above.Z = Edge.Z + 1.0f;
            FVector Extent(35.0f, 35.0f, 87.5f);
            GetLevel()->SingleLineCheck(Hit, Pawn, Above, Feet, 0x2df, Extent);
            if (Hit.Time == 1.0f) {
                FVector Forward = Above - Direction * 112.4f;
                GetLevel()->SingleLineCheck(Hit, Pawn, Forward, Above, 0x2df, Extent);
                if (Hit.Time == 1.0f) {
                    eventAutoFeetLedge();
                    return 1;
                }
            }
        }
        return 0;
    }
    FVector Target = Closest + Direction * (Pawn->CollisionRadius + 2.0f);
    Target.Z -= 20.0f;
    FVector Feet = Pawn->Location;
    if (SBPawn->ZoneConfig) {
        Feet.Z -= SBPawn->ZCDecal[SBPawn->ZoneConfig * 4];
    }
    FCoords Local = Pawn->ToLocal();
    FVector LocalVelocity = Pawn->Velocity.TransformVectorBy(Local);
    FVector ToTarget = Target - Pawn->Location;
    if ((View | Direction) < -0.7 && Pawn->Velocity.Z < 600.0f
        && Pawn->Velocity.Z > -300.0f && Feet.Z > Target.Z - 18.0
        && Feet.Z < Target.Z + 22.0 && LocalVelocity.X > -1.0
        && ToTarget.SizeSquared2D() < 225.0f && !bTestBackFeetGrab) {
        FCheckResult Hit(1.0f);
        FVector Start = Feet;
        Start.Z = Target.Z;
        FVector End = Start;
        End.Z += 114.5f;
        FVector Extent(35.0f, 35.0f, 87.5f);
        GetLevel()->SingleLineCheck(Hit, Pawn, End, Feet, 0x2df, Extent);
        if (Hit.Time == 1.0f) {
            Start = End - Direction * 56.0f;
            GetLevel()->SingleLineCheck(Hit, Pawn, Start, End, 0x2df, Extent);
            if (Hit.Time == 1.0f) {
                eventWaistLedge(1);
                return 1;
            }
        }
        Start = Feet;
        Start.Z -= Pawn->CollisionHeight - Pawn->CrouchHeight;
        End = Start;
        End.Z += 109.2f;
        Extent.Z = Pawn->CrouchHeight;
        GetLevel()->SingleLineCheck(Hit, Pawn, End, Start, 0x2df, Extent);
        if (Hit.Time == 1.0f) {
            Start = End - Direction * 77.0f;
            GetLevel()->SingleLineCheck(Hit, Pawn, Start, End, 0x2df, Extent);
            if (Hit.Time == 1.0f) {
                eventWaistLedge(0);
                return 1;
            }
        }
    }
    FVector Side = Direction;
    Side.Z = 0.0f;
    Side.Normalize();
    Target = Closest + Side * SBPawn->m_LedgeGrabArmsZone.X;
    Target.Z -= SBPawn->m_LedgeGrabArmsZone.Z;
    FLOAT DistanceSquared = (Target - Pawn->Location).SizeSquared2D();
    FLOAT ToFirst = (Closest - First).Size();
    FLOAT ToLast = (Closest - Last).Size();
    if (ToLast < ToFirst) {
        ToFirst = ToLast;
    }
    if (ToFirst >= 24.5f) {
        Feet.Z = Pawn->Location.Z + Pawn->CollisionHeight - 87.5f;
        if (bInAir && Pawn->Velocity.Z > -1270.0f && Feet.Z > Target.Z - 5.0
            && Feet.Z < Target.Z + 35.0 && DistanceSquared < 830.0f) {
            FCheckResult Hit(1.0f);
            FVector Start = Feet;
            FVector Extent(35.0f, 35.0f, 87.5f);
            GetLevel()->SingleLineCheck(Hit, Pawn, Target, Start, 0x2df, Extent);
            if (Hit.Time == 1.0f) {
                FVector End = Target + FVector(0.0f, 0.0f, 50.0f);
                GetLevel()->SingleLineCheck(Hit, Pawn, End, Target, 0x2df, Extent);
                if (Hit.Time == 1.0f) {
                    eventLedge();
                    bFound = 1;
                }
            }
        }
    }
    return bFound;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_arms_ledge(ASPlayerController *Player, FGeometricElement **Elements)
{
    Escape(&GMath);
    if (Player->CheckLedge(Elements[2], Elements[1])) {
        Escape(Player);
    }
}
