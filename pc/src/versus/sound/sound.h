// sound.h -- USound and its wave data
#ifndef VERSUS_SOUND_SOUND_H
#define VERSUS_SOUND_SOUND_H

#include "../core/lazy_array.h"
#include "../object/object.h"

class USound;

// The members and GetPeriod and GetDuration have invented names, taken from what the functions do.

// The wave file of a sound, which is read when it is first needed.
class FSoundData : public TLazyArray<BYTE> {
public:
    FSoundData(USound *InOwner) : Owner(InOwner) {}
    void Load();
    FLOAT GetPeriod();

    USound *Owner;
};

// USound::Flags; the names are invented. The last three stand for a choice or a list of others.
enum ESoundFlags {
    SOUND_Streamed = 0x4,                           // read from its file while it plays
    SOUND_BySurface = 0x80,
    SOUND_AtRandom = 0x100,
    SOUND_Sequence = 0x800
};

// Engine.Sound: 0x84 bytes
class USound : public UObject {
public:
    USound();
    virtual ~USound();
    static void InternalConstructor(void *Mem);

    virtual void PostLoad();
    virtual void Destroy();
    virtual void Serialize(FArchive &Ar);
    virtual FLOAT GetDuration();                    // slot 22

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    FSoundData RawData;
    FName FileType;
    FString FileName;
    INT OriginalSize;
    FLOAT Duration;                                 // +0x58, in seconds
    INT Handle;                                     // 1 + the sample or stream index
    DWORD Flags;                                    // SOUND_ values
    FLOAT Volume;
    FLOAT Radius;
    TArray<USound *> Sounds;                        // +0x6c, what a multiple sound chooses from
    TArray<INT> Choices;                            // a rate, surface type or repeat count for each
};

#endif
