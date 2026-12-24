// class.cpp -- UField, UStruct, UState, UFunction and UClass: storing the script structures and
// binding them to the program
#include "class.h"
#include "../core/app_strings.h"
#include "../core/app_text.h"
#include "../core/array_archive.h"
#include "../engine/editor_globals.h"
#include "../script/script_frame.h"
#include "field_iterator.h"
#include "function.h"
#include "package.h"
#include "property.h"
#include "text_buffer.h"

// UField::PostLoad: binds the field to the code of the program
void UField::PostLoad()
{
    UObject::PostLoad();
    Bind();
}

// UField::Serialize: the field it extends and the next one of its owner
void UField::Serialize(FArchive &Ar)
{
    UObject::Serialize(Ar);
    Ar << SuperField << Next;
    if (Ar.IsLoading())
        HashNext = 0;
}

// UClass::Bind: takes the constructor from the program, or else from the class it extends
void UClass::Bind()
{
    if (!ClassConstructor && (GetFlags() & RF_Native)) {
        TCHAR ProcName[256];
        appSprintf(ProcName, L"autoclass%s", GetNameCPP());
        UClass **NativeClass = (UClass **)((UPackage *)GetOuter())->GetNativeExport(ProcName, 0);
        if (NativeClass)
            ClassConstructor = (*NativeClass)->ClassConstructor;
    }
    if (!ClassConstructor && GetSuperClass()) {
        GetSuperClass()->Bind();
        ClassConstructor = GetSuperClass()->ClassConstructor;
    }
}

// UConst::Serialize: adds the text of the constant
void UConst::Serialize(FArchive &Ar)
{
    UField::Serialize(Ar);
    Ar << Value;
}

// UStruct::Destroy: frees the bytecode
void UStruct::Destroy()
{
    Script.Empty();
    UField::Destroy();
}

// UState::Destroy: frees the bytecode
void UState::Destroy()
{
    UStruct::Destroy();
}

// UClass::Destroy: frees the default object, the lists and the source text
void UClass::Destroy()
{
    Dependencies.Empty();
    if (!(ClassFlags & ClassFlag_00004000)) {
        ExitProperties((BYTE *)Defaults.Data, this);
        Defaults.Empty();
    }
    HideCategories.Empty();
    DefaultPropText = L"";
    UState::Destroy();
}

// FDependency::FDependency: a class with the checksum of its source text
FDependency::FDependency(UClass *InClass, UBOOL InDeep)
    : Class(InClass), Deep(InDeep), ScriptTextCRC(Class && Class->ScriptText ? appStrCrc(*Class->ScriptText->Text) : 0)
{
}

// UFunction::Bind: finds the code of the function, by its number or by its name
void UFunction::Bind()
{
    if (!(FunctionFlags & FUNC_Native)) {
        Func = &UObject::ProcessInternal;
    } else if (iNative) {
        Func = GNatives[iNative];
    } else {
        TCHAR ProcName[256];
        appSprintf(ProcName, L"int%sexec%s", GetOwnerClass()->GetNameCPP(), GetName());
        Native *Export = (Native *)((UPackage *)GetOwnerClass()->GetOuter())->GetNativeExport(ProcName, 1);
        if (Export)
            Func = *Export;
    }
}

// UStruct::SerializeBin: each property of a value one after another, as plain data
void UStruct::SerializeBin(FArchive &Ar, BYTE *Data, INT MaxReadBytes)
{
    for (TFieldIterator<UProperty> It(this); It; ++It) {
        if (!(It->PropertyFlags & CPF_Native) && (!(It->PropertyFlags & CPF_Transient) || !Ar.IsPersistent())
            && (!(It->PropertyFlags & CPF_NoSaveTrans) || !Ar.IsSaving()))
            for (INT i = 0; i < It->ArrayDim; i++)
                It->SerializeItem(Ar, Data + It->Offset + i * It->ElementSize, 0);
    }
}

