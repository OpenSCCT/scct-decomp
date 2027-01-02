// find_object.cpp -- an object by its name
#include "class.h"

// VIEW: part of UObject, to be joined with object.h
UBOOL ResolveName(UObject *&Outer, const TCHAR *&Name, UBOOL Create, UBOOL Throw);      // 0x3dfa10

// UObject::StaticFindObject (0x3dfde0): an object by name, in one package or, when the package is -1, in any
UObject *UObject::StaticFindObject(UClass *ObjectClass, UObject *InOuter, const TCHAR *InName, UBOOL ExactClass)
{
    UBOOL AnyPackage = InOuter == (UObject *)-1;
    UObject *ObjectOuter = AnyPackage ? 0 : InOuter;
    if (!ResolveName(ObjectOuter, InName, 0, 0))
        return 0;
    FName ObjectName(InName, FNAME_Find);
    if (ObjectName == NAME_None)
        return 0;
    for (UObject *Object = GObjHash[ObjectName.GetIndex() & 4095]; Object; Object = Object->HashNext)
        if (Object->Name == ObjectName && (Object->Outer == ObjectOuter || InOuter == (UObject *)-1)
            && (!ObjectClass || (ExactClass ? Object->Class == ObjectClass : Object->IsA(ObjectClass))))
            return Object;
    return 0;
}
