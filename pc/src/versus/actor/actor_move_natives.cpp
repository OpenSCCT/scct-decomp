// actor_move_natives.cpp -- AActor's script natives that move or turn it
//
// Names come from the Engine native registration table; member offsets from the script class index.

#include "../build.h"
#include "../../unreal_types.h"
#include "../object/object.h"
#include "../math/core_math.h"
#include "../script/frame.h"


class __single_inheritance UObject;
class UPrimitive;
class UMaterial;
class ULevel;

#define P_GET_VECTOR(Var) FVector Var; Stack.Step(Stack.Object, &Var)
#define P_GET_ROTATOR(Var) FRotator Var; Stack.Step(Stack.Object, &Var)
#define P_FINISH Stack.Code++

class AActor : public UObject {
public:
    BYTE     unk_28[0xe0 - 0x28];
    FRotator Rotation;                      // +0xe0
    BYTE     unk_ec[0x1a4 - 0xec];
    ULevel  *XLevel;                        // +0x1a4

    ULevel *GetLevel() const { return XLevel; }

    void execMove(FFrame &Stack, RESULT_DECL);
    void execSetRotation(FFrame &Stack, RESULT_DECL);
};

struct FCheckResult {
    FCheckResult *Next;
    AActor       *Actor;
    FVector       Location;
    FVector       Normal;
    UPrimitive   *Primitive;
    FLOAT         Time;
    INT           Item;
    UMaterial    *Material;
    INT           unk_30;
    UBOOL         bNonBlocking;

    FCheckResult(FLOAT InTime, FCheckResult *InNext = 0);
};

class ULevel : public UObject {
public:
    UBOOL MoveActor(AActor *Actor, const FVector &Delta, const FRotator &NewRotation,
                    FCheckResult &Hit, UBOOL bTest = 0, UBOOL bIgnorePawns = 0,
                    UBOOL bIgnoreBases = 0, UBOOL bNoFail = 0, UBOOL bUnused = 0);
};

// AActor::execMove
void AActor::execMove(FFrame &Stack, RESULT_DECL)
{
    P_GET_VECTOR(Delta);
    P_FINISH;

    FCheckResult Hit(1.f);
    *(UBOOL *)Result = GetLevel()->MoveActor(this, Delta, Rotation, Hit);
}

// AActor::execSetRotation
void AActor::execSetRotation(FFrame &Stack, RESULT_DECL)
{
    P_GET_ROTATOR(NewRotation);
    P_FINISH;

    FCheckResult Hit(1.f);
    *(UBOOL *)Result = GetLevel()->MoveActor(this, GMath_Zero, NewRotation, Hit);
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);

void Driver_MoveNatives(void (AActor::**Out)(FFrame &, RESULT_DECL))
{
    Escape(GNatives);
    Escape((void *)&GMath_Zero);
    Out[0] = &AActor::execMove;
    Out[1] = &AActor::execSetRotation;
}
