// synth_player.h -- the sounds that the synthesizer makes for impacts, rolling and scraping
#ifndef CAMPAIGN_LIB_DARE_SYNTH_PLAYER_H
#define CAMPAIGN_LIB_DARE_SYNTH_PLAYER_H

#include "sound_library.h"
#include "sound_list.h"
#include "voice_param.h"

extern "C" {
#include "bank_layout.h"
}

struct SoundVoice;
struct SynthCommand;
class SynthGroup;

// What the game tells about the contact of two objects. Rolling uses all values, the others use four.
struct SynthParam {
    long values[5];
};

// All names are invented.

// A sound of the synthesizer.
class SynthVoice {
public:
    SynthVoice(SoundVoice *new_voice, long new_id, long new_kind, tdstBlockResourceMem *new_resource);
    static void *operator new(unsigned int size);
    static void operator delete(void *memory);

    int is_stopping;
    int has_ended;
    long kind;
    long id;
    SoundVoice *voice;
    SynthGroup *group;
    tdstBlockResourceMem *resource;
};

typedef SoundList<SynthVoice *, SynthVoice *const &> SynthVoiceList;
typedef SoundList<SynthGroup *, SynthGroup *const &> SynthGroupList;

// The sounds that share an id. The latest one is the first.
class SynthGroup {
public:
    SynthGroup(long new_id);
    ~SynthGroup();
    static void *operator new(unsigned int size);
    static void operator delete(void *memory);

    long GetId();
    int IsCurrent(SynthVoice *voice);
    void Add(SynthVoice *voice);
    int Remove(SynthVoice *voice);
    void Clear();

private:
    SynthVoiceList voices;
    long id;
};

class SynthPlayer {
public:
    SynthPlayer();
    ~SynthPlayer();

    void PauseImpact(SynthVoice *voice);
    void PauseRolling(SynthVoice *voice);
    void PauseScraping(SynthVoice *voice);
    void ResumeImpact(SynthVoice *voice);
    void ResumeRolling(SynthVoice *voice);
    void ResumeScraping(SynthVoice *voice);
    SndReal GetImpactTime(SynthVoice *voice);
    SndReal GetRollingTime(SynthVoice *voice);
    SndReal GetScrapingTime(SynthVoice *voice);

    int LoadHeader(const tdstBlockResourceDisk *disk, tdstBlockResourceMem *resource);
    int Load(const tdstBlockResourceDisk *disk, tdstBlockResourceMem *resource, unsigned char *data);
    int GetState(tdstBlockResourceMem *resource);
    void AddErrors(tdstBlockResourceMem *resource, long *errors);
    long GetLength(tdstBlockResourceMem *resource);

    void Refresh(long resource_id);
    SynthVoice *StartImpact(long id, tdstBlockResourceMem **resource, const VoiceParam *param,
                            const SynthParam *synth_param, void *owner, long priority);
    SynthVoice *StartRolling(long id, tdstBlockResourceMem **resource, const VoiceParam *param,
                             const SynthParam *synth_param, void *owner, long priority);
    SynthVoice *StartScraping(long id, tdstBlockResourceMem **resource, const VoiceParam *param,
                              const SynthParam *synth_param, void *owner, long priority);
    int HasEnded(SynthVoice *voice);
    int IsImpactActive(SynthVoice *voice);
    int IsRollingActive(SynthVoice *voice);
    int IsScrapingActive(SynthVoice *voice);
    int UpdateParam(SynthVoice *voice, const VoiceParam *param);
    int UpdateRolling(SynthVoice *voice, const SynthParam *synth_param);
    int UpdateScraping(SynthVoice *voice, const SynthParam *synth_param);
    void Stop(SynthVoice *voice);
    int StopImpact(SynthVoice *voice);
    int StopRolling(SynthVoice *voice);
    int StopScraping(SynthVoice *voice);
    void StopSounds(tdstBlockResourceMem *resource);

private:
    SynthGroup *FindGroup(long id);
    void EndVoices(long id);
    void EndVoices(long id, long kind);
    SoundVoice *FindVoice(long id, long kind);
    SoundVoice *FindVoice(long id);
    SynthGroup *AddToGroup(SynthVoice *voice);
    void RemoveFromGroup(SynthVoice *voice);
    SynthVoice *NewVoice(SoundVoice *voice, long id, long kind, tdstBlockResourceMem *resource);
    void DeleteVoice(SynthVoice *voice);
    SynthVoice *Start(long id, tdstBlockResourceMem **resource, const VoiceParam *param,
                      const SynthCommand *command, void *owner, long priority);

    SynthVoiceList voices;
    SynthGroupList groups;
};

extern SynthPlayer GSynthPlayer;

SynthPlayer *GetSynthPlayer();

#endif
