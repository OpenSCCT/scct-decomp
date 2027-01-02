// theme_source.h -- plays the parts of a theme one after the other
#ifndef CAMPAIGN_LIB_DARE_THEME_SOURCE_H
#define CAMPAIGN_LIB_DARE_THEME_SOURCE_H

#include "play_tracker.h"
#include "sound_source.h"

// All names of this header are invented.

class ThemeSource : public SoundSource {
public:
    ThemeSource();
    ~ThemeSource();

    virtual void Pause();
    virtual void Resume();
    virtual void SetTime(long time);
    virtual void Fade(long time, long shape, long volume, FadeCallback callback, void *callback_user);
    virtual void SetVolume(long volume);
    virtual long GetTime();
    virtual void GetVolumes(long *left, long *right);
    virtual MixSource *GetOutput();
    virtual void SetParam(const VoiceParam *new_param);
    virtual void SetTrackVolume(long volume, long time, long shape, long track, long group);
    virtual void FadeTrackVolume(long volume, long time, long shape, long track, long group);
    virtual void GetFadeState(FadeState *state);
    virtual void SetFadeState(const FadeState *state);

    void SetUser(void *new_user);
    int SetNextPart(tdstBlockResourceMem *new_resource);
    int Build(const VoiceParam *new_param);
    void FreeStages();
    void UpdateParam();

    static SourceData GetSourceData(tdstBlockResourceMem *resource);

private:
    static void __stdcall WaitDone(void *user);
    static void __stdcall PartEnds(void *user);
    static void __stdcall PartHeard(void *user);
    static void __stdcall PartRead(void *user);

public:
    void *user;

private:
    PlayTracker *tracker;
    int input;
    ResourceSource *source;
    ResourceSource *next_source;

public:
    tdstBlockResourceMem *part;
    tdstBlockResourceMem *next_part;

private:
    tdstBlockResourceMem *part_after_next;
    int is_part_ending;
    int is_fading;
    long unk_6c;
    FadeCallback fade_callback;
    void *fade_user;
    VoiceParam param;
};

void SetThemePartEndedCallback(void *callback);
void SetThemeNextPartCallback(void *callback);
void EndThemeSources();
int CreateThemeSource(ThemeSource **source, MixFormat *format, tdstBlockResourceMem *first,
                      tdstBlockResourceMem *following, const VoiceParam *param);
void DestroyThemeSource(ThemeSource **source);

#endif
