// electro_chromatic_trigger.h -- AEElectroChromaticTrigger
#ifndef CAMPAIGN_GAME_OBJECTS_ELECTRO_CHROMATIC_TRIGGER_H
#define CAMPAIGN_GAME_OBJECTS_ELECTRO_CHROMATIC_TRIGGER_H

#include "switch_object.h"
#include "../ingredient_event_names.h"

class AEElectroChromaticGlass;

// EchelonIngredient.EElectroChromaticTrigger.sDelayedActor: 0xc bytes
struct FsDelayedActor {
    TArray<AEElectroChromaticGlass *> Glass;
};

// EchelonIngredient.EElectroChromaticTrigger: 0x430 bytes, 182 virtual functions
class AEElectroChromaticTrigger : public AESwitchObject {
public:
    FLOAT TriggerDelay;
    TArrayNoInit<FsDelayedActor> GlassSet;
    INT iCurrentSet;
    INT iTotalGlasses;
    INT iRemainingGlasses;

    virtual ~AEElectroChromaticTrigger() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual void PostBeginPlay();
    virtual void CheckForErrors();

    void SwitchGlassEnd();

    // Functions that scripts call.
    void execTriggerSet(FFrame &Stack, void *const Result);

    // Events that the scripts define.
    void eventSwitchStart()
    {
        ProcessEvent(FindFunctionChecked(INGREDIENT_SwitchStart), 0);
    }

    DECLARE_LAZY_CLASS_IN(AEElectroChromaticTrigger, L"EchelonIngredient")
};

#endif // CAMPAIGN_GAME_OBJECTS_ELECTRO_CHROMATIC_TRIGGER_H
