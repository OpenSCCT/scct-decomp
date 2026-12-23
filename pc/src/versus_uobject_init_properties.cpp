// versus_uobject_init_properties.cpp -- an object's starting property values
#include "versus_core_class.h"
#include "versus_app_memzero.h"

// UObject::InitProperties
__declspec(noinline) void UObject::InitProperties(BYTE *Data, INT DataCount,
    UClass *DefaultsClass, BYTE *Defaults, INT DefaultsCount, UObject *DestObject,
    UObject *SuperObject)
{
    INT Inited = sizeof(UObject);

    // The object's own part is already set up: take the rest from the given or the class defaults.
    if (!Defaults && DefaultsClass && DefaultsClass->Defaults.Num()) {
        Defaults = &DefaultsClass->Defaults(0);
        DefaultsCount = DefaultsClass->Defaults.Num();
    }
    if (Defaults) {
        appMemcpy(Data + Inited, Defaults + Inited, DefaultsCount - Inited);
        Inited = DefaultsCount;
    }
    if (Inited < DataCount)
        appMemzero(Data + Inited, DataCount - Inited);

    // A copied object still takes its transient properties from its class.
    if (SuperObject) {
        BYTE *ClassDefaults = &DefaultsClass->Defaults(0);
        for (TFieldIterator<UProperty, CLASS_IsAUProperty> It(DestObject->GetClass()); It; ++It)
            if (It->PropertyFlags & CPF_Transient) {
                if (It->IsA(UBoolProperty::StaticClass()))
                    It->CopySingleValue(Data + It->Offset, ClassDefaults + It->Offset, 0);
                else
                    appMemcpy(Data + It->Offset, ClassDefaults + It->Offset, It->GetSize());
            }
    }

    // Values that own memory need copies of their own.
    if (DefaultsClass)
        for (UProperty *Property = DefaultsClass->ConstructorLink; Property;
             Property = Property->ConstructorLinkNext)
            if (Property->Offset < DefaultsCount) {
                appMemzero(Data + Property->Offset, Property->GetSize());
                Property->CopyCompleteValue(Data + Property->Offset, Defaults + Property->Offset,
                    SuperObject ? SuperObject : DestObject);
            }
}

// Scaffolding for the link, not part of the unit.
void Driver_InitProperties(BYTE *Data, INT Count, UClass *Class, UObject *Object)
{
    UObject::InitProperties(Data, Count, Class, 0, 0, Object, Object);
    UObject::InitProperties(Data + 1, Count + 1, Class, Data, Count, Object, 0);
}
