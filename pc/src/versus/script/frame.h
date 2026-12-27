// frame.h -- running script: frames, states and the table of native functions
#ifndef VERSUS_SCRIPT_FRAME_H
#define VERSUS_SCRIPT_FRAME_H

#include "../object/property_globals.h"
#include "../core/qword.h"
#include "../object/object.h"
#include "script_delegate.h"

class UStruct;
class UState;

#define RESULT_DECL void *const Result
#define DECLARE_NATIVE(Name) void Name(FFrame &Stack, RESULT_DECL);

// A function that script bytecode calls by number.
typedef void (UObject::*Native)(FFrame &Stack, RESULT_DECL);

extern Native GNatives[];     // indexed by bytecode token

// One running script function. The address of a frame is also a log device.
struct FFrame : public FOutputDevice {
    UStruct *Node;      // the function or the state
    UObject *Object;
    BYTE    *Code;      // the next bytecode token
    BYTE    *Locals;

    FFrame(UObject *InObject);
    FFrame(UObject *InObject, UStruct *InNode, INT CodeOffset, void *InLocals);

    virtual void Serialize(const TCHAR *Text, EName Event);

    // Runs one bytecode token.
    void Step(UObject *Context, RESULT_DECL)
    {
        INT B = *Code++;
        (Context->*GNatives[B])(*this, Result);
    }
    // The same for a parameter that the function may change.
    void StepRef(UObject *Context, RESULT_DECL)
    {
        INT B = *Code++;
        GPropAddr = 0;
        (Context->*GNatives[B])(*this, Result);
    }
    INT ReadInt()
    {
        INT Value = *(INT *)Code;
        Code += sizeof(INT);
        return Value;
    }
    INT ReadWord()
    {
        INT Value = *(_WORD *)Code;
        Code += sizeof(_WORD);
        return Value;
    }
    FName ReadName()
    {
        FName Value = *(FName *)Code;
        Code += sizeof(FName);
        return Value;
    }
    UObject *ReadObject()
    {
        UObject *Value = *(UObject **)Code;
        Code += sizeof(INT);
        return Value;
    }
};

// The script state of an object. Core packs its structures to four bytes: ProbeMask lies at +0x1c.
#pragma pack(push, 4)
struct FStateFrame : public FFrame {
    FFrame *CurrentFrame;
    UState *StateNode;
    QWORD   ProbeMask;      // the events that the state lets through, one bit each
    INT     LatentAction;   // the latent function that is running, by number, or 0

    FStateFrame(UObject *InObject);

    virtual void Serialize(const TCHAR *Text, EName Event);
};
#pragma pack(pop)

#endif // VERSUS_SCRIPT_FRAME_H
