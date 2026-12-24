// script_calls.cpp -- calls of script functions, by the program and by the script
#include "script_frame.h"
#include "../core/app_memory.h"
#include "../engine/editor_globals.h"
#include "../object/class.h"
#include "../object/property.h"

extern INT GScriptDepth;                // 0x112327c4: how many calls of ProcessEvent run; the name is invented

enum {
    EX_Return      = 0x04,
    MAX_CONST_SIZE = 1024               // room for any value; the name is invented
};

// An out parameter of a call: the caller's variable gets the value when the function is done.
struct FOutParameter {
    UProperty *Property;
    BYTE      *Address;
};

// UObject::execUndefined: stands in the table for every token without a native
void UObject::execUndefined(FFrame &Stack, RESULT_DECL)
{
    Stack.Logf(NAME_Critical, L"Unknown code token %02X", Stack.Code[-1]);
}

// UObject::ProcessInternal: runs the bytecode of a function up to its return value
void UObject::ProcessInternal(FFrame &Stack, RESULT_DECL)
{
    DWORD SingularFlag = ((UFunction *)Stack.Node)->FunctionFlags & FUNC_Singular;
    if (!ProcessRemoteFunction((UFunction *)Stack.Node, Stack.Locals, 0) && IsProbing(Stack.Node->GetFName())
        && !(ObjectFlags & SingularFlag)) {
        ObjectFlags |= SingularFlag;
        BYTE Buffer[MAX_CONST_SIZE];
        appMemzero(Buffer, sizeof(FString));
        while (*Stack.Code != EX_Return)
            Stack.Step(Stack.Object, Buffer);
        Stack.Code++;
        Stack.Step(Stack.Object, Result);
        if (*Stack.Code == EX_DebugInfo)
            Stack.Step(Stack.Object, Result);
        ObjectFlags &= ~SingularFlag;
    }
}

// UObject::CallFunction: the script calls a function, the program's or its own
void UObject::CallFunction(FFrame &Stack, RESULT_DECL, UFunction *Function)
{
    UBOOL SkipIt = 0;
    if (Function->iNative) {
        (this->*Function->Func)(Stack, Result);
        return;
    }
    if (Function->FunctionFlags & FUNC_Native) {
        BYTE Buffer[MAX_CONST_SIZE];
        if (!ProcessRemoteFunction(Function, Buffer, &Stack)) {
            (this->*Function->Func)(Stack, Result);
            return;
        }
        SkipIt = 1;
    }
    BYTE *Frame = (BYTE *)appAlloca(Function->PropertiesSize);
    appMemzero(Frame, Function->PropertiesSize);
    FFrame NewStack(this, Function, 0, Frame);
    FOutParameter Outs[32];
    FOutParameter *Out = Outs;
    for (UProperty *Property = (UProperty *)Function->Children; *Stack.Code != EX_EndFunctionParms;
         Property = (UProperty *)Property->Next) {
        GPropAddr = 0;
        GPropObject = 0;
        Stack.Step(Stack.Object, NewStack.Locals + Property->Offset);
        if ((Property->PropertyFlags & CPF_OutParm) && GPropAddr) {
            Out->Address = GPropAddr;
            Out->Property = Property;
            Out++;
        }
    }
    P_FINISH;
    if (!SkipIt)
        ProcessInternal(NewStack, Result);
    while (--Out >= Outs)
        Out->Property->CopyCompleteValue(Out->Address, NewStack.Locals + Out->Property->Offset);
    for (UProperty *P = Function->ConstructorLink; P; P = P->ConstructorLinkNext)
        P->DestroyValue(NewStack.Locals + P->Offset);
}

// UObject::ProcessEvent: the program calls a script function
void UObject::ProcessEvent(UFunction *Function, void *Parms, void *Result)
{
    if (GIsScriptable && IsProbing(Function->GetFName()) && !IsPendingKill() && Function->iNative == 0
        && (!(Function->FunctionFlags & FUNC_Native) || !ProcessRemoteFunction(Function, Parms, 0))) {
        GScriptDepth++;
        FFrame NewStack(this, Function, 0, appAlloca(Function->PropertiesSize));
        appMemcpy(NewStack.Locals, Parms, Function->ParmsSize);
        appMemzero(NewStack.Locals + Function->ParmsSize, Function->PropertiesSize - Function->ParmsSize);
        (this->*Function->Func)(NewStack, NewStack.Locals + Function->ReturnValueOffset);
        appMemcpy(Parms, NewStack.Locals, Function->ParmsSize);
        for (UProperty *P = Function->ConstructorLink; P; P = P->ConstructorLinkNext)
            if (P->Offset >= Function->ParmsSize)
                P->DestroyValue(NewStack.Locals + P->Offset);
        GScriptDepth--;
    }
}

// UObject::execStructMember: a member of a structure
void UObject::execStructMember(FFrame &Stack, RESULT_DECL)
{
    UProperty *Property = (UProperty *)Stack.ReadObject();
    UStruct *Struct = Cast<UStruct>(Property->GetOuter());
    BYTE *Buffer = (BYTE *)appAlloca(Struct->PropertiesSize);
    appMemzero(Buffer, Struct->PropertiesSize);
    GPropAddr = 0;
    Stack.Step(this, Buffer);
    GProperty = Property;
    GPropObject = this;
    if (GPropAddr)
        GPropAddr += Property->Offset;
    if (Result)
        Property->CopyCompleteValue(Result, Buffer + Property->Offset);
    for (UProperty *P = Struct->ConstructorLink; P; P = P->ConstructorLinkNext)
        P->DestroyValue(Buffer + P->Offset);
}
