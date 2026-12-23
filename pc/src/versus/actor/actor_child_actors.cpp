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

typedef unsigned short WORD;

#define NULL 0
#define RESULT_DECL void *const Result
#define MAX_SIMPLE_RETURN_VALUE_SIZE 32

template <class T> class TArray {
public:
    T *Data;
    INT ArrayNum;
    INT ArrayMax;

    INT Num() const { return ArrayNum; }
    T &operator()(INT i) { return Data[i]; }
};

class __single_inheritance UObject;
class UClass;
class UStruct;
class UProperty;
class ULevel;
class AActor;
struct FFrame;

typedef void (UObject::*Native)(FFrame &Stack, RESULT_DECL);

extern Native GNatives[];       // 0x10c819d8

struct FFrame {
    void *VfTable;
    UStruct *Node;              // +0x04
    UObject *Object;            // +0x08
    BYTE *Code;                 // +0x0c

    __forceinline void Step(UObject *Context, RESULT_DECL)
    {
        INT B = *Code++;
        (Context->*GNatives[B])(*this, Result);
    }

    __forceinline INT ReadWord()
    {
        INT Result = *(WORD *)Code;
        Code += sizeof(WORD);
        return Result;
    }
};

class UStruct : public UObject {
public:
    BYTE unk_28[0x3c - 0x28];
    TArray<BYTE> Script;                            // +0x3c
};

class UClass : public UStruct {
public:
    BYTE unk_48[0x10c - 0x48];
    DWORD ParentDivisor;                            // +0x10c
    DWORD ClassProduct;                             // +0x110
};

inline UBOOL UObject::IsA(UClass *SomeBase) const
{
    if (!SomeBase || Class == SomeBase)
        return 1;
    return Class->ClassProduct % SomeBase->ParentDivisor == 0;
}

class ULevel : public UObject {
public:
    BYTE unk_28[0x2c - 0x28];
    TArray<AActor *> Actors;                        // +0x2c
};

class AActor : public UObject {
public:
    static UClass PrivateStaticClass;               // 0x10cc52a8
    static UClass *StaticClass() { return &PrivateStaticClass; }

    BYTE unk_28[0x104 - 0x28];
    AActor *Owner;                                  // +0x104
    BYTE unk_108[0x1a4 - 0x108];
    ULevel *XLevel;                                 // +0x1a4

    UBOOL IsOwnedBy(const AActor *SomeOwner) const
    {
        for (const AActor *Actor = this; Actor; Actor = Actor->Owner) {
            if (Actor == SomeOwner)
                return 1;
        }
        return 0;
    }

    void execChildActors(FFrame &Stack, RESULT_DECL);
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
