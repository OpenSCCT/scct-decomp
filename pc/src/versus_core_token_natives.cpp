// versus_core_token_natives.cpp -- variable, switch, call and cast tokens of the script interpreter
#include "versus_core_token_natives.h"
#include "versus_app_memzero.h"

extern "C" int __cdecl memcmp(const void *A, const void *B, unsigned int Size);
#pragma intrinsic(memcmp)

// UObject::execLocalVariable
void UObject::execLocalVariable(FFrame &Stack, RESULT_DECL)
{
    GProperty = (UProperty *)Stack.ReadObject();
    GPropAddr = Stack.Locals + GProperty->Offset;
    GPropObject = 0;
    if (Result)
        GProperty->CopyCompleteValue(Result, GPropAddr);
}

// UObject::execDynArrayElement: an element of a dynamic array. An assignment past the end grows
// the array.
void UObject::execDynArrayElement(FFrame &Stack, RESULT_DECL)
{
    INT Index = 0;
    Stack.Step(Stack.Object, &Index);
    GProperty = 0;
    Stack.Step(this, 0);
    GPropObject = this;

    if (GProperty && GPropAddr) {
        FArray *Array = (FArray *)GPropAddr;
        UArrayProperty *ArrayProperty = (UArrayProperty *)GProperty;
        if (Index >= Array->Num() || Index < 0) {
            if (!Result && Index >= 0) {
                Array->AddZeroed(ArrayProperty->Inner->ElementSize, Index - Array->Num() + 1);
            } else {
                Stack.Logf(L"Accessed array '%s' out of bounds (%i/%i)", ArrayProperty->GetName(),
                           Index, Array->Num());
                GPropAddr = 0;
                GPropObject = 0;
                if (Result)
                    appMemzero(Result, ArrayProperty->Inner->ElementSize);
                return;
            }
        }
        GPropAddr = (BYTE *)Array->Data + Index * ArrayProperty->Inner->ElementSize;
        if (Result)
            ArrayProperty->Inner->CopySingleValue(Result, GPropAddr);
    }
}

// UObject::execDynArrayLength: without a result, the token is the target of an assignment and
// execLet sets the length
void UObject::execDynArrayLength(FFrame &Stack, RESULT_DECL)
{
    GProperty = 0;
    Stack.Step(this, 0);
    GPropObject = this;
    if (GPropAddr) {
        if (!Result)
            GRuntimeUCFlags |= RUC_ArrayLengthSet;
        else
            *(INT *)Result = ((FArray *)GPropAddr)->Num();
    }
}

// UObject::execDynArrayInsert
void UObject::execDynArrayInsert(FFrame &Stack, RESULT_DECL)
{
    GPropObject = this;
    GProperty = 0;
    Stack.Step(this, 0);
    UArrayProperty *ArrayProperty = Cast<UArrayProperty>(GProperty);
    FArray *Array = (FArray *)GPropAddr;
    P_GET_INT(Index);
    P_GET_INT(Count);

    if (Array && Count) {
        if (Count < 0) {
            Stack.Logf(L"Attempt to insert a negative number of elements");
            return;
        }
        if (Index < 0 || Index > Array->Num()) {
            Stack.Logf(L"Attempt to insert %i elements at %i an %i-element array", Count, Index,
                       Array->Num());
            Index = Clamp(Index, 0, Array->Num());
        }
        Array->InsertZeroed(Index, Count, ArrayProperty->Inner->ElementSize);
    }
}

// UObject::execDynArrayRemove
void UObject::execDynArrayRemove(FFrame &Stack, RESULT_DECL)
{
    GProperty = 0;
    GPropObject = this;
    Stack.Step(this, 0);
    UArrayProperty *ArrayProperty = Cast<UArrayProperty>(GProperty);
    FArray *Array = (FArray *)GPropAddr;
    P_GET_INT(Index);
    P_GET_INT(Count);

    if (Array && Count) {
        if (Count < 0) {
            Stack.Logf(L"Attempt to remove a negative number of elements");
            return;
        }
        if (Index < 0 || Index >= Array->Num() || Index + Count > Array->Num()) {
            if (Count == 1)
                Stack.Logf(L"Attempt to remove element %i in an %i-element array", Index,
                           Array->Num());
            else
                Stack.Logf(L"Attempt to remove elements %i through %i in an %i-element array",
                           Index, Index + Count - 1, Array->Num());
            Index = Clamp(Index, 0, Array->Num());
            if (Index + Count > Array->Num())
                Count = Array->Num() - Index;
        }
        for (INT i = Index + Count - 1; i >= Index; i--)
            ArrayProperty->Inner->DestroyValue((BYTE *)Array->Data
                                               + ArrayProperty->Inner->ElementSize * i);
        Array->Remove(Index, Count, ArrayProperty->Inner->ElementSize);
    }
}

// UObject::execBoolVariable: reads the property out of the variable token that follows
void UObject::execBoolVariable(FFrame &Stack, RESULT_DECL)
{
    BYTE B = *Stack.Code++;
    UBoolProperty *Property = *(UBoolProperty **)Stack.Code;
    (this->*GNatives[B])(Stack, 0);
    GProperty = Property;
    GPropObject = this;
    if (Result)
        *(UBOOL *)Result = GPropAddr && (*(DWORD *)GPropAddr & Property->BitMask) ? 1 : 0;
}

