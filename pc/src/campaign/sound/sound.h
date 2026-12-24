// sound.h -- USound, a sound of the game packages
#ifndef CAMPAIGN_SOUND_SOUND_H
#define CAMPAIGN_SOUND_SOUND_H

#include "../object/object.h"

class UObject;

// Engine.Sound: 0x54 bytes, 25 virtual functions. No script declares its members, their names are invented.
class USound : public UObject {
public:
    FLOAT Duration;  // 0x28, below zero until the sound system has been asked
    INT SoundId;  // 0x2c, what the sound system knows the sound by
    INT unk_30;
    INT unk_34;
    UObject *unk_38;
    UBOOL bHasLipSync;  // 0x3c
    INT unk_40;
    FString LipSyncFile;  // 0x44
    void *LipSync;  // 0x50

    USound()
    {
        LipSync = 0;
        Duration = -1.0f;
        unk_34 = -1;
        unk_38 = 0;
        unk_30 = 0;
        unk_40 = 0;
    }
    virtual ~USound() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual void PostLoad();
    virtual void Destroy();
    virtual void Serialize(FArchive &Ar);

    // New virtual functions, with their slots.
    virtual FLOAT GetDuration();  // 24, 0x16d940, named after AActor::execGetSoundDuration

    DECLARE_LAZY_CLASS_IN(USound, L"Engine")
};

#endif // CAMPAIGN_SOUND_SOUND_H
