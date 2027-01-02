// registrants.cpp -- the registration of the objects that are compiled into the program, and the root set
#include "class.h"

extern UObject *GAutoRegister;          // 0x11311ff4: the objects that wait for registration, linked by LinkerIndex
extern INT GRegisterCount;              // 0x11311fec, name invented

// UObject::ConditionalRegister, in line here as well as a function of its own (0x3d7a60)
// VIEW: part of UObject, to be joined with object.h
inline void UObject::ConditionalRegister()
{
    if (Index == -1) {
        INT i;
        for (i = 0; i < GObjRegistrants.Num(); i++)
            if (GObjRegistrants(i) == this)
                break;
        Register();
    }
}

// UObject::ProcessRegistrants (0x3db920): registers the waiting objects in the order of the list. A call from within the
// registration of an object does nothing.
void UObject::ProcessRegistrants()
{
    GRegisterCount++;
    if (GRegisterCount == 1) {
        for (; GAutoRegister; GAutoRegister = *(UObject **)&GAutoRegister->LinkerIndex)
            GObjRegistrants.AddItem(GAutoRegister);
        for (INT i = 0; i < GObjRegistrants.Num(); i++)
            GObjRegistrants(i)->ConditionalRegister();
        GObjRegistrants.Empty();
    }
    GRegisterCount--;
}

// UObject::AddToRoot (0x3dbd20): garbage collection starts from this object
void UObject::AddToRoot()
{
    GObjRoot.AddItem(this);
}
