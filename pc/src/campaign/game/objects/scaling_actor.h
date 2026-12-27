// scaling_actor.h -- AEScalingActor
#ifndef CAMPAIGN_GAME_OBJECTS_SCALING_ACTOR_H
#define CAMPAIGN_GAME_OBJECTS_SCALING_ACTOR_H

#include "../../actor/actor.h"

enum eScaleState {
    SCALE_None,
    SCALE_In,
    SCALE_Out,
};

// EchelonIngredient.EScalingActor: 0x2c4 bytes, 166 virtual functions
class AEScalingActor : public AActor {
public:
    BYTE eState;  // eScaleState
    FLOAT ScaleInTime;
    FLOAT ScaleOutTime;
    DWORD bDestroyWhenScaledOut : 1;

    virtual ~AEScalingActor() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual void PostBeginPlay();
    virtual UBOOL Tick(FLOAT DeltaTime, ELevelTick TickType);

    void SwitchState(eScaleState newState);

    // Functions that scripts call.
    void execSwitchState(FFrame &Stack, void *const Result);

    DECLARE_LAZY_CLASS_IN(AEScalingActor, L"EchelonIngredient")
};

#endif // CAMPAIGN_GAME_OBJECTS_SCALING_ACTOR_H
