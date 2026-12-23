// actor_iterators.cpp -- the script iterators over actors
//
// Over the level's lists of actors, over those based on or touching one, over those a line or a
// sphere meets, and over those that can be seen from a point.
#include "actor_iterators.h"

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

// AActor::execAllActors
void AActor::execAllActors(FFrame &Stack, RESULT_DECL)
{
    IterateAllActors(XLevel->Actors, Stack, Result);
}

// AActor::execAllPawns
void AActor::execAllPawns(FFrame &Stack, RESULT_DECL)
{
    IterateAllActors(XLevel->Pawns, Stack, Result);
}

// AActor::execAllPlayerControllers
void AActor::execAllPlayerControllers(FFrame &Stack, RESULT_DECL)
{
    IterateAllActors(XLevel->PlayerControllers, Stack, Result);
}

// AActor::execAllObjectives
void AActor::execAllObjectives(FFrame &Stack, RESULT_DECL)
{
    IterateAllActors(XLevel->Objectives, Stack, Result);
}

// AActor::execAllInfos
void AActor::execAllInfos(FFrame &Stack, RESULT_DECL)
{
    IterateAllActors(XLevel->Infos, Stack, Result);
}

// AActor::execDynamicActors
void AActor::execDynamicActors(FFrame &Stack, RESULT_DECL)
{
    IterateDynamicActors(XLevel->Actors, XLevel->iFirstDynamicActor, Stack, Result);
}

// AActor::execDynamicPawns
void AActor::execDynamicPawns(FFrame &Stack, RESULT_DECL)
{
    IterateDynamicActors(XLevel->Pawns, 0, Stack, Result);
}

// AActor::execDynamicPlayerControllers
void AActor::execDynamicPlayerControllers(FFrame &Stack, RESULT_DECL)
{
    IterateDynamicActors(XLevel->PlayerControllers, 0, Stack, Result);
}

// AActor::execDynamicInfos
void AActor::execDynamicInfos(FFrame &Stack, RESULT_DECL)
{
    IterateDynamicActors(XLevel->Infos, 0, Stack, Result);
}

// AActor::execBasedActors
void AActor::execBasedActors(FFrame &Stack, RESULT_DECL)
{
    P_GET_OBJECT(UClass, BaseClass);
    P_GET_OBJECT_REF(AActor, OutActor);
    P_FINISH;

    BaseClass = BaseClass ? BaseClass : AActor::StaticClass();
    INT iActor = 0;

    PRE_ITERATOR;
        OutActor = NULL;
        while (iActor < XLevel->Actors.Num() && OutActor == NULL) {
            AActor *TestActor = XLevel->Actors(iActor++);
            if (TestActor && TestActor->IsA(BaseClass) && TestActor->Base == this)
                OutActor = TestActor;
        }
        if (OutActor == NULL) {
            Stack.Code = &Stack.Node->Script(wEndOffset + 1);
            break;
        }
    POST_ITERATOR;
}

// AActor::execTouchingActors
void AActor::execTouchingActors(FFrame &Stack, RESULT_DECL)
{
    P_GET_OBJECT(UClass, BaseClass);
    P_GET_OBJECT_REF(AActor, OutActor);
    P_FINISH;

    BaseClass = BaseClass ? BaseClass : AActor::StaticClass();
    INT iTouching = 0;

    PRE_ITERATOR;
        OutActor = NULL;
        for (; iTouching < Touching.Num() && OutActor == NULL; iTouching++) {
            AActor *TestActor = Touching(iTouching);
            if (TestActor && TestActor->IsA(BaseClass))
                OutActor = TestActor;
        }
        if (OutActor == NULL) {
            Stack.Code = &Stack.Node->Script(wEndOffset + 1);
            break;
        }
    POST_ITERATOR;
}

// AZoneInfo::execZoneActors
void AZoneInfo::execZoneActors(FFrame &Stack, RESULT_DECL)
{
    P_GET_OBJECT(UClass, BaseClass);
    P_GET_OBJECT_REF(AActor, OutActor);
    P_FINISH;

    BaseClass = BaseClass ? BaseClass : AActor::StaticClass();
    INT iActor = 0;

    PRE_ITERATOR;
        OutActor = NULL;
        while (iActor < XLevel->Actors.Num() && OutActor == NULL) {
            AActor *TestActor = XLevel->Actors(iActor++);
            if (TestActor && TestActor->IsA(BaseClass) && TestActor->IsInZone(this))
                OutActor = TestActor;
        }
        if (OutActor == NULL) {
            Stack.Code = &Stack.Node->Script(wEndOffset + 1);
            break;
        }
    POST_ITERATOR;
}

