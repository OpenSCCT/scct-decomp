// uobject_static_init.cpp -- the object system's start-up
#include "../core/misc.h"
#include "../classes/object_globals.h"
#include "../core/output_device.h"
#include "object.h"
#include "package.h"

// Names the engine registers in a fixed order.

template<class T> class TObjectList {
public:
    INT Num() const { return ArrayNum; }
    INT AddItem(const T &Item)
    {
        INT Index = ArrayNum;
        if (++ArrayNum > ArrayMax) {
            ArrayMax = ArrayNum + 3 * ArrayNum / 8 + 32;
            if (!Data)
                Data = (T *)GMalloc->Malloc(ArrayMax * sizeof(T), L"FArray::Add");
            else
                Data = (T *)GMalloc->Realloc(Data, ArrayMax * sizeof(T), L"FArray");
        }
        Data[Index] = Item;
        return Index;
    }

    T *Data;
    INT ArrayNum;
    INT ArrayMax;
};

// UObject::AddToRoot
inline void UObject::AddToRoot() { ((TObjectList<UObject *> &)GObjRoot).AddItem(this); }

class UClass;

// UObject::StaticInit
__declspec(noinline) void UObject::StaticInit()
{
    GObjNoRegister = 1;
    GShowConflicts = ParseParam(GCmdLine, L"CONFLICTS");
    GNoGarbageCollection = ParseParam(GCmdLine, L"NOGC");
    for (INT i = 0; i < 4096; i++)
        GObjHash[i] = 0;
    GObjInitialized = 1;
    ProcessRegistrants();
    UObject::GObjTransientPkg = new(0, NAME_Transient) UPackage;
    UObject::GObjTransientPkg->AddToRoot();
}

// Scaffolding for the link, not part of the unit.
void Driver_StaticInit()
{
    UObject::StaticInit();
    UObject::StaticInit();
}
