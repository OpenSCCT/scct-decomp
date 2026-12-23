// feet_ledge.cpp -- dropping from the ledge under the player's feet
#define VERSUS_COORDS_SUBTRACT_POINT_CALLED   // retail calls the copy out of line
#define VERSUS_ROTATOR_VECTOR_CALLED   // retail calls the copy out of line
#include "splayer_geometry.h"

// Retail calls this copy here; the link would expand it.
__declspec(noinline) inline FVector FRotator::Vector() { return (GMath.UnitCoords / *this).XAxis; }

// The feet found a ledge the player falls past. Name invented.
void ASPlayerController::CheckFeetLedge(FGeometricElement *Element, const FVector &Center,
                                        FLOAT Radius)
{
    if (!Pawn || !SBPawn || Pawn->Velocity.Z < -1.0f) {
        return;
    }
    FVector Closest, Direction;
    Element->FindClosest(Closest, Direction, Center);
    FVector First, Second;
    Element->GetEnds(First, Second);

    FVector View = Pawn->Rotation.Vector();
    View = View.SafeNormal();
    FVector ToLedge = Closest - Pawn->Location;
    UBOOL bFacing = (View | ToLedge.SafeNormal()) > 0.0f;
    FLOAT Along = Direction.X;
    Direction.X = Direction.Y;
    Direction.Y = -Along;
    if ((View | Direction) > 0.0f && bFacing) {
        Direction = -Direction;
    }

    FVector Target = Closest + Direction * (Pawn->CollisionRadius + 2.0f);
    FVector Feet = Pawn->Location;
    if (SBPawn->ZoneConfig) {
        Feet.Z -= SBPawn->ZCDecal[SBPawn->ZoneConfig * 4];
    }
    FCoords Local = Pawn->ToLocal();
    FVector LocalVelocity = Pawn->Velocity.TransformVectorBy(Local);
    Target.Z += 50.5f;
    if ((View | Direction) < -0.7f && bFacing && Pawn->Velocity.Z > -500.0f && Feet.Z >= Target.Z
        && Feet.Z < Target.Z + 15.0 && LocalVelocity.X > -1.0
        && (Closest - Feet).SizeSquared2D() < 1600.0f) {
        FCheckResult Hit(1.0f);
        FVector Extent(35.0f, 35.0f, 87.5f);
        if (SPawnType == 1) {
            FVector Below = Feet - FVector(0.0f, 0.0f, 51.0f);
            GetLevel()->SingleLineCheck(Hit, Pawn, Below, Feet, 0x2df, Extent);
            if (Hit.Time == 1.0f) {
                return;
            }
        }
        FVector Above = Feet;
        Above.Z = Target.Z + 39.0f;
        GetLevel()->SingleLineCheck(Hit, Pawn, Above, Feet, 0x2df, Extent);
        if (Hit.Time == 1.0f) {
            FVector Back;
            Back = Above - Direction * 112.4f;
            GetLevel()->SingleLineCheck(Hit, Pawn, Back, Above, 0x2df, Extent);
            if (Hit.Time == 1.0f) {
                eventFeetLedge();
            }
        }
    }
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_feet_ledge(ASPlayerController *Player, FGeometricElement *Element, FVector *Center)
{
    Escape(&GMath);
    Player->CheckFeetLedge(Element, *Center, Center->X);
}