// UObject::execNativeParm
void UObject::execNativeParm(FFrame &Stack, RESULT_DECL)
{
    UProperty *Property = (UProperty *)Stack.ReadObject();
    if (Result) {
        GPropAddr = Stack.Locals + Property->Offset;
        GPropObject = 0;
        Property->CopyCompleteValue(Result, GPropAddr);
    }
}

// UObject::execEndFunctionParms: an omitted parameter; the caller still has to read this token
void UObject::execEndFunctionParms(FFrame &Stack, RESULT_DECL)
{
    GPropObject = 0;
    Stack.Code--;
}

enum { MAX_VARIABLE_SIZE = 1024, SKIP_DEFAULT = 0xffff };   // names invented

// UObject::execSwitch: compares the switch value with each case. The size byte is 0 for strings.
void UObject::execSwitch(FFrame &Stack, RESULT_DECL)
{
    BYTE Size = *Stack.Code++;
    BYTE SwitchBuffer[MAX_VARIABLE_SIZE], Buffer[MAX_VARIABLE_SIZE];
    appMemzero(Buffer, sizeof(FString));
    appMemzero(SwitchBuffer, sizeof(FString));
    Stack.Step(Stack.Object, SwitchBuffer);

    for (;;) {
        Stack.Code++;
        INT Next = Stack.ReadWord();
        if (Next == SKIP_DEFAULT)
            break;
        Stack.Step(Stack.Object, Buffer);
        if (Size ? memcmp(SwitchBuffer, Buffer, Size) == 0
                 : *(FString *)SwitchBuffer == *(FString *)Buffer)
            break;
        Stack.Code = &Stack.Node->Script(Next);
    }

    if (!Size) {
        ((FString *)SwitchBuffer)->~FString();
        ((FString *)Buffer)->~FString();
    }
}

// UObject::execCase: a case reached by falling through skips its value
void UObject::execCase(FFrame &Stack, RESULT_DECL)
{
    INT Next = Stack.ReadWord();
    if (Next != SKIP_DEFAULT) {
        BYTE Buffer[MAX_VARIABLE_SIZE];
        appMemzero(Buffer, sizeof(FString));
        Stack.Step(Stack.Object, Buffer);
    }
}

// UObject::execGotoLabel
void UObject::execGotoLabel(FFrame &Stack, RESULT_DECL)
{
    P_GET_NAME(N);
    if (!GotoLabel(N))
        Stack.Logf(L"GotoLabel (%s): Label not found", *N);
}

// UObject::execContext
void UObject::execContext(FFrame &Stack, RESULT_DECL)
{
    UObject *NewContext = 0;
    Stack.Step(this, &NewContext);
    if (NewContext) {
        Stack.Code += 3;
        Stack.Step(NewContext, Result);
    } else {
        Stack.Logf(L"Accessed None");
        INT SkipCount = Stack.ReadWord();
        BYTE Size = *Stack.Code++;
        Stack.Code += SkipCount;
        GPropAddr = 0;
        GProperty = 0;
        GPropObject = 0;
        if (Result)
            appMemzero(Result, Size);
    }
}

// UObject::execFinalFunction
void UObject::execFinalFunction(FFrame &Stack, RESULT_DECL)
{
    CallFunction(Stack, Result, (UFunction *)Stack.ReadObject());
}

// UObject::execGlobalFunction: finds the function in the class, past the object's state
void UObject::execGlobalFunction(FFrame &Stack, RESULT_DECL)
{
    FName FunctionName = Stack.ReadName();
    CallFunction(Stack, Result, FindFunction(FunctionName, 1));
}

// UObject::execDynamicCast
void UObject::execDynamicCast(FFrame &Stack, RESULT_DECL)
{
    UClass *Type = (UClass *)Stack.ReadObject();
    UObject *Castee = 0;
    Stack.Step(Stack.Object, &Castee);
    *(UObject **)Result = Castee && Castee->IsA(Type) ? Castee : 0;
}

// UObject::execMetaCast
void UObject::execMetaCast(FFrame &Stack, RESULT_DECL)
{
    UClass *MetaClass = (UClass *)Stack.ReadObject();
    UObject *Castee = 0;
    Stack.Step(Stack.Object, &Castee);
    *(UObject **)Result = Castee && Castee->IsA(&UClass::PrivateStaticClass)
        && ((UClass *)Castee)->IsChildOf(MetaClass) ? Castee : 0;
}

// Scaffolding for the link, not part of the unit.
void Driver_tokens(Native *Out)
{
    Escape(GNatives);
    *Out++ = &UObject::execLocalVariable;
    *Out++ = &UObject::execDynArrayElement;
    *Out++ = &UObject::execDynArrayLength;
    *Out++ = &UObject::execDynArrayInsert;
    *Out++ = &UObject::execDynArrayRemove;
    *Out++ = &UObject::execBoolVariable;
    *Out++ = &UObject::execNativeParm;
    *Out++ = &UObject::execEndFunctionParms;
    *Out++ = &UObject::execSwitch;
    *Out++ = &UObject::execCase;
    *Out++ = &UObject::execGotoLabel;
    *Out++ = &UObject::execContext;
    *Out++ = &UObject::execFinalFunction;
    *Out++ = &UObject::execGlobalFunction;
    *Out++ = &UObject::execDynamicCast;
    *Out++ = &UObject::execMetaCast;
}
