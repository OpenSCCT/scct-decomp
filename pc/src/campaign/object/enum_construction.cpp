// enum_construction.cpp -- an enumeration without names
#include "conditional_destroy.h"

// VIEW: part of UEnum, to be joined with field.h
class UListedEnum : public UField {
public:
    UListedEnum() {}
    UListedEnum(UStruct *InSuper);
    virtual ~UListedEnum() { ConditionalDestroy(); }
    static void InternalConstructor(void *Place);
    void Serialize(FArchive &Ar);                       // 0x3dbf70

    TSArray<FName> Names;
};

// UEnum::UEnum (0x3dc8a0): an enumeration that extends another one
UListedEnum::UListedEnum(UStruct *InSuper) : UField(InSuper) {}

// UEnum::InternalConstructor (0x3dcd90): over memory that holds the defaults of the class. The constructor that it uses
// is at 0x3dc590.
void UListedEnum::InternalConstructor(void *Place)
{
    new(Place) UListedEnum;
}
