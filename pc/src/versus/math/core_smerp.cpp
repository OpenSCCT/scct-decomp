// core_smerp.cpp -- UObject Smerp script native (Core)
#include "../build.h"
#include "../../unreal_types.h"
#include "../object/object.h"

#define RESULT_DECL void *const Result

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
#define P_FINISH Stack.Code++

// UObject::execSmerp
void UObject::execSmerp(FFrame &Stack, RESULT_DECL)
{
    P_GET_FLOAT(V);
    P_GET_FLOAT(A);
    P_GET_FLOAT(B);
    P_FINISH;
    *(FLOAT *)Result = A + (3.0f * V * V - 2.0f * V * V * V) * (B - A);
}

// Scaffolding for the link, not part of the unit.
// The native is reached through GNatives, so its address escapes.
void Escape(void *);
void Driver_45b20(Native *Out)
{
    *Out = &UObject::execSmerp;
    Escape(GNatives);
}
