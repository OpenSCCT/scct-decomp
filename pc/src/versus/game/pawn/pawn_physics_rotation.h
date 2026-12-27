// pawn_physics_rotation.h -- what APawn::physicsRotation and its callees read (Versus)
//
// Member names and offsets come from the script class index.
#ifndef VERSUS_GAME_PAWN_PAWN_PHYSICS_ROTATION_H
#define VERSUS_GAME_PAWN_PAWN_PHYSICS_ROTATION_H

#include "../../build.h"
#include "../../../unreal_types.h"
#include "../../math/core_math.h"
#include "../../object/object.h"
#include "../../actor/pawn.h"
#include "../../actor/controller.h"
#include "../../object/uclass.h"

extern "C" __declspec(dllimport) double __cdecl floor(double);

inline INT appTrunc(FLOAT Value) { return (INT)Value; }
inline INT appFloor(FLOAT Value) { return appTrunc(floor(Value)); }
INT appRound(FLOAT Value);

template <class T> inline T Abs(const T A) { return (A >= (T)0) ? A : -A; }
template <class T> inline T Min(const T A, const T B) { return (A <= B) ? A : B; }
template <class T> inline T Max(const T A, const T B) { return (A >= B) ? A : B; }
template <class T> inline T Clamp(const T X, const T Low, const T High)
{
    return X < Low ? Low : X < High ? X : High;
}

// FAKEMATCH: the original is the inline member of math/core_math.h, which the link does not expand
// in APawn::physicsRotation. With that member the link here expands it: 97.44%, and 92.26% at best
// with core/program_size_link.cpp, whole or in part.
__declspec(noinline) inline FLOAT FVector::SizeSquared() const { return X * X + Y * Y + Z * Z; }

enum EPhysics {
    PHYS_Walking = 1,
    PHYS_Falling = 2,
    PHYS_RootMotion = 5,
    PHYS_FollowParent = 12,
};

class ULevel;
class UMaterial;
class UPrimitive;

// True if Object is of class SomeBase or of one derived from it. The name is ours.
inline UBOOL UObject::IsA(UClass *SomeBase) const
{
    for (UClass *Test = Class; Test; Test = Test->GetSuperClass())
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

    FCheckResult(FLOAT InTime, FCheckResult *InNext = 0);
};

template <class T> inline T *Cast(UObject *Object)
{
    return Object && Object->IsA(T::StaticClass()) ? (T *)Object : 0;
}

class ULevel : public UObject {
public:
    UBOOL MoveActor(AActor *Actor, const FVector &Delta, const FRotator &NewRotation,
                    FCheckResult &Hit, UBOOL bTest = 0, UBOOL bIgnorePawns = 0,
                    UBOOL bIgnoreBases = 0, UBOOL bNoFail = 0, UBOOL bUnused = 0);
};

#endif
