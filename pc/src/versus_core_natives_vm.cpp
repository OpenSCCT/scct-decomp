// versus_core_natives_vm.cpp -- bytecode token natives of the Versus script interpreter
#include "versus_core_natives.h"
#include "versus_app_memzero.h"

extern "C" void *__cdecl _alloca(unsigned int Size);

// Stack storage that lasts until the calling function returns.
#define appAlloca(Size) ((Size) == 0 ? 0 : _alloca(((Size) + 7) & ~7))

// UObject::execInstanceVariable
void UObject::execInstanceVariable(FFrame &Stack, RESULT_DECL)
{
    GProperty = (UProperty *)Stack.ReadObject();
    GPropAddr = (BYTE *)this + GProperty->Offset;
    GPropObject = this;
    if (Result)
        GProperty->CopyCompleteValue(Result, GPropAddr);
}

// UObject::execDefaultVariable
void UObject::execDefaultVariable(FFrame &Stack, RESULT_DECL)
{
    GProperty = (UProperty *)Stack.ReadObject();
    GPropAddr = (BYTE *)Class->Defaults.Data + GProperty->Offset;
    GPropObject = 0;
    if (Result)
        GProperty->CopyCompleteValue(Result, GPropAddr);
}

// UObject::execClassContext
void UObject::execClassContext(FFrame &Stack, RESULT_DECL)
{
    UClass *ClassContext = 0;
    Stack.Step(Stack.Object, &ClassContext);
    if (ClassContext) {
        Stack.Code += 3;
        Stack.Step((UObject *)ClassContext->Defaults.Data, Result);
    } else {
        Stack.Logf(L"Accessed null class context");
        INT SkipCount = Stack.ReadWord();
        BYTE Size = *Stack.Code++;
        Stack.Code += SkipCount;
        GPropAddr = 0;
        GPropObject = 0;
        GProperty = 0;
        if (Result)
            appMemzero(Result, Size);
    }
}

// UObject::execArrayElement
void UObject::execArrayElement(FFrame &Stack, RESULT_DECL)
{
    INT Index = 0;
    Stack.Step(Stack.Object, &Index);
    GProperty = 0;
    Stack.Step(this, 0);

    if (GProperty && GPropAddr) {
        if (Index >= GProperty->ArrayDim || Index < 0) {
            Stack.Logf(L"Accessed array out of bounds (%i/%i)", Index, GProperty->ArrayDim);
            Index = Clamp(Index, 0, GProperty->ArrayDim - 1);
        }
        GPropAddr += Index * GProperty->ElementSize;
        if (Result)
            GProperty->CopySingleValue(Result, GPropAddr);
    }
}

// UObject::execAssert
void UObject::execAssert(FFrame &Stack, RESULT_DECL)
{
    INT Line = Stack.ReadWord();
    UBOOL Value = 0;
    Stack.Step(Stack.Object, &Value);
    if (!Value)
        Stack.Logf(NAME_Critical, L"Assertion failed, line %i", Line);
}

// UObject::execLet
void UObject::execLet(FFrame &Stack, RESULT_DECL)
{
    GPropAddr = 0;
    Stack.Step(Stack.Object, 0);
    if (!GPropAddr) {
        Stack.Logf(NAME_ScriptWarning, L"Attempt to assign variable through None");
        GPropAddr = GLetScratch;
        appMemzero(GPropAddr, sizeof(FString));
    } else if (GPropObject) {
        GPropObject->NetDirty(GProperty);
    }

    if (GRuntimeUCFlags & RUC_ArrayLengthSet) {
        // The assignment sets the length of a dynamic array.
        FArray *Array = (FArray *)GPropAddr;
        UArrayProperty *ArrayProperty = (UArrayProperty *)GProperty;
        INT Count = 0;
        GRuntimeUCFlags &= ~RUC_ArrayLengthSet;
        Stack.Step(Stack.Object, &Count);
        if (Count > Array->ArrayNum) {
            Array->AddZeroed(ArrayProperty->Inner->ElementSize, Count - Array->ArrayNum);
        } else if (Count < Array->ArrayNum) {
            for (INT Index = Array->ArrayNum - 1; Index >= Count; Index--)
                ArrayProperty->Inner->DestroyValue((BYTE *)Array->Data
                                                   + ArrayProperty->Inner->ElementSize * Index);
            Array->Remove(Count, Array->ArrayNum - Count, ArrayProperty->Inner->ElementSize);
        }
    } else {
        Stack.Step(Stack.Object, GPropAddr);
    }
}

// UObject::execLetBool
void UObject::execLetBool(FFrame &Stack, RESULT_DECL)
{
    GPropAddr = 0;
    GProperty = 0;
    GPropObject = 0;
    Stack.Step(Stack.Object, 0);
    UBOOL *BoolAddr = (UBOOL *)GPropAddr;
    UBoolProperty *BoolProperty = (UBoolProperty *)GProperty;
    INT NewValue = 0;
    if (GPropObject)
        GPropObject->NetDirty(GProperty);
    Stack.Step(Stack.Object, &NewValue);
    if (BoolAddr) {
        if (NewValue)
            *BoolAddr |= BoolProperty->BitMask;
        else
            *BoolAddr &= ~BoolProperty->BitMask;
    }
}

