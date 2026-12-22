// versus_controller_see_pawn_link.cpp -- what the sight functions of a controller call, linked in as
// context
//
// The bodies follow the retail functions at the addresses given. Never a unit.
#define CONTROLLER_MEMBERS                                                                  \
    UBOOL IsProbing(FName ProbeName);                                                       \
    void eventSeePlayer(APawn *Seen);                                                       \
    void eventSeeMonster(APawn *Seen);                                                      \
    void eventEnemyNotVisible();
#include "versus_controller_layout.h"

extern "C" __declspec(dllimport) int __cdecl rand(void);

// 0xf430
__declspec(noinline) FLOAT appFrand()
{
    return rand() / 32767.f;
}

// 0x50d30
FVector FVector::SafeNormal() const
{
    FLOAT SquareSum = X * X + Y * Y + Z * Z;
    if (SquareSum < 1e-8f)
        return FVector(0.f, 0.f, 0.f);
    FLOAT Scale = 1.f / (FLOAT)sqrt(SquareSum);
    return FVector(X * Scale, Y * Scale, Z * Scale);
}

struct AController_eventSeen_Parms {
    APawn *Seen;
};

// 0xf20c0
void AController::eventSeePlayer(APawn *Seen)
{
    if (IsProbing(NAME_SeePlayer)) {
        AController_eventSeen_Parms Parms;
        Parms.Seen = Seen;
        ProcessEvent(FindFunctionChecked(NAME_SeePlayer, 0), &Parms, 0);
    }
}

// 0xf2070
void AController::eventSeeMonster(APawn *Seen)
{
    if (IsProbing(NAME_SeeMonster)) {
        AController_eventSeen_Parms Parms;
        Parms.Seen = Seen;
        ProcessEvent(FindFunctionChecked(NAME_SeeMonster, 0), &Parms, 0);
    }
}

// 0xf2110
__declspec(noinline) void AController::eventEnemyNotVisible()
{
    if (IsProbing(NAME_EnemyNotVisible))
        ProcessEvent(FindFunctionChecked(NAME_EnemyNotVisible, 0), 0, 0);
}

// Scaffolding for the link, not part of the unit.
void Driver_SeePawnLink(AController *A, AController *B, APawn *Seen, FVector *V)
{
    A->eventSeePlayer(Seen);
    B->eventSeePlayer(Seen);
    A->eventSeeMonster(Seen);
    B->eventSeeMonster(Seen);
    B->eventEnemyNotVisible();
    V[0] = V[1].SafeNormal();
    V[2] = V[3].SafeNormal();
}
