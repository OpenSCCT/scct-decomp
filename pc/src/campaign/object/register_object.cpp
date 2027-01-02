// register_object.cpp -- how an object that is compiled into the program takes its place among the others
#include "class.h"

// UObject::AddObject, in line here as well as a function of its own (0x3dc5f0): gives the object an index, a free one
// or a new one when none is asked for, and puts it into the hash table
// VIEW: part of UObject, to be joined with object.h
inline void UObject::AddObject(INT InIndex)
{
    if (InIndex == -1) {
        if (GObjAvailable.Num())
            InIndex = GObjAvailable.Pop();
        else
            InIndex = GObjObjects.Add();
    }
    GObjObjects(InIndex) = this;
    Index = InIndex;
    INT Hash = Name.GetIndex() & 4095;
    HashNext = GObjHash[Hash];
    GObjHash[Hash] = this;
}

// UObject::Register (0x3dfeb0): the two names that the constructor kept as text become a package and a name
void UObject::Register()
{
    const TCHAR *InOuter = *(const TCHAR **)&Outer;
    const TCHAR *InName = *(const TCHAR **)&Name;
    Outer = CreatePackage(0, InOuter);
    FName NewName(InName, FNAME_Add);
    Name = NewName;
    LinkerIndex = -1;
    AddObject(-1);
}
