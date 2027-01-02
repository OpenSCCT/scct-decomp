// struct_property.cpp -- UStructProperty: a script structure
#include "property.h"
#include "class.h"
#include "property_text.h"
#include "field_iterator.h"
#include "../core/align.h"
#include "../core/app_strings.h"
#include "../core/output_device.h"
#include "../core/feedback_context.h"

// UStructProperty::CleanupDestroyed, 0x3e9b50. Gives up the references to destroyed objects in a
// value.
void UStructProperty::CleanupDestroyed(BYTE *Data) const
{
    for (INT i = 0; i < ArrayDim; i++)
        Struct->CleanupDestroyed(Data + i * ElementSize);
}

// UStructProperty::ExportCppItem, 0x3e9b90. Writes the name of the C++ type.
void UStructProperty::ExportCppItem(FOutputDevice &Out, UBOOL IsStruct) const
{
    Out.Logf(L"%s", Struct->GetNameCPP());
}

// UStructProperty::DestroyValue, 0x3e9bc0. Releases what the members own.
void UStructProperty::DestroyValue(void *Dest) const
{
    for (UProperty *P = Struct->ConstructorLink; P; P = P->ConstructorLinkNext) {
        if (ArrayDim <= 0) {
            P->DestroyValue((BYTE *)Dest + P->Offset);
        } else {
            for (INT i = 0; i < ArrayDim; i++)
                P->DestroyValue((BYTE *)Dest + i * ElementSize + P->Offset);
        }
    }
}

// UStructProperty::Link, 0x3eacf0. Takes the size of the structure. Its place is a multiple of 4,
// or of 2 or 1 for a structure below 4 bytes.
void UStructProperty::Link(FArchive &Ar, UProperty *Previous)
{
    Ar.Preload(Struct);
    ElementSize = Struct->PropertiesSize;
    INT Alignment = ElementSize == 2 ? 2 : ElementSize >= 4 ? 4 : 1;
    Offset = Align(GetOuterUField()->GetPropertiesSize(), Alignment);
    if (Struct->ConstructorLink && !(PropertyFlags & CPF_Native))
        PropertyFlags |= CPF_NeedCtorLink;
}

// UStructProperty::SerializeItem, 0x3ead60. Reads or writes one value: member by member with tags,
// or as plain data for vectors, rotators and colors.
void UStructProperty::SerializeItem(FArchive &Ar, void *Value, INT MaxReadBytes) const
{
    if ((Ar.IsLoading() || Ar.IsSaving()) && Struct->GetFName() != NAME_Vector
        && Struct->GetFName() != NAME_Rotator && Struct->GetFName() != NAME_Color) {
        Struct->SerializeTaggedProperties(Ar, (BYTE *)Value, 0);
    } else {
        Ar.Preload(Struct);
        Struct->SerializeBin(Ar, (BYTE *)Value, MaxReadBytes);
    }
}

// UStructProperty::Serialize, 0x3eadd0. Reads or writes the property itself.
void UStructProperty::Serialize(FArchive &Ar)
{
    UProperty::Serialize(Ar);
    Ar << (UObject *&)Struct;
}

// UStructProperty::Identical, 0x3ecc40. Whether all members are equal.
UBOOL UStructProperty::Identical(const void *A, const void *B) const
{
    for (TFieldIterator<UProperty> It(Struct); It; ++It)
        for (INT i = 0; i < It->ArrayDim; i++) {
            INT Place = It->Offset + i * It->ElementSize;
            if (!It->Identical((BYTE *)A + Place, B ? (BYTE *)B + Place : 0))
                return 0;
        }
    return 1;
}

// UStructProperty::ExportTextItem, 0x3ecd00. Writes the members that differ from the default as
// (Name=Value,Name[1]=Value).
void UStructProperty::ExportTextItem(TCHAR *Text, BYTE *Value, BYTE *Default, INT PortFlags) const
{
    INT Count = 0;
    for (TFieldIterator<UProperty> It(Struct); It; ++It) {
        if (It->HasTextForm()) {
            for (INT Index = 0; Index < It->ArrayDim; Index++) {
                TCHAR Element[65536];
                if (It->ExportText(Index, Element, Value, Default, PPF_Delimited)) {
                    Count++;
                    if (Count == 1)
                        *Text++ = '(';
                    else
                        *Text++ = ',';
                    if (It->ArrayDim == 1)
                        Text += appSprintf(Text, L"%s=", *It->Name);
                    else
                        Text += appSprintf(Text, L"%s[%i]=", *It->Name, Index);
                    Text += appSprintf(Text, L"%s", Element);
                }
            }
        }
    }
    if (Count > 0) {
        *Text++ = ')';
        *Text++ = 0;
    }
}

