// versus_process_internal.cpp -- calls a script function on an object and runs its bytecode body
#include "versus_build.h"
#include "versus_process_internal.h"
#include "versus_app_memzero.h"

extern "C" void *__cdecl _alloca(unsigned int Size);
#define appAlloca(Size) (((Size) == 0) ? 0 : _alloca(((Size) + 7) & ~7))

void appMemcpy(void *Dest, const void *Src, INT Count);

// guess: cleared while script calls are not allowed.
extern UBOOL GIsScriptable;

// guess: UObject::execStructMember. Evaluates a structure expression into a stack buffer and
// copies one member of it into Result.
void UObject::execStructMember(FFrame &Stack, RESULT_DECL)
{
    UProperty *Property = (UProperty *)Stack.ReadObject();
    UStruct *Struct = (UStruct *)Property->Outer;
    BYTE *Buffer = (BYTE *)appAlloca(Struct->PropertiesSize);
    appMemzero(Buffer, Struct->PropertiesSize);

    GPropAddr = 0;
    Stack.Step(this, Buffer);

    GProperty = Property;
    GPropObject = this;
    if (GPropAddr)
        GPropAddr += Property->Offset;
    if (Result)
        Property->CopyCompleteValue(Result, Buffer + Property->Offset, 0);
    for (UProperty *P = Struct->ConstructorLink; P; P = P->ConstructorLinkNext)
        P->DestroyValue(Buffer + P->Offset);
}

// guess: UObject::CallFunction. Calls a native directly; otherwise evaluates the arguments into
// a new frame, runs the body, copies the out parameters back and destroys the locals.
void UObject::CallFunction(FFrame &Stack, RESULT_DECL, UFunction *Function)
{
    UBOOL SkipIt = 0;
    if (Function->FunctionFlags & FUNC_Native) {
        BYTE Buffer[1024];
        if (!ProcessRemoteFunction(Function, Buffer, &Stack)) {
            (this->*Function->Func)(Stack, Result);
            return;
        }
        SkipIt = 1;
    }

    BYTE *Frame = (BYTE *)appAlloca(Function->PropertiesSize);
    appMemzero(Frame, Function->PropertiesSize);
    FFrame NewStack(this, Function, 0, Frame);
    FOutParmRec Outs[MAX_FUNC_PARMS], *Out = Outs;
    for (UProperty *Property = Function->Children; *Stack.Code != EX_EndFunctionParms;
         Property = Property->Next) {
        GPropAddr = 0;
        GPropObject = 0;
        BYTE *Param = NewStack.Locals + Property->Offset;
        Stack.Step(Stack.Object, Param);
        if ((Property->PropertyFlags & CPF_OutParm) && GPropAddr) {
            Out->PropAddr = GPropAddr;
            Out->Property = Property;
            Out++;
            if (GPropObject)
                GPropObject->NetDirty(GProperty);
        }
    }
    Stack.Code++;

    if (!SkipIt)
        ProcessInternal(NewStack, Result);

    while (--Out >= Outs)
        Out->Property->CopyCompleteValue(Out->PropAddr,
                                         NewStack.Locals + Out->Property->Offset, 0);

    for (UProperty *Destruct = Function->ConstructorLink; Destruct;
         Destruct = Destruct->ConstructorLinkNext)
        Destruct->DestroyValue(NewStack.Locals + Destruct->Offset);
}

// guess: UObject::ProcessInternal. Runs the function's statements up to the return token, then
// evaluates the return expression into Result. A singular function does not re-enter.
void UObject::ProcessInternal(FFrame &Stack, RESULT_DECL)
{
    DWORD SingularFlag = Stack.Node->FunctionFlags & FUNC_Singular;
    if (!ProcessRemoteFunction(Stack.Node, Stack.Locals, 0)
        && IsProbing(Stack.Node->GetFName())
        && !(ObjectFlags & SingularFlag)) {
        ObjectFlags |= SingularFlag;
        BYTE Buffer[1024];
        // 12 bytes: the size of the largest value a statement leaves here that must start empty
        appMemzero(Buffer, 12);
        while (*Stack.Code != EX_Return)
            Stack.Step(Stack.Object, Buffer);
        Stack.Code++;
        Stack.Step(Stack.Object, Result);
        ObjectFlags &= ~SingularFlag;
    }
}

// guess: UObject::ProcessEvent. Builds a frame on the stack, copies the parameters into its
// locals, runs the function, copies the parameters back and destroys the other locals.
void UObject::ProcessEvent(UFunction *Function, void *Parms, void *Result)
{
    if (!GIsScriptable
        || !IsProbing(Function->GetFName())
        || IsPendingKill()
        || ((Function->FunctionFlags & FUNC_Native)
            && ProcessRemoteFunction(Function, Parms, 0)))
        return;

    FFrame NewStack(this, Function, 0, appAlloca(Function->PropertiesSize));
    appMemcpy(NewStack.Locals, Parms, Function->ParmsSize);
    appMemzero(NewStack.Locals + Function->ParmsSize,
               Function->PropertiesSize - Function->ParmsSize);

    (this->*Function->Func)(NewStack, NewStack.Locals + Function->ReturnValueOffset);

    appMemcpy(Parms, NewStack.Locals, Function->ParmsSize);

    for (UProperty *P = Function->ConstructorLink; P; P = P->ConstructorLinkNext)
        if (P->Offset >= Function->ParmsSize)
            P->DestroyValue(NewStack.Locals + P->Offset);
}

// FAKEMATCH: the original defines UObject::IsProbing once, at file offset 0x40450, which is
// before both callers in the image (unit versus-vd-40450 holds its matched source). The
// bytes of ProcessInternal and ProcessEvent come out only when the compiler has this
// definition in the same unit after the callers: without it ProcessInternal reloads `this`
// after the call instead of keeping it in EDI, and with it placed first two scratch registers
// swap. The original arrangement (unit order, or link-time code generation with the
// definition in another object) is open.
UBOOL UObject::IsProbing(FName ProbeName)
{
    return ProbeName.Index < NAME_PROBEMIN
        || ProbeName.Index >= NAME_PROBEMAX
        || !StateFrame
        || (StateFrame->ProbeMask & ((QWORD)1 << (ProbeName.Index - NAME_PROBEMIN)));
}
