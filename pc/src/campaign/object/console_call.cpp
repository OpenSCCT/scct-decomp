// console_call.cpp -- script functions that a line of the console calls
#include "../core/align.h"
#include "../core/app_memory.h"
#include "../core/app_text.h"
#include "../core/compiled_out_check.h"
#include "../script/script_frame.h"
#include "class.h"
#include "field_iterator.h"
#include "function.h"
#include "name.h"
#include "property.h"

extern UBOOL GIsScriptable;             // 0x11232790: script functions may run

// Functions of their own here (0x3d8a10 and 0x1a010).
// VIEW: part of class.h
template<> UFunction *Cast<UFunction>(UObject *Src);
template<> UObjectProperty *Cast<UObjectProperty>(UObject *Src);

// UObject::FindObjectField, in line here as well as a function of its own (0x3d7b30): a field of the present state or
// of the class
// VIEW: part of UObject, to be joined with object.h
inline UObject *UObject::FindObjectField(FName InName, UBOOL Global)
{
    INT Hash = InName.GetIndex() & 127;
    UField *Field;
    if (StateFrame && StateFrame->StateNode && !Global)
        for (Field = StateFrame->StateNode->FieldHash[Hash]; Field; Field = Field->HashNext)
            if (Field->GetFName() == InName)
                return Field;
    for (Field = GetClass()->FieldHash[Hash]; Field; Field = Field->HashNext)
        if (Field->GetFName() == InName)
            return Field;
    return 0;
}

// UObject::ScriptConsoleExec (0x3db320): calls the function named first if scripts mark it for the console. The words
// behind it are its parameters. A first parameter that can hold the executor gets the executor.
UBOOL UObject::ScriptConsoleExec(const TCHAR *Cmd, FOutputDevice &Ar, UObject *Executor)
{
    TCHAR Token[100];
    if (!GIsScriptable)
        return 0;
    if (!ParseToken(Cmd, Token, ARRAY_COUNT(Token), 1))
        return 0;
    FName Message;
    Message = FName(Token, FNAME_Find);
    if (Message == NAME_None)
        return 0;
    UFunction *Function = Cast<UFunction>(FindObjectField(Message));
    if (!Function || !(Function->FunctionFlags & FUNC_Exec))
        return 0;

    check(Function->ParmsSize >= 0);
    BYTE *Parms = (BYTE *)appAlloca(Function->ParmsSize);
    appMemzero(Parms, Function->ParmsSize);
    UBOOL Failed = 0;
    INT ParmCount = 0;
    for (TFieldIterator<UProperty> It(Function);
         It && (It->PropertyFlags & (CPF_Parm | CPF_ReturnParm)) == CPF_Parm; ++It, ParmCount++) {
        if (ParmCount == 0 && Executor) {
            UObjectProperty *ObjectProperty = Cast<UObjectProperty>(*It);
            if (ObjectProperty && Executor->IsA(ObjectProperty->PropertyClass)) {
                *(UObject **)(Parms + It->Offset) = Executor;
                continue;
            }
        }
        ParseNext(&Cmd);
        Cmd = It->ImportText(Cmd, Parms + It->Offset, 1);
        if (!Cmd) {
            if (!(It->PropertyFlags & CPF_OptionalParm)) {
                Ar.Logf(LocalizeError(L"BadProperty", L"Core", 0), *Message, It->GetName());
                Failed = 1;
            }
            break;
        }
    }
    if (!Failed)
        ProcessEvent(Function, Parms);
    for (TFieldIterator<UProperty> ItParm(Function);
         ItParm && (ItParm->PropertyFlags & (CPF_Parm | CPF_ReturnParm)) == CPF_Parm; ++ItParm)
        ItParm->DestroyValue(Parms + ItParm->Offset);
    return 1;
}