// UStructProperty::ImportText, 0x3eced0. Reads members written as (Name=Value,Name[1]=Value). An
// unknown member is skipped with a warning.
const TCHAR *UStructProperty::ImportText(const TCHAR *InBuffer, BYTE *Data, INT PortFlags) const
{
    const TCHAR *Buffer = InBuffer;
    if (*Buffer++ == '(') {
        while (*Buffer != ')') {
            TCHAR Key[100];
            INT Count = 0;
            while (Count < 99 && *Buffer && *Buffer != '=' && *Buffer != '[')
                Key[Count++] = *Buffer++;
            Key[Count] = 0;
            INT Index = 0;
            if (*Buffer == '[') {
                const TCHAR *Start = ++Buffer;
                while (*Buffer >= '0' && *Buffer <= '9')
                    Buffer++;
                if (*Buffer++ != ']') {
                    GWarn->Logf(NAME_Error, L"ImportText: Illegal array element in: %s", InBuffer);
                    return 0;
                }
                Index = appAtoi(Start);
            }
            if (*Buffer++ != '=') {
                GWarn->Logf(NAME_Error, L"ImportText: Missing key name in: %s", InBuffer);
                return 0;
            }
            FName ItemName(Key, FNAME_Find);
            UBOOL Imported = 0;
            if (ItemName != NAME_None) {
                for (TFieldIterator<UProperty> It(Struct); It; ++It) {
                    UProperty *Property = *It;
                    if (Property->GetFName() == ItemName && Index >= 0 && Index < Property->ArrayDim
                        && Property->GetSize() && Property->HasTextForm()) {
                        Buffer = Property->ImportText(Buffer,
                                                      Data + Index * Property->ElementSize + Property->Offset,
                                                      PortFlags | PPF_Delimited);
                        if (!Buffer)
                            return 0;
                        Imported = 1;
                    }
                }
            }
            if (!Imported) {
                GWarn->Logf(NAME_Error, L"Unknown member %s in %s", Key, *Name);
                INT SubCount = 0;
                while (*Buffer && *Buffer != 10 && *Buffer != 13
                       && (SubCount > 0 || (*Buffer != ')' && *Buffer != ','))) {
                    if (*Buffer == '"') {
                        while (*Buffer && *Buffer != '"' && *Buffer != 10 && *Buffer != 13)
                            Buffer++;
                        if (*Buffer != '"') {
                            GWarn->Logf(NAME_Error, L"ImportText: Bad quoted string in: %s", InBuffer);
                            return 0;
                        }
                    } else if (*Buffer == '(') {
                        SubCount++;
                    } else if (*Buffer == ')') {
                        if (--SubCount < 0) {
                            GWarn->Logf(NAME_Error, L"ImportText: Bad parenthesised struct in: ", InBuffer);
                            return 0;
                        }
                    }
                    Buffer++;
                }
                if (SubCount > 0) {
                    GWarn->Logf(NAME_Error, L"ImportText: Incomplete parenthesised struct in: ", InBuffer);
                    return 0;
                }
            }
            if (*Buffer == ',') {
                Buffer++;
            } else if (*Buffer != ')') {
                GWarn->Logf(NAME_Error, L"ImportText: Bad termination in: %s", InBuffer);
                return 0;
            }
        }
        return Buffer + 1;
    }
    GWarn->Logf(NAME_Warning, L"ImportText: Struct missing '(' in: %s", InBuffer);
    return 0;
}

// UStructProperty::CopySingleValue, 0x3ed2a0. Copies member by member.
void UStructProperty::CopySingleValue(void *Dest, void *Src, UObject *Obj) const
{
    for (TFieldIterator<UProperty> It(Struct); It; ++It)
        It->CopyCompleteValue((BYTE *)Dest + It->Offset, (BYTE *)Src + It->Offset);
}
