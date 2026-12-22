// versus_system_construct.cpp -- the allocation and the construction of the USystem object
#include "versus_build.h"
#include "unreal_subsystem.h"

class FOutputDevice;
extern FOutputDevice *GError;

// An object that executes console commands.
class FExec {
public:
    virtual UBOOL Exec(const TCHAR *Cmd, FOutputDevice &Ar) { return 0; }
};

// Core.System: 0x84 bytes. The object system clears the memory, so there is nothing to construct
// but the vtables.
class USystem : public USubsystem, public FExec {
public:
    __declspec(noinline) USystem() {}
    virtual ~USystem();
    virtual UBOOL Exec(const TCHAR *Cmd, FOutputDevice &Ar);
    __declspec(noinline) void *operator new(unsigned int Size, UObject *Outer, FName Name, DWORD Flags);

    static UClass PrivateStaticClass;
    BYTE unk_2c[0x84 - 0x2c];
};

UObject *StaticAllocateObject(UClass *Class, UObject *Outer, FName Name, DWORD Flags,
                              UObject *Template, FOutputDevice *Error, UObject *Ptr,
                              UObject *SubobjectRoot);

// USystem::operator new
void *USystem::operator new(unsigned int Size, UObject *Outer, FName Name, DWORD Flags)
{
    return StaticAllocateObject(&PrivateStaticClass, Outer, Name, Flags, 0, GError, 0, 0);
}

// Scaffolding for the link, not part of the unit.
extern UObject *GObjTransientPkg;
USystem *Driver_cb60()
{
    return new (GObjTransientPkg, NAME_None, 0) USystem;
}
