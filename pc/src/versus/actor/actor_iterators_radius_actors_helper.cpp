// w4_item_0030.cpp -- Versus AActor radius-actor iterator helper (RVA 0x127d80)

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/unknown.h"
#include "../core/output_device.h"
#include "../object/property_globals.h"
#include "../math/core_math.h"
#include "../object/field.h"
#include "../core/containers.h"
#include "actor.h"
#include "../script/frame.h"
#include "../object/uclass.h"

#define NULL 0
#define MAX_CONST_SIZE 32
#define EX_IteratorPop 0x30
#define EX_IteratorNext 0x31

struct FGuid;
class UProperty;

template<class T> inline T Square(const T A)
{
    return A * A;
}

inline UBOOL UObject::IsA(UClass *SomeBase) const
{
    return (!SomeBase || Class == SomeBase)
        ? 1
        : ((Class->PrimeProduct % SomeBase->Prime) == 0);
}

class ULevelBase : public UObject {
public:
    BYTE unk_28[0x4];
    TArray<AActor *> Actors;
    BYTE unk_38[0x24];
    TArray<AActor *> Pawns;
    BYTE unk_68[0x14];
    TArray<AActor *> GamePlayObjects;
    BYTE unk_88[0x14];
    TArray<AActor *> Alarms;
};

#define P_GET_FLOAT(Var) FLOAT Var = 0.0f; Stack.Step(Stack.Object, &Var)
#define P_GET_OBJECT(Cls, Var) Cls *Var = NULL; Stack.Step(Stack.Object, &Var)
#define P_GET_VECTOR_OPTX(Var, Def) FVector Var = Def; Stack.Step(Stack.Object, &Var)
#define P_GET_ACTOR_REF(Var) \
    AActor *Var##T = NULL; \
    GPropAddr = 0; \
    Stack.Step(Stack.Object, &Var##T); \
    if (GPropObject) \
        GPropObject->NetDirty(GProperty); \
    AActor **Var = GPropAddr ? (AActor **)GPropAddr : &Var##T
#define P_FINISH Stack.Code++

#define PRE_ITERATOR \
    INT wEndOffset = Stack.ReadWord(); \
    BYTE B = 0, Buffer[MAX_CONST_SIZE]; \
    BYTE *StartCode = Stack.Code; \
    do {

#define POST_ITERATOR \
        while ((B = *Stack.Code) != EX_IteratorPop && B != EX_IteratorNext) \
            Stack.Step(Stack.Object, Buffer); \
        if (*Stack.Code++ == EX_IteratorNext) \
            Stack.Code = StartCode; \
    } while (B != EX_IteratorPop);

// AActor::RadiusActorsHelper (RVA 0x127d80; inferred name for the shared helper called by
// the RadiusActors / RadiusPawns / RadiusAlarms / RadiusGamePlayObjects script iterators)
void AActor::RadiusActorsHelper(TArray<AActor *> &ActorList, FFrame &Stack, RESULT_DECL)
{
    P_GET_OBJECT(UClass, BaseClass);
    P_GET_ACTOR_REF(Actor);
    P_GET_FLOAT(Radius);
    P_GET_VECTOR_OPTX(BaseLoc, Location);
    P_FINISH;

    INT iActor = 0;
    if (BaseClass)
    {
        PRE_ITERATOR;
            *Actor = NULL;
            while (iActor < ActorList.Num())
            {
                AActor *TestActor = ActorList(iActor++);
                if (TestActor && TestActor->IsA(BaseClass) &&
                    (TestActor->Location - BaseLoc).SizeSquared() <
                        Square(Radius + TestActor->CollisionRadius))
                {
                    *Actor = TestActor;
                    break;
                }
            }
            if (*Actor == NULL)
            {
                Stack.Code = &Stack.Node->Script(wEndOffset + 1);
                break;
            }
        POST_ITERATOR;
    }
    else
    {
        PRE_ITERATOR;
            *Actor = NULL;
            while (iActor < ActorList.Num())
            {
                AActor *TestActor = ActorList(iActor++);
                if (TestActor &&
                    (TestActor->Location - BaseLoc).SizeSquared() <
                        Square(Radius + TestActor->CollisionRadius))
                {
                    *Actor = TestActor;
                    break;
                }
            }
            if (*Actor == NULL)
            {
                Stack.Code = &Stack.Node->Script(wEndOffset + 1);
                break;
            }
        POST_ITERATOR;
    }
}

// Scaffolding for the link, not part of the unit.
void AActor::execRadiusActors(FFrame &Stack, RESULT_DECL)
{
    RadiusActorsHelper(((ULevelBase *)XLevel)->Actors, Stack, Result);
}
void AActor::execRadiusPawns(FFrame &Stack, RESULT_DECL)
{
    RadiusActorsHelper(((ULevelBase *)XLevel)->Pawns, Stack, Result);
}
void AActor::execRadiusAlarms(FFrame &Stack, RESULT_DECL)
{
    RadiusActorsHelper(((ULevelBase *)XLevel)->Alarms, Stack, Result);
}
void AActor::execRadiusGamePlayObjects(FFrame &Stack, RESULT_DECL)
{
    RadiusActorsHelper(((ULevelBase *)XLevel)->GamePlayObjects, Stack, Result);
}

void Escape(void *);
void Driver_127d80()
{
    void (AActor::*P1)(FFrame &, RESULT_DECL) = &AActor::execRadiusActors;
    void (AActor::*P2)(FFrame &, RESULT_DECL) = &AActor::execRadiusPawns;
    void (AActor::*P3)(FFrame &, RESULT_DECL) = &AActor::execRadiusAlarms;
    void (AActor::*P4)(FFrame &, RESULT_DECL) = &AActor::execRadiusGamePlayObjects;
    Escape(&P1);
    Escape(&P2);
    Escape(&P3);
    Escape(&P4);
}
