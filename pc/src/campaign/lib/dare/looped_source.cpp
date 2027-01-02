// looped_source.cpp -- plays a resource whose end repeats

#include <stdio.h>

#include "looped_source.h"

// LoopedSource::PartRead: starts the loop when the data before it has been read
void __stdcall LoopedSource::PartRead(void *user)
{
    LoopedSource *looped = (LoopedSource *)user;
    if (looped && looped->source) {
        looped->tracker->Close(looped->input);
        looped->source->Restart(&looped->loop_data, looped->resource);
        looped->tracker->Reset();
        looped->input = looped->tracker->Open(looped->source->GetOutput());
    }
    looped->is_loop_open = 0;
    looped->is_in_loop = 1;
}

// LoopedSource::WaitDone: nothing waits
void __stdcall LoopedSource::WaitDone(void *user)
{
}

// LoopedSource::GetLoopStart: the time at which the loop of a resource starts
long LoopedSource::GetLoopStart(tdstBlockResourceMem *resource)
{
    if (resource->eType == TYPE_SAMPLE) {
        return SND_fn_rDivRealRealSnd(((SampleResource *)resource)->loop_start_samples,
                                      ((SampleResource *)resource)->rate);
    }
    return 0;
}

// LoopedSource::~LoopedSource
LoopedSource::~LoopedSource()
{
}

// LoopedSource::SetParam: passes the pitch, the volume and the position to the source
void LoopedSource::SetParam(const VoiceParam *new_param)
{
    SND_fn_vMemCopySnd(&param, new_param, sizeof(param));
    if (((SampleResource *)resource)->source.is_external && param.Freq > 1 << 16) {
        char message[1024];
        sprintf(message,
                "Pitch factor cannot be greater than 1.0 for streamed resources 0x%x.\n"
                "Pitch ratio will be clamped to 1.0",
                resource->Id);
        SND_fn_vDisplayErrorEx(E_uwSndInvalidDynParamForResource, message, 3);
        param.Freq = 1 << 16;
    }
    if (source) {
        source->SetParam(&param);
    }
}

// LoopedSource::Build: makes the stages and joins them
int LoopedSource::Build()
{
    if (CreatePlayTracker(&tracker, &format)) {
        return 0;
    }
    tracker->SetEndCallback(PartEnds, this);
    tracker->SetPartReadCallback(PartRead, this);
    tracker->SetWaitCallback(WaitDone, this);
    int error;
    if (first_data.size > 0) {
        error = CreateResourceSource(&source, &first_data, &format, resource, &param);
    } else {
        error = CreateResourceSource(&source, &loop_data, &format, resource, &param);
    }
    if (error) {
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
    tracker->is_immediate = 1;
    return 1;
}

// LoopedSource::FreeStages
void LoopedSource::FreeStages()
{
    if (source) {
        DestroyResourceSource(&source);
        source = 0;
    }
    if (tracker) {
        DestroyPlayTracker(&tracker);
        tracker = 0;
    }
}

// LoopedSource::Pause: pauses every stage
void LoopedSource::Pause()
{
    if (tracker) {
        tracker->Pause();
    }
    if (source) {
        source->Pause();
    }
}

// LoopedSource::SetTime: moves the reading position
void LoopedSource::SetTime(long time)
{
    if (source) {
        if (is_in_loop) {
            source->SetTime(time - loop_start);
        } else {
            source->SetTime(time);
        }
    }
}

// LoopedSource::Fade: a loop does not fade
void LoopedSource::Fade(long time, long shape, long volume, FadeCallback callback, void *callback_user)
{
}

// LoopedSource::SetVolume: a loop does not fade
void LoopedSource::SetVolume(long volume)
{
}

// LoopedSource::GetTime: the time that is heard now, from the start of the resource
long LoopedSource::GetTime()
{
    if (!source) {
        return MIX_NO_TIME;
    }
    long time = source->GetTime();
    if (is_in_loop && time != MIX_NO_TIME && time != MIX_TIME_ENDED) {
        time += loop_start;
    }
    return time;
}

// LoopedSource::GetVolumes: the volumes of the two speakers
void LoopedSource::GetVolumes(long *left, long *right)
{
    source->GetVolumes(left, right);
}

// LoopedSource::GetOutput: the last stage
MixSource *LoopedSource::GetOutput()
{
    return tracker;
}

// LoopedSource::HasEnded: whether the last stage has played everything
int LoopedSource::HasEnded()
{
    return tracker->HasEnded();
}

// LoopedSource::SetTrackVolume: moves the volume of a track that the game sets
void LoopedSource::SetTrackVolume(long volume, long time, long shape, long track, long group)
{
    if (resource->eType == TYPE_MULTITRACK) {
        source->SetTrackVolume(volume, time, shape, track, group);
    }
}

// LoopedSource::FadeTrackVolume: fades a track on top of the volume that the game sets
void LoopedSource::FadeTrackVolume(long volume, long time, long shape, long track, long group)
{
    if (resource->eType == TYPE_MULTITRACK) {
        source->FadeTrackVolume(volume, time, shape, track, group);
    }
}

// LoopedSource::GetFadeState: a loop does not fade
void LoopedSource::GetFadeState(FadeState *state)
{
}

// LoopedSource::SetFadeState: a loop does not fade
void LoopedSource::SetFadeState(const FadeState *state)
{
}

// CreateLoopedSource: makes the source of a resource whose end repeats
int CreateLoopedSource(SoundSource **source, MixFormat *format, tdstBlockResourceMem *resource,
                       const VoiceParam *param)
{
    if (!resource) {
        return -1;
    }
    LoopedSource *new_source = new LoopedSource;
    if (!new_source) {
        return -1;
    }
    if (!new_source->SetFormat(format)) {
        delete new_source;
        return -1;
    }
    GetLoopData(&new_source->loop_data, resource);
    GetFirstData(&new_source->first_data, resource);
    new_source->loop_start = LoopedSource::GetLoopStart(resource);
    new_source->resource = resource;
    if (!new_source->Build()) {
        delete new_source;
        return -1;
    }
    new_source->SetParam(param);
    *source = new_source;
    return 0;
}
