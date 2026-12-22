// versus_object_goto_state.cpp -- UObject::GotoState, which moves an object to another script state
#include "versus_core_natives.h"

enum {
    CLASS_IsAUState = 0x00040000,   // ClassFlags bit; name inferred
    STATE_Auto = 0x00000002         // StateFlags bit; name inferred
};

enum {
    RF_StateChanged = 0x00001000,   // ObjectFlags bits; names inferred
    RF_InEndState = 0x00002000
};

// What GotoState returns; names inferred.
enum EGotoState {
    GOTOSTATE_NotFound = 0,
    GOTOSTATE_Success = 1,
    GOTOSTATE_Preempted = 2
};

// The two notifications of a state change, by their index in the name table.
enum {
    NAME_BeginState = 0x13c,
    NAME_EndState = 0x13d
};

// A script state.
class UState : public UStruct {
public:
    // The flags lie in a range the shared header leaves unnamed.
    DWORD &GetStateFlags() { return *(DWORD *)unk_78; }
};

// The state frame with the member after the ones of the shared header.
struct FStateFrameLatent : public FStateFrame {
    INT LatentAction;           // +0x24: the latent function the state waits for; name inferred
};

// Walks the fields of one kind in a struct and in what it extends.
template <class T, DWORD ClassFlag> class TFieldIterator {
public:
    TFieldIterator(UStruct *InStruct)
        : Struct(InStruct), Field(InStruct ? InStruct->Children : 0)
    {
        IterateToNext();
    }
    operator UBOOL() { return Field != 0; }
    void operator++()
    {
        Field = Field->Next;
        IterateToNext();
    }
    T *operator*() { return (T *)Field; }
    T *operator->() { return (T *)Field; }
    __declspec(noinline) void IterateToNext()
    {
        while (Struct) {
            while (Field) {
                if (Field->Class->ClassFlags & ClassFlag)
                    return;
                Field = Field->Next;
            }
            Struct = Struct->GetInheritanceSuper();
            if (Struct)
                Field = Struct->Children;
        }
    }

    UStruct *Struct;
    UField  *Field;
};

// UObject with the members GotoState uses beside those of the shared header.
class UStateObject : public UObject {
public:
    virtual INT GotoState(FName NewState);

    UBOOL IsProbing(FName ProbeName);
    UFunction *FindFunctionChecked(FName InName, UBOOL bGlobal = 0);

    UClass *GetClass() const { return Class; }
    void SetFlags(DWORD NewFlags) { ObjectFlags |= NewFlags; }
    void ClearFlags(DWORD NewFlags) { ObjectFlags &= ~NewFlags; }
    UState *FindState(FName InName)
    {
        UStateObject *Found = (UStateObject *)FindFieldInHash(GetClass(), &GetClass()->FieldHash,
                                                              InName);
        if (Found && (Found->GetClass()->ClassFlags & CLASS_IsAUState))
            return (UState *)(UObject *)Found;
        return 0;
    }
    void eventBeginState() { ProcessEvent(FindFunctionChecked((EName)NAME_BeginState), 0, 0); }
    void eventEndState() { ProcessEvent(FindFunctionChecked((EName)NAME_EndState), 0, 0); }
};

// UObject::GotoState
INT UStateObject::GotoState(FName NewState)
{
    if (!StateFrame)
        return GOTOSTATE_NotFound;

    ((FStateFrameLatent *)StateFrame)->LatentAction = 0;
    FName OldStateName = StateFrame->StateNode != Class ? StateFrame->StateNode->GetFName()
                                                        : FName(NAME_None);
    UState *StateNode = 0;
    if (NewState != NAME_Auto) {
        StateNode = FindState(NewState);
    } else {
        for (TFieldIterator<UState, CLASS_IsAUState> It(GetClass()); It && !StateNode; ++It)
            if (It->GetStateFlags() & STATE_Auto)
                StateNode = *It;
    }
    if (!StateNode) {
        StateNode = (UState *)(UStruct *)GetClass();
        NewState = NAME_None;
    } else if (NewState == NAME_Auto) {
        NewState = StateNode->GetFName();
    }

    if (OldStateName != NAME_None && NewState != OldStateName && IsProbing((EName)NAME_EndState)
        && !(ObjectFlags & RF_InEndState)) {
        ClearFlags(RF_StateChanged);
        SetFlags(RF_InEndState);
        eventEndState();
        ClearFlags(RF_InEndState);
        if (ObjectFlags & RF_StateChanged)
            return GOTOSTATE_Preempted;
    }

    StateFrame->Node = StateNode;
    StateFrame->StateNode = StateNode;
    StateFrame->Code = 0;
    StateFrame->ProbeMask = (GetClass()->ProbeMask | StateNode->ProbeMask) & StateNode->IgnoreMask;

    if (NewState != NAME_None) {
        if (NewState != OldStateName && IsProbing((EName)NAME_BeginState)) {
            ClearFlags(RF_StateChanged);
            eventBeginState();
            if (ObjectFlags & RF_StateChanged)
                return GOTOSTATE_Preempted;
        }
        SetFlags(RF_StateChanged);
        return GOTOSTATE_Success;
    } else {
        return GOTOSTATE_NotFound;
    }
}

// Scaffolding for the link, not part of the unit: the function is reached through its vtable.
void Escape(void *);
void Driver_GotoState()
{
    static UStateObject Object;
    Escape(&Object);
}
