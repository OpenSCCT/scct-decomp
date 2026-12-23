// core_vector_scale.cpp -- UObject vector *= float script native (Core)
#include "../build.h"
#include "../../unreal_types.h"
#include "../object/property_globals.h"
#include "../math/core_math.h"
#include "../object/object.h"

#define RESULT_DECL void *const Result

class UProperty;
struct FFrame;

typedef void (UObject::*Native)(FFrame &Stack, RESULT_DECL);
extern Native GNatives[];

struct FFrame {
    void *VfTable;
    void *Node;                 // +0x04
    UObject *Object;            // +0x08
    BYTE *Code;                 // +0x0c

    void Step(UObject *Context, RESULT_DECL)
    {
        INT B = *Code++;
        (Context->*GNatives[B])(*this, Result);
    }
};

#define P_GET_FLOAT(Var) FLOAT Var = 0.0f; Stack.Step(Stack.Object, &Var)
#define P_GET_VECTOR_REF(Var) \
    FVector Var##T; GPropAddr = 0; Stack.Step(Stack.Object, &Var##T); \
    if (GPropObject) GPropObject->NetDirty(GProperty); \
    FVector *Var = GPropAddr ? (FVector *)GPropAddr : &Var##T
#define P_FINISH Stack.Code++

// UObject::execMultiplyEqual_VectorFloat
void UObject::execMultiplyEqual_VectorFloat(FFrame &Stack, RESULT_DECL)
{
    P_GET_VECTOR_REF(A);
    P_GET_FLOAT(B);
    P_FINISH;
    *(FVector *)Result = (*A *= B);
}

// Scaffolding for the link, not part of the unit.
// The natives are reached through GNatives, so their addresses escape.
void Escape(void *);
void Driver_46910(Native *Out)
{
    *Out = &UObject::execMultiplyEqual_VectorFloat;
    Escape(&GPropObject);
    Escape(&GProperty);
    Escape(GNatives);
}
