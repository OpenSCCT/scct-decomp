// versus_level_move_link.cpp -- a body for ULevel::MoveActor (retail 0x11b780), linked as context
//
// Not a reconstruction. It only tells the link that MoveActor does floating-point work and may
// write any memory; its callers are what the units match. versus_level_move_users.cpp holds it to
// the ordinary member convention.

#include "versus_build.h"
#include "unreal_types.h"

struct FVector {
    FLOAT X, Y, Z;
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

UBOOL MoveActorImpl(ULevel *Level, AActor *Actor, FLOAT DeltaSum, const FRotator *Rotation,
                    FCheckResult *Hit, UBOOL bTest, UBOOL bIgnorePawns, UBOOL bIgnoreBases,
                    UBOOL bNoFail, UBOOL bUnused);

// FAKEMATCH: the original is ULevel::MoveActor (0x11b780), 4328 bytes, not reconstructed. This body
// only does floating-point work and passes every address on.
__declspec(noinline) UBOOL ULevel::MoveActor(AActor *Actor, const FVector &Delta,
                                             const FRotator &NewRotation, FCheckResult &Hit,
                                             UBOOL bTest, UBOOL bIgnorePawns, UBOOL bIgnoreBases,
                                             UBOOL bNoFail, UBOOL bUnused)
{
    return MoveActorImpl(this, Actor, Delta.X + Delta.Y + Delta.Z, &NewRotation, &Hit, bTest,
                         bIgnorePawns, bIgnoreBases, bNoFail, bUnused);
}
