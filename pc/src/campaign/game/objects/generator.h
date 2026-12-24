// generator.h -- AEGenerator
#ifndef CAMPAIGN_GAME_OBJECTS_GENERATOR_H
#define CAMPAIGN_GAME_OBJECTS_GENERATOR_H

#include "gameplay_object.h"

class AActor;
class AEGameplayObjectLight;

enum eGeneratorHeat {
    eGeneratorHeat_None,
    eGeneratorHeat_HeatUp,
    eGeneratorHeat_HeatDown,
};

// EchelonIngredient.EGenerator: 0x420 bytes, 180 virtual functions
class AEGenerator : public AEGameplayObject {
public:
    FLOAT fPowerUpTime;
    FLOAT fPowerDownTime;
    FLOAT fPierceDownTime;
    FLOAT fDamageTolerance;
    TArrayNoInit<AEGameplayObjectLight *> PoweredObjects;
    DWORD bPierced : 1;
    BYTE eGenHeat;  // eGeneratorHeat

    virtual ~AEGenerator() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual void PostBeginPlay();
    virtual void LinkedChangedActor(TArray<AActor *> &LinkedChangedActor, UBOOL bRemovingFromList);

    // Functions that scripts call.
    void execMakeAllFlicker(FFrame &Stack, void *const Result);

    DECLARE_LAZY_CLASS_IN(AEGenerator, L"EchelonIngredient")
};

#endif // CAMPAIGN_GAME_OBJECTS_GENERATOR_H
