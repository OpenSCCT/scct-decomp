// resource_voice.h -- a playing sound resource of any type
#ifndef CAMPAIGN_LIB_DARE_RESOURCE_VOICE_H
#define CAMPAIGN_LIB_DARE_RESOURCE_VOICE_H

#include "sound_library.h"
#include "sound_settings.h"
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
#define ERRORS_NOT_LOADED 80000000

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

// What the resource player calls for each type.
struct ResourceCalls {
    void (*pause)(void *player);
    void (*resume)(void *player);
    int (*update)(void *player, const VoiceParam *param, const MultiLayerControl *control);
    void (*stop)(void *player);
    long (*get_time)(void *player);
    int (*is_active)(void *player);
};

#define VOICE_COUNT 256

extern ResourceCalls GResourceCalls[];
extern ResourceVoice GResourceVoices[VOICE_COUNT];
extern int GRendererStarted;
extern int GResourcesReady;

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

int InitResources(const SoundSettings *settings);
void EndResources();

void ChangeTheme(void *theme);
void *AddRendererMicrophone(void *microphone);
void RemoveRendererMicrophone(void *microphone);
void UpdateRendererMicrophone(void *microphone, const MicroParam *param);
void ChangeGroupVolume(SndReal volume, SndReal fade, SND_tdeFadeType fade_type, long group, long value);
SndReal GetGroupVolume(long group, long value);
long OpenRendererStream(long format, long size, const VoiceParam *param, long *buffer_size);
void CloseRendererStream(long stream);
void PauseRendererStream(long stream);
void ResumeRendererStream(long stream);
SndReal GetRendererStreamTime(long stream);
long WriteRendererStream(long stream, void *data, unsigned long size, long flags);
long GetRendererStreamFreeSize(long stream);
void FlushRendererStream(long stream);
void UpdateRendererStream(long stream, const VoiceParam *param);
void SynchronizeRenderer();
long GetVoiceCount();
void SetVoiceCount(long count);
int SetOutputVolume(SndReal volume);
tdstBlockResourceMem *NewMemoryResource(void *data, const void *format, int looped, long unk);
tdstBlockResourceMem *NewFileResource(const char *file, unsigned long offset, void *data, const void *format,
                                      int looped);
void DeleteResource(tdstBlockResourceMem *resource);
int SetVoiceOutputMode(long mode);
long GetVoiceOutputMode();
int SupportsVoiceOutputMode(long mode);

#endif
