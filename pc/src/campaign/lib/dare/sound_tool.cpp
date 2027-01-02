// sound_tool.cpp -- the entry points of the renderer for every kind of resource (sndxdtool.cpp)

#include "sound_manager.h"

#include <stdio.h>

extern "C" {
#include "options.h"
}

int StartSoundReceivers(const SoundSettings *settings);
void AddLoadedErrors(tdstBlockResourceMem *resource, long *errors);
void AddLoadedMultiTrackErrors(tdstBlockResourceMem *resource, long *errors);
SampleLoader *BeginSampleLoad(SampleDesc *desc, Sample *sample, unsigned char *data, unsigned char *stream);
int ContinueSampleLoad(SampleLoader *loader);
int LoadSilenceResource(const tdstBlockResourceDisk *disk, tdstBlockResourceMem *resource, void *file);
long GetSampleResourceLength(tdstBlockResourceMem **resource);
long GetRendererVoiceCount();
void SetRendererVoiceCount(long count);
void LoadSampleNow(SampleDesc *desc, Sample *sample, unsigned char *data);
void UnloadSampleData(Sample *sample, int force);
int IsSampleLooped(tdstTypeSampleMem *sample);
unsigned long GetDiskSampleDataSize(const int *sample);
int IsDiskSampleInStream(const int *sample);
int IsMultiTrackLooped(tdstTypeMultiTrackMem *tracks);
unsigned long GetDiskMultiTrackDataSize(const int *tracks);

// StartRenderer: starts the renderer with the rate that the options name
int StartRenderer(const SoundSettings *settings)
{
    MixFormat format;
    char text[8];
    int started = 0;

    format.type = 1;
    format.rate = 44100;
    format.channels = 2;
    format.bits = 16;
    if (SND_fn_bGetOptions("Renderer options", "Output frequency", text, sizeof(text))) {
        sscanf(text, "%d", &format.rate);
    }
    if (StartSoundReceivers(settings) == 1) {
        if (SndManager::GetInstance()->Init(&format, settings) == 0) {
            started = 1;
        }
    }
    return started;
}

// StopRenderer: ends the renderer and all its voices
void StopRenderer()
{
    SndManager::GetInstance()->End();
}

// SetRendererOutputMode: changes the speaker layout
int SetRendererOutputMode(long mode)
{
    return SndManager::GetInstance()->SetOutputMode(mode);
}

// GetRendererOutputMode: the number of the speaker layout
long GetRendererOutputMode()
{
    return SndManager::GetInstance()->GetOutputMode();
}

// SupportsRendererOutputMode: whether the renderer knows a speaker layout
int SupportsRendererOutputMode(long mode)
{
    return SndManager::GetInstance()->SupportsOutputMode(mode);
}

// SetRendererPitch: sets the pitch of everything
int SetRendererPitch(long pitch)
{
    return SndManager::GetInstance()->SetMixerPitch(pitch);
}

// AddSampleErrors: collects what is wrong with a sample resource
void AddSampleErrors(tdstBlockResourceMem *resource, long *errors)
{
    AddLoadedErrors(resource, errors);
}

// PauseSample: pauses the voice of a sample
void PauseSample(SoundVoice *voice)
{
    SndManager::GetInstance()->PauseVoice(voice);
}

// ResumeSample: lets the voice of a sample go on
void ResumeSample(SoundVoice *voice)
{
    SndManager::GetInstance()->ResumeVoice(voice);
}

// StopSample: stops the voice of a sample
void StopSample(SoundVoice *voice)
{
    SndManager::GetInstance()->StopVoice(voice);
}

// IsSamplePlaying: whether the voice of a sample still plays
int IsSamplePlaying(SoundVoice *voice)
{
    return SndManager::GetInstance()->IsVoiceActive(voice);
}

// UpdateSample: gives the voice of a sample its parameters
int UpdateSample(SoundVoice *voice, const VoiceParam *param)
{
    return SndManager::GetInstance()->UpdateVoice(voice, param);
}

// RequestSampleLoad: begins to load a sample
long RequestSampleLoad(const tdstBlockResourceDisk *disk, tdstBlockResourceMem *resource, void *file,
                       unsigned char *data)
{
    return (long)BeginSampleLoad((SampleDesc *)disk, (Sample *)resource, (unsigned char *)file, data);
}

