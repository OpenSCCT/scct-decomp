// versus_level_move_users.cpp -- an ordinary caller of ULevel::MoveActor, linked in as context
//
// Compiled without /GL, so the link keeps MoveActor on the ordinary member convention as retail does.

#include "versus_build.h"
#include "unreal_types.h"

struct FVector {
    float X, Y, Z;
};

struct FRotator;
struct FCheckResult;
class AActor;

class ULevel {
public:
    UBOOL MoveActor(AActor *Actor, const FVector &Delta, const FRotator &NewRotation,
                    FCheckResult &Hit, UBOOL bTest, UBOOL bIgnorePawns, UBOOL bIgnoreBases,
                    UBOOL bNoFail, UBOOL bUnused);
};

void UseMoveActor(ULevel *Level, AActor *Actor, const FVector &Delta, const FRotator &Rotation,
                  FCheckResult &Hit)
{
    Level->MoveActor(Actor, Delta, Rotation, Hit, 0, 0, 0, 0, 0);
}
