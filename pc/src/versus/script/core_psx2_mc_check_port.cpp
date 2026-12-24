// core_psx2_mc_check_port.cpp -- UObject PSX2McCheckPort script native (Core)
// A PlayStation 2 memory-card native: on PC it reads its two out parameters and returns 0.
#include "../build.h"
#include "../../unreal_types.h"
#include "../object/property_globals.h"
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

#define P_GET_INT_REF(Var) \
    INT Var##T = 0; GPropAddr = 0; Stack.Step(Stack.Object, &Var##T); \
    if (GPropObject) GPropObject->NetDirty(GProperty); \
    INT *Var = GPropAddr ? (INT *)GPropAddr : &Var##T
#define P_FINISH Stack.Code++

// UObject::execPSX2McCheckPort
void UObject::execPSX2McCheckPort(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT_REF(Port0);
    P_GET_INT_REF(Port1);
    P_FINISH;
    *(UBOOL *)Result = 0;
}

// Scaffolding for the link, not part of the unit.
// The native is reached through GNatives, so its address escapes; GPropObject and
// GProperty have their addresses taken elsewhere in the program.
void Escape(void *);
void Driver_4ebf0(Native *Out)
{
    *Out = &UObject::execPSX2McCheckPort;
    Escape(&GPropObject);
    Escape(&GProperty);
    Escape(GNatives);
}
