// versus_uobject_destroy.cpp -- release what an object's properties and linker hold
#include "versus_core_object.h"

// UObject::SetLinker
inline void UObject::SetLinker(ULinkerLoad *Linker, INT LinkerIndex)
{
    if (_Linker)
        _Linker->ExportMap(_LinkerIndex).Object = 0;
    _Linker = Linker;
    _LinkerIndex = LinkerIndex;
}

// UObject::Destroy
__declspec(noinline) void UObject::Destroy()
{
    ObjectFlags |= RF_DebugDestroy;
    for (UProperty *Property = GetClass()->ConstructorLink; Property;
         Property = Property->ConstructorLinkNext)
        Property->DestroyValue(reinterpret_cast<BYTE *>(this) + Property->Offset);
    SetLinker(0, -1);
    _LinkerIndex = Outer ? Outer->Index : 0;
}

// Scaffolding for the link, not part of the unit.
void Driver_Destroy(UObject *Object)
{
    Object->UObject::Destroy();
    Object[1].UObject::Destroy();
}
