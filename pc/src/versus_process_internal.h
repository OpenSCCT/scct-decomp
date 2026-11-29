// versus_process_internal.h -- the object, function and frame members the script runners read
#ifndef VERSUS_PROCESS_INTERNAL_H
#define VERSUS_PROCESS_INTERNAL_H

#include "unreal_types.h"
#include "versus_name.h"

#define RESULT_DECL void *const Result

struct FFrame;
class UFunction;

typedef unsigned __int64 QWORD;

// The names whose events an object can probe, as a range of name indices.
enum { NAME_PROBEMIN = 300, NAME_PROBEMAX = 364 };

// The state frame of an object: only its probe mask is read here.
struct FStateFrame {
    BYTE  unk_0[0x1c];
    QWORD ProbeMask;
};

// UFunction::FunctionFlags bits.
enum {
    FUNC_Singular = 0x00000020,     // must not re-enter on the same object
    FUNC_Native   = 0x00000400      // guess: the bit the event caller tests before the remote hook
};

// Bytecode tokens: the end of a function body's statements and of a call's arguments.
enum { EX_Return = 0x04, EX_EndFunctionParms = 0x16 };

// guess: the UProperty::PropertyFlags bit of a parameter whose value is copied back.
enum { CPF_OutParm = 0x00000100 };

// The most out parameters one call can copy back: the record array is 0x80 bytes.
enum { MAX_FUNC_PARMS = 16 };

// Core.Object as the script runners read it. Slots 0 to 3, 5, 6 and 8 to 10 are not used here.
class UObject {
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void ProcessEvent(UFunction *Function, void *Parms, void *Result);
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    // guess: the replication hook. Slot 7 takes the function, its locals and a null third
    // argument, and a non-zero result suppresses the local call.
    virtual UBOOL ProcessRemoteFunction(UFunction *Function, void *Parms, FFrame *Stack);
    virtual void VirtualSlot8();
    virtual void VirtualSlot9();
    virtual void VirtualSlot10();
    // guess: slot 11 takes no argument, and a non-zero result suppresses an event.
    virtual UBOOL IsPendingKill();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void NetDirty(class UProperty *Property);   // slot 21, as unreal_object.h names it

    BYTE         unk_4[0x8];
    FStateFrame *StateFrame;
    BYTE         unk_10[0xc];
    DWORD        ObjectFlags;
    FName        Name;

    FName GetFName() const { return Name; }
    UBOOL IsProbing(FName ProbeName);
    void ProcessInternal(FFrame &Stack, RESULT_DECL);
    void execStructMember(FFrame &Stack, RESULT_DECL);
    void CallFunction(FFrame &Stack, RESULT_DECL, UFunction *Function);
};

typedef void (UObject::*Native)(FFrame &Stack, RESULT_DECL);
extern Native GNatives[];       // indexed by bytecode token

// A property of a function: only what the event caller reads when it destroys the locals.
class UProperty {
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual void VirtualSlot7();
    virtual void VirtualSlot8();
    virtual void VirtualSlot9();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    // guess: slot 36 copies a value from Src to Dest; the third argument is null here.
    virtual void CopyCompleteValue(void *Dest, void *Src, UObject *SubobjectRoot);
    virtual void DestroyValue(void *Dest);      // guess: slot 37, called on each local

    BYTE       unk_4[0x14];
    UObject   *Outer;               // the structure or function the property belongs to
    BYTE       unk_1c[0x10];
    UProperty *Next;                // the next property of the same function
    BYTE       unk_30[0x4];
    DWORD      PropertyFlags;
    BYTE       unk_38[0x4];
    INT        Offset;
    BYTE       unk_40[0x8];
    UProperty *ConstructorLinkNext;
};

// A structure of properties; a function is one.
class UStruct : public UObject {
public:
    BYTE       unk_24[0xc];
    UProperty *Children;            // the first property (of a function: the first parameter)
    INT        PropertiesSize;      // bytes of all the properties together
    BYTE       unk_38[0x4];
    BYTE      *Script;              // the bytecode
    BYTE       unk_40[0x24];
    UProperty *ConstructorLink;     // the properties that need destroying
};

// The function a frame executes.
class UFunction : public UStruct {
public:
    DWORD      FunctionFlags;
    Native     Func;                // the native, or the bytecode body runner
    BYTE       unk_70[0x4];
    _WORD      ParmsSize;
    _WORD      ReturnValueOffset;
};

// A sink for text; FFrame is one.
class FOutputDevice {
public:
    virtual void Serialize(const TCHAR *V, EName Event);
};

// The state of one executing script function.
struct FFrame : public FOutputDevice {
    UFunction *Node;            // the function being executed
    UObject   *Object;          // the object it executes on
    BYTE      *Code;            // next bytecode to read
    BYTE      *Locals;

    FFrame(UObject *InObject, UFunction *InNode, INT CodeOffset, void *InLocals)
        : Node(InNode), Object(InObject), Code(InNode->Script + CodeOffset),
          Locals((BYTE *)InLocals)
    {
    }
    void Serialize(const TCHAR *V, EName Event);

    UObject *ReadObject()
    {
        UObject *Result = *(UObject **)Code;
        Code += sizeof(INT);
        return Result;
    }

    // Executes one bytecode expression and stores its value in Result.
    void Step(UObject *Context, RESULT_DECL)
    {
        INT B = *Code++;
        (Context->*GNatives[B])(*this, Result);
    }
};

// An out parameter to copy back after the call.
struct FOutParmRec {
    UProperty *Property;
    BYTE      *PropAddr;
};

// the property the last variable expression addressed
extern BYTE      *GPropAddr;
extern UObject   *GPropObject;
extern UProperty *GProperty;

#endif // VERSUS_PROCESS_INTERNAL_H
