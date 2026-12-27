// array_property_text.cpp -- comparing dynamic arrays and converting them to and from text
#include "property_text.h"
#include "../lib/crt/kept_text.h"

// FSArray::Add: the unit's own copy is versus-vd-3b5e0; the property code expands it.
inline INT FSArray::Add(INT Count, INT ElementSize)
{
    INT Index = ArrayNum;
    ArrayNum += Count;
    if (!Data)
        Data = ArrayNum * ElementSize > 0
            ? GMalloc->Malloc(ArrayNum * ElementSize, FSArrayAddTag) : 0;
    else
        Data = GMalloc->Realloc(Data, ArrayNum * ElementSize, FSArrayTag);
    return Index;
}

// UArrayProperty::Identical: same count, and the same value in every item. A missing B counts as
// an empty array.
UBOOL UArrayProperty::Identical(const void *A, const void *B) const
{
    INT Num;
    BYTE *DataA;
    BYTE *DataB;
    if (PropertyFlags & CPF_CompactArray) {
        Num = ((FSArray *)A)->ArrayNum;
        if (Num != (B ? ((FSArray *)B)->ArrayNum : 0))
            return 0;
        DataA = (BYTE *)((FSArray *)A)->Data;
        BYTE *Other = B ? (BYTE *)((FSArray *)B)->Data : 0;
        DataB = Other;
    } else {
        Num = ((FArray *)A)->ArrayNum;
        if (Num != (B ? ((FArray *)B)->ArrayNum : 0))
            return 0;
        DataA = (BYTE *)((FArray *)A)->Data;
        void *Other = B ? ((FArray *)B)->Data : 0;
        DataB = (BYTE *)Other;
    }
    INT Size = Inner->ElementSize;
    if (DataB) {
        for (INT i = 0; i < Num; i++, DataA += Size, DataB += Size)
            if (!Inner->Identical(DataA, DataB))
                return 0;
    } else {
        for (INT i = 0; i < Num; i++, DataA += Size)
            if (!Inner->Identical(DataA, 0))
                return 0;
    }
    return 1;
}

// UArrayProperty::ExportTextItem
void UArrayProperty::ExportTextItem(TCHAR *Text, BYTE *Value, BYTE *Default, INT PortFlags) const
{
    *Text++ = '(';
    INT Size = Inner->ElementSize;
    BYTE *Data;
    INT Num;
    BYTE *DefaultData;
    INT DefaultNum;
    if (PropertyFlags & CPF_CompactArray) {
        Num = ((FSArray *)Value)->ArrayNum;
        Data = (BYTE *)((FSArray *)Value)->Data;
        INT OtherNum = Default ? ((FSArray *)Default)->ArrayNum : -1;
        DefaultNum = OtherNum;
        BYTE *Other = Default ? (BYTE *)((FSArray *)Default)->Data : 0;
        DefaultData = Other;
    } else {
        Num = ((FArray *)Value)->ArrayNum;
        Data = (BYTE *)((FArray *)Value)->Data;
        INT OtherNum = Default ? ((FArray *)Default)->ArrayNum : -1;
        DefaultNum = OtherNum;
        void *Other = Default ? ((FArray *)Default)->Data : 0;
        DefaultData = (BYTE *)Other;
    }
    for (INT i = 0; i < Num; i++, Data += Size, DefaultData += Size) {
        if (i > 0)
            *Text++ = ',';
        Inner->ExportTextItem(Text, Data, DefaultNum >= i ? DefaultData : 0,
                              PortFlags | PPF_Delimited);
        Text += wcslen(Text);
    }
    *Text++ = ')';
    *Text = 0;
}

// UArrayProperty::ImportText
const TCHAR *UArrayProperty::ImportText(const TCHAR *Buffer, BYTE *Data, INT PortFlags) const
{
    if (*Buffer++ != '(')
        return 0;
    INT Size = Inner->ElementSize;
    if (PropertyFlags & CPF_CompactArray) {
        FSArray *Array = (FSArray *)Data;
        Array->Empty();
        while (*Buffer != ')') {
            INT Index = Array->Add(1, Size);
            appMemzero((BYTE *)Array->Data + Index * Size, Size);
            BYTE *Items = (BYTE *)Array->Data;
            Buffer = Inner->ImportText(Buffer, Items + Index * Size, PortFlags | PPF_Delimited);
            if (!Buffer)
                return 0;
            if (*Buffer != ',')
                break;
            Buffer++;
        }
    } else {
        FArray *Array = (FArray *)Data;
        Array->ArrayNum = 0;
        if (Array->Data) {
            GMalloc->Free(Array->Data);
            Array->Data = 0;
            Array->ArrayMax = 0;
        }
        while (*Buffer != ')') {
            INT Index = Array->Add(1, Size);
            appMemzero((BYTE *)Array->Data + Index * Size, Size);
            BYTE *Items = (BYTE *)Array->Data;
            Buffer = Inner->ImportText(Buffer, Items + Index * Size, PortFlags | PPF_Delimited);
            if (!Buffer)
                return 0;
            if (*Buffer != ',')
                break;
            Buffer++;
        }
    }
    if (*Buffer++ != ')')
        return 0;
    return Buffer;
}
