// pawn_fall_step.h -- the actor, pawn and level members APawn::physFalling uses
//
// Member names and offsets are those the retail script packages record. The header stands alone:
// never include another actor layout beside it.
#ifndef VERSUS_GAME_PAWN_PAWN_FALL_STEP_H
#define VERSUS_GAME_PAWN_PAWN_FALL_STEP_H

#include "../../build.h"
#include "../../../unreal_types.h"
#include "../../core/name.h"
#include "../../math/core_math.h"
#include "../../object/object.h"
#include "../../core/qword.h"
#include "../../actor/controller.h"
#include "../../actor/pawn.h"
#include "../../script/frame.h"

extern "C" double __cdecl sqrt(double);
#pragma intrinsic(sqrt)

template<class T> inline T Min(const T A, const T B) { return A <= B ? A : B; }

#pragma pack(push, 4)

// UObject::IsProbing
inline UBOOL UObject::IsProbing(FName ProbeName) const
{
    return ProbeName.Index < NAME_ProbeFirst || ProbeName.Index >= NAME_ProbeEnd || !StateFrame
        || (StateFrame->ProbeMask & ((QWORD)1 << (ProbeName.Index - NAME_ProbeFirst)));
}
#pragma pack(pop)

class UFunction;

class ULevel;

// The result of a trace against the level.
struct FCheckResult {
    FCheckResult *Next;
    AActor       *Actor;
    FVector       Location;
    FVector       Normal;
    void         *Primitive;
    FLOAT         Time;
    INT           Item;
    void         *Material;
    INT           unk_30;
    UBOOL         bNonBlocking;

    FCheckResult() {}
    FCheckResult(FLOAT InTime, FCheckResult *InNext = 0)
        : Next(InNext), Actor(0), Location(GMath_Zero), Normal(GMath_Zero), Primitive(0),
          Time(InTime), Item(-1), Material(0), bNonBlocking(0)
    {
    }
};

inline void AController::eventNotifyJumpApex()
{
    ProcessEvent(FindFunctionChecked(NAME_NotifyJumpApex, 0), 0, 0);
}

class ULevel : public UObject {
public:
    UBOOL MoveActor(AActor *Actor, const FVector &Delta, const FRotator &NewRotation,
                    FCheckResult &Hit, UBOOL bTest = 0, UBOOL bIgnorePawns = 0,
                    UBOOL bIgnoreBases = 0, UBOOL bNoFail = 0, UBOOL bUnused = 0);
    UBOOL SingleLineCheck(FCheckResult &Hit, AActor *SourceActor, const FVector &End,
                          const FVector &Start, DWORD TraceFlags, const FVector &Extent);
};

#endif // VERSUS_PAWN_FALL_STEP_H
