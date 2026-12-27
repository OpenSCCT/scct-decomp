// object_allocate.cpp -- makes room for a new object, or takes over one of the same name

#include "struct_linking.h"
#include "../classes/object_globals.h"
#include "object_flags.h"
#include "package.h"

enum {
    CLASS_Abstract = 0x1,
    CLASS_Transient = 0x8,
    CLASS_PerObjectConfig = 0x400
};

FName MakeUniqueObjectName(UObject *Outer, UClass *Class);

inline INT GetObjectHash(FName Name)
{
    return Name.Index & 4095;
}

// UObject::StaticAllocateObject
UObject *UObject::StaticAllocateObject(UClass *ObjectClass, UObject *InOuter, FName InName,
    DWORD SetFlags, UObject *Template, FOutputDevice *Error, UObject *Ptr, UObject *SuperObject)
{
    if (!ObjectClass) {
        Error->Logf(L"Empty class for object %s", *InName);
        return 0;
    }
    if (ObjectClass->GetIndex() == -1 && GRegistrationDepth == 0) {
        Error->Logf(L"Unregistered class for %s", *InName);
        return 0;
    }
    if (ObjectClass->ClassFlags & CLASS_Abstract) {
        Error->Logf(L"Can't create object %s: class %s is abstract", *InName,
            ObjectClass->GetName());
        return 0;
    }
    if (!InOuter) {
        if (ObjectClass != UPackage::StaticClass()) {
            Error->Logf(L"Object is not packaged: %s %s", ObjectClass->GetName(), *InName);
            return 0;
        }
    } else {
        UClass *Within = ObjectClass->ClassWithin;
        if (!InOuter->IsKindOfClass(Within)) {
            Error->Logf(L"Object %s %s created in %s instead of %s", ObjectClass->GetName(),
                *InName, InOuter->GetClass()->GetName(), Within->GetName());
            return 0;
        }
    }

    UObject *Object = 0;
    if (InName == NAME_None)
        InName = MakeUniqueObjectName(InOuter, ObjectClass);
    else
        Object = StaticFindObject(ObjectClass, InOuter, NAME_None, NAME_None, InName, 0);

    if (GShowConflicts && InName != NAME_None) {
        // Retail walks the name's bin twice; what it did on the way is compiled out.
        UObject *Hash;
        for (Hash = GObjHash[GetObjectHash(InName)]; Hash; Hash = Hash->HashNext)
            ;
        for (Hash = GObjHash[GetObjectHash(InName)]; Hash; Hash = Hash->HashNext)
            ;
    }

    UClass *Class = Cast<UClass>(Object);
    INT Index = -1;
    UClass *ClassWithin = 0;
    DWORD ClassFlags = 0;
    void (*ClassConstructor)(void *) = 0;
    if (!Object) {
        FNameEntry *Entry = FName::Names(InName.Index);
        Object = Ptr ? Ptr
            : (UObject *)GMalloc->Malloc(ObjectClass->GetPropertiesSize(), Entry->Name);
    } else {
        // Destroy the object of that name and build the new one in its place.
        SetFlags |= Object->ObjectFlags & (RF_PerObjectLocalized | RF_Native | RF_Marked);
        Index = Object->Index;
        if (Class) {
            ClassWithin = Class->ClassWithin;
            ClassFlags = Class->ClassFlags & CLASS_Abstract;
            ClassConstructor = Class->ClassConstructor;
        }
        Object->~UObject();
        GObjAvailable.FArray::Remove(GObjAvailable.Num() - 1, 1, sizeof(INT));
    }

    if (ObjectClass->ClassFlags & CLASS_Transient)
        SetFlags |= RF_Transient;
    Object->Index = -1;
    Object->HashNext = 0;
    Object->StateFrame = 0;
    Object->Linker = 0;
    Object->LinkerIndex = -1;
    Object->Outer = InOuter;
    Object->ObjectFlags = SetFlags;
    Object->Name = InName;
    Object->Class = ObjectClass;
    InitProperties((BYTE *)Object, ObjectClass->GetPropertiesSize(), ObjectClass,
        (BYTE *)Template, ObjectClass->GetPropertiesSize(),
        (SetFlags & RF_NeedLoad) ? 0 : Object, SuperObject);
    Object->AddObject(Index);
    if (ObjectClass->ClassFlags & CLASS_PerObjectConfig) {
        Object->LoadConfig();
        Object->LoadLocalized();
    }
    if (Class) {
        Class->ClassWithin = ClassWithin;
        Class->ClassFlags |= ClassFlags;
        Class->ClassConstructor = ClassConstructor;
    }
    return Object;
}

// Scaffolding for the link, not part of the unit.
void *operator new(unsigned int, UObject *Outer, UClass *Class)
{
    return UObject::StaticAllocateObject(Class, Outer, NAME_None, 0, 0, GNull, 0, 0);
}

// The body follows the unit object-add-object. Never a unit of its own; its one retail caller is
// StaticAllocateObject.

// UObject::AddObject
__declspec(noinline) void UObject::AddObject(INT InIndex)
{
    if (InIndex == -1) {
        if (GObjAvailable.Num()) {
            InIndex = GObjAvailable(GObjAvailable.Num() - 1);
            GObjAvailable.FArray::Remove(GObjAvailable.Num() - 1, 1, sizeof(INT));
        } else
            InIndex = GObjObjects.Add();
    }
    GObjObjects(InIndex) = this;
    Index = InIndex;
    INT Bin = GetObjectHash(Name);
    HashNext = GObjHash[Bin];
    GObjHash[Bin] = this;
}
