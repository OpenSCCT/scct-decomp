// actor_iterators.cpp -- the script iterators of AActor: the functions behind a foreach loop over actors
#include "../core/mem_stack.h"
#include "../level/level.h"
#include "../object/class.h"
#include "../script/script_frame.h"

// Bytecode tokens that end the body of a foreach loop.
enum {
    EX_IteratorPop  = 0x30,         // leaves the loop
    EX_IteratorNext = 0x31          // goes round again
};

// The body between these two runs once for each step of a script foreach loop. The names are invented.
#define ITERATOR_BEGIN \
    INT EndOffset = Stack.ReadWord(); \
    BYTE Token = 0, Buffer[32]; \
    BYTE *StartCode = Stack.Code; \
    do {
#define ITERATOR_LEAVE \
    Stack.Code = &Stack.Node->Script(EndOffset + 1); \
    break
#define ITERATOR_END \
        while ((Token = *Stack.Code) != EX_IteratorPop && Token != EX_IteratorNext) \
            Stack.Step(Stack.Object, Buffer); \
        if (*Stack.Code++ == EX_IteratorNext) \
            Stack.Code = StartCode; \
    } while (Token != EX_IteratorPop)

// AActor::execAllActors: every actor of a class, with a tag if one is given. The name comes from the native table.
void AActor::execAllActors(FFrame &Stack, RESULT_DECL)
{
    P_GET_OBJECT(UClass, BaseClass);
    P_GET_OBJECT_REF(AActor, OutActor);
    P_GET_NAME(TagName);
    P_FINISH;

    BaseClass = BaseClass ? BaseClass : AActor::StaticClass();
    INT iActor = 0;

    ITERATOR_BEGIN;
        *OutActor = 0;
        while (iActor < GetLevel()->Actors.Num() && !*OutActor) {
            AActor *TestActor = GetLevel()->Actors(iActor++);
            if (TestActor && TestActor->IsA(BaseClass) && (TagName == NAME_None || TestActor->Tag == TagName))
                *OutActor = TestActor;
        }
        if (!*OutActor) {
            ITERATOR_LEAVE;
        }
    ITERATOR_END;
}

// AActor::execDynamicActors: every actor that can move or be destroyed, with a tag if one is given. The name comes from the native table.
void AActor::execDynamicActors(FFrame &Stack, RESULT_DECL)
{
    P_GET_OBJECT(UClass, BaseClass);
    P_GET_OBJECT_REF(AActor, OutActor);
    P_GET_NAME(TagName);
    P_FINISH;

    BaseClass = BaseClass ? BaseClass : AActor::StaticClass();
    INT iActor = GetLevel()->iFirstDynamicActor;

    ITERATOR_BEGIN;
        *OutActor = 0;
        while (iActor < GetLevel()->Actors.Num() && !*OutActor) {
            AActor *TestActor = GetLevel()->Actors(iActor++);
            if (TestActor && TestActor->IsA(BaseClass) && (TagName == NAME_None || TestActor->Tag == TagName))
                *OutActor = TestActor;
        }
        if (!*OutActor) {
            ITERATOR_LEAVE;
        }
    ITERATOR_END;
}

// AActor::execChildActors: every actor that this one owns. The name comes from the native table.
void AActor::execChildActors(FFrame &Stack, RESULT_DECL)
{
    P_GET_OBJECT(UClass, BaseClass);
    P_GET_OBJECT_REF(AActor, OutActor);
    P_FINISH;

    BaseClass = BaseClass ? BaseClass : AActor::StaticClass();
    INT iActor = 0;

    ITERATOR_BEGIN;
        *OutActor = 0;
        while (iActor < GetLevel()->Actors.Num() && !*OutActor) {
            AActor *TestActor = GetLevel()->Actors(iActor++);
            if (TestActor && TestActor->IsA(BaseClass) && TestActor->IsOwnedBy(this))
                *OutActor = TestActor;
        }
        if (!*OutActor) {
            ITERATOR_LEAVE;
        }
    ITERATOR_END;
}

