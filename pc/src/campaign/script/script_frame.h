// script_frame.h -- the frame of a running script function and the macros that script natives read it with
#ifndef CAMPAIGN_SCRIPT_SCRIPT_FRAME_H
#define CAMPAIGN_SCRIPT_SCRIPT_FRAME_H

#define UNREAL_SCRIPT_H                 // this header takes the place of unreal_script.h

#include "../core/containers.h"
#include "../core/output_device.h"
#include "../object/function.h"

extern Native GNatives[];               // 0x113127b8, by bytecode token

// Bytecode tokens that the program itself looks for.
enum {
    EX_EndFunctionParms = 0x16,
    EX_DebugInfo        = 0x42      // the record of a source line, for the debugger
};

// The state of one running script function (table at 0x1113255c): 0x18 bytes.
struct FFrame : public FOutputDevice {
    UStruct *Node;              // the function or state that runs
    UObject *Object;            // the object it runs on
    BYTE    *Code;              // the next bytecode
    BYTE    *Locals;            // parameters and local variables
    INT      unk_14;            // no constructor sets it; 0x3f4a90 and 0x3f4890 leave room for it

    FFrame(UObject *InObject)
        : Node(InObject ? (UStruct *)InObject->GetClass() : 0), Object(InObject), Code(0), Locals(0) {}
    FFrame(UObject *InObject, UStruct *InNode, INT CodeOffset, void *InLocals)
        : Node(InNode), Object(InObject), Code((BYTE *)InNode->Script.Data + CodeOffset), Locals((BYTE *)InLocals) {}

    void Serialize(const TCHAR *V, EName Event);

    // Executes one bytecode expression and stores its value in Result.
    void Step(UObject *Context, RESULT_DECL)
    {
        INT B = *Code++;
        (Context->*GNatives[B])(*this, Result);
    }
    INT ReadInt()
    {
        INT Result = *(INT *)Code;
        Code += sizeof(INT);
        return Result;
    }
    FLOAT ReadFloat()
    {
        FLOAT Result = *(FLOAT *)Code;
        Code += sizeof(FLOAT);
        return Result;
    }
    INT ReadWord()
    {
        INT Result = *(_WORD *)Code;
        Code += sizeof(_WORD);
        return Result;
    }
    // The EX_Skip token and the byte count of its optional operand.
    _WORD ReadSkipCount()
    {
        Code++;
        _WORD Count = *(_WORD *)Code;
        Code += sizeof(Count);
        return Count;
    }
    UObject *ReadObject()
    {
        UObject *Result = *(UObject **)Code;
        Code += sizeof(INT);
        return Result;
    }
    FName ReadName()
    {
        FName Result = *(FName *)Code;
        Code += sizeof(FName);
        return Result;
    }
};

#pragma pack(push, 4)

// The frame of an object that runs state code (table at 0x11132560): 0x2c bytes.
struct FStateFrame : public FFrame {
    INT      unk_18;            // 0 at first
    UState  *StateNode;         // the state the object is in
    unsigned __int64 ProbeMask; // the probe functions that the state answers, one bit each
    INT      LatentAction;      // native index of the latent function in progress, or 0

    FStateFrame(UObject *InObject);     // 0x3d7260
};

#pragma pack(pop)

// UObject::IsProbing: whether the state of the object lets a probe function run. Other names always may.
inline UBOOL UObject::IsProbing(FName ProbeName) const
{
    return ProbeName.GetIndex() < NAME_ProbeFirst || ProbeName.GetIndex() >= NAME_ProbeEnd || !StateFrame
        || (StateFrame->ProbeMask & ((unsigned __int64)1 << (ProbeName.GetIndex() - NAME_ProbeFirst)));
}

// The property that the last variable expression named: its value, its object and the property itself.
extern BYTE      *GPropAddr;    // 0x11230540
extern UObject   *GPropObject;  // 0x11230544
extern UProperty *GProperty;

