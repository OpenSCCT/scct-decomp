// engine_persistent_data.cpp -- the engine's object that outlives a level
#include "../../engine/viewport_classes.h"
#include "persistent_data_types.h"

// Read from the class they load and the event they name; the texts are in the name table.

template <class T> inline T *ConstructObject(UClass *Class, UObject *Outer, FName Name = NAME_None,
                                             DWORD Flags = 0)
{
    T *Result = (T *)UObject::StaticAllocateObject(Class, Outer, Name, Flags, 0, GError, 0, 0);
    if (Result)
        Class->ClassConstructor(Result);
    return Result;
}

// UPersistentData::eventInit
inline void UPersistentData::eventInit()
{
    ProcessEvent(FindFunctionChecked(NAME_Init, 0), 0, 0);
}

class UGameEngine : public UObject {
public:
    BYTE             unk_28[0x15c];
    UPersistentData *PersistentData;        // +0x184
};

// CreatePersistentData: called when the engine has been made. Names are ours.
void CreatePersistentData(UGameEngine *Engine)
{
    UClass *Class = UObject::StaticLoadClass(&UPersistentData::PrivateStaticClass, 0,
                                             NAME_SBase, NAME_None,
                                             NAME_SPersistentData, 0, 0x40, 0);
    Engine->PersistentData = ConstructObject<UPersistentData>(Class, UObject::GObjTransientPkg);
    Engine->PersistentData->eventInit();
}

// Scaffolding for the link, not part of the unit.
void Driver_persistent_data(UGameEngine **Engines)
{
    CreatePersistentData(Engines[0]);
    CreatePersistentData(Engines[1]);
}
