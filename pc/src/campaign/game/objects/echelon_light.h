// echelon_light.h -- AELight
#ifndef CAMPAIGN_GAME_OBJECTS_ECHELON_LIGHT_H
#define CAMPAIGN_GAME_OBJECTS_ECHELON_LIGHT_H

#include "../../actor/lights.h"

class AActor;
class AEGameplayObjectLight;

// Echelon.ELight.stLightCtrlInfo: 0x8 bytes
struct FstLightCtrlInfo {
    AEGameplayObjectLight *Light;
    DWORD bNormal : 1;
};

// Echelon.ELight: 0x374 bytes, 169 virtual functions
class AELight : public ALight {
public:
    BYTE InitialLightType;  // ELightType
    FLOAT fLightBrightnessDist;
    FLOAT fSpecBrightnessDist;
    DWORD bFlickers : 1;
    DWORD bNPCShadowDetect : 1;
    DWORD bDeadLight : 1;
    DWORD bHasController : 1;
    FLOAT InitialHeatIntensity;
    TArrayNoInit<FstLightCtrlInfo> LightCtrls;

    virtual ~AELight() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual void PreBuild();
    virtual void PostBuild();
    virtual void PreBeginPlay();
    virtual void PostBeginPlay();
    virtual void PostScriptDestroyed();
    virtual void CheckForErrors();
    virtual EValidToActorReturn ValidToActor(AActor *actor, INT currentStep = 0,
        UBOOL bCheckLuminosity = 1, INT *NextStep = 0);

    // New virtual functions, with their slots.
    virtual UBOOL hasController() const { return bHasController; }  // 169

    UBOOL CheckLightProjectionPoint(AActor *actor, FVector &end, FVector &start);
    UBOOL IsFlickering() const;
    void SetController(AEGameplayObjectLight *goLight, UBOOL bNormal);
    void CalculateBrightness();
    void ProcessTurn(UBOOL bOn);
    void RefreshStatus();
    void Flicker(UBOOL bOn);

    // Functions that scripts call.
    void execProcessTurn(FFrame &Stack, void *const Result);
    void execFlicker(FFrame &Stack, void *const Result);

    DECLARE_LAZY_CLASS_IN(AELight, L"Echelon")
};

#endif // CAMPAIGN_GAME_OBJECTS_ECHELON_LIGHT_H
