// versus_construct_object_link.cpp -- ConstructObject as link context for the Windows driver
//
// Not a unit: the function's own record is versus-vd-edc40. The driver's callers need its body in
// the link, so that they pass its arguments in the registers retail uses.
#include "versus_windows_viewport.h"

class UClass : public UObject {
public:
    BYTE unk_28[0x104 - 0x28];
    void (*ClassConstructor)(void *);
};
extern UObject *GTransientPackage;

// ConstructObject: a new object of the class, constructed in place.
__declspec(noinline) UObject *ConstructObject(UClass *Class, UObject *Outer, FName Name,
    DWORD SetFlags)
{
    if (Outer == (UObject *)-1)
        Outer = GTransientPackage;
    UObject *Result = UObject::StaticAllocateObject(Class, Outer, Name, SetFlags, 0, GError, 0, 0);
    if (Result)
        (*Class->ClassConstructor)(Result);
    return Result;
}
