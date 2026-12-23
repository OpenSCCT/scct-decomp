// versus_actor_visible_natives.cpp -- AActor's script iterators over the actors in sight
#include "versus_actor_iterators.h"

// AActor::IterateVisibleActors (name invented): the actors of ActorArray that are not hidden, are
// within a radius of a point (any distance when it is 0) and have no wall in front of them.
void AActor::IterateVisibleActors(TArray<AActor *> &ActorArray, FFrame &Stack, RESULT_DECL)
{
    P_GET_OBJECT(UClass, BaseClass);
    P_GET_OBJECT_REF(AActor, OutActor);
    P_GET_FLOAT(Radius);
    P_GET_VECTOR_OPTX(TraceLocation, Location);
    P_FINISH;

    BaseClass = BaseClass ? BaseClass : AActor::StaticClass();
    INT iActor = 0;
    FCheckResult Hit(1.f);

    PRE_ITERATOR;
        OutActor = NULL;
        while (iActor < ActorArray.Num()) {
            AActor *TestActor = ActorArray(iActor++);
            if (TestActor && !TestActor->bHidden && TestActor->IsA(BaseClass) &&
                (Radius == 0.f || (TestActor->Location - TraceLocation).SizeSquared() <
                                      Square(Radius))) {
                GetLevel()->SingleLineCheck(Hit, this, TestActor->Location, TraceLocation,
                                            TRACE_VisibleWorld, GMath_Zero);
                if (!Hit.Actor || Hit.Actor == TestActor) {
                    OutActor = TestActor;
                    break;
                }
            }
        }
        if (OutActor == NULL) {
            Stack.Code = &Stack.Node->Script(wEndOffset + 1);
            break;
        }
    POST_ITERATOR;
}

// AActor::execVisibleActors
void AActor::execVisibleActors(FFrame &Stack, RESULT_DECL)
{
    IterateVisibleActors(XLevel->Actors, Stack, Result);
}

// AActor::execVisiblePawns
void AActor::execVisiblePawns(FFrame &Stack, RESULT_DECL)
{
    IterateVisibleActors(XLevel->Pawns, Stack, Result);
}

// AActor::execVisibleProjectiles
void AActor::execVisibleProjectiles(FFrame &Stack, RESULT_DECL)
{
    IterateVisibleActors(XLevel->Projectiles, Stack, Result);
}

// AActor::execVisibleMovers
void AActor::execVisibleMovers(FFrame &Stack, RESULT_DECL)
{
    IterateVisibleActors(XLevel->Movers, Stack, Result);
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);

void Driver_VisibleNatives(void (AActor::**Out)(FFrame &, RESULT_DECL))
{
    Escape(GNatives);
    Escape((void *)&GMath_Zero);
    Escape(&AActor::PrivateStaticClass);
    Out[0] = &AActor::execVisibleActors;
    Out[1] = &AActor::execVisiblePawns;
    Out[2] = &AActor::execVisibleProjectiles;
    Out[3] = &AActor::execVisibleMovers;
}
