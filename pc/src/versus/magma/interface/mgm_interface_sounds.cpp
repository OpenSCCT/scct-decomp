// mgm_interface_sounds.cpp -- the sounds that the Magma menus ask for by number
//
// The constructor of the menu system registers the player. The engine members carry their script
// names.
#include "../../math/core_math.h"
#include "../../build.h"
#include "../../../unreal_types.h"
#include "../../core/name.h"
#include "../../core/containers.h"
#include "system.h"
#include "../../object/object.h"

#define NULL 0

class UFunction;

class USound;
class AActor;
class APlayerController;

#include "../../game/mission/persistent_data_types.h"
#include "../../sound/audio_subsystem.h"

// UPersistentData::eventInitSounds
inline void UPersistentData::eventInitSounds()
{
    ProcessEvent(FindFunctionChecked(NAME_InitSounds), NULL);
}

class UViewport {
public:
    BYTE unk_0[0x30];
    APlayerController *Actor; // 0x30
};

// The sound slot and flag of menu sounds. The names are invented.
enum { SLOT_Interface = 6, SF_16 = 0x10 };

class UEngine {
public:
    BYTE unk_0[0x34];
    UAudioSubsystem *Audio; // 0x34
};

class ULevel {
public:
    BYTE unk_0[0xf0];
    UEngine *Engine; // 0xf0
};

class UGameEngine {
public:
    BYTE unk_0[0x130];
    ULevel *GLevel;                  // 0x130
    BYTE unk_134[0x184 - 0x134];
    UPersistentData *GPersistentData; // 0x184
};

// The number a menu hands over for each sound.
enum EMgmSound {
    MGMSND_Navigation = 0,
    MGMSND_Validation = 1,
    MGMSND_Validation2 = 2,
    MGMSND_OpenPage = 3,
    MGMSND_Bip = 4,
    MGMSND_Flash = 5,
    MGMSND_Scan = 6
};

// FMagmaSoundPlayer::PlaySound
void FMagmaSoundPlayer::PlaySound(INT Sound)
{
    UGameEngine *Engine = GMgmMenuSystem->Engine;
    UAudioSubsystem *Audio = Engine->GLevel->Engine->Audio;
    UPersistentData *PersistentData = Engine->GPersistentData;
    if (!PersistentData->SND_Navigation)
        PersistentData->eventInitSounds();
    if (Audio && Audio->GetViewport() && Audio->GetViewport()->Actor) {
        switch (Sound) {
        case MGMSND_Navigation:
            Audio->PlaySound(NULL, SLOT_Interface, PersistentData->SND_Navigation, FVector(0.f, 0.f, 0.f),
                             1.f, 100.f, 1.f, SF_16, 0.f, 0.f, -1);
            break;
        case MGMSND_Validation:
            Audio->PlaySound(NULL, SLOT_Interface, PersistentData->SND_Validation, FVector(0.f, 0.f, 0.f),
                             1.f, 100.f, 1.f, SF_16, 0.f, 0.f, -1);
            break;
        case MGMSND_Validation2:
            Audio->PlaySound(NULL, SLOT_Interface, PersistentData->SND_Validation, FVector(0.f, 0.f, 0.f),
                             1.f, 100.f, 1.f, SF_16, 0.f, 0.f, -1);
            break;
        case MGMSND_OpenPage:
            Audio->PlaySound(NULL, SLOT_Interface, PersistentData->SND_OpenPage, FVector(0.f, 0.f, 0.f),
                             1.f, 100.f, 1.f, SF_16, 0.f, 0.f, -1);
            break;
        case MGMSND_Bip:
            Audio->PlaySound(NULL, SLOT_Interface, PersistentData->SND_Bip, FVector(0.f, 0.f, 0.f),
                             1.f, 100.f, 1.f, SF_16, 0.f, 0.f, -1);
            break;
        case MGMSND_Flash:
            Audio->PlaySound(NULL, SLOT_Interface, PersistentData->SND_Flash, FVector(0.f, 0.f, 0.f),
                             1.f, 100.f, 1.f, SF_16, 0.f, 0.f, -1);
            break;
        case MGMSND_Scan:
            Audio->PlaySound(NULL, SLOT_Interface, PersistentData->SND_Scan, FVector(0.f, 0.f, 0.f),
                             1.f, 100.f, 1.f, SF_16, 0.f, 0.f, -1);
            break;
        }
    }
}
