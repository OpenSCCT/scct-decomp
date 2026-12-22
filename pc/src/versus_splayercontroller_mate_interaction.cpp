// versus_splayercontroller_mate_interaction.cpp -- the team mate the player can climb with
#include "versus_splayer_mate_layout.h"

#define HOIST_HEIGHT 296.7f         // name invented

// ASPlayerController::CheckIfCanInteractWithMate: looks for a team mate who is ready to give the
// player's pawn a short ladder (returns 1) or a hoist climb (returns 3). Unless bTestOnly is set,
// the ends of the ledge a short ladder leads to go into ZipP1 and ZipP2 and to the server.
// The name bTestOnly is invented; MateFound is the script function's parameter.
BYTE ASPlayerController::CheckIfCanInteractWithMate(AActor *&MateFound, UBOOL bTestOnly)
{
    if (!Pawn)
        return 0;

    FVector Direction, MateFacing;
    for (INT i = 0; i < GetLevel()->Actors.Num(); i++) {
        ASBasePawn *Mate = (ASBasePawn *)GetLevel()->Actors(i);
        if (Mate && Mate != Pawn && Mate->SPawnType == SPawnType) {
            Direction = Mate->Location - Pawn->Location;
            Direction.Z = 0.0f;
            Direction.Normalize();
            MateFacing = Mate->Rotation.Vector();
            MateFacing.Z = 0.0f;
            MateFacing.Normalize();
            FVector Facing = Pawn->Rotation.Vector();
            Facing.Z = 0.0f;
            Facing.Normalize();

            if (Mate->bReadyForShortLadder) {
                FLOAT Height = Mate->Location.Z - Pawn->Location.Z;
                FLOAT Reach = Mate->CollisionRadius + 15.0f;
                if (Height > -Reach && Height < Reach
                    && (Mate->Location - Pawn->Location).SizeSquared2D()
                        < Square(fMaxDistToShortLadder)
                    && (Direction | Facing) > 0.75 && -(MateFacing | Facing) > 0.75) {
                    FCheckResult Hit(1.0f);
                    GetLevel()->SingleLineCheck(Hit, Pawn, Pawn->Location, Mate->Location, 0x86,
                                                GMath_Zero);
                    if (!Hit.Actor || Hit.Actor == Mate) {
                        MateFound = Mate;
                        if (Mate->bReadyForShortLadder) {
                            if (bTestOnly)
                                return 1;
                            FVector Start, Ahead, LedgeStart, LedgeEnd;
                            if (!Mate->CheckIfCanStartSHL(Start, Ahead, LedgeStart, LedgeEnd, 0))
                                return 0;
                            ((ASBasePawn *)Pawn)->ZipP1 = LedgeStart;
                            ((ASBasePawn *)Pawn)->ZipP2 = LedgeEnd;
                            ((ASBasePawn *)Pawn)->eventSendZipPToServer();
                            return 1;
                        }
                        return 0;
                    }
                }
            } else if (Mate->bReadyForHoistClimb) {
                FVector View = Mate->Rotation.Vector();
                View.Z = 0.0f;
                View.Normalize();
                Direction = Mate->Location + View * 40.0f - Pawn->Location;
                Direction.Z = 0.0f;
                Direction.Normalize();
                FCoords Coords = GMath.UnitCoords / Mate->Rotation;
                FCheckResult Hit(1.0f);
                FLOAT Height = Mate->Location.Z - Pawn->Location.Z;
                if (Height > HOIST_HEIGHT * 0.8 && Height < HOIST_HEIGHT * 1.2
                    && (Mate->Location - Pawn->Location).SizeSquared2D() < Square(300.0f)
                    && (Direction | Facing) > 0.2 && (MateFacing | Facing) > 0.0
                    && Mate->FindHoistClimbType(0, Mate->Location - HOIST_HEIGHT * GMath_UnitZ,
                                                -Mate->Rotation.Vector(), 0, 1) > 0) {
                    FVector Extent(Pawn->CollisionRadius, Pawn->CollisionRadius,
                                   Pawn->CollisionHeight * 0.85f);
                    FVector End = Mate->Location - Coords.XAxis * 130.7f
                                  - Coords.ZAxis * HOIST_HEIGHT;
                    if (GetLevel()->SingleLineCheck(Hit, this, End, Pawn->Location, 0x286,
                                                    Extent)) {
                        MateFound = Mate;
                        return 3;
                    }
                }
            }
        }
    }
    return 0;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_mate_interaction(ASPlayerController *Player, AActor *Mate)
{
    Escape(&GMath);
    if (Player->CheckIfCanInteractWithMate(Mate, 1)) {
        Escape(Mate);
    }
    if (Player->CheckIfCanInteractWithMate(Mate, 0)) {
        Escape(Mate);
    }
}
