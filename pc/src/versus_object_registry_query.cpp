// versus_object_registry_query.cpp -- the registered classes of one kind

#include "versus_object_registry.h"

class UClass;
extern TArray<FNameEntry *> FName_Names;

class UObject {
public:
    const TCHAR *GetPathName(UObject *StopOuter = 0, TCHAR *Buffer = 0) const;
    const TCHAR *GetName() const { return FName_Names(Name.Index)->Name; }

    void *VTable;
    INT unk_4[7];
    FName Name;
    UClass *Class;
};

class UClass : public UObject {
};

// UObject::GetRegistryObjects
void GetRegistryObjects(TInfoArray<FRegistryObjectInfo> &Results, UClass *Class, UClass *MetaClass,
                        UBOOL bForceRefresh)
{
    CacheDrivers(bForceRefresh);
    const TCHAR *ClassName = Class->GetName();
    const TCHAR *MetaClassName = MetaClass ? MetaClass->GetPathName() : L"";
    for (INT i = 0; i < GObjDrivers.Num(); i++)
        if (appStricmp(*GObjDrivers(i).Class, ClassName) == 0
            && appStricmp(*GObjDrivers(i).MetaClass, MetaClassName) == 0)
            new(Results) FRegistryObjectInfo(GObjDrivers(i));
}

// Scaffolding for the link, not part of the unit.
void Driver_GetRegistryObjects(TInfoArray<FRegistryObjectInfo> *Results, UClass *Class)
{
    GetRegistryObjects(Results[0], Class, Class, 0);
    GetRegistryObjects(Results[1], Class, 0, 1);
}
