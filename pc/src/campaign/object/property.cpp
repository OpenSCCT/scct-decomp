// property.cpp -- UProperty: one variable of a script class, structure or function
#include "property.h"
#include "class.h"
#include "../core/app_memory.h"
#include "../core/app_strings.h"
#include "../core/output_device.h"

// UProperty::ExportElement, 0x3e9030. Name invented. Writes one element as text.
UBOOL UProperty::ExportElement(INT ArrayElement, TCHAR *Text, BYTE *Data, INT PortFlags) const
{
    Text[0] = 0;
    ExportTextItem(Text, Data + ArrayElement * ElementSize + Offset, Data + ArrayElement * ElementSize + Offset,
                   PortFlags);
    return 1;
}

// UProperty::CopySingleValue, 0x3e9070. Copies one element.
void UProperty::CopySingleValue(void *Dest, void *Src, UObject *Obj) const
{
    appMemcpy(Dest, Src, ElementSize);
}

// UProperty::DestroyValue, 0x3e90a0. Most values own nothing.
void UProperty::DestroyValue(void *Dest) const
{
}

// UProperty::CopyCompleteValue, 0x3e90b0. Copies all elements.
void UProperty::CopyCompleteValue(void *Dest, void *Src, UObject *Obj) const
{
    for (INT i = 0; i < ArrayDim; i++)
        CopySingleValue((BYTE *)Dest + i * ElementSize, (BYTE *)Src + i * ElementSize, Obj);
}

// UProperty::UProperty, 0x3e9fa0. Joins the property to the class whose StaticConstructor describes
// a C++ member with it.
UProperty::UProperty(ECppProperty, INT InOffset, const TCHAR *InCategory, DWORD InFlags,
                     const TCHAR *Text5)
    : UField(0), ArrayDim(1), PropertyFlags(InFlags), Category(InCategory), unk_40(Text5), Offset(InOffset),
      NextRef(0)
{
    GetOuterUField()->AddCppProperty(this);
}

// UProperty::Serialize, 0x3ea000. Reads or writes the property itself. The place of the value is
// found anew after loading.
void UProperty::Serialize(FArchive &Ar)
{
    UField::Serialize(Ar);
    Ar << ArrayDim << PropertyFlags;
    Ar << Category << unk_40;
    if (Ar.IsLoading()) {
        Offset = 0;
        ConstructorLinkNext = 0;
    }
}

// UProperty::ExportText, 0x3ea060. Writes one element as text unless it equals the default. The
// result says whether it did.
UBOOL UProperty::ExportText(INT ArrayElement, TCHAR *Text, BYTE *Data, BYTE *Delta, INT PortFlags) const
{
    Text[0] = 0;
    if (Data != Delta) {
        INT Place = Offset + ArrayElement * ElementSize;
        if (Identical(Data + Place, Delta ? Delta + Place : 0))
            return 0;
    }
    ExportTextItem(Text, Data + ArrayElement * ElementSize + Offset,
                   Delta ? Delta + ArrayElement * ElementSize + Offset : 0, PortFlags);
    return 1;
}

// UProperty::HasTextForm, 0x3ea100. Name invented. Whether the value takes part in texts: it has a
// size, it has a category or is neither native nor transient, and it is not the member Class.
UBOOL UProperty::HasTextForm() const
{
    return GetSize() && (Category != NAME_None || !(PropertyFlags & (CPF_Transient | CPF_Native)))
        && GetFName() != NAME_Class;
}

// UProperty::GetID, 0x3ea130. The number that stands for the kind of the property in a package: the
// index of its class name.
BYTE UProperty::GetID() const
{
    return GetClass()->GetFName().GetIndex();
}

// UProperty::ExportCpp, 0x3ed390. Writes the C++ declaration of the variable as a local, a
// parameter or a member.
void UProperty::ExportCpp(FOutputDevice &Out, UBOOL IsLocal, UBOOL IsParm, UBOOL IsStruct) const
{
    TCHAR ArrayText[80] = L"";
    if (IsParm && IsA(UStrProperty::StaticClass()) && !(PropertyFlags & CPF_OutParm))
        Out.Log(L"const ");
    ExportCppItem(Out, IsStruct);
    if (ArrayDim != 1)
        appSprintf(ArrayText, L"[%i]", ArrayDim);
    if (IsA(UBoolProperty::StaticClass())) {
        if (ArrayDim == 1 && !IsLocal && !IsParm)
            Out.Logf(L" %s%s:1", GetName(), ArrayText);
        else if (IsParm && (PropertyFlags & CPF_OutParm))
            Out.Logf(L"& %s%s", GetName(), ArrayText);
        else
            Out.Logf(L" %s%s", GetName(), ArrayText);
    } else if (IsA(UStrProperty::StaticClass())) {
        if (IsParm && ArrayDim > 1)
            Out.Logf(L"* %s", GetName());
        else if (IsParm)
            Out.Logf(L"& %s", GetName());
        else if (IsLocal)
            Out.Logf(L" %s", GetName());
        else
            Out.Logf(L"NoInit %s%s", GetName(), ArrayText);
    } else {
        if (IsParm && ArrayDim > 1)
            Out.Logf(L"* %s", GetName());
        else if (IsParm && (PropertyFlags & CPF_OutParm))
            Out.Logf(L"& %s%s", GetName(), ArrayText);
        else
            Out.Logf(L" %s%s", GetName(), ArrayText);
    }
}
