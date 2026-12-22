// versus_struct_serialize_tagged.cpp -- a structure's property values, each behind its own tag

#include "versus_property_tag.h"

enum {
    CPF_1000 = 0x1000,              // never stored
    CPF_Transient = 0x2000,
    CPF_20000000 = 0x20000000       // stored by neither saves nor transactions
};

inline INT appStricmp(const TCHAR *A, const TCHAR *B)
{
    return _wcsicmp(A, B);
}

inline FArchive &operator<<(FArchive &Ar, BYTE &Value)
{
    Ar.Serialize(&Value, sizeof(Value));
    return Ar;
}

// UProperty::ShouldSerializeValue
inline UBOOL ShouldSerializeValue(const UProperty *Property, const FArchive &Ar)
{
    UBOOL bSkip = (Property->PropertyFlags & CPF_1000)
        || ((Property->PropertyFlags & CPF_Transient) && Ar.IsPersistent())
        || ((Property->PropertyFlags & CPF_20000000) && (Ar.IsSaving() || Ar.IsTrans()));
    return !bSkip;
}

// FAKEMATCH: the copy the compiler kept out of line of ShouldSerializeValue; the original has one
// function, which the compiler inlined at the other call.
__declspec(noinline) UBOOL ShouldSerializeValueCall(const UProperty *Property, const FArchive &Ar)
{
    return ShouldSerializeValue(Property, Ar);
}

// FAKEMATCH: likewise the copy of FPropertyTag::SerializeTaggedProperty kept out of line.
void FPropertyTag::SerializeTaggedPropertyCall(FArchive &Ar, UProperty *Property, BYTE *Value,
    INT MaxReadBytes)
{
    SerializeTaggedProperty(Ar, Property, Value, MaxReadBytes, 0);
}

// UStruct::SerializeTaggedProperties
void UStruct::SerializeTaggedProperties(FArchive &Ar, BYTE *Data, UClass *DefaultsClass)
{
    BYTE *Defaults = 0;
    INT DefaultsCount = 0;
    if (DefaultsClass) {
        Defaults = &DefaultsClass->Defaults(0);
        DefaultsCount = DefaultsClass->Defaults.Num();
    }

    if (Ar.IsLoading()) {
        for (;;) {
            UBOOL bLoadValue = 0;
            INT Start = 0;
            FPropertyTag Tag;
            Ar << Tag;
            if (Tag.Name == NAME_None)
                break;

            UProperty *Property;
            for (Property = PropertyLink; Property; Property = Property->PropertyLinkNext)
                if (Property->GetFName() == Tag.Name)
                    break;
            if (Property) {
                // An element of a dynamic array.
                if (Tag.Type != NAME_ArrayProperty && Property->IsA(UArrayProperty::StaticClass())
                    && ((UArrayProperty *)Property)->Inner->GetID() == Tag.Type) {
                    UProperty *Inner = ((UArrayProperty *)Property)->Inner;
                    FArray *Array = (FArray *)(Data + Property->Offset);
                    if (Array->Num() <= Tag.ArrayIndex)
                        Array->AddZeroed(Inner->ElementSize, Tag.ArrayIndex - Array->Num() + 1);
                    Tag.SerializeTaggedProperty(Ar, Inner,
                        (BYTE *)Array->Data + Tag.ArrayIndex * Inner->ElementSize, 0, 0);
                    continue;
                }

                // A byte that has become a floating-point number.
                if (Tag.Type == NAME_ByteProperty && Property->GetID() == NAME_FloatProperty) {
                    BYTE Value;
                    Ar << Value;
                    *(float *)(Data + Property->Offset + Tag.ArrayIndex * Property->ElementSize)
                        = Value;
                    continue;
                }

                if (Tag.Type == Property->GetID() && Tag.ArrayIndex < Property->ArrayDim
                    && (Tag.Type != NAME_StructProperty
                        || Tag.ItemName == ((UStructProperty *)Property)->Struct->GetFName())) {
                    if (ShouldSerializeValueCall(Property, Ar))
                        bLoadValue = 1;
                    else
                        // The comparison's result guarded a message that retail does not have.
                        appStricmp(*Tag.Name, L"XLevel");
                }
            }

            if (!bLoadValue) {
                // Step over a value that has no place here.
                appStricmp(*Tag.Name, L"XLevel");
                for (INT i = 0; i < Tag.Size; i++) {
                    BYTE Skipped;
                    Ar << Skipped;
                }
            } else {
                Start = Ar.Tell();
                Tag.SerializeTaggedPropertyCall(Ar, Property,
                    Data + Property->Offset + Tag.ArrayIndex * Property->ElementSize, Tag.Size);
                if (Ar.Ver() < 118) {
                    INT Used = Ar.Tell() - Start;
                    if (Used != Tag.Size)
                        Ar.Seek(Start + Tag.Size);
                }
            }
        }
    } else {
        for (TFieldIterator<UProperty> It(this); It; ++It) {
            if (ShouldSerializeValue(*It, Ar)) {
                for (INT Index = 0; Index < It->ArrayDim; Index++) {
                    INT Offset = It->Offset + Index * It->ElementSize;
                    if ((!IsA(UClass::StaticClass()) && !Defaults)
                        || !It->Matches(Data, Offset + It->ElementSize <= DefaultsCount ? Defaults : 0,
                               Index)) {
                        FPropertyTag Tag(Ar, *It, Index, Data + Offset);
                        Ar << Tag;
                        Tag.SerializeTaggedProperty(Ar, *It, Data + Offset, 0, 0);
                    }
                }
            }
        }
        FName End(NAME_None);
        Ar << End;
    }
}

// Scaffolding for the link, not part of the unit.
void *operator new(unsigned int);
void Escape(void *);
void Driver_StructSerializeTagged()
{
    Escape(new UStruct);
}
