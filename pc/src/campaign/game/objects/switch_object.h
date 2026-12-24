// switch_object.h -- AESwitchObject
#ifndef CAMPAIGN_GAME_OBJECTS_SWITCH_OBJECT_H
#define CAMPAIGN_GAME_OBJECTS_SWITCH_OBJECT_H

#include "gameplay_object.h"

class AActor;
class APawn;

enum eSwitchObjectState {
    SWOBJ_On,
    SWOBJ_Off,
    SWOBJ_Malfunction,
    SWOBJ_Destructed,
};

// EchelonIngredient.ESwitchObject: 0x414 bytes, 182 virtual functions
class AESwitchObject : public AEGameplayObject {
public:
    TArrayNoInit<AActor *> TriggeredObjects;
    DWORD TriggerOnlyOnce : 1;
    BYTE eState;  // eSwitchObjectState
    APawn *mEventInstigator;

    virtual ~AESwitchObject() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual void PostBeginPlay();
    virtual void CheckForErrors();
    virtual void PostLoad();
    virtual void PostPropEditChange(FName ChangedProp);
    virtual void SetMalfunctionning(UBOOL bOn);
    virtual void SetPower(UBOOL bOn, APawn *pawnInstigator);
    virtual void LinkedChangedActor(TArray<AActor *> &LinkedChangedActor, UBOOL bRemovingFromList);
    virtual AActor *GetFirstTriggeredObject();

    // New virtual functions, with their slots.
    virtual void TriggerAll();  // 180
    virtual void MalfunctionAll();  // 181

    void SynchObjectState();

    // Functions that scripts call.
    void execTriggerAll(FFrame &Stack, void *const Result);
    void execMalfunctionAll(FFrame &Stack, void *const Result);

    DECLARE_LAZY_CLASS_IN(AESwitchObject, L"EchelonIngredient")
};

#endif // CAMPAIGN_GAME_OBJECTS_SWITCH_OBJECT_H
