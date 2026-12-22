// versus_uobject_static_init.cpp -- the object system's start-up
#include "versus_core_misc.h"

// Names the engine registers in a fixed order.
const EName NAME_TransientPackage = (EName)0x6b;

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

class UClass;
extern FOutputDevice *GError;

class UObject {
public:
    virtual ~UObject();

    void AddToRoot() { GObjRoot.AddItem(this); }

    static void StaticInit();
    static void ProcessRegistrants();
    static UObject *StaticAllocateObject(UClass *ObjectClass, UObject *InOuter, FName InName,
                                         DWORD SetFlags, UObject *Template, FOutputDevice *Error,
                                         UObject *Ptr, UObject *SubobjectRoot);

    static UBOOL GObjInitialized;
    static UBOOL GObjNoRegister;
    static UObject *GObjHash[4096];
    static TObjectList<UObject *> GObjRoot;
    static UObject *GObjTransientPkg;

    BYTE unk_4[0x24];
};

class UPackage : public UObject {
public:
    BYTE unk_28[8];
    void *DllHandle;

    static UClass PrivateStaticClass;

    UPackage();
    void *operator new(unsigned int, UObject *InOuter, FName InName)
    {
        return StaticAllocateObject(&PrivateStaticClass, InOuter, InName, 0, 0, GError, 0, 0);
    }
};

extern UBOOL GShowConflicts;
extern UBOOL GNoGarbageCollection;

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
    GObjTransientPkg = new(0, NAME_TransientPackage) UPackage;
    GObjTransientPkg->AddToRoot();
}

// Scaffolding for the link, not part of the unit.
void Driver_StaticInit()
{
    UObject::StaticInit();
    UObject::StaticInit();
}
