// dual_lock.h -- AEDualLock
#ifndef CAMPAIGN_GAME_OBJECTS_DUAL_LOCK_H
#define CAMPAIGN_GAME_OBJECTS_DUAL_LOCK_H

#include "gameplay_object.h"

enum eTelemetricLockType {
    eTELELOCK_Undefined,
    eTELELOCK_Receiver,
    eTELELOCK_Emitter,
};

// EchelonIngredient.EDualLock: 0x418 bytes, 180 virtual functions
class AEDualLock : public AEGameplayObject {
public:
    AEDualLock *LinkedLock;
    FstPickLockInfo PickLockSetting;
    BYTE eType;  // eTelemetricLockType

    virtual ~AEDualLock() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual void PostBeginPlay();
    virtual void CheckForErrors();

    DECLARE_LAZY_CLASS_IN(AEDualLock, L"EchelonIngredient")
};

#endif // CAMPAIGN_GAME_OBJECTS_DUAL_LOCK_H