// UObject::execVirtualFunction
void UObject::execVirtualFunction(FFrame &Stack, RESULT_DECL)
{
    FName FunctionName = Stack.ReadName();
    CallFunction(Stack, Result, FindFunction(FunctionName));
}

// UObject::execDelegateFunction: calls the function a delegate property holds, or the delegate's
// own body when it holds none
void UObject::execDelegateFunction(FFrame &Stack, RESULT_DECL)
{
    UProperty *DelegateProperty = (UProperty *)Stack.ReadObject();
    FScriptDelegate *Delegate = (FScriptDelegate *)((BYTE *)this + DelegateProperty->Offset);
    FName DelegateName = Stack.ReadName();

    if (Delegate->Object && Delegate->Object->IsPendingKill()) {
        Delegate->Object = 0;
        Delegate->FunctionName = NAME_None;
    } else if (Delegate->Object) {
        UObject *Target = Delegate->Object;
        Target->CallFunction(Stack, Result, Target->FindFunction(Delegate->FunctionName));
        return;
    }
    CallFunction(Stack, Result, FindFunction(DelegateName));
}

// UObject::execDelegateProperty
void UObject::execDelegateProperty(FFrame &Stack, RESULT_DECL)
{
    FName FunctionName = Stack.ReadName();
    ((FScriptDelegate *)Result)->FunctionName = FunctionName;
    if (FunctionName == NAME_None)
        ((FScriptDelegate *)Result)->Object = 0;
    else
        ((FScriptDelegate *)Result)->Object = this;
}

// UObject::execLetDelegate
void UObject::execLetDelegate(FFrame &Stack, RESULT_DECL)
{
    GPropAddr = 0;
    GProperty = 0;
    GPropObject = 0;
    Stack.Step(Stack.Object, 0);
    FScriptDelegate *DelegateAddr = (FScriptDelegate *)GPropAddr;
    FScriptDelegate Delegate;
    Stack.Step(Stack.Object, &Delegate);
    if (DelegateAddr) {
        DelegateAddr->FunctionName = Delegate.FunctionName;
        DelegateAddr->Object = Delegate.Object;
    }
}

// UObject::execStructCmpEq
void UObject::execStructCmpEq(FFrame &Stack, RESULT_DECL)
{
    UStruct *Struct = (UStruct *)Stack.ReadObject();
    BYTE *Buffer1 = (BYTE *)appAlloca(Struct->PropertiesSize);
    BYTE *Buffer2 = (BYTE *)appAlloca(Struct->PropertiesSize);
    appMemzero(Buffer1, Struct->PropertiesSize);
    appMemzero(Buffer2, Struct->PropertiesSize);
    Stack.Step(this, Buffer1);
    Stack.Step(this, Buffer2);
    *(UBOOL *)Result = Struct->StructCompare(Buffer1, Buffer2);
}

// UObject::execStructCmpNe
void UObject::execStructCmpNe(FFrame &Stack, RESULT_DECL)
{
    UStruct *Struct = (UStruct *)Stack.ReadObject();
    BYTE *Buffer1 = (BYTE *)appAlloca(Struct->PropertiesSize);
    BYTE *Buffer2 = (BYTE *)appAlloca(Struct->PropertiesSize);
    appMemzero(Buffer1, Struct->PropertiesSize);
    appMemzero(Buffer2, Struct->PropertiesSize);
    Stack.Step(this, Buffer1);
    Stack.Step(this, Buffer2);
    *(UBOOL *)Result = !Struct->StructCompare(Buffer1, Buffer2);
}

// UObject::execStringConst
void UObject::execStringConst(FFrame &Stack, RESULT_DECL)
{
    *(FString *)Result = appFromAnsi((ANSICHAR *)Stack.Code);
    while (*Stack.Code)
        Stack.Code++;
    Stack.Code++;
}

// UObject::execNameToString
void UObject::execNameToString(FFrame &Stack, RESULT_DECL)
{
    P_GET_NAME(N);
    *(FString *)Result = *N;
}

// Scaffolding for the link, not part of the unit.
void Driver_vm(Native *Out)
{
    Escape(GNatives);
    *Out++ = &UObject::execInstanceVariable;
    *Out++ = &UObject::execDefaultVariable;
    *Out++ = &UObject::execClassContext;
    *Out++ = &UObject::execArrayElement;
    *Out++ = &UObject::execAssert;
    *Out++ = &UObject::execLet;
    *Out++ = &UObject::execLetBool;
    *Out++ = &UObject::execVirtualFunction;
    *Out++ = &UObject::execDelegateFunction;
    *Out++ = &UObject::execDelegateProperty;
    *Out++ = &UObject::execLetDelegate;
    *Out++ = &UObject::execStructCmpEq;
    *Out++ = &UObject::execStructCmpNe;
    *Out++ = &UObject::execStringConst;
    *Out++ = &UObject::execNameToString;
}
