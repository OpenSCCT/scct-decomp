// Work item 0157: UObject state machine (UnObj.cpp / UnScript.cpp).
// RVA 0x415a0 UObject::GotoState, 0x41790 UObject::GotoLabel,
// 0x41810 UObject::execUndefined.
// Also matched here: 0x4efc0 TFieldIterator<UState,CLASS_IsAUState>::IterateToNext
// (LTCG, this in ESI). GotoState is a near miss: same length, but the compiler
// keeps the later of the two identical "return GOTOSTATE_Preempted" tails where
// retail keeps the earlier one. UState::FindField (retail 0x158d0, another
// object) is a near-miss stand-in so the call site gets retail's convention.

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/memory_allocator.h"
#include "../core/name.h"
#include "../core/core_globals.h"
#include "../object/field_iterator.h"
#include "../object/field.h"
#include "../core/containers.h"
#include "../object/goto_state.h"
#include "../core/qword.h"

#define NULL 0
#pragma pack(push, 4)
#define MAXWORD 0xffff

enum EStateFlags { STATE_Auto = 0x00000002 };

#include "../core/name_table.h"
#include "../core/output_device.h"
#include "frame.h"
#include "../object/uclass.h"

// UObject::eventEndState
inline void UObject::eventEndState() { ProcessEvent(FindFunctionChecked(NAME_EndState), NULL); }

// UObject::eventBeginState
inline void UObject::eventBeginState() { ProcessEvent(FindFunctionChecked(NAME_BeginState), NULL); }

class UFunction;

struct FLabelEntry
{
    FName Name;
    INT iCode;
};

template <class T, DWORD ClassFlag>
void TFieldIterator<T, ClassFlag>::IterateToNext()
{
    while (Struct)
    {
        while (Field)
        {
            if (Field->GetClass()->ClassFlags & ClassFlag)
                return;
            Field = Field->Next;
        }
        Struct = Struct->GetInheritanceSuper();
        if (Struct)
            Field = Struct->Children;
    }
}

// FindFieldInHash, 0x158d0: looks a field up by name in a state's table, then in those of the states it extends.
UObject *__stdcall FindFieldInHash(UState *Struct, FFieldHash *Hash, FName InName)
{
    for (;;) {
        if (Hash->HashCount) {
            FFieldHashEntry *Entry = &Hash->Entries[(Hash->HashCount - 1) & InName.GetIndex()];
            for (UObject *Field = Entry->Field; Field; Field = Entry->Field) {
                if (Field->Name == InName)
                    return Field;
                if (!Entry->Next)
                    break;
                Entry = &Hash->Entries[Entry->Next];
            }
        }
        UState *Super = Struct->GetSuperState();
        if (!Super)
            return 0;
        Struct = Super;
        Hash = &Struct->FieldHash;
    }
}

inline UState *UObject::FindState(FName InName)
{
    UObject *Found = FindFieldInHash(GetClass(), &GetClass()->FieldHash, InName);
    if (Found && (Found->GetClass()->ClassFlags & CLASS_IsAUState))
        return (UState *)Found;
    return NULL;
}

INT UObject::GotoState(FName NewState)
{
    if (StateFrame)
    {
        StateFrame->LatentAction = 0;
        UState *StateNode = NULL;
        FName OldStateName = StateFrame->StateNode != (UState *)Class ? StateFrame->StateNode->GetFName() : FName(NAME_None);
        if (NewState != NAME_Auto)
        {
            // Find regular state.
            StateNode = FindState(NewState);
        }
        else
        {
            // Find auto state.
            for (TFieldIterator<UState, CLASS_IsAUState> It(GetClass()); It && !StateNode; ++It)
                if (It->StateFlags & STATE_Auto)
                    StateNode = *It;
        }
        if (!StateNode)
        {
            // Going nowhere.
            NewState = NAME_None;
            StateNode = GetClass();
        }
        else if (NewState == NAME_Auto)
        {
            // Going to auto state.
            NewState = StateNode->GetFName();
        }

        // Send EndState notification.
        if (OldStateName != NAME_None && NewState != OldStateName && IsProbing(NAME_EndState) && !(GetFlags() & RF_InEndState))
        {
            ClearFlags(RF_StateChanged);
            SetFlags(RF_InEndState);
            eventEndState();
            ClearFlags(RF_InEndState);
            if (GetFlags() & RF_StateChanged)
                return GOTOSTATE_Preempted;
        }

        // Go there.
        StateFrame->Node = StateNode;
        StateFrame->StateNode = StateNode;
        StateFrame->Code = NULL;
        StateFrame->ProbeMask = (GetClass()->ProbeMask | StateNode->ProbeMask) & StateNode->IgnoreMask;

        // Send BeginState notification.
        if (NewState != NAME_None && NewState != OldStateName && IsProbing(NAME_BeginState))
        {
            ClearFlags(RF_StateChanged);
            eventBeginState();
            if (GetFlags() & RF_StateChanged)
                return GOTOSTATE_Preempted;
        }

        // Return result.
        SetFlags(RF_StateChanged);
        return GOTOSTATE_Success;
    }
    return GOTOSTATE_NotFound;
}

