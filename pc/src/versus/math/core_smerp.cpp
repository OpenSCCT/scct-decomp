// core_smerp.cpp -- UObject Smerp script native (Core)
#include "../build.h"
#include "../../unreal_types.h"
#include "../object/object.h"
#include "../script/frame.h"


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

// Scaffolding for the link, not part of the units.
// The native is reached through GNatives, so its address escapes.
void Escape(void *);
void Driver_45b20(Native *Out)
{
    *Out = &UObject::execSmerp;
    Escape(GNatives);
}
