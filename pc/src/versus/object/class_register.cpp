// class_register.cpp -- prepares a class that C++ code declared

#include "struct_linking.h"
#include "../core/array_free.h"

extern "C" void *__cdecl memset(void *Dest, int Value, unsigned int Count);

// UClass::Register
void UClass::Register()
{
    UObject::Register();
    if (SuperField)
        SuperField->ConditionalRegister();
    FriendlyName = GetFName();

    // The default object: the class object's own vtable, then the defaults it inherits.
    INT Size = GetPropertiesSize();
    Defaults.FArray::Empty(sizeof(BYTE), Size);
    Defaults.Add(GetPropertiesSize());
    UObject *Default = GetDefaultObject();
    memset(Default, 0, sizeof(UObject));
    *(void **)Default = *(void **)this;
    Default->Class = this;
    Default->Index = -1;
    InitProperties((BYTE *)Default, GetPropertiesSize(), GetSuperClass(), 0, 0, 0, 0);
    if (!GetSuperClass() || GetSuperClass()->ClassStaticConstructor != ClassStaticConstructor)
        (GetDefaultObject()->*ClassStaticConstructor)();
    if (GetSuperClass())
        ClassFlags |= GetSuperClass()->ClassFlags & CLASS_Inherit;

    FArchive ArDummy;
    Link(ArDummy, 0);
    GetDefaultObject()->LoadConfig();
    GetDefaultObject()->LoadLocalized();
}

// Scaffolding for the link, not part of the unit.
void *operator new(unsigned int);
void Escape(void *);
void Driver_ClassRegister()
{
    Escape(::new UClass);
}
