// theme_source.cpp -- plays the parts of a theme one after the other

#include "sound_manager.h"
#include "theme_source.h"

extern "C" void __cdecl queue_mixer_callback(void *callback, void *context);

// Whom the themes call back.
struct ThemeCallbacks {
    void *part_ended;
    void *next_part;
};

static ThemeCallbacks GThemeCallbacks;

// ThemeSource::~ThemeSource
ThemeSource::~ThemeSource()
{
}

// ThemeSource::GetSourceData: where the data of a part lies
SourceData ThemeSource::GetSourceData(tdstBlockResourceMem *resource)
{
    SndManager::GetInstance();
    const SourceData *data = (const SourceData *)FindResourceStream(resource);
    if (data) {
        return *data;
    }
    SourceData no_data;
    SND_fn_vMemsetSnd(&no_data, 0, sizeof(no_data));
    return no_data;
}

// ThemeSource::WaitDone: ends the theme when its fade is over
void __stdcall ThemeSource::WaitDone(void *user)
{
    ThemeSource *theme = (ThemeSource *)user;
    if (theme) {
        theme->is_fading = 0;
        theme->is_part_ending = 0;
        theme->tracker->Close(theme->input);
        if (theme->source) {
            DestroyResourceSource(&theme->source);
            theme->source = 0;
        }
        if (theme->next_source) {
            DestroyResourceSource(&theme->next_source);
            theme->next_source = 0;
        }
        theme->part = 0;
        theme->next_part = 0;
        theme->part_after_next = 0;
        if (theme->fade_callback) {
            theme->fade_callback(theme->fade_user);
        }
    }
}

// ThemeSource::PartEnds: opens the next part and asks the game for the one after it
void __stdcall ThemeSource::PartEnds(void *user)
{
    SourceData data;
    ThemeSource *theme = (ThemeSource *)user;
    if (theme) {
        if (theme->next_part) {
            if (theme->part->eType != theme->next_part->eType && !theme->is_part_ending) {
                data = GetSourceData(theme->next_part);
                CreateResourceSource(&theme->next_source, &data, &theme->format, theme->next_part, &theme->param);
            } else {
                data = GetSourceData(theme->next_part);
                theme->source->SetNextData(&data, theme->next_part);
            }
        }
        if (GThemeCallbacks.next_part && !theme->is_part_ending) {
            theme->is_part_ending = 1;
            queue_mixer_callback(GThemeCallbacks.next_part, theme->user);
        }
        theme->is_part_ending = 1;
    }
}

// ThemeSource::PartHeard: tells the game that a part is over
void __stdcall ThemeSource::PartHeard(void *user)
{
    ThemeSource *theme = (ThemeSource *)user;
    if (theme && GThemeCallbacks.part_ended) {
        queue_mixer_callback(GThemeCallbacks.part_ended, theme->user);
    }
}

// SetThemePartEndedCallback: sets whom to tell that a part is over
void SetThemePartEndedCallback(void *callback)
{
    GThemeCallbacks.part_ended = callback;
}

// SetThemeNextPartCallback: sets whom to ask for the next part
void SetThemeNextPartCallback(void *callback)
{
    GThemeCallbacks.next_part = callback;
}

// EndThemeSources: there is nothing to end
void EndThemeSources()
{
}

// ThemeSource::SetNextPart: takes the part to play next
int ThemeSource::SetNextPart(tdstBlockResourceMem *new_resource)
{
    if (is_part_ending) {
        if (next_part) {
            part_after_next = new_resource;
        } else {
            next_part = new_resource;
            if (part->eType != new_resource->eType) {
                SourceData data = GetSourceData(new_resource);
                CreateResourceSource(&next_source, &data, &format, next_part, &param);
            } else {
                SourceData data = GetSourceData(new_resource);
                source->SetNextData(&data, next_part);
            }
        }
    } else if (part) {
        next_part = new_resource;
    } else {
        SourceData data = GetSourceData(new_resource);
        if (CreateResourceSource(&source, &data, &format, new_resource, &param)) {
            return 0;
        }
        input = tracker->Open(source->GetOutput());
        if (input == MIX_NO_INPUT) {
            DestroyResourceSource(&source);
            return 0;
        }
        part = new_resource;
        resource = new_resource;
    }
    return 1;
}

// ThemeSource::FreeStages
void ThemeSource::FreeStages()
{
    if (source) {
        DestroyResourceSource(&source);
    }
    if (next_source) {
        DestroyResourceSource(&next_source);
    }
    if (tracker) {
        DestroyPlayTracker(&tracker);
    }
}

// ThemeSource::GetTime: the time that is heard now
long ThemeSource::GetTime()
{
    return tracker->GetTime();
}

// ThemeSource::SetTime: moves the reading position
void ThemeSource::SetTime(long time)
{
    source->SetTime(time);
}

// ThemeSource::GetVolumes: the volumes of the two speakers
void ThemeSource::GetVolumes(long *left, long *right)
{
    if (source) {
        source->GetVolumes(left, right);
        return;
    }
    *left = 0;
    *right = 0;
}

