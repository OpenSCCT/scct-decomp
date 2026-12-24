// surround_ambience.h -- AESurroundAmbience
#ifndef CAMPAIGN_GAME_OBJECTS_SURROUND_AMBIENCE_H
#define CAMPAIGN_GAME_OBJECTS_SURROUND_AMBIENCE_H

#include "../../actor/actor.h"

class AActor;
class AEAmbianceSplitter;
class AEBaseDoor;
class AESpeaker;
class AZoneInfo;

// Echelon.ESurroundAmbience: 0x324 bytes, 166 virtual functions
class AESurroundAmbience : public AActor {
public:
    AESpeaker *Speakers[8];
    DWORD bInit : 1;
    DWORD bBasicSet03 : 1;
    DWORD RenderDebugOk : 1;
    AZoneInfo *CurrZone;
    AZoneInfo *LastZone;
    FLOAT CurrFadeIn;
    FLOAT CurrFadeOut;
    BYTE CurveFadeIn;  // ESoundFadeType
    BYTE CurveFadeOut;  // ESoundFadeType
    FLOAT Min_dB;
    FLOAT MinDoor_dB;
    FLOAT DoorPad_dB;
    FLOAT CurrentZoneVolume;
    FLOAT CurrentOcclusionValue;
    AEBaseDoor *DM;
    AEAmbianceSplitter *AS;
    TArrayNoInit<AEBaseDoor *> RegisteredDoors;
    TArrayNoInit<AEAmbianceSplitter *> RegisteredAS;
    BYTE AmbiancePreset;  // ESoundOccluderType

    virtual ~AESurroundAmbience() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual UBOOL Tick(FLOAT DeltaTime, ELevelTick TickType);
    virtual void PostBeginPlay();

    UBOOL IsInZone(TArray<AZoneInfo *> Zones);
    void SetClosestSpeakers(AEAmbianceSplitter *AS, AEBaseDoor *DM);
    AActor *GetNearestAmbianceSplitter();
    void ComputeOcclusionValue(FLOAT fWanted, bool bInside);

    // Functions that scripts call.
    void execPlayOn4Speakers(FFrame &Stack, void *const Result);

    DECLARE_LAZY_CLASS_IN(AESurroundAmbience, L"Echelon")
};

#endif // CAMPAIGN_GAME_OBJECTS_SURROUND_AMBIENCE_H
