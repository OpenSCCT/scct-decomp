// versus_engine_persistent_data.cpp -- the engine's object that outlives a level
#include "versus_core_objects.h"

// Read from the class they load and the event they name; the texts are in the name table.
#define NAME_PersistentDataPackage ((EName)0xb4)
#define NAME_PersistentDataClass ((EName)0xcadcf)
#define NAME_PersistentDataCreated ((EName)0x24e)

class UFunction;

extern UObject *GObjTransientPkg;

// The class record's constructor function lies past the members the shared header has.
struct FClassConstructorView {
    BYTE unk_0[0x104];
    void (__cdecl *ClassConstructor)(void *);
};

template <class T> inline T *ConstructObject(UClass *Class, UObject *Outer, FName Name = NAME_None,
                                             DWORD Flags = 0)
{
    T *Result = (T *)UObject::StaticAllocateObject(Class, Outer, Name, Flags, 0, GError, 0, 0);
    if (Result)
        ((FClassConstructorView *)Class)->ClassConstructor(Result);
    return Result;
}

// An object that runs script; UObject's slots as versus_core_natives.h names them.
class UScriptObject {
public:
    virtual void VirtualSlot00(); virtual void VirtualSlot01(); virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void ProcessEvent(UFunction *Function, void *Parms, void *Result);  // +0x10

    UFunction *FindFunctionChecked(FName InName, UBOOL bGlobal);
};

// Engine.PersistentData
class UPersistentData : public UScriptObject {
public:
    static UClass PrivateStaticClass;

    void eventCreated() { ProcessEvent(FindFunctionChecked(NAME_PersistentDataCreated, 0), 0, 0); }
};

class UGameEngine : public UObject {
public:
    BYTE             unk_28[0x15c];
    UPersistentData *PersistentData;        // +0x184
};

// CreatePersistentData: called when the engine has been made. Names are ours.
void CreatePersistentData(UGameEngine *Engine)
{
    UClass *Class = UObject::StaticLoadClass(&UPersistentData::PrivateStaticClass, 0,
                                             NAME_PersistentDataPackage, NAME_None,
                                             NAME_PersistentDataClass, 0, 0x40, 0);
    Engine->PersistentData = ConstructObject<UPersistentData>(Class, GObjTransientPkg);
    Engine->PersistentData->eventCreated();
}

// Scaffolding for the link, not part of the unit.
void Driver_persistent_data(UGameEngine **Engines)
{
    CreatePersistentData(Engines[0]);
    CreatePersistentData(Engines[1]);
}
