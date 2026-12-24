// hand_cuffs.h -- AEHandCuffs
#ifndef CAMPAIGN_GAME_OBJECTS_HAND_CUFFS_H
#define CAMPAIGN_GAME_OBJECTS_HAND_CUFFS_H

#include "gameplay_object.h"

// EchelonIngredient.EHandCuffs: 0x410 bytes, 180 virtual functions
class AEHandCuffs : public AEGameplayObject {
public:
    FstPickLockInfo PickLockSetting;

    virtual ~AEHandCuffs() { ConditionalDestroy(); }

    DECLARE_LAZY_CLASS_IN(AEHandCuffs, L"EchelonIngredient")
};

#endif // CAMPAIGN_GAME_OBJECTS_HAND_CUFFS_H