// UStruct::Serialize: the fields, the source text and the bytecode
void UStruct::Serialize(FArchive &Ar)
{
    UField::Serialize(Ar);
    Ar << ScriptText;
    Ar << Children;
    Ar << FriendlyName;
    Ar << Line << TextPos;
    if (Ar.GetPackageVer() >= 39)
        Ar << CppText;
    INT ScriptSize = Script.Num();
    Ar << ScriptSize;
    if (Ar.IsLoading()) {
        Script.Empty(ScriptSize);
        Script.Add(ScriptSize);
    }
    INT Code = 0;
    while (Code < ScriptSize)
        SerializeExpr(Code, Ar);
    if (Ar.IsLoading())
        Link(Ar, 1);
}

// UStruct::CleanupDestroyed: gives up the references to destroyed objects in a value
void UStruct::CleanupDestroyed(BYTE *Data)
{
    if (GIsEditor) {
        for (TFieldIterator<UProperty> It(this); It; ++It)
            It->CleanupDestroyed(Data + It->Offset);
    } else {
        for (UProperty *Property = RefLink; Property; Property = Property->NextRef)
            Property->CleanupDestroyed(Data + Property->Offset);
    }
}

// UState::Serialize: adds the masks of the probe functions, the labels and the flags
void UState::Serialize(FArchive &Ar)
{
    UStruct::Serialize(Ar);
    Ar << ProbeMask << IgnoreMask;
    Ar << LabelTableOffset << StateFlags;
}

// UClass::Serialize: adds the flags, the lists of names and the default object
void UClass::Serialize(FArchive &Ar)
{
    UState::Serialize(Ar);
    Ar << ClassFlags << ClassGuid;
    Ar << Dependencies;
    Ar << HideCategories;
    Ar << ClassWithin << ClassConfigName;
    Ar << PackageImports;
    if (!(ClassFlags & ClassFlag_00004000)) {
        if (Ar.IsLoading()) {
            GetPropertiesSize();
            Defaults.Empty();
            Defaults.Add(GetPropertiesSize());
            GetDefaultObject()->InitClassDefaultObject(this);
            SerializeTaggedProperties(Ar, &Defaults(0), GetSuperClass());
            GetDefaultObject()->LoadConfig();
            GetDefaultObject()->LoadLocalized();
            unk_288 = 0;
        } else if (Ar.IsSaving()) {
            SerializeTaggedProperties(Ar, &Defaults(0), GetSuperClass());
        } else {
            Ar.CountBytes(Defaults.Num(), Defaults.Num());
            SerializeBin(Ar, &Defaults(0), 0);
        }
    }
}

// UFunction::Serialize: adds the number and the flags, and measures the parameters
void UFunction::Serialize(FArchive &Ar)
{
    UStruct::Serialize(Ar);
    Ar << iNative << OperPrecedence << FunctionFlags;
    if (Ar.IsLoading()) {
        NumParms = 0;
        ParmsSize = 0;
        ReturnValueOffset = 0xffff;
        for (UProperty *Property = Cast<UProperty>(Children); Property && (Property->PropertyFlags & CPF_Parm);
             Property = Cast<UProperty>(Property->Next)) {
            NumParms++;
            ParmsSize = Property->Offset + Property->GetSize();
            if (Property->PropertyFlags & CPF_ReturnParm)
                ReturnValueOffset = Property->Offset;
        }
    }
}

// UFunction::GetReturnProperty: the parameter that takes the return value, or 0
UProperty *UFunction::GetReturnProperty()
{
    for (TFieldIterator<UProperty> It(this); It && (It->PropertyFlags & CPF_Parm); ++It)
        if (It->PropertyFlags & CPF_ReturnParm)
            return *It;
    return 0;
}

// UField::GetOwnerClass: the class that the field lies in
UClass *UField::GetOwnerClass()
{
    UObject *Object;
    for (Object = this; Object->GetClass() != UClass::StaticClass(); Object = Object->GetOuter())
        ;
    return (UClass *)Object;
}

// UState::Link: enters its functions and states into the table of fields by name
void UState::Link(FArchive &Ar, UBOOL Props)
{
    UStruct::Link(Ar, Props);
    if (GetSuperState())
        appMemcpy(FieldHash, GetSuperState()->FieldHash, sizeof(FieldHash));
    else
        appMemzero(FieldHash, sizeof(FieldHash));
    for (TFieldIterator<UStruct> It(this); It && It->GetOuter() == this; ++It) {
        INT Hash = It->GetFName().GetIndex() & 127;
        It->HashNext = FieldHash[Hash];
        FieldHash[Hash] = *It;
    }
}
