// resource_voice.h -- a playing sound resource of any type
#ifndef CAMPAIGN_LIB_DARE_RESOURCE_VOICE_H
#define CAMPAIGN_LIB_DARE_RESOURCE_VOICE_H

#include "sound_library.h"
#include "voice_param.h"

extern "C" {
#include "bank_layout.h"
}

// All names are invented.
#define NO_VOICE ((ResourceVoice *)-1)
#define NO_TIME (-1 << 16)
#define SILENCE_VOLUME (-96 << 16)
#define MULTI_LAYER_PARAMETERS 32
#define VOICE_MAGIC 0x4902385

// The numbers the messages of the program do not name.
enum ResourceType { TYPE_SEQUENCE = 2, TYPE_SWITCH = 3, TYPE_RANDOM = 4, TYPE_THEME = 5, TYPE_MULTI_LAYER = 7, TYPE_SYNTH = 9 };

// The values the game sends to the layers of a multilayer sound.
struct MultiLayerControl {
    long values[MULTI_LAYER_PARAMETERS];
    unsigned long switches;
};

struct ResourceVoice {
    int finished;
    int started;
    int unk_08;
    int is_transition;              // it joins one part of a theme to the next
    unsigned long magic;            // VOICE_MAGIC while it is in use
    void *player;
    tdstBlockResourceMem *resource;
    int paused;
};

ResourceVoice *PlayResource(tdstBlockResourceMem *resource, long start, const VoiceParam *param, void *owner, long priority,
                            const MultiLayerControl *control);
int __stdcall UpdateResourceVoice(ResourceVoice *voice, const VoiceParam *param, const MultiLayerControl *control);
int IsResourceVoiceActive(ResourceVoice *voice);
void __stdcall StopResourceVoice(ResourceVoice *voice);
void __stdcall PauseResourceVoice(ResourceVoice *voice);
void __stdcall ResumeResourceVoice(ResourceVoice *voice);
long __stdcall GetResourceVoiceTime(ResourceVoice *voice);
long __stdcall GetResourceLength(tdstBlockResourceMem *resource);
int IsValidResourceType(tdeTypeResource type);
int GetResourceState(tdstBlockResourceMem *resource);
void AddResourceErrors(tdstBlockResourceMem *resource, long *errors);
long GetRandomReal(long limit);

#endif
