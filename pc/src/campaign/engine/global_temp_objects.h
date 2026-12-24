// global_temp_objects.h -- UGlobalTempObjects
#ifndef CAMPAIGN_ENGINE_GLOBAL_TEMP_OBJECTS_H
#define CAMPAIGN_ENGINE_GLOBAL_TEMP_OBJECTS_H

#include "../object/object.h"

// Engine.GlobalTempObjects: 0x34 bytes, 24 virtual functions (table at 0x110d4d20). A list of
// global object pointers. A garbage collection sets all of them to 0.
class UGlobalTempObjects : public UObject {
public:
    UGlobalTempObjects();                       // 0x13b4a0

    void Destroy();                             // 0x13b550
    void Serialize(FArchive &Ar);               // 0x13b4d0

    void AddReference(UObject **Reference);     // 0x884d0

    TArray<UObject **> GlobalObjectPtrs;

    DECLARE_LAZY_CLASS_IN(UGlobalTempObjects, L"Engine")
};

extern UGlobalTempObjects *GGlobalTempObjects;  // 0x111f9f68

#endif // CAMPAIGN_ENGINE_GLOBAL_TEMP_OBJECTS_H
