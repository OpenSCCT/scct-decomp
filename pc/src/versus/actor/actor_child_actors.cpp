// actor_child_actors.cpp -- AActor::execChildActors, the script iterator over owned actors
//
// The declarations follow actor/actor_iterators_iterate_all_actors.cpp (the AllActors iterator
// helpers), which this native sits beside in the image. Class, package and function names come from
// the Engine native registration table (Engine.Actor.ChildActors).

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/name.h"
#include "../object/property_globals.h"
#include "../script/core_expr_token.h"
#include "../object/object.h"
#include "../core/containers.h"
#include "actor.h"
#include "actor_owned.h"
#include "../script/frame.h"
#include "../object/uclass.h"

typedef unsigned short WORD;

#define NULL 0
#define MAX_SIMPLE_RETURN_VALUE_SIZE 32

class __single_inheritance UObject;
class UProperty;
class ULevel;

inline UBOOL UObject::IsA(UClass *SomeBase) const
{
    if (!SomeBase || Class == SomeBase)
        return 1;
    return Class->PrimeProduct % SomeBase->Prime == 0;
}

class ULevel : public UObject {
public:
    BYTE unk_28[0x2c - 0x28];
    TArray<AActor *> Actors;                        // +0x2c
};

#define P_GET_OBJECT(cls, var) \
    cls *var = NULL; \
    Stack.Step(Stack.Object, &var);

#define P_GET_OBJECT_REF(cls, var) \
    cls *var##T = NULL; \
    GPropAddr = 0; \
    Stack.Step(Stack.Object, &var##T); \
    if (GPropObject) GPropObject->NetDirty(GProperty); \
    cls *&var = GPropAddr ? *(cls **)GPropAddr : var##T;

#define P_FINISH \
    Stack.Code++;

#define PRE_ITERATOR \
    INT wEndOffset = Stack.ReadWord(); \
    BYTE B = 0, Buffer[MAX_SIMPLE_RETURN_VALUE_SIZE]; \
    BYTE *StartCode = Stack.Code; \
    do {

#define POST_ITERATOR \
        while ((B = *Stack.Code) != EX_IteratorPop && B != EX_IteratorNext) \
            Stack.Step(Stack.Object, Buffer); \
        if (*Stack.Code++ == EX_IteratorNext) \
            Stack.Code = StartCode; \
    } while (B != EX_IteratorPop);

// AActor::execChildActors
void AActor::execChildActors(FFrame &Stack, RESULT_DECL)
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
            if (TestActor && TestActor->IsA(BaseClass) && TestActor->IsOwnedBy(this))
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

void Driver_128470(void *Out)
{
    Escape(GNatives);
    Escape(&AActor::PrivateStaticClass);
    *(void (AActor::**)(FFrame &, RESULT_DECL))Out = &AActor::execChildActors;
}