// AActor::execBasedActors: every actor that stands on this one. The name comes from the native table.
void AActor::execBasedActors(FFrame &Stack, RESULT_DECL)
{
    P_GET_OBJECT(UClass, BaseClass);
    P_GET_OBJECT_REF(AActor, OutActor);
    P_FINISH;

    BaseClass = BaseClass ? BaseClass : AActor::StaticClass();
    INT iActor = 0;

    ITERATOR_BEGIN;
        *OutActor = 0;
        while (iActor < GetLevel()->Actors.Num() && !*OutActor) {
            AActor *TestActor = GetLevel()->Actors(iActor++);
            if (TestActor && TestActor->IsA(BaseClass) && TestActor->Base == this)
                *OutActor = TestActor;
        }
        if (!*OutActor) {
            ITERATOR_LEAVE;
        }
    ITERATOR_END;
}

// AActor::execTouchingActors: every actor that touches this one. The name comes from the native table.
void AActor::execTouchingActors(FFrame &Stack, RESULT_DECL)
{
    P_GET_OBJECT(UClass, BaseClass);
    P_GET_OBJECT_REF(AActor, OutActor);
    P_FINISH;

    BaseClass = BaseClass ? BaseClass : AActor::StaticClass();
    INT iTouching = 0;

    ITERATOR_BEGIN;
        *OutActor = 0;
        for (; iTouching < Touching.Num() && !*OutActor; iTouching++) {
            AActor *TestActor = Touching(iTouching);
            if (TestActor && TestActor->IsA(BaseClass))
                *OutActor = TestActor;
        }
        if (!*OutActor) {
            ITERATOR_LEAVE;
        }
    ITERATOR_END;
}

// AActor::execRadiusActors: every actor whose cylinder comes within a radius of a place. The name comes from the native table.
void AActor::execRadiusActors(FFrame &Stack, RESULT_DECL)
{
    P_GET_OBJECT(UClass, BaseClass);
    P_GET_OBJECT_REF(AActor, OutActor);
    P_GET_FLOAT(Radius);
    P_GET_VECTOR_OPTX(Loc, Location);
    P_FINISH;

    BaseClass = BaseClass ? BaseClass : AActor::StaticClass();
    INT iActor = 0;

    ITERATOR_BEGIN;
        *OutActor = 0;
        while (iActor < GetLevel()->Actors.Num() && !*OutActor) {
            AActor *TestActor = GetLevel()->Actors(iActor++);
            if (TestActor && TestActor->IsA(BaseClass) &&
                (TestActor->Location - Loc).SizeSquared() < Square(Radius + TestActor->CollisionRadius))
                *OutActor = TestActor;
        }
        if (!*OutActor) {
            ITERATOR_LEAVE;
        }
    ITERATOR_END;
}

// AActor::execVisibleActors: every actor that is not hidden, within a radius of a place, with nothing between.
// The name comes from the native table.
void AActor::execVisibleActors(FFrame &Stack, RESULT_DECL)
{
    P_GET_OBJECT(UClass, BaseClass);
    P_GET_OBJECT_REF(AActor, OutActor);
    P_GET_FLOAT_OPTX(Radius, 0.0f);
    P_GET_VECTOR_OPTX(Loc, Location);
    P_FINISH;

    BaseClass = BaseClass ? BaseClass : AActor::StaticClass();
    INT iActor = 0;
    FCheckResult Hit(1.0f);

    ITERATOR_BEGIN;
        *OutActor = 0;
        while (iActor < GetLevel()->Actors.Num() && !*OutActor) {
            AActor *TestActor = GetLevel()->Actors(iActor++);
            if (TestActor && !TestActor->bHidden && TestActor->IsA(BaseClass) &&
                (Radius == 0.0f || (TestActor->Location - Loc).SizeSquared() < Square(Radius))) {
                GetLevel()->SingleLineCheck(Hit, this, TestActor->Location, Loc, 0x26, GDefaultVector);
                if (!Hit.Actor || Hit.Actor == TestActor)
                    *OutActor = TestActor;
            }
        }
        if (!*OutActor) {
            ITERATOR_LEAVE;
        }
    ITERATOR_END;
}