// GetSampleLoadState: goes on to load a sample
int GetSampleLoadState(long request)
{
    return ContinueSampleLoad((SampleLoader *)request);
}

// LoadSilence: loads a silence from a bank file
int LoadSilence(const tdstBlockResourceDisk *disk, tdstBlockResourceMem *resource, void *file)
{
    return LoadSilenceResource(disk, resource, file);
}

// GetSampleTime: the time the voice of a sample has played
long GetSampleTime(SoundVoice *voice)
{
    return SndManager::GetInstance()->GetVoiceTime(voice);
}

// SetSampleTime: sets the time of a voice
void SetSampleTime(void *player, long time)
{
    SndManager::GetInstance()->SetVoiceTime((SoundVoice *)player, time);
}

// GetSampleLength: the length of a sample resource
long GetSampleLength(tdstBlockResourceMem *resource)
{
    return GetSampleResourceLength(&resource);
}

// GetPlatformVoiceCount: the number of voices of the renderer
long GetPlatformVoiceCount()
{
    return GetRendererVoiceCount();
}

// SetPlatformVoiceCount: sets the number of voices of the renderer
void SetPlatformVoiceCount(long count)
{
    SetRendererVoiceCount(count);
}

// LoadSampleResource: loads a sample that the game describes
void LoadSampleResource(SampleDesc *desc, Sample *sample, unsigned char *data)
{
    LoadSampleNow(desc, sample, data);
}

// UnloadSampleResource: frees what the renderer keeps of a sample
void UnloadSampleResource(Sample *sample)
{
    UnloadSampleData(sample, 0);
}

// SetSampleVolume: sets the volume of a sample resource
int SetSampleVolume(tdstBlockResourceMem *resource, long volume)
{
    int done = 0;

    if (resource) {
        ((Sample *)resource)->volume = volume;
        done = 1;
    }
    return done;
}

// PlayTransitionTracks: starts a theme with its first part
void * PlayTransitionTracks(ThemeResource *theme, tdstBlockResourceMem *first, tdstBlockResourceMem *following, const VoiceParam *param,
                           void *owner, long priority, ThemeVoice *user)
{
    return SndManager::GetInstance()->PlayTheme(&theme, &first, &following, param, owner, priority, user);
}

// AreTransitionTracksActive: whether a theme still plays
int AreTransitionTracksActive(void *player)
{
    return SndManager::GetInstance()->IsThemeActive((SoundVoice *)player);
}

// SetNextTransitionTracks: names the part a theme plays next
int SetNextTransitionTracks(void *player, tdstBlockResourceMem *resource)
{
    return SndManager::GetInstance()->SetNextPart((SoundVoice *)player, &resource);
}

// FadeTransitionTrack: fades one track of a theme
int FadeTransitionTrack(void *player, long volume, long time, long shape, unsigned long track, unsigned long stream)
{
    return SndManager::GetInstance()->FadeVoiceTrack((SoundVoice *)player, volume, time, shape, track, stream);
}

// AddMultiTrackErrors: collects what is wrong with a multitrack resource
void AddMultiTrackErrors(tdstBlockResourceMem *resource, long *errors)
{
    AddLoadedMultiTrackErrors(resource, errors);
}

// PauseMultiTrack: pauses the voice of a multitrack resource
void PauseMultiTrack(SoundVoice *voice)
{
    SndManager::GetInstance()->PauseVoice(voice);
}

// ResumeMultiTrack: lets the voice of a multitrack resource go on
void ResumeMultiTrack(SoundVoice *voice)
{
    SndManager::GetInstance()->ResumeVoice(voice);
}

// StopMultiTrack: stops the voice of a multitrack resource
void StopMultiTrack(SoundVoice *voice)
{
    SndManager::GetInstance()->StopVoice(voice);
}

// IsMultiTrackPlaying: whether the voice of a multitrack resource still plays
int IsMultiTrackPlaying(SoundVoice *voice)
{
    return SndManager::GetInstance()->IsVoiceActive(voice);
}

// UpdateMultiTrack: gives the voice of a multitrack resource its parameters
int UpdateMultiTrack(SoundVoice *voice, const VoiceParam *param)
{
    return SndManager::GetInstance()->UpdateVoice(voice, param);
}

// GetMultiTrackTime: the time the voice of a multitrack resource has played
long GetMultiTrackTime(SoundVoice *voice)
{
    return SndManager::GetInstance()->GetVoiceTime(voice);
}

