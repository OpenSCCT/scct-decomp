// pawn_step_up.h -- what APawn::stepUp and its callees read (Versus)
//
// Member names and offsets come from the script class index; the names of the virtual slots come
// from their recorded AActor bodies.
#ifndef VERSUS_GAME_PAWN_PAWN_STEP_UP_H
#define VERSUS_GAME_PAWN_PAWN_STEP_UP_H

#include "../../build.h"
#include "../../../unreal_types.h"
#include "../../object/object.h"
#include "../../math/core_math.h"
#include "../../actor/pawn.h"
#include "../../actor/placed_actors.h"
#include "../../object/uclass.h"

extern "C" double __cdecl sqrt(double);
#pragma intrinsic(sqrt)
extern "C" double __cdecl fabs(double);
#pragma intrinsic(fabs)

inline FLOAT Abs(FLOAT Value) { return (FLOAT)fabs(Value); }

enum EPhysics { PHYS_Walking = 1, PHYS_Falling = 2 };

class ULevel;
class UMaterial;
class UPrimitive;

// True if Object is of class SomeBase or of one derived from it. The name is ours.
__forceinline UBOOL IsA(const UObject *Object, UClass *SomeBase)
{
    for (UClass *Test = Object->Class; Test; Test = Test->GetSuperClass())
        if (Test == SomeBase)
            return 1;
    return SomeBase == 0;
}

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
};

class ULevel : public UObject {
public:
    UBOOL MoveActor(AActor *Actor, const FVector &Delta, const FRotator &NewRotation,
                    FCheckResult &Hit, UBOOL bTest = 0, UBOOL bIgnorePawns = 0,
                    UBOOL bIgnoreBases = 0, UBOOL bNoFail = 0, UBOOL bUnused = 0);
};

#endif
