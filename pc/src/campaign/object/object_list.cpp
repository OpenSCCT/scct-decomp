// object_list.cpp -- how an object gets into the list of all objects and out of it
#include "../core/program_state.h"
#include "../script/script_frame.h"
#include "class.h"
#include "object_flags.h"

// UObject::HashObject, in line here as well as a function of its own (0x3d6fc0)
// VIEW: part of UObject, to be joined with object.h
inline void UObject::HashObject()
{
    INT Hash = Name.GetIndex() & 4095;
    HashNext = GObjHash[Hash];
    GObjHash[Hash] = this;
}

// UObject::AddObject (0x3dc5f0): gives the object an index, a free one or a new one when none is asked for
void UObject::AddObject(INT InIndex)
{
    if (InIndex == -1) {
        if (GObjAvailable.Num())
            InIndex = GObjAvailable.Pop();
        else
            InIndex = GObjObjects.Add();
    }
    GObjObjects(InIndex) = this;
    Index = InIndex;
    HashObject();
}

// UObject::~UObject (0x3dc460): the index becomes free. Nothing of that happens at the end of a program that failed.
UObject::~UObject()
{
    if (Index != -1 && GObjInitialized && !GIsCriticalError) {
        ConditionalDestroy();
        UnhashObject(LinkerIndex);
        GObjObjects(Index) = 0;
        GObjAvailable.AddItem(Index);
    }
    if (StateFrame)
        delete StateFrame;
}