// AddSilenceErrors: collects what is wrong with a silence
void AddSilenceErrors(tdstBlockResourceMem *resource, long *errors)
{
    AddLoadedErrors(resource, errors);
}

// PauseSilence: pauses the voice of a silence
void PauseSilence(SoundVoice *voice)
{
    SndManager::GetInstance()->PauseVoice(voice);
}

// ResumeSilence: lets the voice of a silence go on
void ResumeSilence(SoundVoice *voice)
{
    SndManager::GetInstance()->ResumeVoice(voice);
}

// StopSilence: stops the voice of a silence
void StopSilence(SoundVoice *voice)
{
    SndManager::GetInstance()->StopVoice(voice);
}

// IsSilencePlaying: whether the voice of a silence still plays
int IsSilencePlaying(SoundVoice *voice)
{
    return SndManager::GetInstance()->IsVoiceActive(voice);
}

// UpdateSilence: gives the voice of a silence its parameters
int UpdateSilence(SoundVoice *voice, const VoiceParam *param)
{
    return SndManager::GetInstance()->UpdateVoice(voice, param);
}

// GetSilenceTime: the time the voice of a silence has played
long GetSilenceTime(SoundVoice *voice)
{
    return SndManager::GetInstance()->GetVoiceTime(voice);
}

// CloseGameStream: ends a stream that the game fills itself
void CloseGameStream(long id)
{
    SndManager::GetInstance()->RemoveStream(id);
}

// PauseGameStream: pauses a stream that the game fills itself
void PauseGameStream(long id)
{
    SndManager::GetInstance()->PauseStream(id);
}

// ResumeGameStream: lets a stream that the game fills itself go on
void ResumeGameStream(long id)
{
    SndManager::GetInstance()->ResumeStream(id);
}

// GetGameStreamTime: the time a stream that the game fills itself has played
long GetGameStreamTime(long id)
{
    return SndManager::GetInstance()->GetStreamTime(id);
}

// PushGameStreamBuffer: gives a stream of the game a block and returns its number
long PushGameStreamBuffer(long id, const MixBlock *block, void *owner, int is_last)
{
    return SndManager::GetInstance()->PushStreamBuffer(id, block, owner, is_last);
}

// PushGameStreamReset: ends a part of a stream of the game
long PushGameStreamReset(long id)
{
    return SndManager::GetInstance()->PushStreamReset(id);
}

// FlushGameStream: drops the data of a stream of the game
void FlushGameStream(long id)
{
    SndManager::GetInstance()->FlushStream(id);
}

// GetLoadedTrack: the data the game loaded for a track
void * GetLoadedTrack(long track, long group)
{
    return SndManager::GetInstance()->GetTrackData(track, group);
}

// IsSampleStreamed: guess: whether a sample repeats without end
int IsSampleStreamed(const tdstTypeSampleMem *sample)
{
    return IsSampleLooped((tdstTypeSampleMem *)sample);
}

// GetDiskSampleSize: the size of the data of a sample in its bank file
unsigned long GetDiskSampleSize(const int *sample)
{
    return GetDiskSampleDataSize(sample);
}

// IsDiskSampleStreamed: whether the data of a sample in a bank file is streamed
int IsDiskSampleStreamed(const int *sample)
{
    return IsDiskSampleInStream(sample);
}

// IsMultiTrackStreamed: guess: whether a multitrack resource repeats without end
int IsMultiTrackStreamed(const tdstTypeMultiTrackMem *tracks)
{
    return IsMultiTrackLooped((tdstTypeMultiTrackMem *)tracks);
}

// GetDiskMultiTrackSize: the size of the data of a multitrack resource in its bank file
unsigned long GetDiskMultiTrackSize(const int *tracks)
{
    return GetDiskMultiTrackDataSize(tracks);
}

// GetPlatformRate: the sample rate the game asked for
unsigned long GetPlatformRate()
{
    return SndManager::GetInstance()->GetRate();
}

// RestorePlatformOutput: gives every voice its place on the renderer again
int RestorePlatformOutput()
{
    return SndManager::GetInstance()->RestoreOutput();
}

// ShutDownPlatform: guess: ends the streams of the renderer
void ShutDownPlatform()
{
    SndManager::GetInstance()->ShutDown();
}

// GetPlatformRoomEffect: the room effect of the listener
long GetPlatformRoomEffect()
{
    return SndManager::GetInstance()->GetRoomEffect();
}
