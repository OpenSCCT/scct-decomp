// object_property.cpp -- UObjectProperty and UClassProperty: a reference to an object or to a class
#include "property.h"
#include "class.h"
#include "property_text.h"
#include "../core/align.h"
#include "../core/app_strings.h"
#include "../core/app_text.h"
#include "../core/output_device.h"
#include "../core/feedback_context.h"

// UObjectProperty::CleanupDestroyed, 0x3e9550. Gives up the references to destroyed objects in a
// value.
void UObjectProperty::CleanupDestroyed(BYTE *Data) const
{
    for (INT i = 0; i < ArrayDim; i++) {
        UObject *&Object = *(UObject **)(Data + i * ElementSize);
        if (Object && Object->IsPendingKill()) {
            Object->Modify();
            Object = 0;
        }
    }
}

// UObjectProperty::CopySingleValue, 0x3e95a0. Copies one element.
void UObjectProperty::CopySingleValue(void *Dest, void *Src, UObject *Obj) const
{
    *(UObject **)Dest = *(UObject **)Src;
}

// UObjectProperty::Identical, 0x3e95b0. Whether two values are equal. No second value counts as the
// empty one.
UBOOL UObjectProperty::Identical(const void *A, const void *B) const
{
    return *(UObject **)A == (B ? *(UObject **)B : 0);
}

// UObjectProperty::SerializeItem, 0x3e95f0. Reads or writes one value.
void UObjectProperty::SerializeItem(FArchive &Ar, void *Value, INT MaxReadBytes) const
{
    Ar << *(UObject **)Value;
}

// UObjectProperty::ExportCppItem, 0x3e9610. Writes the name of the C++ type.
void UObjectProperty::ExportCppItem(FOutputDevice &Out, UBOOL IsStruct) const
{
    Out.Logf(L"class %s*", PropertyClass->GetNameCPP());
}

// The answer of UObjectProperty::ImportText for a name without an object, 0x3e9640, name invented:
// nothing. With -WARNRESOLVE on the command line the log gets a warning.
const TCHAR *ObjectNotResolved(const TCHAR *Name)
{
    if (ParseParam(appCmdLine(), L"WARNRESOLVE"))
        GWarn->Logf(NAME_Warning, L"ImportText: Could not resolve UObject %s", Name);
    return 0;
}

// UObjectProperty::Link, 0x3ea4f0. Sets size and place. An object that is made with its owner needs
// construction; what flag 0x40000 means is open.
void UObjectProperty::Link(FArchive &Ar, UProperty *Previous)
{
    ElementSize = sizeof(UObject *);
    Offset = Align(GetOuterUField()->GetPropertiesSize(), sizeof(UObject *));
    if ((PropertyFlags & 0x40000) && (PropertyFlags & CPF_ExportObject))
        PropertyFlags |= CPF_NeedCtorLink;
}

// UObjectProperty::CopyCompleteValue, 0x3ea530. Copies the references. Where the objects belong to
// Obj it makes a copy of each object for it.
void UObjectProperty::CopyCompleteValue(void *Dest, void *Src, UObject *Obj) const
{
    UObject **DestValue = (UObject **)Dest;
    UObject **SrcValue = (UObject **)Src;
    if ((PropertyFlags & CPF_NeedCtorLink) && Obj) {
        for (INT i = 0; i < ArrayDim; i++) {
            if (SrcValue[i]) {
                UClass *ObjectClass = SrcValue[i]->GetClass();
                DestValue[i] = StaticConstructObject(ObjectClass, Obj);
                InitProperties((BYTE *)DestValue[i], ObjectClass->GetPropertiesSize(), ObjectClass,
                               (BYTE *)SrcValue[i], ObjectClass->GetPropertiesSize(), DestValue[i], 1);
            } else {
                DestValue[i] = SrcValue[i];
            }
        }
    } else {
        for (INT i = 0; i < ArrayDim; i++)
            DestValue[i] = SrcValue[i];
    }
}

// UObjectProperty::Serialize, 0x3ea610. Reads or writes the property itself.
void UObjectProperty::Serialize(FArchive &Ar)
{
    UProperty::Serialize(Ar);
    Ar << (UObject *&)PropertyClass;
}

// UClassProperty::Serialize, 0x3ea630. Reads or writes the property itself.
void UClassProperty::Serialize(FArchive &Ar)
{
    UProperty::Serialize(Ar);
    Ar << (UObject *&)PropertyClass;
    Ar << (UObject *&)MetaClass;
}

// UClassProperty::GetID, 0x3eaf50. Classes are stored under the number of object properties.
BYTE UClassProperty::GetID() const
{
    return NAME_ObjectProperty;
}

// UObjectProperty::ExportTextItem, 0x3eb680. Writes class'path of the object, or None.
void UObjectProperty::ExportTextItem(TCHAR *Text, BYTE *Value, BYTE *Default, INT PortFlags) const
{
    UObject *Object = *(UObject **)Value;
    if (Object)
        appSprintf(Text, L"%s'%s'", Object->GetClass()->GetName(), Object->GetPathName());
    else
        appStrcpy(Text, L"None");
}

// UObjectProperty::ImportText, 0x3eb6d0. Reads None, the name of an object or class'name'. An
// object of a named class is loaded if need be.
const TCHAR *UObjectProperty::ImportText(const TCHAR *Buffer, BYTE *Data, INT PortFlags) const
{
    TCHAR Temp[1024], Other[1024], Rest[1024];
    Buffer = ReadToken(Buffer, Temp, 1024, 1);
    if (!Buffer)
        return 0;
    if (appStricmp(Temp, L"None") == 0) {
        *(UObject **)Data = 0;
    } else {
        appStrncpy(Rest, Buffer, 1024);
        while (*Buffer == ' ')
            Buffer++;
        if (*Buffer++ != '\'') {
            *(UObject **)Data = StaticFindObject(PropertyClass, ANY_PACKAGE, Temp);
            if (!*(UObject **)Data)
                return ObjectNotResolved(Rest);
        } else {
            Buffer = ReadToken(Buffer, Other, 1024, 1);
            if (!Buffer)
                return ObjectNotResolved(Rest);
            if (*Buffer++ != '\'')
                return ObjectNotResolved(Rest);
            UClass *ObjectClass = FindObject<UClass>(ANY_PACKAGE, Temp);
            if (!ObjectClass)
                return ObjectNotResolved(Rest);
            *(UObject **)Data = StaticFindObject(ObjectClass, ANY_PACKAGE, Other);
            if (!*(UObject **)Data) {
                *(UObject **)Data = StaticLoadObject(ObjectClass, 0, Other, 0, LOAD_NoWarn, 0);
                if (!*(UObject **)Data)
                    return ObjectNotResolved(Rest);
            }
        }
    }
    return Buffer;
}

// UClassProperty::ImportText, 0x3eb9f0. Reads a class and drops it unless it descends from
// MetaClass.
const TCHAR *UClassProperty::ImportText(const TCHAR *Buffer, BYTE *Data, INT PortFlags) const
{
    const TCHAR *Result = UObjectProperty::ImportText(Buffer, Data, PortFlags);
    if (Result) {
        UClass *&Value = *(UClass **)Data;
        if ((Value && Value->GetClass() != UClass::StaticClass()) || !Value->IsChildOf(MetaClass))
            Value = 0;
    }
    return Result;
}