UBOOL UObject::GotoLabel(FName FindLabel)
{
    if (StateFrame)
    {
        StateFrame->LatentAction = 0;
        if (FindLabel != NAME_None)
        {
            for (UState *SourceState = StateFrame->StateNode; SourceState; SourceState = SourceState->GetSuperState())
            {
                if (SourceState->LabelTableOffset != MAXWORD)
                {
                    for (FLabelEntry *Label = (FLabelEntry *)&SourceState->Script(SourceState->LabelTableOffset); Label->Name != NAME_None; Label++)
                    {
                        if (Label->Name == FindLabel)
                        {
                            StateFrame->Node = SourceState;
                            StateFrame->Code = &SourceState->Script(Label->iCode);
                            return 1;
                        }
                    }
                }
            }
        }
        StateFrame->Code = NULL;
    }
    return 0;
}

#pragma pack(pop)

extern const TCHAR UnknownCodeToken[]; // L"Unknown code token %02X"

void UObject::execUndefined(FFrame &Stack, void *const Result)
{
    Stack.Logf(NAME_Critical, UnknownCodeToken, Stack.Code[-1]);
}

// Scaffolding for the link, not part of the unit: retail reaches GotoState and
// execUndefined through tables (vtable, GNatives), so their addresses are taken.
typedef void (UObject::*NativeFn)(FFrame &, void *const);
extern UObject *KeepObject;             // the virtual table refers to GotoState
extern NativeFn KeepUndefined;
void Driver_415a0() { UObject Object; KeepObject = &Object; }
void Driver_41810() { KeepUndefined = &UObject::execUndefined; }

// Scaffolding for the LTCG link, not part of the unit: FOutputDevice::Logf
// (retail 0x11850, UnMisc.cpp) must be compiled with /GL for the linker to
// give it its register convention (this in EBX, Event in EAX).
typedef char *va_list;
extern "C" int _vsnwprintf(TCHAR *, unsigned int, const TCHAR *, va_list);
extern const TCHAR Logf_Tag[];
extern FNameEntry **GNameTable;
extern const TCHAR Logf_FlushParam[];
const TCHAR *appStrfind(const TCHAR *Str, const TCHAR *Find);
UBOOL ParseParam(const TCHAR *Stream, const TCHAR *Param)
{
    const TCHAR *Start = Stream;
    if (*Stream)
    {
        while ((Start = appStrfind(Start + 1, Param)) != 0)
        {
            if (Start > Stream && (Start[-1] == '-' || Start[-1] == '/'))
                return 1;
        }
    }
    return 0;
}
void FOutputDevice::Logf(EName Event, const TCHAR *Fmt, ...)
{
    if (!FName::Initialized || !(GNameTable[Event]->Flags & 0x1000))
    {
        TCHAR *TempStr = (TCHAR *)GMalloc->Malloc(0x10000, Logf_Tag);
        _vsnwprintf(TempStr, 0x8000, Fmt, (va_list)(&Fmt + 1));
        Serialize(TempStr, Event);
        GMalloc->Free(TempStr);
    }
    if (!ParseParam(GCmdLine, Logf_FlushParam))
        Flush();
}