// AActor::execVisibleCollidingActors: every colliding actor within a radius of a place, with nothing between.
// The name comes from the native table.
void AActor::execVisibleCollidingActors(FFrame &Stack, RESULT_DECL)
{
    P_GET_OBJECT(UClass, BaseClass);
    P_GET_OBJECT_REF(AActor, OutActor);
    P_GET_FLOAT(Radius);
    P_GET_VECTOR_OPTX(Loc, Location);
    P_GET_UBOOL(bIgnoreHidden);
    P_GET_UBOOL(bUseProjTrace);
    P_FINISH;

    BaseClass = BaseClass ? BaseClass : AActor::StaticClass();
    FMemMark Mark(GMem);
    FCheckResult *Link = GetLevel()->Hash->ActorRadiusCheck(GMem, Loc, Radius, 0);

    ITERATOR_BEGIN;
        *OutActor = 0;
        FCheckResult Hit(1.0f);
        while (Link) {
            if (Link->Actor && Link->Actor->IsA(BaseClass) && (!bIgnoreHidden || !Link->Actor->bHidden)) {
                GetLevel()->SingleLineCheck(Hit, this, Link->Actor->Location, Loc,
                                              (bUseProjTrace ? 0x20000 : 6) | 8, GDefaultVector);
                if (Hit.Actor && Hit.Actor != Link->Actor) {
                    Link = Link->Next;
                    continue;
                }
                *OutActor = Link->Actor;
                Link = Link->Next;
                break;
            }
            Link = Link->Next;
        }
        if (!*OutActor) {
            ITERATOR_LEAVE;
        }
    ITERATOR_END;
    Mark.Pop();
}

// AZoneInfo::execZoneActors: every actor in this zone, or in the level itself. The name comes from the native table.
void AZoneInfo::execZoneActors(FFrame &Stack, RESULT_DECL)
{
    P_GET_OBJECT(UClass, BaseClass);
    P_GET_OBJECT_REF(AActor, OutActor);
    P_FINISH;

    BaseClass = BaseClass ? BaseClass : AActor::StaticClass();
    INT iActor = 0;

    ITERATOR_BEGIN;
        *OutActor = 0;
        while (iActor < GetLevel()->Actors.Num() && !*OutActor) {
            AActor *TestActor = GetLevel()->Actors(iActor++);
            if (TestActor && TestActor->IsA(BaseClass) && TestActor->IsInZone(this))
                *OutActor = TestActor;
        }
        if (!*OutActor) {
            ITERATOR_LEAVE;
        }
    ITERATOR_END;
}

// AActor::execCollidingActors: every colliding actor within a radius of a place. The name comes from the native table.
void AActor::execCollidingActors(FFrame &Stack, RESULT_DECL)
{
    P_GET_OBJECT(UClass, BaseClass);
    P_GET_OBJECT_REF(AActor, OutActor);
    P_GET_FLOAT(Radius);
    P_GET_VECTOR_OPTX(Loc, Location);
    P_FINISH;

    BaseClass = BaseClass ? BaseClass : AActor::StaticClass();
    FMemMark Mark(GMem);
    FCheckResult *Link = GetLevel()->Hash->ActorRadiusCheck(GMem, Loc, Radius, 0);

    ITERATOR_BEGIN;
        *OutActor = 0;
        while (Link) {
            if (Link->Actor && Link->Actor->IsA(BaseClass)) {
                *OutActor = Link->Actor;
                Link = Link->Next;
                break;
            }
            Link = Link->Next;
        }
        if (!*OutActor) {
            ITERATOR_LEAVE;
        }
    ITERATOR_END;
    Mark.Pop();
}
