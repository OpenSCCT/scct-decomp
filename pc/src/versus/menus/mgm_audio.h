#ifndef VERSUS_MENUS_MGM_AUDIO_H
#define VERSUS_MENUS_MGM_AUDIO_H

#include "../object/native_subsystem.h"
#include "../sound/audio_subsystem.h"

class UViewport;
class USound;

class UClient;
class UEngine : public USubsystem {
public:
    BYTE Unknown28[0x30 - 0x28];
    UClient *Client;
    UAudioSubsystem *Audio;
};

#endif
