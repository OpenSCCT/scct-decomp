// speaker.h -- AESpeaker
#ifndef CAMPAIGN_GAME_OBJECTS_SPEAKER_H
#define CAMPAIGN_GAME_OBJECTS_SPEAKER_H

#include "../../actor/actor.h"

class AESurroundAmbience;
class USound;

// Echelon.ESpeaker: 0x2d4 bytes, 166 virtual functions
class AESpeaker : public AActor {
public:
    AESurroundAmbience *Owner;
    USound *CurrentSound;
    FLOAT CurrVolume;
    FLOAT CurrDist;
    DWORD IsPlaying : 1;
    DWORD IsClosest : 1;
    DWORD UseOcclusion : 1;
    FLOAT OcclusionRatio;
    INT ID;
    FLOAT SplitPad;

    virtual ~AESpeaker() { ConditionalDestroy(); }

    void Init(USound *snd, INT _Id);
    void Stop();
    void PlayAndSetVolume(USound *snd, FLOAT NewVol, UBOOL SlowTrans);
    void SetOcclusionValue(FLOAT Value);
    void SetOcclusion(bool bOn, bool bForce);

    DECLARE_LAZY_CLASS_IN(AESpeaker, L"Echelon")
};

#endif // CAMPAIGN_GAME_OBJECTS_SPEAKER_H