// ThemeSource::Fade: fades the part and calls back when the time is over
void ThemeSource::Fade(long time, long shape, long volume, FadeCallback callback, void *callback_user)
{
    is_fading = 1;
    fade_callback = callback;
    fade_user = callback_user;
    if (source) {
        source->Fade(time, shape, volume, 0, 0);
    }
    tracker->StartWait(time, shape, volume);
}

// ThemeSource::SetVolume: a theme does not take it
void ThemeSource::SetVolume(long volume)
{
}

// ThemeSource::GetOutput: the last stage
MixSource *ThemeSource::GetOutput()
{
    return tracker;
}

// ThemeSource::UpdateParam: passes the parameters to the source again
void ThemeSource::UpdateParam()
{
    if (source) {
        source->SetParam(&param);
    }
}

// ThemeSource::SetParam: passes the pitch, the volume and the position to the source
void ThemeSource::SetParam(const VoiceParam *new_param)
{
    SND_fn_vMemCopySnd(&param, new_param, sizeof(param));
    if (source) {
        source->SetParam(&param);
    }
}

// ThemeSource::SetTrackVolume: moves the volume of a track that the game sets
void ThemeSource::SetTrackVolume(long volume, long time, long shape, long track, long group)
{
    if (source) {
        source->SetTrackVolume(volume, time, shape, track, group);
    }
    if (next_source) {
        next_source->SetTrackVolume(volume, time, shape, track, group);
    }
}

// ThemeSource::FadeTrackVolume: fades a track on top of the volume that the game sets
void ThemeSource::FadeTrackVolume(long volume, long time, long shape, long track, long group)
{
    if (source) {
        source->FadeTrackVolume(volume, time, shape, track, group);
    }
    if (next_source) {
        next_source->FadeTrackVolume(volume, time, shape, track, group);
    }
}

// ThemeSource::GetFadeState: a theme does not tell
void ThemeSource::GetFadeState(FadeState *state)
{
}

// ThemeSource::SetFadeState: a theme does not take it
void ThemeSource::SetFadeState(const FadeState *state)
{
}

// DestroyThemeSource
void DestroyThemeSource(ThemeSource **source)
{
    ThemeSource *theme = *source;
    if (theme) {
        theme->FreeStages();
        delete theme;
        *source = 0;
    }
}

// ThemeSource::PartRead: goes on with the next part when the current one has been read
void __stdcall ThemeSource::PartRead(void *user)
{
    ThemeSource *theme = (ThemeSource *)user;
    if (theme) {
        if (theme->next_part) {
            theme->tracker->Close(theme->input);
            if (theme->next_source) {
                if (theme->is_fading) {
                    FadeState state;
                    theme->source->GetFadeState(&state);
                    theme->next_source->SetFadeState(&state);
                }
                theme->next_source->SetDolbyAngle(theme->source->GetDolbyAngle());
                DestroyResourceSource(&theme->source);
                theme->source = theme->next_source;
                theme->next_source = 0;
            }
            theme->part = theme->next_part;
            theme->resource = theme->next_part;
            theme->next_part = theme->part_after_next;
            theme->part_after_next = 0;
            {
                SourceData data = GetSourceData(theme->part);
                theme->source->Restart(&data, theme->part);
            }
            theme->tracker->Reset();
            theme->input = theme->tracker->Open(theme->source->GetOutput());
            theme->UpdateParam();
        } else {
            theme->part_after_next = 0;
            theme->next_part = 0;
            theme->part = 0;
            theme->resource = 0;
            theme->tracker->Close(theme->input);
            DestroyResourceSource(&theme->source);
            theme->source = 0;
        }
        theme->is_part_ending = 0;
    }
}

// ThemeSource::Build: makes the stages and joins them
int ThemeSource::Build(const VoiceParam *new_param)
{
    SourceData data;
    if (CreatePlayTracker(&tracker, &format)) {
        goto failed;
    }
    tracker->SetEndCallback(PartEnds, this);
    tracker->SetPartReadCallback(PartRead, this);
    tracker->SetWaitCallback(WaitDone, this);
    tracker->SetPartHeardCallback(PartHeard, this);
    data = GetSourceData(part);
    if (CreateResourceSource(&source, &data, &format, part, new_param)) {
        goto failed;
    }
    input = tracker->Open(source->GetOutput());
    if (input == MIX_NO_INPUT) {
failed:
        if (tracker) {
            DestroyPlayTracker(&tracker);
        }
        if (source) {
            DestroyResourceSource(&source);
        }
        return 0;
    }
    SetParam(new_param);
    return 1;
}

// CreateThemeSource: makes the source of a theme
int CreateThemeSource(ThemeSource **source, MixFormat *format, tdstBlockResourceMem *first,
                      tdstBlockResourceMem *following, const VoiceParam *param)
{
    if (!first) {
        return -1;
    }
    ThemeSource *new_source = new ThemeSource;
    if (!new_source) {
        return -1;
    }
    new_source->next_part = following;
    new_source->part = first;
    new_source->resource = first;
    if (!new_source->SetFormat(format)) {
        delete new_source;
        return -1;
    }
    if (!new_source->Build(param)) {
        delete new_source;
        return -1;
    }
    *source = new_source;
    return 0;
}
