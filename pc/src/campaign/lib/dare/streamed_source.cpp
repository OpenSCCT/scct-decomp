// streamed_source.cpp -- plays the samples that the game delivers itself

#include "sound_manager.h"
#include "streamed_source.h"

// SampleInput::Pause: the input gives silence
void SampleInput::Pause()
{
    state = STATE_PAUSED;
}

// SampleInput::Resume: the input gives samples again
void SampleInput::Resume()
{
    state = STATE_PLAYING;
}

// StreamSource::SetInputKind: tells where the samples come from
void StreamSource::SetInputKind(long kind)
{
    input_kind = kind;
}

// StreamSource::SetTrackVolume: a stream has no tracks
void StreamSource::SetTrackVolume(long volume, long time, long shape, long track, long group)
{
}

// StreamSource::FadeTrackVolume: a stream has no tracks
void StreamSource::FadeTrackVolume(long volume, long time, long shape, long track, long group)
{
}

// StreamSource::~StreamSource
StreamSource::~StreamSource()
{
}

// StreamSource::OnEnd: the last part has been read
void __stdcall StreamSource::OnEnd(void *user)
{
    StreamSource *source = (StreamSource *)user;
    if (source) {
        source->part_state = PART_ENDED;
    }
}

// StreamSource::OnPartHeard: a part has been heard. The game learns of it.
void __stdcall StreamSource::OnPartHeard(void *user)
{
    StreamSource *source = (StreamSource *)user;
    if (source) {
        source->stream_input->Restart();
        source->part_state = PART_PLAYING;
        if (source->ended) {
            source->ended(source->ended_user);
        }
    }
}

// StreamSource::FreeStages
void StreamSource::FreeStages()
{
    if (tracker) {
        DestroyPlayTracker(&tracker);
    }
    if (stream_input) {
        DestroySampleInput(&stream_input);
    }
    if (chain) {
        DestroyMixChain(&chain);
    }
}

// StreamSource::GetTime: the time that is heard now
long StreamSource::GetTime()
{
    if (tracker) {
        return tracker->GetTime();
    }
    return MIX_NO_TIME;
}

// StreamSource::SetTime: the game decides what comes next
void StreamSource::SetTime(long time)
{
}

// StreamSource::GetLength: the length of a stream is not known
long StreamSource::GetLength()
{
    return MIX_NO_TIME;
}

// StreamSource::Pause: pauses the stages
void StreamSource::Pause()
{
    tracker->Pause();
    chain->Pause();
    stream_input->Pause();
}

// StreamSource::Resume: lets the stages go on
void StreamSource::Resume()
{
    stream_input->Resume();
    chain->Resume();
    tracker->Resume();
}

// StreamSource::PushBuffer: gives the stream a block and returns its number
int StreamSource::PushBuffer(const MixBlock *block, void *owner, int is_last)
{
    return stream_input->PushBuffer(block, owner, is_last);
}

// StreamSource::PushReset: ends a part of the stream
int StreamSource::PushReset()
{
    return stream_input->PushReset();
}

// StreamSource::Clear: drops the blocks that wait
void StreamSource::Clear()
{
    stream_input->Clear();
}

// StreamSource::Reopen: gets the stages ready for another part
void StreamSource::Reopen()
{
    if (chain) {
        chain->Close(chain_input);
    }
    chain->Reopen(&input_format, &format, description.decoder_type, (tdstBlockResourceMem *)&description);
    chain->SetFormats(&input_format, &format, description.decoder_type, (tdstBlockResourceMem *)&description);
    chain_input = chain->Open(stream_input);
}

// StreamSource::GetVolumes: a stream does not tell its volumes
void StreamSource::GetVolumes(long *left, long *right)
{
    *left = 0;
    *right = 0;
}

// StreamSource::GetOutput: the last stage
MixSource *StreamSource::GetOutput()
{
    return tracker;
}

// StreamSource::Fade: a stream cannot be faded
void StreamSource::Fade(long time, long shape, long volume, FadeCallback callback, void *callback_user)
{
}

// StreamSource::SetVolume: a stream cannot be faded
void StreamSource::SetVolume(long volume)
{
}

// StreamSource::HasEnded: a stream plays until it is removed
int StreamSource::HasEnded()
{
    return 0;
}

// StreamSource::IsStereo: whether the samples have two channels
int StreamSource::IsStereo()
{
    return stream_input->IsStereo();
}

// StreamSource::SetParam: passes the pitch, the volume and the position to the stages
void StreamSource::SetParam(const VoiceParam *param)
{
    PrivateSoundParam converted;
    SND_fn_vBestConvertionForSndParToPrivSndPar(*param, &converted, SndManager::GetInstance()->GetPositionFormat(),
                                                resource);
    chain->SetParam(&converted);
}

// StreamSource::GetFadeState: a stream cannot be faded
void StreamSource::GetFadeState(FadeState *state)
{
}

// StreamSource::SetFadeState: a stream cannot be faded
void StreamSource::SetFadeState(const FadeState *state)
{
}

// DestroyStreamSource
void DestroyStreamSource(StreamSource **source)
{
    StreamSource *old_source = *source;
    if (old_source) {
        old_source->FreeStages();
        delete old_source;
        *source = 0;
    }
}

// StreamSource::OnPartRead: a part has been read
void __stdcall StreamSource::OnPartRead(void *user)
{
    StreamSource *source = (StreamSource *)user;
    if (source) {
        source->part_state = PART_READ;
        source->Reopen();
    }
}

// CreateStreamSource: makes the source of a stream
int CreateStreamSource(StreamSource **source, long type, MixFormat *input_format, MixFormat *format,
                       const StreamSetup *setup, long id)
{
    StreamSource *new_source = new StreamSource;
    if (!new_source) {
        return -1;
    }
    if (!new_source->SetFormat(format)) {
        delete new_source;
        return -1;
    }
    new_source->description.channels = input_format->channels;
    new_source->description.decoder_type = type;
    new_source->description.rate = input_format->rate;
    new_source->input_format = *input_format;
    new_source->input_kind = setup->input_kind;
    if (CreatePlayTracker(&new_source->tracker, &new_source->format)) {
        return -1;
    }
    new_source->tracker->SetEndCallback(StreamSource::OnEnd, new_source);
    new_source->tracker->SetPartReadCallback(StreamSource::OnPartRead, new_source);
    new_source->tracker->SetPartHeardCallback(StreamSource::OnPartHeard, new_source);
    new_source->ended = setup->ended;
    new_source->ended_user = setup->ended_user;
    if (CreateSampleInput(&new_source->stream_input, input_format, setup, id)) {
        DestroyStreamSource(&new_source);
        return -1;
    }
    if (CreateMixChain(&new_source->chain, input_format, format, new_source->description.decoder_type,
                       (tdstBlockResourceMem *)&new_source->description)) {
        DestroyStreamSource(&new_source);
        return -1;
    }
    new_source->chain_input = new_source->chain->Open(new_source->stream_input);
    if (new_source->chain_input == MIX_NO_INPUT) {
        DestroyStreamSource(&new_source);
        return -1;
    }
    new_source->tracker_input = new_source->tracker->Open(new_source->chain->GetOutput());
    if (new_source->tracker_input == MIX_NO_INPUT) {
        DestroyStreamSource(&new_source);
        return -1;
    }
    *source = new_source;
    return 0;
}
