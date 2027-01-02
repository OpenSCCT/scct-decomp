// computer_music.h -- UComputerMusic
#ifndef CAMPAIGN_GAME_OBJECTS_COMPUTER_MUSIC_H
#define CAMPAIGN_GAME_OBJECTS_COMPUTER_MUSIC_H

#include "computer_access_component.h"

class AEPlayerController;
class USound;

// EchelonIngredient.ComputerMusic: 0x74 bytes, 28 virtual functions
class UComputerMusic : public UComputerAccessComponent {
public:
    TArrayNoInit<USound *> Musics;
    INT MusicIdx;

    virtual ~UComputerMusic() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual UBOOL Access(AEPlayerController *epc);

    DECLARE_LAZY_CLASS_IN(UComputerMusic, L"EchelonIngredient")
};

#endif // CAMPAIGN_GAME_OBJECTS_COMPUTER_MUSIC_H