// Parameter readers of a script native. P_FINISH steps over the end-of-parameters token; the
// Campaign interpreter also executes a debugger line record that follows it.
#define P_GET_UBOOL(Var) DWORD Var = 0; Stack.Step(Stack.Object, &Var)
#define P_GET_UBOOL_OPTX(Var, Def) DWORD Var = Def; Stack.Step(Stack.Object, &Var)
#define P_GET_BYTE(Var) BYTE Var = 0; Stack.Step(Stack.Object, &Var)
#define P_GET_INT(Var) INT Var = 0; Stack.Step(Stack.Object, &Var)
#define P_GET_FLOAT(Var) FLOAT Var = 0.0f; Stack.Step(Stack.Object, &Var)
#define P_GET_FLOAT_OPTX(Var, Def) FLOAT Var = Def; Stack.Step(Stack.Object, &Var)
#define P_GET_OBJECT(Cls, Var) Cls *Var = 0; Stack.Step(Stack.Object, &Var)
#define P_GET_NAME(Var) FName Var; Var.Index = 0; Stack.Step(Stack.Object, &Var)
#define P_GET_NAME_OPTX(Var, Def) FName Var = Def; Stack.Step(Stack.Object, &Var)
#define P_GET_STR(Var) FString Var; Stack.Step(Stack.Object, &Var)
#define P_GET_VECTOR(Var) FVector Var; Stack.Step(Stack.Object, &Var)
#define P_GET_VECTOR_OPTX(Var, Def) FVector Var = Def; Stack.Step(Stack.Object, &Var)
#define P_GET_ROTATOR(Var) FRotator Var; Stack.Step(Stack.Object, &Var)
#define P_GET_ROTATOR_OPTX(Var, Def) FRotator Var = Def; Stack.Step(Stack.Object, &Var)
#define P_GET_BYTE_OPTX(Var, Def) BYTE Var = Def; Stack.Step(Stack.Object, &Var)
#define P_GET_INT_OPTX(Var, Def) INT Var = Def; Stack.Step(Stack.Object, &Var)
#define P_GET_STRUCT(Type, Var) Type Var; Stack.Step(Stack.Object, &Var)
// An out parameter: Var points at the script variable, or at a local when the expression
// was not a variable.
#define P_GET_FLOAT_REF(Var) \
    FLOAT Var##T = 0.0f; GPropAddr = 0; Stack.Step(Stack.Object, &Var##T); \
    FLOAT *Var = GPropAddr ? (FLOAT *)GPropAddr : &Var##T
#define P_GET_INT_REF(Var) \
    INT Var##T = 0; GPropAddr = 0; Stack.Step(Stack.Object, &Var##T); \
    INT *Var = GPropAddr ? (INT *)GPropAddr : &Var##T
#define P_GET_NAME_REF(Var) \
    FName Var##T; Var##T.Index = 0; GPropAddr = 0; Stack.Step(Stack.Object, &Var##T); \
    FName *Var = GPropAddr ? (FName *)GPropAddr : &Var##T
#define P_GET_OBJECT_REF(Cls, Var) \
    Cls *Var##T = 0; GPropAddr = 0; Stack.Step(Stack.Object, &Var##T); \
    Cls **Var = GPropAddr ? (Cls **)GPropAddr : &Var##T
#define P_GET_VECTOR_REF(Var) \
    FVector Var##T; GPropAddr = 0; Stack.Step(Stack.Object, &Var##T); \
    FVector *Var = GPropAddr ? (FVector *)GPropAddr : &Var##T
#define P_GET_ROTATOR_REF(Var) \
    FRotator Var##T; GPropAddr = 0; Stack.Step(Stack.Object, &Var##T); \
    FRotator *Var = GPropAddr ? (FRotator *)GPropAddr : &Var##T
#define P_FINISH Stack.Code++; if (*Stack.Code == EX_DebugInfo) Stack.Step(Stack.Object, 0)

#endif // CAMPAIGN_SCRIPT_SCRIPT_FRAME_H
