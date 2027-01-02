// synth_source.h -- plays the sounds that the synthesizer makes for impacts, rolling and scraping
#ifndef CAMPAIGN_LIB_DARE_SYNTH_SOURCE_H
#define CAMPAIGN_LIB_DARE_SYNTH_SOURCE_H

#include "group_mixer.h"
#include "impact_noise.h"
#include "low_pass_filter.h"
#include "rate_converter.h"
#include "sound_source.h"
#include "surface_player.h"

// All names of this header are invented.

// How an object rolls. The meaning of the first value is not known.
struct RollingParam {
    long unk_00;
    ContactParam contact;
};

class SynthSource : public SoundSource {
public:
    SynthSource();
    ~SynthSource();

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

    int Build(tdstBlockResourceMem *new_resource);
    void FreeStages();

    int StartImpact(const ContactParam *contact);
    int SetImpactBody(const ContactParam *contact);
    void Refresh(long resource_id);
    void StopImpact();
    long GetImpactTime();
    int IsImpactPlaying();

    int StartRolling(const RollingParam *rolling);
    int UpdateRolling(const RollingParam *rolling);
    void StopRolling();
    long GetRollingTime();
    int IsRollingPlaying();

    int StartScraping(const ContactParam *contact);
    int UpdateScraping(const ContactParam *contact);
    void StopScraping();
    long GetScrapingTime();
    int IsScrapingPlaying();

private:
    SynthBody *FindBody(long id);
    float GetFilterFrequency(float speed);
    int BuildImpact();
    int OpenImpact(const ModeList *modes);
    int BuildRolling(const RollingParam *rolling);
    int OpenRolling(const ModeList *modes);
    int BuildScraping(const ContactParam *contact);
    int OpenScraping(const ModeList *modes);
    float GetContactTime(long surface);
    void SetPosition(const PrivateSoundParam *param);

    int has_impact_noise;
    int has_rolling_filter;
    MixFormat body_format;
    RateConverter *converter;
    PanFilter *pan;
    FadeFilter *fade;
    ToneStage *impact_tone;
    ImpactNoise *impact_noise;
    SurfacePlayer *rolling_player;
    SurfacePlayer *scraping_player;
    GroupMixer *body_mixer;
    unsigned long unk_7c;
    unsigned long unk_80;
    SoftwareMixer *mixer;
    LowPassFilter *rolling_filter;
    const SynthBodyList *bodies;
    long dolby_angle;
    long rolling_filter_input;
    int filter_input;
    long rolling_input;
    long scraping_input;
    long impact_tone_input;
    int impact_noise_input;
};

int CreateSynthSource(SynthSource **source, MixFormat *format, tdstBlockResourceMem *resource,
                      const VoiceParam *param);
void DestroySynthSource(SynthSource **source);

#endif
