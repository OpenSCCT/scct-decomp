// array_natives.cpp -- script natives: elements of arrays, assignments, and the comparison of structures
#include "script_frame.h"
#include "script_globals.h"
#include "../core/app_memory.h"
#include "../object/class.h"
#include "../object/field_iterator.h"
#include "../object/property.h"

// UObject::execArrayElement: an element of a static array
void UObject::execArrayElement(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(Index);
    GProperty = 0;
    Stack.Step(this, 0);
    GPropObject = this;
    if (GProperty && GPropAddr) {
        if (Index >= GProperty->ArrayDim || Index < 0) {
            Stack.Logf(L"Accessed array out of bounds (%i/%i)", Index, GProperty->ArrayDim);
            Index = Clamp(Index, 0, GProperty->ArrayDim - 1);
        }
        GPropAddr += GProperty->ElementSize * Index;
        if (Result)
            GProperty->CopySingleValue(Result, GPropAddr);
    }
}

// UObject::execDynArrayRemove: Array.Remove(Index, Count)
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
                Stack.Logf(L"Attempt to remove element %i in an %i-element array", Index, Array->Num());
            else
                Stack.Logf(L"Attempt to remove elements %i through %i in an %i-element array", Index, Index + Count - 1,
                           Array->Num());
            Index = Clamp(Index, 0, Array->Num());
            if (Index + Count > Array->Num())
                Count = Array->Num() - Index;
        }
        for (INT i = Index + Count - 1; i >= Index; i--)
            ArrayProperty->Inner->DestroyValue((BYTE *)Array->Data + ArrayProperty->Inner->ElementSize * i);
        Array->Remove(Index, Count, ArrayProperty->Inner->ElementSize);
    }
}

// UStruct::StructCompare: whether two structures have the same values
UBOOL UStruct::StructCompare(const void *A, const void *B)
{
    for (TFieldIterator<UProperty> It(this); It; ++It)
        for (INT i = 0; i < It->ArrayDim; i++) {
            INT Place = It->Offset + i * It->ElementSize;
            if (!It->Identical((BYTE *)A + Place, B ? (BYTE *)B + Place : 0))
                return 0;
        }
    return 1;
}

// FArray::InsertZeroed: makes room for Count elements at Index, all zero. The name comes from Versus.
void FArray::InsertZeroed(INT Index, INT Count, INT ElementSize)
{
    Insert(Index, Count, ElementSize);
    appMemzero((BYTE *)Data + Index * ElementSize, Count * ElementSize);
}

// UObject::execDynArrayElement: an element of a dynamic array, which grows when the script assigns behind its end
void UObject::execDynArrayElement(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(Index);
    GProperty = 0;
    Stack.Step(this, 0);
    GPropObject = this;
    if (GProperty && GPropAddr) {
        FArray *Array = (FArray *)GPropAddr;
        UArrayProperty *ArrayProperty = (UArrayProperty *)GProperty;
        if (Index >= Array->Num() || Index < 0) {
            if (Result || Index < 0) {
                Stack.Logf(L"Accessed array '%s' out of bounds (%i/%i)", ArrayProperty->GetName(), Index,
                           Array->Num());
                GPropAddr = 0;
                GPropObject = 0;
                if (Result)
                    appMemzero(Result, ArrayProperty->Inner->ElementSize);
                return;
            }
            Array->AddZeroed(ArrayProperty->Inner->ElementSize, Index - Array->Num() + 1);
        }
        GPropAddr = (BYTE *)Array->Data + Index * ArrayProperty->Inner->ElementSize;
        if (Result)
            ArrayProperty->Inner->CopySingleValue(Result, GPropAddr);
    }
}

// UObject::execDynArrayInsert: Array.Insert(Index, Count)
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
            Stack.Logf(L"Attempt to insert %i elements at %i an %i-element array", Count, Index, Array->Num());
            Index = Clamp(Index, 0, Array->Num());
        }
        Array->InsertZeroed(Index, Count, ArrayProperty->Inner->ElementSize);
    }
}

// UObject::execLet: an assignment, also to Array.Length
void UObject::execLet(FFrame &Stack, RESULT_DECL)
{
    GPropAddr = 0;
    Stack.Step(Stack.Object, 0);
    BYTE *PropAddr = GPropAddr;
    if (!PropAddr) {
        Stack.Logf(NAME_ScriptWarning, L"Attempt to assigned variable through None");
        static BYTE Crud[sizeof(FString)];
        GPropAddr = PropAddr = Crud;
        appMemzero(PropAddr, sizeof(FString));
    }
    if (GUnk_11230574 & 1) {
        GUnk_11230574 &= ~1;
        FArray *Array = (FArray *)PropAddr;
        UArrayProperty *ArrayProperty = (UArrayProperty *)GProperty;
        P_GET_INT(NewNum);
        if (NewNum > Array->Num()) {
            Array->AddZeroed(ArrayProperty->Inner->ElementSize, NewNum - Array->Num());
        } else if (NewNum < Array->Num()) {
            for (INT i = Array->Num() - 1; i >= NewNum; i--)
                ArrayProperty->Inner->DestroyValue((BYTE *)Array->Data + ArrayProperty->Inner->ElementSize * i);
            Array->Remove(NewNum, Array->Num() - NewNum, ArrayProperty->Inner->ElementSize);
        }
    } else {
        Stack.Step(Stack.Object, PropAddr);
    }
}