// AActor::execTraceActors
void AActor::execTraceActors(FFrame &Stack, RESULT_DECL)
{
    P_GET_OBJECT(UClass, BaseClass);
    P_GET_OBJECT_REF(AActor, OutActor);
    P_GET_VECTOR_REF(HitLocation);
    P_GET_VECTOR_REF(HitNormal);
    P_GET_VECTOR(End);
    P_GET_VECTOR_OPTX(Start, Location);
    P_GET_VECTOR_OPTX(TraceExtent, GMath_Zero);
    P_FINISH;

    FMemMark Mark(GMem);
    BaseClass = BaseClass ? BaseClass : AActor::StaticClass();
    FCheckResult *Link = GetLevel()->MultiLineCheck(GMem, End, Start, TraceExtent, TRACE_Actors,
                                                     this, Level);

    PRE_ITERATOR;
        if (Link) {
            if (Link->Actor && Link->Actor->IsA(BaseClass)) {
                OutActor = Link->Actor;
                HitLocation = Link->Location;
                HitNormal = Link->Normal;
            }
            Link = Link->Next;
        } else {
            Stack.Code = &Stack.Node->Script(wEndOffset + 1);
            OutActor = NULL;
            break;
        }
    POST_ITERATOR;

    Mark.Pop();
}

// AActor::execVisibleCollidingActors
void AActor::execVisibleCollidingActors(FFrame &Stack, RESULT_DECL)
{
    P_GET_OBJECT(UClass, BaseClass);
    P_GET_OBJECT_REF(AActor, OutActor);
    P_GET_FLOAT(Radius);
    P_GET_VECTOR_OPTX(TraceLocation, Location);
    P_GET_UBOOL_OPTX(bIgnoreHidden, 0);
    P_FINISH;

    BaseClass = BaseClass ? BaseClass : AActor::StaticClass();
    FMemMark Mark(GMem);
    FCheckResult *Link = GetLevel()->Hash->ActorRadiusCheck(GMem, TraceLocation, Radius, 0);

    PRE_ITERATOR;
        OutActor = NULL;
        FCheckResult Hit(1.f);
        while (Link) {
            if (Link->Actor && Link->Actor->IsA(BaseClass) &&
                (!bIgnoreHidden || !Link->Actor->bHidden)) {
                GetLevel()->SingleLineCheck(Hit, this, Link->Actor->Location, TraceLocation,
                                            TRACE_World, GMath_Zero);
                if (Hit.Actor && Hit.Actor != Link->Actor) {
                    Link = Link->Next;
                    continue;
                }
                OutActor = Link->Actor;
                Link = Link->Next;
                break;
            }
            Link = Link->Next;
        }
        if (OutActor == NULL) {
            Stack.Code = &Stack.Node->Script(wEndOffset + 1);
            break;
        }
    POST_ITERATOR;

    Mark.Pop();
}

// AActor::execCollidingActors
void AActor::execCollidingActors(FFrame &Stack, RESULT_DECL)
{
    P_GET_OBJECT(UClass, BaseClass);
    P_GET_OBJECT_REF(AActor, OutActor);
    P_GET_FLOAT(Radius);
    P_GET_VECTOR_OPTX(TraceLocation, Location);
    P_FINISH;

    BaseClass = BaseClass ? BaseClass : AActor::StaticClass();
    FMemMark Mark(GMem);
    FCheckResult *Link = GetLevel()->Hash->ActorRadiusCheck(GMem, TraceLocation, Radius, 0);

    PRE_ITERATOR;
        OutActor = NULL;
        while (Link) {
            if (Link->Actor && Link->Actor->IsA(BaseClass))
                break;
            Link = Link->Next;
        }
        if (Link) {
            OutActor = Link->Actor;
            Link = Link->Next;
        }
        if (OutActor == NULL) {
            Stack.Code = &Stack.Node->Script(wEndOffset + 1);
            break;
        }
    POST_ITERATOR;

    Mark.Pop();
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

void Driver_ListNatives(void (AActor::**Out)(FFrame &, RESULT_DECL))
{
    Escape(GNatives);
    Escape(&AActor::PrivateStaticClass);
    Out[0] = &AActor::execAllActors;
    Out[1] = &AActor::execAllPawns;
    Out[2] = &AActor::execAllPlayerControllers;
    Out[3] = &AActor::execAllObjectives;
    Out[4] = &AActor::execAllInfos;
    Out[5] = &AActor::execDynamicActors;
    Out[6] = &AActor::execDynamicPawns;
    Out[7] = &AActor::execDynamicPlayerControllers;
    Out[8] = &AActor::execDynamicInfos;
}

void Driver_RelatedNatives(void (AActor::**Out)(FFrame &, RESULT_DECL),
                           void (AZoneInfo::**ZoneOut)(FFrame &, RESULT_DECL))
{
    Escape(GNatives);
    Escape(&AActor::PrivateStaticClass);
    Out[0] = &AActor::execBasedActors;
    Out[1] = &AActor::execTouchingActors;
    ZoneOut[0] = &AZoneInfo::execZoneActors;
}

void Driver_CollisionNatives(void (AActor::**Out)(FFrame &, RESULT_DECL))
{
    Escape(GNatives);
    Escape((void *)&GMath_Zero);
    Escape(&GMem);
    Escape(&AActor::PrivateStaticClass);
    Out[0] = &AActor::execTraceActors;
    Out[1] = &AActor::execVisibleCollidingActors;
    Out[2] = &AActor::execCollidingActors;
}
