// class_default_object.cpp -- the default object of a class
#include "class.h"

// UObject::InitClassDefaultObject (0x3db8b0): makes the default object of a class from the defaults of the class it
// extends
void UObject::InitClassDefaultObject(UClass *InClass, UBOOL SetOuter)
{
    appMemset(this, 0, sizeof(UObject));
    *(void **)this = *(void **)InClass;
    Class = InClass;
    Index = -1;
    if (SetOuter)
        Outer = InClass->GetOuter();
    InitProperties((BYTE *)this, InClass->GetPropertiesSize(), InClass->GetSuperClass(), 0, 0, SetOuter ? this : 0, 0);
}
