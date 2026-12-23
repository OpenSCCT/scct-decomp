// versus_pawn_death_direction.cpp -- finds a direction with room for the falling body
#include "versus_pawn_physics_layout.h"

// Directions a death animation can take. The names follow the actions of ExecuteAction.
enum EDeathDirection { DEATH_None, DEATH_Forward, DEATH_Back, DEATH_Left, DEATH_Right };

// ASBasePawn::ChooseDeathDirection. Starting from the wanted direction, tries each of the four
// until one has free space ahead and ground below. The name is descriptive.
INT ASBasePawn::ChooseDeathDirection(INT Wanted)
{
    FVector Extent;
    Extent = FVector(CollisionRadius, CollisionRadius, CollisionHeight);
    Extent.X += 20.f;
    Extent.Y += 20.f;
    Extent.Z -= 15.f;
    FVector Down = GMath_UnitZ * (CollisionHeight * -1.25f);
    INT Direction = Wanted;
    for (INT Try = 0; Try < 4; ++Try) {
        FCheckResult Hit(1.f);
        switch (Direction) {
        case DEATH_Forward: {
            FVector Dir = (GMath.UnitCoords / Rotation).XAxis;
            if (!GetLevel()->SinglePointCheck(Hit, Location + Dir * CollisionRadius * 2.f, Extent,
                                              0x97, GetLevel()->GetLevelInfo(), 0))
                break;
            GetLevel()->SingleLineCheck(Hit, this, Location + Dir * CollisionRadius * 1.5f + Down,
                                        Location + Dir * CollisionRadius * 1.5f, 0x2df,
                                        GMath_Zero);
            if (!Hit.Actor)
                break;
            GetLevel()->SingleLineCheck(Hit, this, Location + Dir * CollisionRadius * 2.5f + Down,
                                        Location + Dir * CollisionRadius * 2.5f, 0x2df,
                                        GMath_Zero);
            if (!Hit.Actor)
                break;
            return DEATH_Forward;
        }
        case DEATH_Left: {
            FCoords Coords = GMath.UnitCoords * Rotation;
            FVector Dir = FVector(0.f, -1.f, 0.f).TransformVectorBy(Coords);
            if (!GetLevel()->SinglePointCheck(Hit, Location + Dir * CollisionRadius * 2.f, Extent,
                                              0x97, GetLevel()->GetLevelInfo(), 0))
                break;
            GetLevel()->SingleLineCheck(Hit, this, Location + Dir * CollisionRadius * 1.5f + Down,
                                        Location + Dir * CollisionRadius * 1.5f, 0x2df,
                                        GMath_Zero);
            if (!Hit.Actor)
                break;
            GetLevel()->SingleLineCheck(Hit, this, Location + Dir * CollisionRadius * 2.5f + Down,
                                        Location + Dir * CollisionRadius * 2.5f, 0x2df,
                                        GMath_Zero);
            if (!Hit.Actor)
                break;
            return DEATH_Left;
        }
        case DEATH_Right: {
            FCoords Coords = GMath.UnitCoords * Rotation;
            const FVector &Side = GMath_UnitY;
            FVector Dir = Side.TransformVectorBy(Coords);
            if (!GetLevel()->SinglePointCheck(Hit, Location + Dir * CollisionRadius * 2.f, Extent,
                                              0x97, GetLevel()->GetLevelInfo(), 0))
                break;
            GetLevel()->SingleLineCheck(Hit, this, Location + Dir * CollisionRadius * 1.5f + Down,
                                        Location + Dir * CollisionRadius * 1.5f, 0x2df,
                                        GMath_Zero);
            if (!Hit.Actor)
                break;
            GetLevel()->SingleLineCheck(Hit, this, Location + Dir * CollisionRadius * 2.5f + Down,
                                        Location + Dir * CollisionRadius * 2.5f, 0x2df,
                                        GMath_Zero);
            if (!Hit.Actor)
                break;
            return DEATH_Right;
        }
        case DEATH_Back: {
            FCoords Coords = GMath.UnitCoords * Rotation;
            FVector Dir = FVector(-1.f, 0.f, 0.f).TransformVectorBy(Coords);
            if (!GetLevel()->SinglePointCheck(Hit, Location + Dir * CollisionRadius * 2.f, Extent,
                                              0x97, GetLevel()->GetLevelInfo(), 0))
                break;
            GetLevel()->SingleLineCheck(Hit, this, Location + Dir * CollisionRadius * 1.5f + Down,
                                        Location + Dir * CollisionRadius * 1.5f, 0x2df,
                                        GMath_Zero);
            if (!Hit.Actor)
                break;
            GetLevel()->SingleLineCheck(Hit, this, Location + Dir * CollisionRadius * 2.5f + Down,
                                        Location + Dir * CollisionRadius * 2.5f, 0x2df,
                                        GMath_Zero);
            if (!Hit.Actor)
                break;
            return DEATH_Back;
        }
        }
        if (Try == 0 || Try == 2) {
            if (Direction == DEATH_Forward)
                Direction = DEATH_Back;
            else if (Direction == DEATH_Back)
                Direction = DEATH_Forward;
            else if (Direction == DEATH_Left)
                Direction = DEATH_Right;
            else if (Direction == DEATH_Right)
                Direction = DEATH_Left;
        } else if (Try == 1) {
            if (Wanted == DEATH_Forward || Wanted == DEATH_Back)
                Direction = DEATH_Left;
            else
                Direction = DEATH_Forward;
        }
    }
    return DEATH_None;
}

// Scaffolding for the link, not part of the unit.
INT Driver_ChooseDeathDirection(ASBasePawn *Pawn, INT Wanted)
{
    return Pawn->ChooseDeathDirection(Wanted) + Pawn->ChooseDeathDirection(DEATH_Forward);
}
