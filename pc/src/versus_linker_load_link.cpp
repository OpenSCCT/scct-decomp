// versus_linker_load_link.cpp -- the object functions the package loader calls, linked in as
// context so that they get retail's register conventions
//
// Not a unit. The bodies are those of the units recorded at 0x15d60 and 0x1d6f0. noinline stands
// for the callers this link does not have.
#include "versus_linker_tables.h"

// UObject::SetLinker
__declspec(noinline) void UObject::SetLinker(ULinkerLoad *InLinker, INT InLinkerIndex)
{
    if (Linker)
        Linker->ExportMap(LinkerIndex).Object = 0;
    Linker = InLinker;
    LinkerIndex = InLinkerIndex;
}

// UObject::StaticConstructObject
__declspec(noinline) UObject *UObject::StaticConstructObject(UClass *InClass, UObject *InOuter,
                                                             FName InName, DWORD SetFlags,
                                                             UObject *Template,
                                                             FOutputDevice *Error,
                                                             UObject *SubobjectRoot)
{
    UObject *Result = StaticAllocateObject(InClass, InOuter, InName, SetFlags, Template, Error, 0,
                                           SubobjectRoot);
    if (Result)
        (*InClass->ClassConstructor)(Result);
    return Result;
}
