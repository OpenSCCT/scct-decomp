// random_sound_event.h -- UERandomSoundEvent
#ifndef CAMPAIGN_GAME_OBJECTS_RANDOM_SOUND_EVENT_H
#define CAMPAIGN_GAME_OBJECTS_RANDOM_SOUND_EVENT_H

#include "../../object/object.h"
#include "../event_names.h"

class AActor;
class USound;

// Echelon.ERandomSoundEvent: 0x40 bytes, 24 virtual functions
class UERandomSoundEvent : public UObject {
public:
    TArrayNoInit<USound *> sounds;
    DWORD DontAllowConsecutivePlay : 1;
    DWORD RandomBingo : 1;
    DWORD bInit : 1;
    INT LastPlayed;
    INT Played;

    virtual ~UERandomSoundEvent() { ConditionalDestroy(); }

    // Functions that scripts call.
    void execGetRandom(FFrame &Stack, void *const Result);

    // Events that the scripts define.
    INT eventPlayRandom(AActor *Owner, FLOAT Delay)
    {
        struct {
            AActor *Owner;
            FLOAT Delay;
            INT ReturnValue;
        } Parms;
        Parms.ReturnValue = 0;
        Parms.Owner = Owner;
        Parms.Delay = Delay;
        ProcessEvent(FindFunctionChecked(ECHELON_PlayRandom), &Parms);
        return Parms.ReturnValue;
    }

    DECLARE_LAZY_CLASS_IN(UERandomSoundEvent, L"Echelon")
};

#endif // CAMPAIGN_GAME_OBJECTS_RANDOM_SOUND_EVENT_H
