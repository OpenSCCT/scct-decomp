// vm_bytecode_natives.cpp -- functions at file offsets 0x3ed920 to 0x3f4f10.

#include "script_frame_partial.h"
#include "../object/property_partial.h"
#include "../core/containers_partial.h"
#include "script_globals.h"
#include "../object/class_partial.h"

// UObject::execBoolVariable
// Executes the variable expression that follows, then reads the property's bit.
void UObject::execBoolVariable(FFrame &Stack, RESULT_DECL)
{
    BYTE B = *Stack.Code++;
    UBoolProperty *Property = *(UBoolProperty **)Stack.Code;
    (this->*GNatives[B])(Stack, 0);
    GProperty = Property;
    GPropObject = this;
    if (Result)
        *(DWORD *)Result = (GPropAddr && (*(DWORD *)GPropAddr & Property->BitMask)) ? 1 : 0;
}

// UObject::execNothing
void UObject::execNothing(FFrame &Stack, RESULT_DECL)
{
}

// UObject::execEndFunctionParms
// Steps back onto the end-of-parameters token so that the caller's P_FINISH consumes it.
void UObject::execEndFunctionParms(FFrame &Stack, RESULT_DECL)
{
    GPropObject = 0;
    Stack.Code--;
}

// UObject::execEqualEqual_NameName
void UObject::execEqualEqual_NameName(FFrame &Stack, RESULT_DECL)
{
    P_GET_NAME(A);
    P_GET_NAME(B);
    P_FINISH;
    *(DWORD *)Result = A == B;
}

// UObject::execNotEqual_NameName
void UObject::execNotEqual_NameName(FFrame &Stack, RESULT_DECL)
{
    P_GET_NAME(A);
    P_GET_NAME(B);
    P_FINISH;
    *(DWORD *)Result = A != B;
}

// UObject::execEqualEqual_ObjectObject
void UObject::execEqualEqual_ObjectObject(FFrame &Stack, RESULT_DECL)
{
    P_GET_OBJECT(UObject, A);
    P_GET_OBJECT(UObject, B);
    P_FINISH;
    *(DWORD *)Result = A == B;
}

// UObject::execNotEqual_ObjectObject
void UObject::execNotEqual_ObjectObject(FFrame &Stack, RESULT_DECL)
{
    P_GET_OBJECT(UObject, A);
    P_GET_OBJECT(UObject, B);
    P_FINISH;
    *(DWORD *)Result = A != B;
}

// UObject::execIterator
void UObject::execIterator(FFrame &Stack, RESULT_DECL)
{
}

// UObject::execLocalVariable
// Addresses a local variable of the executing function and copies its value to Result.
void UObject::execLocalVariable(FFrame &Stack, RESULT_DECL)
{
    GProperty = (UProperty *)Stack.ReadObject();
    GPropAddr = Stack.Locals + GProperty->Offset;
    GPropObject = 0;
    if (Result)
        GProperty->CopyCompleteValue(Result, GPropAddr);
}

// UObject::execDynArrayLength
// Reads the length of a dynamic array; without a Result the script is assigning the length,
// which the interpreter records in a flag.
void UObject::execDynArrayLength(FFrame &Stack, RESULT_DECL)
{
    GProperty = 0;
    Stack.Step(this, 0);
    GPropObject = this;
    if (GPropAddr)
    {
        FArray *Array = (FArray *)GPropAddr;
        if (!Result)
            GUnk_11230574 |= 1;
        else
            *(INT *)Result = Array->ArrayNum;
    }
}

// UObject::execNativeParm
// Copies a parameter of the executing function to Result.
void UObject::execNativeParm(FFrame &Stack, RESULT_DECL)
{
    UProperty *Property = (UProperty *)Stack.ReadObject();
    if (Result)
    {
        GPropAddr = Stack.Locals + Property->Offset;
        GPropObject = 0;
        Property->CopyCompleteValue(Result, Stack.Locals + Property->Offset);
    }
}

// UObject::execFinalFunction
// Calls the function whose object the bytecode names, without a virtual lookup.
void UObject::execFinalFunction(FFrame &Stack, RESULT_DECL)
{
    CallFunction(Stack, Result, (UFunction *)Stack.ReadObject());
}

// UObject::execDynamicCast
void UObject::execDynamicCast(FFrame &Stack, RESULT_DECL)
{
    UClass *Class = (UClass *)Stack.ReadObject();
    P_GET_OBJECT(UObject, Castee);
    *(UObject **)Result = (Castee && Castee->IsA(Class)) ? Castee : 0;
}

// UObject::execMetaCast: Castee when it is a class derived from MetaClass, otherwise none
void UObject::execMetaCast(FFrame &Stack, RESULT_DECL)
{
    UClass *MetaClass = (UClass *)Stack.ReadObject();
    P_GET_OBJECT(UObject, Castee);
    *(UObject **)Result = (Castee && Castee->IsA(UClass::StaticClass())
                           && ((UClass *)Castee)->IsChildOf(MetaClass)) ? Castee : 0;
}
