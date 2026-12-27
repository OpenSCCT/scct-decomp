// system_construct.cpp -- the allocation and the construction of the USystem object
#include "../build.h"
#include "subsystem_includes.h"
#include "../core/exec.h"
#include "../core/output_device.h"
#include "subsystem_construct.h"
#include "system_object.h"

class FOutputDevice;

UObject *StaticAllocateObject(UClass *Class, UObject *Outer, FName Name, DWORD Flags,
                              UObject *Template, FOutputDevice *Error, UObject *Ptr,
                              UObject *SubobjectRoot);

// USystem::USystem
__declspec(noinline) USystem::USystem()
{
}

// USystem::operator new
__declspec(noinline) void *USystem::operator new(unsigned int Size, UObject *Outer, FName Name, DWORD Flags)
{
    return StaticAllocateObject(&PrivateStaticClass, Outer, Name, Flags, 0, GError, 0, 0);
}

// Scaffolding for the link, not part of the unit.
USystem *Driver_cb60()
{
    return new (UObject::GObjTransientPkg, NAME_None, 0) USystem;
}
