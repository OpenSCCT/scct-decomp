// sound_manager.h -- the class that owns the renderer, the mixers and every playing voice (sndmanager.cpp)
#ifndef CAMPAIGN_LIB_DARE_SOUND_MANAGER_H
#define CAMPAIGN_LIB_DARE_SOUND_MANAGER_H

#include "linked_list.h"
#include "rdsound3d.h"
#include "resource_players.h"
#include "voice_pool.h"

// The class SndManager and its member m_pRenderer are named in the sibling builds. The other names are invented.

class ThemeSource;
struct SoundVoice;

// What a source hands on to its mixer.
struct PcmFormat {
    unsigned long bits;
    unsigned long channels;
    unsigned long rate;
};

// Produces sound data. The names of its slots are invented.
class SoundSource {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Pause();
    virtual void Resume();
    virtual void SetPitch(long pitch);
    virtual void FadeTrack(long volume, long time, long shape, unsigned long track, unsigned long stream);
    virtual void Slot6();
    virtual long GetTime();
    virtual void Slot8();
    virtual MixSource *GetOutput();
    virtual int HasEnded();
    virtual void SetParam(const VoiceParam *param);
    virtual void SetTrackData(void *data, long unk_1, long unk_2, long track, long group);
    virtual void RemoveTrackData(long unk_0, long unk_1, long unk_2, long unk_3, long unk_4);

    unsigned long unk_04[6];
    int closing;
    unsigned long unk_20[9];
    void *callback_owner;
};

// A source that the game fills itself.
class StreamSource : public SoundSource {
public:
    long Write(void *data, unsigned long size, long flags);
    long GetFreeSize();
    void Flush();
};

// Plays the parts of a theme one after the other.
class ThemeSource : public SoundSource {
public:
    void SetUser(void *new_user);
    int SetNextPart(tdstBlockResourceMem *resource);
};

// A sound that a program computes.
class SynthSource : public SoundSource {
public:
    long GetTimeLeft();
    long GetPartTime();
    long GetPartLength();
    int Release();
    int Trigger();
    int IsReleased();
    int Excite(const long *values);
    int PlayParts(const long *values);
    int Change(const long *values);
    void End();
    void EndPart();
    void Cut();
    int SetExcitationValues(const void *values);
    void SetSynthParam(const void *values);
    void SetExcitation(long value);
};

// Joins sources to one.
class SoundMixer {
public:
    virtual int Open(void *source);
    virtual int Reopen(void *source, int force);
    virtual int Close(int index);
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void SetVolume(long volume);
};

struct StreamInput {
    StreamSource *source;
    long index;
    long id;
    StreamInput *next;
    StreamInput *previous;
    LinkedList<StreamInput> *list;
};

enum TrackType { TRACK_ONE_SHOT = 0, TRACK_LOOPED = 1, TRACK_THEME = 2, TRACK_SYNTH = 3 };
enum TrackState { TRACK_STOPPED = 0, TRACK_PLAYING = 1, TRACK_CLOSING = 2 };

// The part of a voice that plays from a source.
struct SourceTrack {
    int state;
    int type;
    int paused;
    SoundSource *source;
    int is_mixed;                   // the mixer plays it, not a hardware stream
    long index;
    unsigned long occlusion[27];
};

struct SoundVoice {
    PooledVoice *sample_voice;
    int is_source;
    SourceTrack track;
    SoundVoice *next;
    SoundVoice *previous;
    LinkedList<SoundVoice> *list;
};

#define NO_SAMPLE_VOICE ((PooledVoice *)-1)
#define NO_SOUND_VOICE ((SoundVoice *)-1)
#define NO_MIXER_INDEX (-1)
#define NO_HARDWARE_INDEX 0xffff

// The data of the tracks of a multitrack resource that the game loads itself.
struct TrackDataList {
    void **items;
    long count;
};

// A stream of the game as it describes it.
struct StreamInfo {
    long format;
    unsigned long bits;
    unsigned long channels;
    unsigned long rate;
};

struct StreamSetup;
struct SoundSettings;

struct SoundVoice;

enum SynthCommandKind { SYNTH_EXCITE = 0, SYNTH_PLAY_PARTS = 1, SYNTH_CHANGE = 2 };

// What a synth sound does when it starts.
struct SynthCommand {
    long kind;
    long values[5];
};

// The listener of the DirectSound renderer.
class ReverbListener {
public:
    long SetRoomEffect(long value);
};

class SndManager {
public:
    SndManager();
    ~SndManager();

    static SndManager *GetInstance();
    static SoundRenderer *GetRenderer();

    int Init(MixFormat *settings, const SoundSettings *renderer_settings);
    void End();
    void Update();
    int SetOutputMode(long mode);
    long GetOutputMode();
    int SupportsOutputMode(long mode);
    unsigned long GetRate();
    int RestoreOutput();
    void ShutDown();

    long AddStream(const StreamInfo *info, StreamSetup *setup, const VoiceParam *param, unsigned long *buffer_size);
    void RemoveStream(long id);
    void SetStreamParam(long id, const VoiceParam *param);
    void PauseStream(long id);
    void ResumeStream(long id);
    long WriteStream(long id, void *data, unsigned long size, long flags);
    long GetStreamFreeSize(long id);
    void FlushStream(long id);
    long GetStreamTime(long id);

