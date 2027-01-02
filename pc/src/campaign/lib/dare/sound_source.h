// sound_source.h -- what plays a resource or a stream of the game through the software mixer
#ifndef CAMPAIGN_LIB_DARE_SOUND_SOURCE_H
#define CAMPAIGN_LIB_DARE_SOUND_SOURCE_H

#include "fade_filter.h"
#include "mix_source.h"
#include "resource_layout.h"
#include "voice_param.h"

// All names of this header are invented. A source builds the stages for one sound and hands the last one to the mixer.

class SoundSource {
public:
    static void *operator new(unsigned int size);
    static void operator delete(void *memory);

    typedef void(__stdcall *FadeCallback)(void *user);

    SoundSource();
    ~SoundSource() {}

    virtual int IsValidFormat(MixFormat *new_format);
    virtual int SetFormat(MixFormat *new_format);
    virtual void Pause() = 0;
    virtual void Resume() = 0;
    virtual void SetTime(long time) = 0;
    virtual void Fade(long time, long shape, long volume, FadeCallback callback, void *callback_user) = 0;
    virtual void SetVolume(long volume) = 0;
    virtual long GetTime() = 0;
    virtual void GetVolumes(long *left, long *right) = 0;
    virtual MixSource *GetOutput() = 0;
    virtual int HasEnded();
    virtual void SetParam(const VoiceParam *param) = 0;
    virtual void SetTrackVolume(long volume, long time, long shape, long track, long group) {}
    virtual void FadeTrackVolume(long volume, long time, long shape, long track, long group) {}
    virtual void GetFadeState(FadeState *state) = 0;
    virtual void SetFadeState(const FadeState *state) = 0;

    tdstBlockResourceMem *resource;
    int is_attached;
    unsigned long unk_0c[4];
    int closing;
    MixFormat format;
    unsigned long unk_30[5];
};

// Plays one resource.
class ResourceSource : public SoundSource {
public:
    typedef void (*DestroyFunction)(ResourceSource **source);

    ResourceSource();
    ~ResourceSource();

    virtual int SetNextData(const SourceData *next_data, tdstBlockResourceMem *next_resource) = 0;
    virtual int Restart(const SourceData *new_data, tdstBlockResourceMem *new_resource) = 0;

    void SetDolbyAngle(long angle) { dolby_angle = angle; }
    long GetDolbyAngle() { return dolby_angle; }

    DestroyFunction destroy;
    SourceData data;
    long dolby_angle;
};

int CreateResourceSource(ResourceSource **source, const SourceData *data, MixFormat *format,
                         tdstBlockResourceMem *resource, const VoiceParam *param);
void DestroyResourceSource(ResourceSource **source);

#endif
