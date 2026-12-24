// gameplay_object_light.h -- AEGameplayObjectLight
#ifndef CAMPAIGN_GAME_OBJECTS_GAMEPLAY_OBJECT_LIGHT_H
#define CAMPAIGN_GAME_OBJECTS_GAMEPLAY_OBJECT_LIGHT_H

#include "gameplay_object.h"
#include "../event_names.h"

class APawn;
class AActor;
class AELight;
class UEAdInfoObject;

enum eLgtLinkType {
    LLT_Normal,
    LLT_Inverted,
};

// Echelon.EGameplayObjectLight.sLinkedLight: 0xc bytes
struct FsLinkedLight {
    AELight *Light;
    BYTE LType;  // eLgtLinkType
    DWORD MakeBase : 1;
};

// Echelon.EGameplayObjectLight: 0x424 bytes, 180 virtual functions
class AEGameplayObjectLight : public AEGameplayObject {
public:
    TArrayNoInit<FsLinkedLight> LinkedLights;
    AActor *LightBeam;
    DWORD bUseOwnerPower : 1;
    FLOAT FlickeringTime;
    FLOAT DefaultHeatIntensity;
    FLOAT InitialHeatIntensity;
    INT iStatusFlags;
    UEAdInfoObject *AdSystemData;

    virtual ~AEGameplayObjectLight() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual void PreBuild();
    virtual void PreBeginPlay();
    virtual void PostBeginPlay();
    virtual void PostPropEditChange(FName ChangedProp);
    virtual void SelectLinked(TArray<AActor *> &LinkedActors);
    virtual UBOOL Tick(FLOAT DeltaTime, ELevelTick TickType);
    virtual void CheckForErrors();
    virtual EValidToActorReturn ValidToActor(AActor *actor, INT currentStep = 0,
        UBOOL bCheckLuminosity = 1, INT *NextStep = 0);
    virtual UBOOL HasPower();
    virtual void SetMalfunctionning(UBOOL bOn);
    virtual void LinkedChangedActor(TArray<AActor *> &LinkedChangedActor, UBOOL bRemovingFromList);
    virtual CAdClientTargetInterface *GetAdSpot();
    virtual void SetAdSpot(const CAdClientTargetInterface *spotPtr);
    virtual bool IsPublicityTarget();
    virtual bool HasAdvertisement();
    virtual void GetDefaultPubTextureName(const TCHAR *&textureName);
    virtual void GetPublicityTargetName(const TCHAR *&targetName);
    virtual void AdvertisementDestroyed();

    void TurnLight(UBOOL bOn, const AIEventType &eventType);
    void MakeFlicker(UBOOL bOn);

    // Functions that scripts call.
    void execTurnLight(FFrame &Stack, void *const Result);

    // Events that the scripts define.
    void eventTurnOn(BYTE Type, APawn *EventInstigator)
    {
        struct {
            BYTE Type;
            APawn *EventInstigator;
        } Parms;
        Parms.Type = Type;
        Parms.EventInstigator = EventInstigator;
        ProcessEvent(FindFunctionChecked(ECHELON_TurnOn), &Parms);
    }

    DECLARE_LAZY_CLASS_IN(AEGameplayObjectLight, L"Echelon")
};

#endif // CAMPAIGN_GAME_OBJECTS_GAMEPLAY_OBJECT_LIGHT_H