    void StopVoice(SoundVoice *voice);
    int IsVoiceActive(SoundVoice *voice);
    int IsThemeActive(SoundVoice *voice);
    int UpdateVoice(SoundVoice *voice, const VoiceParam *param);
    void PauseVoice(SoundVoice *voice);
    void ResumeVoice(SoundVoice *voice);
    long GetVoiceTime(SoundVoice *voice);
    long GetThemeVoiceTime(SoundVoice *voice);
    void PauseThemeVoice(SoundVoice *voice);
    void ResumeThemeVoice(SoundVoice *voice);
    void SetVoicePitch(SoundVoice *voice, long pitch);
    int FadeVoiceTrack(SoundVoice *voice, long volume, long time, long shape, unsigned long track,
                       unsigned long stream);
    int SetNextPart(SoundVoice *voice, tdstBlockResourceMem **resource);
    long GetSynthTime(SoundVoice *voice, long kind);
    int ReleaseSynth(SoundVoice *voice);
    int TriggerSynth(SoundVoice *voice);
    int IsSynthReleased(SoundVoice *voice);
    void SetSynthExcitation(SoundVoice *voice, long value);
    SoundVoice *StartSynth(SoundVoice *voice, tdstBlockResourceMem **resource, void *owner, const VoiceParam *param,
                           const SynthCommand *command, long priority);
    int StopSynth(SoundVoice *voice, long how);
    int ExciteSynth(SoundVoice *voice, const void *values);
    int UpdateSynth(SoundVoice *voice, const void *values);
    SoundVoice *PlayTheme(ThemeResource **theme, tdstBlockResourceMem **first, tdstBlockResourceMem **following,
                          const VoiceParam *param, void *owner, long priority, void *user);
    SoundVoice *PlaySynth(tdstBlockResourceMem **resource, VoiceParam *param, void *owner);

    void SetRollOff(const RollOffParam *rolloff);
    void SetDopplerFactor(long factor);
    long StartListener(const MicroParam *listener, long id);
    void UpdateListener(long id, const MicroParam *listener);
    void StopListener(long id);
    void SetReverb(long id);
    int SetReverbSlot(int value);
    long GetRoomEffect();
    long SetRoomEffect(long value);
    int SetMixerVolume(long volume);
    void SetPartEndedCallback(void *callback);
    void SetNextPartCallback(void *callback);
    int SetFormat(const MixFormat *new_format);

    void InitTrackData(TrackDataList *list);
    void FreeTrackData(TrackDataList *list);
    void *GetTrackData(long track, long group);
    void AddTrackData(void *data, long unk_1, long unk_2, long track, long group);
    void RemoveTrackData(long unk_0, long unk_1, long unk_2, long unk_3, long unk_4);

    int StartMixing(SourceTrack *track, tdstBlockResourceMem **resource, long priority);
    int UpdateTrack(SourceTrack *track, const VoiceParam *param);
    int IsTrackActive(SourceTrack *track);
    void ReleaseTrack(SourceTrack *track);
    int AttachTrack(SourceTrack *track, tdstBlockResourceMem **resource, long priority);
    int DetachTrack(SourceTrack *track);
    void PauseTrack(SourceTrack *track);
    void ResumeTrack(SourceTrack *track);
    long GetTrackTime(SourceTrack *track);
    int IsAttached(SourceTrack *track);

private:
    int IsFormatSupported(const MixFormat *new_format);
    int SetSpeakers(long mode);
    StreamInput *FindStream(long id);
    int OpenStream(StreamInput *input);
    int CloseStream(StreamInput *input);
    SoundVoice *NewVoice(tdstBlockResourceMem *resource, const VoiceParam *param, void *owner);
    void DeleteVoice(SoundVoice **voice);
    int CreateSource(SourceTrack *track, tdstBlockResourceMem **resource, VoiceParam *param);
    int CreateOneShotSource(SourceTrack *track, tdstBlockResourceMem **resource, MixFormat *source_format,
                            VoiceParam *param);
    int CreateLoopedSource(SourceTrack *track, tdstBlockResourceMem **resource, MixFormat *source_format,
                           VoiceParam *param);
    int CreateThemeSource(SourceTrack *track, ThemeResource **theme, tdstBlockResourceMem **first,
                          tdstBlockResourceMem **following, const VoiceParam *param, void *user);
    int StartThemeVoice(SoundVoice *voice, ThemeResource **theme, tdstBlockResourceMem **first,
                        tdstBlockResourceMem **following, const VoiceParam *param, void *owner, long priority,
                        void *user);
    void StoreTrackData(void *data, long track, long group);

    int initialized;
    VoicePool samples;
    VoicePoolCallbacks calls;
    int mixer_index;
    SoundMixer *mixer;
    unsigned long unk_54;
    SoundMixer *output;
    long next_stream_id;
    unsigned long rate;
    long mixer_volume;
    MixFormat format;
    LinkedList<StreamInput> streams;
    LinkedList<SoundVoice> voices;
    long output_mode;
    long unk_94;
    long unk_98;

    static SoundRenderer *m_pRenderer;
};

extern SndManager GSndManager;

#endif
