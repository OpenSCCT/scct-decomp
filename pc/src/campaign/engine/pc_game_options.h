// pc_game_options.h -- UEPCGameOptions, the settings that only the PC version has
//
// The members are those of the script class Engine.EPCGameOptions.
#ifndef CAMPAIGN_ENGINE_PC_GAME_OPTIONS_H
#define CAMPAIGN_ENGINE_PC_GAME_OPTIONS_H

#include "../core/containers.h"
#include "../object/class.h"

// Engine.EPCGameOptions: 0x34 bytes
class UEPCGameOptions : public UObject {
public:
    BYTE Brightness;                                    // 0x28
    BYTE Contrast;                                      // 0x29
    BYTE VoiceSensibility;                              // 0x2a
    BYTE MusicVolume;                                   // 0x2b
    BYTE AmbientVolume;                                 // 0x2c
    BYTE SFXVolume;                                     // 0x2d
    BITFIELD UseVoiceChat : 1;                          // 0x30
    BITFIELD UseOriginalVoices : 1;
};

extern UEPCGameOptions *GPCGameOptions;                 // 0x111f9f64, the name is invented

#endif // CAMPAIGN_ENGINE_PC_GAME_OPTIONS_H
