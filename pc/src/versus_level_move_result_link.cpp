// versus_level_move_result_link.cpp -- a body for ULevel::MoveActor (retail 0x11b780), linked as
// context
//
// Not a reconstruction. It tells the link three things about MoveActor: it does floating-point work,
// it may write any memory, and it does not keep the address of the result it fills in. The callers
// are what the units match. versus_level_move_users.cpp holds it to the ordinary member convention.

#include "versus_build.h"
#include "unreal_types.h"

struct FVector {
    FLOAT X, Y, Z;
};

struct FRotator;
class AActor;

struct FCheckResult {
    FCheckResult *Next;
    AActor       *Actor;
    FVector       Location;
    FVector       Normal;
    void         *Primitive;
    FLOAT         Time;
    int           Item;
    void         *Material;
    int           unk_30;
    UBOOL         bNonBlocking;
};

class ULevel {
public:
    UBOOL MoveActor(AActor *Actor, const FVector &Delta, const FRotator &NewRotation,
                    FCheckResult &Hit, UBOOL bTest, UBOOL bIgnorePawns, UBOOL bIgnoreBases,
                    UBOOL bNoFail, UBOOL bUnused);
};

UBOOL MoveActorImpl(ULevel *Level, AActor *Actor, FLOAT DeltaSum, FCheckResult *Hit,
                    UBOOL bTest, UBOOL bIgnorePawns, UBOOL bIgnoreBases, UBOOL bNoFail,
                    UBOOL bUnused);

// FAKEMATCH: a stand-in for ULevel::MoveActor (0x11b780), which is 4328 bytes in retail.
// MoveActorImpl is invented.
__declspec(noinline) UBOOL ULevel::MoveActor(AActor *Actor, const FVector &Delta,
                                             const FRotator &NewRotation, FCheckResult &Hit,
                                             UBOOL bTest, UBOOL bIgnorePawns, UBOOL bIgnoreBases,
                                             UBOOL bNoFail, UBOOL bUnused)
{
    FCheckResult Result = Hit;
    UBOOL bMoved = MoveActorImpl(this, Actor, Delta.X + Delta.Y + Delta.Z, &Result, bTest,
                                 bIgnorePawns, bIgnoreBases, bNoFail, bUnused);
    Hit = Result;
    return bMoved;
}
