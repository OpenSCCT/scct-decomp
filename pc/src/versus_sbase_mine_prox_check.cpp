// versus_sbase_mine_prox_check.cpp -- how a proximity mine notices the spies that move near it
#include "versus_sbase_mission_types.h"

inline INT Square(INT A) { return A * A; }
inline FLOAT Square(FLOAT A) { return A * A; }

enum { TRACE_MineBlocks = 0x286 };      // name invented

// ASMineProx::CheckMovingSpies: a spy within range who moves faster than the mine allows sets it
// off, unless something stands between them.
void ASMineProx::CheckMovingSpies()
{
    FLOAT MinSpeedSquared = Square(VitesseMin);
    for (INT i = 0; i < GetLevel()->DynamicActors.Num(); i++) {
        AActor *Actor = GetLevel()->DynamicActors(i);
        if (Actor && IsKindOf(Actor, ASPawnAttaque::StaticClass())) {
            FVector Offset = Actor->Location - refloc;
            if (Square(Offset.X) + Square(Offset.Y) + Square(Offset.Z) < Square(MyRange)) {
                FLOAT SpeedSquared;
                if (Actor->Velocity.Z > 0.0f)
                    SpeedSquared = Actor->Velocity.SizeSquared();
                else
                    SpeedSquared = Actor->Velocity.X * Actor->Velocity.X
                        + Actor->Velocity.Y * Actor->Velocity.Y;
                if (SpeedSquared > MinSpeedSquared) {
                    FCheckResult Hit;
                    GetLevel()->SingleLineCheck(Hit, this, Actor->Location, refloc,
                                                TRACE_MineBlocks, GMath_Zero);
                    if (!Hit.Actor || Hit.Actor == Actor) {
                        fTRef = GetLevel()->TimeSeconds;
                        for (AController *C = Level->ControllerList; C; C = C->nextController)
                            if (C->bIsPlayer)
                                C->CheckHearSound(this, 1, BipBeforeExplode,
                                                  FVector(1.5f, 1000.0f, 1.0f), 1000.0f, 1, 0);
                        Explode = 1;
                    }
                }
            }
        }
    }
}

// Scaffolding for the link, not part of the unit.
void Driver_CheckMovingSpies(ASMineProx *Mine, ASMineProx *Other)
{
    Mine->CheckMovingSpies();
    Other->CheckMovingSpies();
}
