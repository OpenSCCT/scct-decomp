// streamed_source.h -- plays the samples that the game delivers itself
#ifndef CAMPAIGN_LIB_DARE_STREAMED_SOURCE_H
#define CAMPAIGN_LIB_DARE_STREAMED_SOURCE_H

#include "mix_chain.h"
#include "play_tracker.h"
#include "sound_source.h"
#include "stream_inputs.h"

// All names of this header are invented.

class StreamSource : public SoundSource {
public:
    // Which part of the stream is heard.
    enum PartState { PART_PLAYING = 0, PART_ENDED = 1, PART_READ = 2 };

    StreamSource();
    ~StreamSource();

    virtual void Pause();
    virtual void Resume();
    virtual void SetTime(long time);
    virtual void Fade(long time, long shape, long volume, FadeCallback callback, void *callback_user);
    virtual void SetVolume(long volume);
    virtual long GetTime();
    virtual void GetVolumes(long *left, long *right);
    virtual MixSource *GetOutput();
    virtual int HasEnded();
    virtual void SetParam(const VoiceParam *param);
    virtual void SetTrackVolume(long volume, long time, long shape, long track, long group);
    virtual void FadeTrackVolume(long volume, long time, long shape, long track, long group);
    virtual void GetFadeState(FadeState *state);
    virtual void SetFadeState(const FadeState *state);

    void SetInputKind(long kind);
    void FreeStages();
    long GetLength();
    int PushBuffer(const MixBlock *block, void *owner, int is_last);
    int PushReset();
    void Clear();
    void Reopen();
    int IsStereo();

    static void __stdcall OnEnd(void *user);
    static void __stdcall OnPartHeard(void *user);
    static void __stdcall OnPartRead(void *user);

    MixChain *chain;
    SampleInput *stream_input;
    PlayTracker *tracker;
    int chain_input;
    int tracker_input;
    void(__stdcall *ended)(void *user);
    void *ended_user;
    int part_state;
    SampleResource description;     // stands for the resource that a stream does not have
    unsigned long unk_b8[5];
    long input_kind;
    MixFormat input_format;
};

int CreateStreamSource(StreamSource **source, long type, MixFormat *input_format, MixFormat *format,
                       const StreamSetup *setup, long id);
void DestroyStreamSource(StreamSource **source);

#endif
