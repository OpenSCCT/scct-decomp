// resource_players.h -- what each type of sound resource provides to the resource player
#ifndef CAMPAIGN_LIB_DARE_RESOURCE_PLAYERS_H
#define CAMPAIGN_LIB_DARE_RESOURCE_PLAYERS_H

#include "multi_layer.h"
#include "random_player.h"
#include "sequence_player.h"
#include "switch_player.h"
#include "theme.h"

extern "C" {
#include "sndspace.h"
}

// All names are invented.
void InitSequences();
int GetSequenceState(SequenceResource *resource);
void AddSequenceErrors(SequenceResource *resource, long *errors);
SequencePlayer *PlaySequence(SequenceResource *resource, const VoiceParam *param, void *owner, long priority,
                             const MultiLayerControl *control);
long __stdcall GetSequenceLength(SequenceResource *resource);
int LoadSequence(const SequenceResourceDisk *disk, SequenceResource *resource, unsigned char *data);

int GetSwitchState(SwitchResource *resource);
void AddSwitchErrors(SwitchResource *resource, long *errors);
SwitchPlayer *PlaySwitch(long start, SwitchResource *resource, const VoiceParam *param, void *owner, long priority,
                         const MultiLayerControl *control);
int SetSwitchVolume(SwitchResource *resource, long volume);
long __stdcall GetSwitchLength(SwitchResource *resource);
int LoadSwitch(const SwitchResourceDisk *disk, SwitchResource *resource, unsigned char *data);

int GetRandomState(RandomResource *resource);
void AddRandomErrors(RandomResource *resource, long *errors);
RandomPlayer *PlayRandom(long start, RandomResource *resource, const VoiceParam *param, void *owner, long priority,
                         const MultiLayerControl *control);
int __stdcall SetRandomVolume(RandomResource *resource, long volume);
long __stdcall GetRandomLength(RandomResource *resource);
int LoadRandom(const RandomResourceDisk *disk, RandomResource *resource, unsigned char *data);

void InitThemes();
void EndThemes();
int GetThemeState(ThemeResource *resource);
void AddThemeErrors(ThemeResource *resource, long *errors);
Theme *PlayTheme(long link, ThemeResource *resource, const VoiceParam *param, void *owner, long priority);
int SetThemeVolume(ThemeResource *resource, long volume);
long __stdcall GetThemeLength(ThemeResource *resource);
int LoadTheme(const ThemeResourceDisk *disk, ThemeResource *resource, unsigned char *data);

int GetMultiLayerState(MultiLayerResource *resource);
void AddMultiLayerErrors(MultiLayerResource *resource, long *errors);
MultiLayerPlayer *PlayMultiLayer(MultiLayerResource *resource, const VoiceParam *param, void *owner, long priority,
                                 const MultiLayerControl *control);
int SetMultiLayerVolume(MultiLayerResource *resource, long volume);
long __stdcall GetMultiLayerLength(MultiLayerResource *resource);
int LoadMultiLayer(const MultiLayerResourceDisk *disk, MultiLayerResource *resource, unsigned char *data);

int GetSampleState(tdstBlockResourceMem *resource);
void AddSampleErrors(tdstBlockResourceMem *resource, long *errors);
void *PlaySample(tdstBlockResourceMem *resource, const VoiceParam *param, void *owner, long priority);
void SetSamplePitch(void *player, long pitch);
int SetSampleVolume(tdstBlockResourceMem *resource, long volume);
int IsSampleStreamed(const tdstTypeSampleMem *sample);
unsigned long GetDiskSampleSize(const int *sample);
int IsDiskSampleStreamed(const int *sample);
long GetSampleLength(tdstBlockResourceMem *resource);
long RequestSampleLoad(const tdstBlockResourceDisk *disk, tdstBlockResourceMem *resource, void *file,
                       unsigned char *data);
int GetSampleLoadState(long request);

int GetMultiTrackState(tdstBlockResourceMem *resource);
void AddMultiTrackErrors(tdstBlockResourceMem *resource, long *errors);
void *PlayMultiTrack(tdstBlockResourceMem *resource, const VoiceParam *param, void *owner, long priority);
int IsMultiTrackStreamed(const tdstTypeMultiTrackMem *tracks);
unsigned long GetDiskMultiTrackSize(const int *tracks);
long GetMultiTrackLength(tdstBlockResourceMem *resource);
int LoadMultiTrack(const tdstBlockResourceDisk *disk, tdstBlockResourceMem *resource, void *file,
                   unsigned char *data);

int GetSilenceState(tdstBlockResourceMem *resource);
void AddSilenceErrors(tdstBlockResourceMem *resource, long *errors);
void *PlaySilence(tdstBlockResourceMem *resource, const VoiceParam *param, void *owner, long priority);
long GetSilenceLength(tdstBlockResourceMem *resource);
int LoadSilence(const tdstBlockResourceDisk *disk, tdstBlockResourceMem *resource, void *file);

// The interface to the synthesizer. It has no members of its own here.
class Synth {
public:
    int Load(const tdstBlockResourceDisk *disk, tdstBlockResourceMem *resource, unsigned char *data);
    int GetState(tdstBlockResourceMem *resource);
    void AddErrors(tdstBlockResourceMem *resource, long *errors);
    long GetLength(tdstBlockResourceMem *resource);
    void StopSounds(tdstBlockResourceMem *resource);
};

Synth *GetSynth();

// The players of the renderer that join one part of a theme to the next.
void *PlayTransitionTracks(ThemeResource *theme, tdstBlockResourceMem *first, tdstBlockResourceMem *following,
                           const VoiceParam *param, void *owner, long priority, ThemeVoice *user);
int UpdateTransitionTracks(void *player, const VoiceParam *param);
int AreTransitionTracksActive(void *player);
long GetTransitionTracksTime(void *player);
int SetNextTransitionTracks(void *player, tdstBlockResourceMem *resource);
void PauseTransitionTracks(void *player);
void ResumeTransitionTracks(void *player);

int StartRenderer(void *settings);
void StopRenderer();
void InitMultiTracks();
void EndMultiTracks();
void EndSequences();
void SetRendererRollOff(const RollOffParam *rolloff);

#endif
