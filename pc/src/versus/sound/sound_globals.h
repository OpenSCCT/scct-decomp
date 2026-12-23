// sound_globals.h -- what the sound streaming threads share
#ifndef VERSUS_SOUND_SOUND_GLOBALS_H
#define VERSUS_SOUND_SOUND_GLOBALS_H

#include "../../unreal_types.h"

class UUNIAudioSubsystem;

extern UUNIAudioSubsystem *GVoiceEngine;    // the sound subsystem in use
extern INT GNextSoundId;

extern FLOAT GAudioMaxRadiusMultiplier;

#endif
