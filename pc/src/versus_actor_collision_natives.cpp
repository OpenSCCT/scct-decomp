// versus_actor_collision_natives.cpp -- AActor's script iterators over trace and radius results
#include "versus_actor_iterators.h"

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
