// electro_chromatic_glass.h -- AEElectroChromaticGlass
#ifndef CAMPAIGN_GAME_OBJECTS_ELECTRO_CHROMATIC_GLASS_H
#define CAMPAIGN_GAME_OBJECTS_ELECTRO_CHROMATIC_GLASS_H

#include "glass.h"

class AEElectroChromaticTrigger;

// EchelonIngredient.EElectroChromaticGlass: 0x40c bytes, 180 virtual functions
class AEElectroChromaticGlass : public AEGlass {
public:
    FLOAT TransitionTime;
    DWORD bOpaque : 1;
    AEElectroChromaticTrigger *ElectroTrigger;

    virtual ~AEElectroChromaticGlass() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual void PushMaterialState();
    virtual void PopMaterialState();

    void execPollSwitchState(FFrame &Stack, RESULT_DECL);

    // Functions that scripts call.
    void execSwitchState(FFrame &Stack, void *const Result);

    DECLARE_LAZY_CLASS_IN(AEElectroChromaticGlass, L"EchelonIngredient")
};

#endif // CAMPAIGN_GAME_OBJECTS_ELECTRO_CHROMATIC_GLASS_H
