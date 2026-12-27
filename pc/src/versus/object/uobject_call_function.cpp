// uobject_call_function.cpp -- calling a script function from a line of text

#include "function_core.h"
#include "../core/app_memzero.h"
#include "class_core.h"

extern "C" void *__cdecl _alloca(unsigned int Size);
void appMemzeroCall(void *Dest, INT Count);

#define appAlloca(Size) ((Size) == 0 ? 0 : _alloca(((Size) + 7) & ~7))

// Retail keeps this text in writable data, apart from the pooled literals.
TCHAR BadPropertyText[] = L"'%s': Bad or missing property '%s'";

// FindFieldByName: in the object's state, else in its class. Name invented from its role.
__forceinline UObject *FindFieldByName(UObject *Object, FName Name)
{
    FStateFrame *Frame = static_cast<FStateFrame *>(Object->StateFrame);
    if (Frame && Frame->StateNode) {
        UObject *Found = FindFieldInHash(Frame->StateNode, &Frame->StateNode->FieldHash, Name);
        if (Found)
            return Found;
    }
    UState *Class = reinterpret_cast<UState *>(Object->GetClass());
    return FindFieldInHash(Class, &Class->FieldHash, Name);
}

// UObject::CallFunctionByName: reads a function name and its arguments from a line of text, then
// calls the function. Executor stands in for a first parameter that takes an object of its class.
UBOOL UObject::ScriptConsoleExec(const TCHAR *Text, FOutputDevice &Ar, UObject *Executor)
{
    TCHAR Token[64];
    if (!GIsScriptable)
        return 0;
    if (!ParseToken(Text, Token, 64, 1))
        return 0;

    FName Message;
    Message = FName(Token, FNAME_Find);
    if (Message == NAME_None)
        return 0;
    UFunction *Function = CastFunction(FindFieldByName(this, Message));
    if (!Function || !(Function->FunctionFlags & FUNC_Exec))
        return 0;

    BYTE *Parms = static_cast<BYTE *>(appAlloca(Function->ParmsSize));
    appMemzeroCall(Parms, Function->ParmsSize);

    UBOOL bFailed = 0;
    INT ParmCount = 0;
    for (TFieldIterator<UProperty, CLASS_IsAUProperty> It(Function);
         It && (It->PropertyFlags & (CPF_Param | CPF_ReturnParam)) == CPF_Param;
         ++It, ParmCount++) {
        if (ParmCount == 0 && Executor) {
            UObjectProperty *Property = Cast<UObjectProperty>(*It);
            if (Property
                && Executor->IsA(Property->PropertyClass)) {
                *reinterpret_cast<UObject **>(Parms + It->Offset) = Executor;
                continue;
            }
        }
        ParseNext(&Text);
        Text = It->ImportText(Text, Parms + It->Offset, 1);
        if (!Text) {
            if (!(It->PropertyFlags & CPF_OptionalParam)) {
                Ar.Logf(BadPropertyText, *Message, It->GetName());
                bFailed = 1;
            }
            break;
        }
    }
    if (!bFailed)
        ProcessEvent(Function, Parms, 0);

    for (TFieldIterator<UProperty, CLASS_IsAUProperty> ItParm(Function);
         ItParm && (ItParm->PropertyFlags & (CPF_Param | CPF_ReturnParam)) == CPF_Param;
         ++ItParm)
        ItParm->DestroyValue(Parms + ItParm->Offset);
    return 1;
}

// Scaffolding for the link, not part of the unit.
void Escape(const void *Value);
void Driver_CallFunctionByName(UStruct *Struct, const TCHAR *Text, UObject *Object)
{
    TFieldIterator<UProperty, CLASS_IsAUProperty> It(Struct);
    TFieldIterator<UProperty, CLASS_IsAUProperty> ItNext(Struct + 1);
    Escape(&It);
    Escape(&ItNext);
    ParseNext(&Text);
    Escape(Text);
    Escape(Cast<UObjectProperty>(Object));
    Escape(Cast<UObjectProperty>(Object + 1));
}

// Context for a link, never a unit of its own. The program has one copy of UObject::IsA (0x4bc0)
// beside the expanded ones, and that copy keeps the convention of its class. Its address stands
// for the callers that the link cannot change. The name of the pointer is invented.

// The link reads the functions below as context. Other sources record them.

typedef UBOOL (UObject::*FClassTest)(UClass *) const;

FClassTest ClassTest = &UObject::IsA;
