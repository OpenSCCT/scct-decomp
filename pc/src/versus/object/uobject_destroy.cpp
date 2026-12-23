// uobject_destroy.cpp -- release what an object's properties and linker hold
#include "object_core.h"
#include "object_flags.h"

// UObject::SetLinker
inline void UObject::SetLinker(ULinkerLoad *InLinker, INT InLinkerIndex)
{
    if (Linker)
        Linker->ExportMap(LinkerIndex).Object = 0;
    Linker = InLinker;
    LinkerIndex = InLinkerIndex;
}

// UObject::Destroy
__declspec(noinline) void UObject::Destroy()
{
    ObjectFlags |= RF_DebugDestroy;
    for (UProperty *Property = GetClass()->ConstructorLink; Property;
         Property = Property->ConstructorLinkNext)
        Property->DestroyValue(reinterpret_cast<BYTE *>(this) + Property->Offset);
    SetLinker(0, -1);
    LinkerIndex = Outer ? Outer->Index : 0;
}

// Scaffolding for the link, not part of the unit.
void Driver_Destroy(UObject *Object)
{
    Object->UObject::Destroy();
    Object[1].UObject::Destroy();
}
