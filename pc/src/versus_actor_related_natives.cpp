// versus_actor_related_natives.cpp -- script iterators over actors based on, touching or in a zone
#include "versus_actor_iterators.h"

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

// Scaffolding for the link, not part of the unit.
void Escape(void *);

void Driver_RelatedNatives(void (AActor::**Out)(FFrame &, RESULT_DECL),
                           void (AZoneInfo::**ZoneOut)(FFrame &, RESULT_DECL))
{
    Escape(GNatives);
    Escape(&AActor::PrivateStaticClass);
    Out[0] = &AActor::execBasedActors;
    Out[1] = &AActor::execTouchingActors;
    ZoneOut[0] = &AZoneInfo::execZoneActors;
}
