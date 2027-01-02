// sound_manager.cpp -- SndManager: the renderer, the mixers and every playing voice

#include "project_info.h"
#include "looped_source.h"
#include "sound_manager.h"

#include <stdio.h>

extern "C" {
#include "sndthread.h"
}

// __FILE__ of the original translation unit.
#define SNDMANAGER_CPP_FILE                                                                        \
    "\\build\\splintercellx-pc\\patch\\SplinterCell2\\technology-group\\sound\\dare\\private"        \
    "\\engine\\common\\src\\toolarch\\managers\\sndmanager.cpp"

// The lines are those the program names.
#define ENTER_MANAGER(line)                                                                        \
    EnterCriticalSectionTool_();                                                                   \
    MouchardThreadTool(SNDMANAGER_CPP_FILE, line)

// One of the error numbers in snderr.h, whose list leaves it out. The name is invented.
#define E_uwSndResourceNotLoaded ((e_uwSndErrNumber)20)

#define ERRORS_NOT_LOADED 0x4c4b400
#define STREAM_FORMAT_OGG_BUFFER 0x1800

int OpenRenderer(RDSound3D **holder, const MixFormat *format, const SoundSettings *settings);
void CloseRenderer(RDSound3D **holder);


int HasHardwareStreams();
long GetHardwareStreamGroup();
int CanStreamInHardware(tdstTypeSampleMem *sample);
long GetSampleTime(tdstTypeSampleMem *sample);
void GetSampleFormat(tdstTypeSampleMem *sample, PcmFormat *format);
int IsSample3D(tdstTypeSampleMem *sample);
int IsSampleSource(tdstTypeSampleMem *sample);
int IsSampleLooped(tdstTypeSampleMem *sample);
int IsMultiTrackLooped(tdstTypeMultiTrackMem *tracks);
void AddSampleBalanceErrors(tdstTypeSampleMem *sample, long *errors);
int UpdateHardwareStream(long index, const VoiceParam *param);
long OpenHardwareStream(MixSource *source, tdstBlockResourceMem *resource, long priority);
int CloseHardwareStream(long index);

long GetListenerRoomEffect();
long SetListenerRoomEffect(long value);
int CheckOutput();
void ShutDownStreams();
unsigned long GetDiskSampleBytes(const int *sample);
int IsDiskSampleExternal(const int *sample);
int IsSampleLoopSet(tdstTypeSampleMem *sample);
void CopySynthResource(const tdstBlockResourceDisk *disk, tdstBlockResourceMem *resource);
void CopyOcclusion(unsigned long *occlusion, const VoiceParam *param);
extern "C" void remove_mixer_callbacks(void *owner);

struct VoiceHandle;
VoiceHandle *CreateVoiceHandle(Sample *sample, const VoiceParam *param, long priority, long unknown);
int UpdateVoiceHandle(VoiceHandle *handle, const VoiceParam *param);
void PauseVoiceHandle(VoiceHandle *handle);
void ResumeVoiceHandle(VoiceHandle *handle);
void StopVoiceHandle(VoiceHandle *handle);
int IsVoiceHandleActive(VoiceHandle *handle);
long GetVoiceHandleTime(VoiceHandle *handle);
long GetSampleGroup(Sample *sample);

int IsResourceLooped(tdstBlockResourceMem *resource);
void AddLoadedSampleErrors(tdstBlockResourceMem *resource, long *errors);
void AddLoadedMultiTrackErrors(tdstBlockResourceMem *resource, long *errors);

// SndManager::GetInstance: the only manager
SndManager * SndManager::GetInstance()
{
    return &GSndManager;
}

// SndManager::~SndManager: ends its members
SndManager::~SndManager()
{
}

// SndManager::FindStream: finds a stream of the game
StreamInput * SndManager::FindStream(long id)
{
    for (StreamInput *input = streams.first; input; input = input->next) {
        if (input->id == id) {
            return input;
        }
    }
    return 0;
}

// SndManager::SetStreamParam: gives a stream of the game its parameters
void SndManager::SetStreamParam(long id, const VoiceParam *param)
{
    ENTER_MANAGER(0xfb);
    if (initialized) {
        StreamInput *input = FindStream(id);
        if (input) {
            input->source->SetParam(param);
        }
    }
    QuitCriticalSectionTool();
}

// SndManager::PauseStream: pauses a stream of the game
void SndManager::PauseStream(long id)
{
    ENTER_MANAGER(0x10c);
    if (initialized) {
        StreamInput *input = FindStream(id);
        if (input) {
            input->source->Pause();
        }
    }
    QuitCriticalSectionTool();
}

// SndManager::ResumeStream: lets a stream of the game go on
void SndManager::ResumeStream(long id)
{
    ENTER_MANAGER(0x119);
    if (initialized) {
        StreamInput *input = FindStream(id);
        if (input) {
            input->source->Resume();
        }
    }
    QuitCriticalSectionTool();
}

// SndManager::PushStreamBuffer: gives a stream of the game a block and returns its number
long SndManager::PushStreamBuffer(long id, const MixBlock *block, void *owner, int is_last)
{
    ENTER_MANAGER(0x126);
    if (!initialized) {
        QuitCriticalSectionTool();
        return -1;
    }
    StreamInput *input = FindStream(id);
    long result = -1;
    if (input) {
        result = input->source->PushBuffer(block, owner, is_last);
    }
    QuitCriticalSectionTool();
    return result;
}

// SndManager::PushStreamReset: ends a part of a stream of the game
long SndManager::PushStreamReset(long id)
{
    ENTER_MANAGER(0x135);
    if (!initialized) {
        QuitCriticalSectionTool();
        return -1;
    }
    StreamInput *input = FindStream(id);
    long result = -1;
    if (input) {
        result = input->source->PushReset();
    }
    QuitCriticalSectionTool();
    return result;
}

// SndManager::FlushStream: drops the blocks of a stream of the game
void SndManager::FlushStream(long id)
{
    ENTER_MANAGER(0x144);
    if (initialized) {
        StreamInput *input = FindStream(id);
        if (input) {
            input->source->Clear();
        }
    }
    QuitCriticalSectionTool();
}

// SndManager::GetStreamTime: the time a stream of the game has played
long SndManager::GetStreamTime(long id)
{
    ENTER_MANAGER(0x14f);
    if (!initialized) {
        QuitCriticalSectionTool();
        return NO_TIME;
    }
    StreamInput *input = FindStream(id);
    long result = NO_TIME;
    if (input) {
        result = input->source->GetTime();
    }
    QuitCriticalSectionTool();
    return result;
}

// SndManager::OpenStream: joins a stream of the game to the mixer
int SndManager::OpenStream(StreamInput *input)
{
    MixSource *source = input->source->GetOutput();

    if (source) {
        input->index = mixer->Open(source);
        if (input->index != NO_MIXER_INDEX) {
            return 1;
        }
    }
    return 0;
}

// SndManager::CloseStream: takes a stream of the game from the mixer
int SndManager::CloseStream(StreamInput *input)
{
    long index = input->index;

    return mixer->Close(index);
}

// SndManager::GetOutputMode: the number of the speaker layout
long SndManager::GetOutputMode()
{
    ENTER_MANAGER(0x192);
    if (!initialized) {
        QuitCriticalSectionTool();
        return 1;
    }
    long mode = output_mode;
    QuitCriticalSectionTool();
    return mode;
}

// SndManager::GetRenderer: the renderer in use
SoundRenderer * SndManager::GetRenderer()
{
    return m_pRenderer;
}

// SndManager::End: ends the voices, the mixers and the renderer
void SndManager::End()
{
    ENTER_MANAGER(0x237);
    if (!initialized) {
        QuitCriticalSectionTool();
        return;
    }
    samples.End();
    m_pRenderer->Close(mixer_index);
    DestroySoftwareMixer(&mixer);
    DestroyRateConverter(&output);
    CloseRenderer((RDSound3D **)&m_pRenderer);
    initialized = 0;
    QuitCriticalSectionTool();
}

// SndManager::InitTrackData: empties a list of track data
void SndManager::InitTrackData(TrackDataList *list)
{
    ENTER_MANAGER(0x248);
    if (initialized && list) {
        list->count = 0;
        list->items = 0;
    }
    QuitCriticalSectionTool();
}

// SndManager::FreeTrackData: frees a list of track data
void SndManager::FreeTrackData(TrackDataList *list)
{
    ENTER_MANAGER(0x257);
    if (initialized && list) {
        if (list->items) {
            SND_fn_vFreeSnd(list->items);
            list->items = 0;
        }
        list->count = 0;
    }
    QuitCriticalSectionTool();
}

// IsSourceResource: whether a source plays the resource and not a renderer sample
int IsSourceResource(tdstBlockResourceMem *resource)
{
    if (resource) {
        switch (resource->eType) {
        case TYPE_SAMPLE:
            return IsSampleSource(&resource->uRes.stSample);
        case TYPE_THEME:
        case TYPE_MULTITRACK:
        case TYPE_SILENCE:
        case TYPE_SYNTH:
            return 1;
        }
    }
    return 0;
}

// IsResource3D: whether everything the resource can play has a place in the world
int IsResource3D(tdstBlockResourceMem *resource)
{
    long i;

    if (!resource) {
        return 0;
    }
    switch (resource->eType) {
    case TYPE_SAMPLE:
        return IsSample3D(&resource->uRes.stSample);
    case TYPE_MULTITRACK:
        return *(int *)&resource->uRes.stMultiTrack.unk_04[4];
    case TYPE_SEQUENCE: {
        SequenceResource *sequence = (SequenceResource *)resource;
        tdstBlockResourceMem **element = sequence->elements;
        for (i = 0; i < sequence->element_count; i++, element++) {
            if (!IsResource3D(*element)) {
                return 0;
            }
        }
        break;
    }
    case TYPE_RANDOM: {
        RandomResource *random = (RandomResource *)resource;
        RandomElement *element = random->choice.elements;
        for (i = 0; i < random->choice.element_count; i++, element++) {
            if (!IsResource3D(element->resource)) {
                return 0;
            }
        }
        break;
    }
    case TYPE_THEME: {
        ThemeResource *theme = (ThemeResource *)resource;
        ThemePartEntry *element = theme->parts;
        for (i = 0; i < theme->part_count; i++, element++) {
            if (!IsResource3D(element->resource)) {
                return 0;
            }
        }
        break;
    }
    case TYPE_SWITCH: {
        SwitchResource *selection = (SwitchResource *)resource;
        SwitchElement *element = selection->elements;
        for (i = 0; i < selection->element_count; i++, element++) {
            if (!IsResource3D(element->resource)) {
                return 0;
            }
        }
        break;
    }
    case TYPE_MULTI_LAYER: {
        MultiLayerResource *layers = (MultiLayerResource *)resource;
        SoundLayer *element = layers->layers;
        for (i = 0; i < layers->layer_count; i++, element++) {
            if (!IsResource3D(element->resource)) {
                return 0;
            }
        }
        break;
    }
    case TYPE_SILENCE:
        break;
    case TYPE_SYNTH:
        return *(int *)&resource->uRes.stType9.unk_04[8];
    default:
        return 0;
    }
    return 1;
}

// GetResourceFormat: the best format of everything the resource can play
void GetResourceFormat(tdstBlockResourceMem *resource, PcmFormat *format)
{
    long i;

    if (!resource) {
        return;
    }
    SND_fn_vMemsetSnd(format, 0, sizeof(PcmFormat));
    switch (resource->eType) {
    case TYPE_SAMPLE:
        GetSampleFormat(&resource->uRes.stSample, format);
        break;
    case TYPE_MULTITRACK: {
        tdstMultiTrackElement *track = resource->uRes.stMultiTrack.hFirstElementOpt;
        for (i = 0; i < resource->uRes.stMultiTrack.lNumberOfElementsOpt; i++, track++) {
            if (track->unk_00[0] > format->rate) {
                format->rate = track->unk_00[0];
            }
            if (track->channels > format->channels) {
                format->channels = track->channels;
            }
            if (track->unk_00[1] > format->bits) {
                format->bits = track->unk_00[1];
            }
        }
        break;
    }
    case TYPE_THEME: {
        ThemeResource *theme = (ThemeResource *)resource;
        ThemePartEntry *entry = theme->parts;
        for (i = 0; i < theme->part_count; i++, entry++) {
            PcmFormat part;
            GetResourceFormat(entry->resource, &part);
            if (part.rate > format->rate) {
                format->rate = part.rate;
            }
            if (part.channels > format->channels) {
                format->channels = part.channels;
            }
            if (part.bits > format->bits) {
                format->bits = part.bits;
            }
        }
        break;
    }
    case TYPE_SYNTH:
        SND_fn_vMemCopySnd(format, &resource->uRes.stType9.unk_04[0x34], sizeof(PcmFormat));
        break;
    }
}

// GetResourceStream: where the data of a streamed resource lies
static __forceinline const void *GetResourceStream(tdstBlockResourceMem *resource)
{
    switch (resource->eType) {
    case TYPE_SAMPLE:
        return &resource->uRes.stSample.external;
    case TYPE_MULTITRACK:
        return &resource->uRes.stMultiTrack.use_external;
    case TYPE_SILENCE:
        return 0;
    }
    return 0;
}

// FindResourceStream: where the data of a streamed resource lies
const void *FindResourceStream(tdstBlockResourceMem *resource)
{
    return GetResourceStream(resource);
}

// SndManager::CreateOneShotSource: makes the source of a sound that ends
int SndManager::CreateOneShotSource(SourceTrack *track, tdstBlockResourceMem **resource, MixFormat *source_format,
                                    VoiceParam *param)
{
    ResourceSource *source = 0;

    if (CreateResourceSource(&source, (const SourceData *)GetResourceStream(*resource), source_format, *resource, param)
        == 0) {
        track->source = source;
        return 1;
    }
    if (source) {
        DestroyResourceSource(&source);
        track->source = 0;
    }
    return 0;
}

// SndManager::PauseTrack: pauses the source
void SndManager::PauseTrack(SourceTrack *track)
{
    if (track->source) {
        track->source->Pause();
        track->paused = 1;
    }
}

// SndManager::ResumeTrack: lets the source go on
void SndManager::ResumeTrack(SourceTrack *track)
{
    if (track->source) {
        track->source->Resume();
        track->paused = 0;
    }
}

// GetTrackGroup: guess: the group of voices that hardware streams count in
long __stdcall GetTrackGroup(SourceTrack *track)
{
    return GetHardwareStreamGroup();
}

// SndManager::Update: updates the voices and the renderer
void SndManager::Update()
{
    ENTER_MANAGER(0x5b7);
    if (!initialized) {
        QuitCriticalSectionTool();
        return;
    }
    samples.Update();
    if (m_pRenderer) {
        m_pRenderer->Update();
    }
    QuitCriticalSectionTool();
}

// SndManager::PauseVoice: pauses a voice
void SndManager::PauseVoice(SoundVoice *voice)
{
    ENTER_MANAGER(0x5da);
    if (!initialized) {
        QuitCriticalSectionTool();
        return;
    }
    if (voice) {
        if (voice->is_source && voice->track.is_mixed) {
            PauseTrack(&voice->track);
        } else {
            samples.PauseVoice(voice->sample_voice);
        }
    }
    QuitCriticalSectionTool();
}

// SndManager::ResumeVoice: lets a voice go on
void SndManager::ResumeVoice(SoundVoice *voice)
{
    ENTER_MANAGER(0x5f7);
    if (!initialized) {
        QuitCriticalSectionTool();
        return;
    }
    if (voice) {
        if (voice->is_source && voice->track.is_mixed) {
            ResumeTrack(&voice->track);
        } else {
            samples.ResumeVoice(voice->sample_voice);
        }
    }
    QuitCriticalSectionTool();
}

// SndManager::StopVoice: stops a voice and deletes it
void SndManager::StopVoice(SoundVoice *voice)
{
    ENTER_MANAGER(0x614);
    if (initialized) {
        SoundVoice *stopped = voice;
        if (stopped) {
            if (stopped->is_source && stopped->track.is_mixed) {
                ReleaseTrack(&stopped->track);
            } else {
                samples.StopVoice(stopped->sample_voice);
            }
            DeleteVoice(&stopped);
        }
    }
    QuitCriticalSectionTool();
}

// SndManager::IsFormatSupported: whether the mixers can work in the format
int SndManager::IsFormatSupported(const MixFormat *new_format)
{
    if (new_format->type != 1) {
        return 0;
    }
    if (new_format->bits != 16) {
        return 0;
    }
    if (new_format->channels != 1 && new_format->channels != 2) {
        return 0;
    }
    return 1;
}

// SndManager::SetVoiceTime: guess: sets a value of the source
void SndManager::SetVoiceTime(SoundVoice *voice, long time)
{
    ENTER_MANAGER(0x666);
    if (initialized && voice && voice->is_source && voice->track.source) {
        voice->track.source->SetTime(time);
    }
    QuitCriticalSectionTool();
}

// SndManager::GetVoiceTime: the time a voice has played
long SndManager::GetVoiceTime(SoundVoice *voice)
{
    ENTER_MANAGER(0x68b);
    if (!initialized) {
        QuitCriticalSectionTool();
        return NO_TIME;
    }
    long time = NO_TIME;
    if (voice) {
        if (voice->is_source && voice->track.is_mixed) {
            time = GetTrackTime(&voice->track);
        } else {
            time = samples.GetTime(voice->sample_voice);
        }
    }
    QuitCriticalSectionTool();
    return time;
}

// PauseSampleVoice: pauses a voice of the renderer or its source
void PauseSampleVoice(Voice *playing, void *owner)
{
    SoundVoice *voice = (SoundVoice *)owner;

    ENTER_MANAGER(0x76e);
    if (voice && voice->is_source) {
        if (voice->track.source) {
            voice->track.source->Pause();
            voice->track.paused = 1;
        }
    } else {
        PauseVoiceHandle((VoiceHandle *)playing);
    }
    QuitCriticalSectionTool();
}

// ResumeSampleVoice: continues a voice of the renderer or its source
void ResumeSampleVoice(Voice *playing, void *owner)
{
    SoundVoice *voice = (SoundVoice *)owner;

    ENTER_MANAGER(0x78e);
    if (voice && voice->is_source) {
        if (voice->track.source) {
            voice->track.source->Resume();
            voice->track.paused = 0;
        }
    } else {
        ResumeVoiceHandle((VoiceHandle *)playing);
    }
    QuitCriticalSectionTool();
}

// GetSampleVoiceTime: the time a voice of the renderer or its source has played
long GetSampleVoiceTime(Voice *playing, void *owner)
{
    SoundVoice *voice = (SoundVoice *)owner;

    ENTER_MANAGER(0x7ae);
    long time;
    if (voice && voice->is_source) {
        if (!voice->track.source) {
            time = NO_TIME;
        } else {
            time = voice->track.source->GetTime();
        }
    } else {
        time = GetVoiceHandleTime((VoiceHandle *)playing);
    }
    QuitCriticalSectionTool();
    return time;
}

// GetSampleVoiceGroup: guess: the group of voices whose number the renderer limits
long GetSampleVoiceGroup(Sample **sample, void *owner)
{
    SoundVoice *voice = (SoundVoice *)owner;

    ENTER_MANAGER(0x824);
    long group;
    if (voice && voice->is_source) {
        group = GetHardwareStreamGroup();
    } else {
        group = GetSampleGroup(*sample);
    }
    QuitCriticalSectionTool();
    return group;
}

// SndManager::RefreshSynth: works out the factors of a sound again whose description has changed
void SndManager::RefreshSynth(SoundVoice *voice, long resource_id)
{
    ENTER_MANAGER(0x95a);
    if (initialized && voice->track.type == TRACK_SYNTH) {
        ((SynthSource *)voice->track.source)->Refresh(resource_id);
    }
    QuitCriticalSectionTool();
}

// SndManager::SetRollOff: sets how sounds fade with their distance
void SndManager::SetRollOff(const RollOffParam *rolloff)
{
    ENTER_MANAGER(0x9cd);
    if (initialized && m_pRenderer) {
        m_pRenderer->SetRollOff(rolloff);
    }
    QuitCriticalSectionTool();
}

// SndManager::SetDopplerFactor: sets the strength of the Doppler effect
void SndManager::SetDopplerFactor(long factor)
{
    ENTER_MANAGER(0x9e2);
    if (initialized && m_pRenderer) {
        m_pRenderer->SetDopplerFactor(factor);
    }
    QuitCriticalSectionTool();
}

// SndManager::StartListener: starts to listen
long SndManager::StartListener(const MicroParam *listener, long id)
{
    ENTER_MANAGER(0x9ee);
    if (!initialized) {
        QuitCriticalSectionTool();
        return -1;
    }
    if (m_pRenderer) {
        m_pRenderer->StartListener(listener);
    }
    QuitCriticalSectionTool();
    return id;
}

// SndManager::UpdateListener: moves the listener
void SndManager::UpdateListener(long id, const MicroParam *listener)
{
    ENTER_MANAGER(0x9fd);
    if (initialized && m_pRenderer) {
        m_pRenderer->UpdateListener(listener);
    }
    QuitCriticalSectionTool();
}

// SndManager::StopListener: stops to listen
void SndManager::StopListener(long id)
{
    ENTER_MANAGER(0xa0a);
    if (initialized && m_pRenderer) {
        m_pRenderer->StopListener();
    }
    QuitCriticalSectionTool();
}

// SndManager::SetReverb: sets the reverb of the place
void SndManager::SetReverb(long id)
{
    ENTER_MANAGER(0xa23);
    if (initialized) {
        if (m_pRenderer) {
            m_pRenderer->SetReverb(id);
        } else {
            SND_fn_vDisplayError(E_uwSndGenericWarning, "Cannot set effect until Renderer has been initialized.");
        }
    }
    QuitCriticalSectionTool();
}

// SndManager::SetMixerPitch: sets the pitch of everything the mixers play
int SndManager::SetMixerPitch(long pitch)
{
    ENTER_MANAGER(0xa31);
    if (!initialized) {
        QuitCriticalSectionTool();
        return 0;
    }
    int done = 0;
    if (output) {
        mixer_pitch = pitch;
        output->SetPitch(pitch);
        done = 1;
    }
    QuitCriticalSectionTool();
    return done;
}

// SndManager::SetNextPartCallback: sets whom a theme source asks for its next part
void SndManager::SetNextPartCallback(void *callback)
{
    ENTER_MANAGER(0xa75);
    if (initialized) {
        SetThemeNextPartCallback(callback);
    }
    QuitCriticalSectionTool();
}

// SndManager::SetPartEndedCallback: sets whom a theme source tells that a part has ended
void SndManager::SetPartEndedCallback(void *callback)
{
    ENTER_MANAGER(0xa7d);
    if (initialized) {
        SetThemePartEndedCallback(callback);
    }
    QuitCriticalSectionTool();
}

// SndManager::CreateThemeSource: makes the source of a theme
int SndManager::CreateThemeSource(SourceTrack *track, ThemeResource **theme, tdstBlockResourceMem **first,
                                  tdstBlockResourceMem **following, const VoiceParam *param, void *user)
{
    MixFormat source_format;
    VoiceParam source_param;
    ThemeSource *source;

    if (track->type == TRACK_THEME) {
        SND_fn_vMemCopySnd(&source_param, param, sizeof(VoiceParam));
        if (track->is_mixed) {
            source_format = format;
        } else {
            source_format.type = 1;
            GetResourceFormat((tdstBlockResourceMem *)*theme, (PcmFormat *)&source_format.bits);
            source_param.rVol_dB = 0;
            source_param.Freq = 0x10000;
            source_param.ucPan = 0x40;
            source_param.iFlags = 1;
        }
        source = 0;
        if (::CreateThemeSource(&source, &source_format, *first, *following, &source_param) == 0) {
            source->SetUser(user);
            track->source = source;
            return 1;
        }
        if (source) {
            DestroyThemeSource(&source);
            track->source = 0;
        }
    }
    return 0;
}

// SndManager::GetThemeVoiceTime: the time the present part has played
long SndManager::GetThemeVoiceTime(SoundVoice *voice)
{
    return GetVoiceTime(voice);
}

// SndManager::SetNextPart: names the part that a theme plays next
int SndManager::SetNextPart(SoundVoice *voice, tdstBlockResourceMem **resource)
{
    ENTER_MANAGER(0xb58);
    if (!initialized) {
        QuitCriticalSectionTool();
        return 0;
    }
    int accepted = 0;
    if (voice) {
        if ((*resource)->eType == TYPE_SAMPLE && !(*resource)->uRes.stSample.owned) {
            char message[1024];
            sprintf(message,
                    "Theme only support resource part using tool software mixing, hardware resources are not supported. "
                    "(resource %d from the group %d)",
                    (*resource)->Id & 0xffff, (*resource)->Id >> 16);
            SND_fn_vDisplayError(E_uwSndSystemError, message);
        } else if (voice->track.source) {
            accepted = ((ThemeSource *)voice->track.source)->SetNextPart(*resource);
        }
    }
    QuitCriticalSectionTool();
    return accepted;
}

// SndManager::FadeVoiceTrack: fades a voice and calls back when the time is over
int SndManager::FadeVoiceTrack(SoundVoice *voice, long volume, long time, long shape, unsigned long callback,
                               unsigned long user)
{
    ENTER_MANAGER(0xb84);
    if (!initialized) {
        QuitCriticalSectionTool();
        return 0;
    }
    int done = 0;
    if (voice && voice->track.source) {
        voice->track.source->Fade(volume, time, shape, (SoundSource::FadeCallback)callback, (void *)user);
        done = 1;
    }
    QuitCriticalSectionTool();
    return done;
}

// SndManager::PauseThemeVoice: pauses the voice of a theme
void SndManager::PauseThemeVoice(SoundVoice *voice)
{
    PauseVoice(voice);
}

// SndManager::ResumeThemeVoice: lets the voice of a theme go on
void SndManager::ResumeThemeVoice(SoundVoice *voice)
{
    ResumeVoice(voice);
}

// GetSampleResourceLength: the length of a sample resource or NO_TIME
long GetSampleResourceLength(tdstBlockResourceMem **resource)
{
    ENTER_MANAGER(0xbcd);
    if ((*resource)->eType != TYPE_SAMPLE) {
        QuitCriticalSectionTool();
        return NO_TIME;
    }
    long length = GetSampleTime(&(*resource)->uRes.stSample);
    QuitCriticalSectionTool();
    return length;
}

// CanUseHardwareStream: whether a hardware stream can play the resource
int CanUseHardwareStream(tdstBlockResourceMem *resource, const VoiceParam *param)
{
    long i;

    if (!HasHardwareStreams()) {
        return 0;
    }
    if (!resource) {
        return 0;
    }
    if (param->iFlags & 1) {
        return 0;
    }
    switch (resource->eType) {
    case TYPE_SAMPLE:
        return CanStreamInHardware(&resource->uRes.stSample);
    case TYPE_THEME: {
        ThemeResource *theme = (ThemeResource *)resource;
        ThemePartEntry *entry = theme->parts;
        for (i = 0; i < theme->part_count; i++, entry++) {
            if (!CanUseHardwareStream(entry->resource, param)) {
                return 0;
            }
        }
        break;
    }
    case TYPE_MULTITRACK:
        if (*(int *)&resource->uRes.stMultiTrack.unk_04[0xc]) {
            tdstMultiTrackElement *track = resource->uRes.stMultiTrack.hFirstElementOpt;
            for (i = 0; i < resource->uRes.stMultiTrack.lNumberOfElementsOpt; i++, track++) {
                if (track->channels != 1) {
                    return 0;
                }
            }
            break;
        }
        return 0;
    case TYPE_SYNTH:
        if (*(int *)&resource->uRes.stType9.unk_04[4] && resource->uRes.stType9.channels == 1) {
            return 1;
        }
        return 0;
    default:
        return 0;
    }
    return 1;
}

// GetDiskSampleDataSize: the size of the data of a sample in its bank file
unsigned long GetDiskSampleDataSize(const int *sample)
{
    ENTER_MANAGER(0xbdb);
    unsigned long result = GetDiskSampleBytes(sample);
    QuitCriticalSectionTool();
    return result;
}

// IsDiskSampleInStream: whether the data of a sample in a bank file is streamed
int IsDiskSampleInStream(const int *sample)
{
    ENTER_MANAGER(0xbe3);
    int result = IsDiskSampleExternal(sample);
    QuitCriticalSectionTool();
    return result;
}

// IsSampleLooped: whether a sample repeats without end
int IsSampleLooped(tdstTypeSampleMem *sample)
{
    ENTER_MANAGER(0xc23);
    int result = IsSampleLoopSet(sample);
    QuitCriticalSectionTool();
    return result;
}

// AddLoadedSampleErrors: collects what is wrong with a sample
void AddLoadedSampleErrors(tdstBlockResourceMem *resource, long *errors)
{
    if (!resource->bIsLoaded) {
        char message[1024];
        sprintf(message, "The resource %d is not currently loaded in the project", resource->Id);
        SND_fn_vDisplayError(E_uwSndResourceNotLoaded, message);
    } else if (resource->eType == TYPE_SAMPLE) {
        AddSampleBalanceErrors(&resource->uRes.stSample, errors);
        return;
    }
    *errors |= ERRORS_NOT_LOADED;
}

// GetDiskMultiTrackDataSize: the size of the data of a multitrack resource in its bank file
unsigned long GetDiskMultiTrackDataSize(const int *tracks)
{
    ENTER_MANAGER(0xc80);
    unsigned long result = tracks[5];
    QuitCriticalSectionTool();
    return result;
}

// IsMultiTrackLooped: whether a multitrack resource repeats without end
int IsMultiTrackLooped(tdstTypeMultiTrackMem *tracks)
{
    ENTER_MANAGER(0xc88);
    int result = *(int *)&tracks->unk_04[8];
    QuitCriticalSectionTool();
    return result;
}

// AddLoadedMultiTrackErrors: collects what is wrong with a multitrack resource
void AddLoadedMultiTrackErrors(tdstBlockResourceMem *resource, long *errors)
{
    ENTER_MANAGER(0xc91);
    if (!resource) {
        *errors |= ERRORS_NOT_LOADED;
    } else if (!resource->bIsLoaded) {
        char message[1024];
        sprintf(message, "The resource %d is not currently loaded in the project", resource->Id);
        SND_fn_vDisplayError(E_uwSndResourceNotLoaded, message);
        *errors |= ERRORS_NOT_LOADED;
    } else if (*(int *)&resource->uRes.stMultiTrack.unk_04[0x10]) {
        *errors |= 1;
    } else {
        *errors |= 4;
    }
    QuitCriticalSectionTool();
}

// BeginSampleLoad: begins to load a sample into the renderer
SampleLoader *BeginSampleLoad(SampleDesc *desc, Sample *sample, unsigned char *data, unsigned char *stream)
{
    ENTER_MANAGER(0xd44);
    SampleLoader *loader = SndManager::GetRenderer()->BeginLoad(desc, sample, data, stream);
    QuitCriticalSectionTool();
    return loader;
}

// ContinueSampleLoad: goes on to load a sample into the renderer
int ContinueSampleLoad(SampleLoader *loader)
{
    ENTER_MANAGER(0xd4c);
    int state = SndManager::GetRenderer()->ContinueLoad(loader);
    QuitCriticalSectionTool();
    return state;
}

// CopyResourceHeader: copies what every resource starts with from the bank file
void CopyResourceHeader(const tdstBlockResourceDisk *disk, tdstBlockResourceMem *resource)
{
    resource->Id = disk->Id;
    resource->eType = disk->eType;
    resource->unk_08 = disk->unk_14;
    resource->uRes.stSample.bBalance = disk->bBalance;
}

// LoadEmptyResource: loads a resource that has nothing but its header
int LoadEmptyResource(const tdstBlockResourceDisk *disk, tdstBlockResourceMem *resource)
{
    ENTER_MANAGER(0xd7f);
    resource->Id = disk->Id;
    resource->eType = disk->eType;
    resource->unk_08 = disk->unk_14;
    resource->uRes.stSample.bBalance = disk->bBalance;
    QuitCriticalSectionTool();
    return 1;
}

// LoadSynthHeader: loads the description of a synth sound
int LoadSynthHeader(const tdstBlockResourceDisk *disk, tdstBlockResourceMem *resource)
{
    ENTER_MANAGER(0xd8c);
    CopySynthResource(disk, resource);
    QuitCriticalSectionTool();
    return 1;
}

// LoadSilenceResource: loads a silence, which has nothing but its header
int LoadSilenceResource(const tdstBlockResourceDisk *disk, tdstBlockResourceMem *resource, void *file)
{
    ENTER_MANAGER(0xd9b);
    resource->Id = disk->Id;
    resource->eType = disk->eType;
    resource->unk_08 = disk->unk_14;
    resource->uRes.stSample.bBalance = disk->bBalance;
    QuitCriticalSectionTool();
    return 1;
}

// UnloadSampleData: frees the data of a sample and what the renderer keeps of it
void UnloadSampleData(Sample *sample, int force)
{
    ENTER_MANAGER(0xe02);
    SndManager::GetRenderer()->UnloadSample(sample, force);
    if (force && sample->external && !sample->streamed && sample->stream_data) {
        SND_fn_vFreeSnd(sample->stream_data);
        sample->stream_data = 0;
        sample->stream_data = 0;
    }
    QuitCriticalSectionTool();
}

// InvalidateSilence: marks a silence as unloaded
void InvalidateSilence(tdstBlockResourceMem *resource)
{
    resource->eType = TYPE_INVALID;
}

// InvalidateSynth: marks a synth sound as unloaded
void InvalidateSynth(tdstBlockResourceMem *resource)
{
    resource->eType = TYPE_INVALID;
}

// LoadSampleNow: loads a sample that the game describes into the renderer
void LoadSampleNow(SampleDesc *desc, Sample *sample, unsigned char *data)
{
    ENTER_MANAGER(0xe39);
    switch (desc->sample_format) {
    case 1:
        SndManager::GetRenderer()->LoadSample(desc, sample, data, 0);
        break;
    default:
        SND_fn_vDisplayError(E_uwSndInvalidStaticParamForResource, "");
        break;
    }
    QuitCriticalSectionTool();
}

// SndManager::AttachTrack: gives the source to the mixer or to a hardware stream
int SndManager::AttachTrack(SourceTrack *track, tdstBlockResourceMem **resource, long priority)
{
    MixSource *output_source = track->source->GetOutput();

    if (output_source) {
        if (track->is_mixed) {
            track->index = mixer->Open(output_source);
            if (track->index != NO_MIXER_INDEX) {
                return 1;
            }
        } else {
            track->index = OpenHardwareStream(output_source, *resource, priority);
            if (track->index != NO_HARDWARE_INDEX) {
                return 1;
            }
        }
    }
    return 0;
}

// SndManager::DetachTrack: takes the source from the mixer or the hardware stream
int SndManager::DetachTrack(SourceTrack *track)
{
    if (track->is_mixed) {
        if (mixer->Close(track->index)) {
            return 1;
        }
    } else {
        if (CloseHardwareStream(track->index)) {
            track->index = NO_HARDWARE_INDEX;
            return 1;
        }
    }
    return 0;
}

// SndManager::IsAttached: whether the mixer or a hardware stream plays the source
int SndManager::IsAttached(SourceTrack *track)
{
    if (track->is_mixed) {
        return track->index != NO_MIXER_INDEX;
    }
    return track->index != NO_HARDWARE_INDEX;
}

// IsResourceLooped: whether the resource repeats without end
int IsResourceLooped(tdstBlockResourceMem *resource)
{
    ENTER_MANAGER(0xeb1);
    int looped = 0;
    switch (resource->eType) {
    case TYPE_SAMPLE:
        looped = IsSampleLooped(&resource->uRes.stSample);
        break;
    case TYPE_THEME:
        looped = ((ThemeResource *)resource)->loop_count == 0;
        break;
    case TYPE_MULTITRACK:
        looped = IsMultiTrackLooped(&resource->uRes.stMultiTrack);
        break;
    case TYPE_SILENCE:
    case TYPE_SYNTH:
        looped = 0;
        break;
    }
    QuitCriticalSectionTool();
    return looped;
}

// AddLoadedErrors: collects what is wrong with a resource
void AddLoadedErrors(tdstBlockResourceMem *resource, long *errors)
{
    ENTER_MANAGER(0xec2);
    if (!resource->bIsLoaded) {
        char message[1024];
        sprintf(message, "The resource %d is not currently loaded in the project", resource->Id);
        SND_fn_vDisplayError(E_uwSndResourceNotLoaded, message);
        *errors |= ERRORS_NOT_LOADED;
    } else {
        switch (resource->eType) {
        case TYPE_SAMPLE:
            AddLoadedSampleErrors(resource, errors);
            break;
        case TYPE_MULTITRACK:
            AddLoadedMultiTrackErrors(resource, errors);
            break;
        case TYPE_SILENCE:
        case TYPE_SYNTH:
            break;
        default:
            *errors |= ERRORS_NOT_LOADED;
            break;
        }
    }
    QuitCriticalSectionTool();
}

// SndManager::GetTrackData: the data the game loaded for a track
void * SndManager::GetTrackData(long track, long group)
{
    ENTER_MANAGER(0xefa);
    if (!initialized) {
        QuitCriticalSectionTool();
        return 0;
    }
    TrackDataList *list = FindTrackData(group);
    void *data = 0;
    if (list) {
        if (track >= 0 && track < list->count) {
            data = list->items[track];
        } else {
            SND_fn_vDisplayError(E_uwSndGenericWarning, "Invalid track Id.");
            data = 0;
        }
    }
    QuitCriticalSectionTool();
    return data;
}

// SndManager::RemoveTrackData: takes the data of a track from every source
void SndManager::RemoveTrackData(long unk_0, long unk_1, long unk_2, long unk_3, long unk_4)
{
    ENTER_MANAGER(0xf10);
    if (initialized) {
        for (SoundVoice *voice = voices.first; voice; voice = voice->next) {
            if (voice->is_source && voice->track.source) {
                voice->track.source->FadeTrackVolume(unk_0, unk_1, unk_2, unk_3, unk_4);
            }
        }
    }
    QuitCriticalSectionTool();
}

// SndManager::StoreTrackData: keeps the data of a track
void SndManager::StoreTrackData(void *data, long track, long group)
{
    TrackDataList *list = FindTrackData(group);

    if (list && track >= 0) {
        long old_count = list->count;
        if (track >= old_count) {
            list->count = track + 1;
            if (!list->items) {
                list->items = (void **)SND_fn_pvMallocSnd(list->count * sizeof(void *));
            } else {
                list->items = (void **)SND_fn_pvReAllocSnd(list->items, list->count * sizeof(void *));
            }
            for (unsigned long i = old_count; i < list->count - 1; i++) {
                list->items[i] = 0;
            }
        }
        list->items[track] = data;
    }
}

// GetRendererLatency: the time between the mixer and the speakers
long GetRendererLatency()
{
    if (SndManager::GetRenderer()) {
        return SndManager::GetRenderer()->GetLatency();
    }
    return 0;
}

// SndManager::GetRate: the sample rate the game asked for
unsigned long SndManager::GetRate()
{
    ENTER_MANAGER(0xf5c);
    if (!initialized) {
        QuitCriticalSectionTool();
        return 0;
    }
    unsigned long result = rate;
    QuitCriticalSectionTool();
    return result;
}

// SndManager::ShutDown: guess: ends the streams of the renderer
void SndManager::ShutDown()
{
    ENTER_MANAGER(0xf93);
    if (initialized) {
        if (m_pRenderer) {
            m_pRenderer->Slot19();
        }
        ShutDownStreams();
    }
    QuitCriticalSectionTool();
}

// SndManager::SetReverbSlot: guess: sets a value of the reverb
int SndManager::SetReverbSlot(int value)
{
    ENTER_MANAGER(0xfab);
    if (!initialized) {
        QuitCriticalSectionTool();
        return 0;
    }
    long result = 0;
    if (m_pRenderer) {
        result = m_pRenderer->Slot21(value);
    }
    QuitCriticalSectionTool();
    return result;
}

// SndManager::GetRoomEffect: the room effect of the listener
long SndManager::GetRoomEffect()
{
    ENTER_MANAGER(0x1028);
    if (!initialized) {
        QuitCriticalSectionTool();
        return 0;
    }
    long result = 0;
    if (m_pRenderer) {
        result = GetListenerRoomEffect();
    }
    QuitCriticalSectionTool();
    return result;
}

// SndManager::SetRoomEffect: sets the room effect of the listener
long SndManager::SetRoomEffect(long value)
{
    ENTER_MANAGER(0x103f);
    if (!initialized) {
        QuitCriticalSectionTool();
        return 0;
    }
    long result = 0;
    if (m_pRenderer) {
        result = ((ReverbListener *)m_pRenderer)->SetRoomEffect(value);
    }
    QuitCriticalSectionTool();
    return result;
}

// SetRendererVoiceCount: sets the number of voices of the renderer
void SetRendererVoiceCount(long count)
{
    SndManager::GetRenderer()->SetVoiceCount(count);
}

// GetRendererVoiceCount: the number of voices of the renderer
long GetRendererVoiceCount()
{
    long count = 0;

    if (SndManager::GetRenderer()) {
        count = SndManager::GetRenderer()->GetVoiceCount();
        if (count == 0) {
            SND_fn_vDisplayErrorEx(E_uwSndGenericWarning, "Number of voices is set to \"0\" in your .ini file!", 3);
        }
    }
    return count;
}

// GetStreamSourceType: the source that plays a stream of the game
static __forceinline long GetStreamSourceType(long format)
{
    switch (format) {
    case 1:
        return 1;
    case 2:
        return 3;
    case 3:
        return 4;
    }
    return 0;
}

// SndManager::AddStream: starts a stream that the game fills itself
long SndManager::AddStream(const StreamInfo *info, StreamSetup *setup, const VoiceParam *param, unsigned long *buffer_size)
{
    ENTER_MANAGER(0x8a);
    if (!initialized) {
        QuitCriticalSectionTool();
        return -1;
    }
    StreamInput *input = (StreamInput *)SND_fn_pvMallocSnd(sizeof(StreamInput));
    input->index = 0;
    input->id = next_stream_id++;
    long type = GetStreamSourceType(info->format);
    MixFormat stream_format;
    stream_format.type = 1;
    stream_format.rate = info->rate;
    stream_format.channels = (short)info->channels;
    stream_format.bits = (short)info->bits;
    if (CreateStreamSource(&input->source, type, &stream_format, &format, setup, input->id) != -1) {
        input->next = 0;
        input->previous = 0;
        input->list = 0;
        APPEND_TO_LIST(streams, input);
        if (param) {
            SetStreamParam(input->id, param);
        }
        if (!OpenStream(input)) {
            if (buffer_size) {
                *buffer_size = 0;
            }
            QuitCriticalSectionTool();
            return -1;
        }
        if (buffer_size) {
            switch (info->format) {
            case 1:
                *buffer_size = (unsigned long)((float)m_pRenderer->GetPeriod() / 65536.0f
                                               * (float)(info->bits / 8 * info->channels * info->rate) * 0.5f);
                break;
            case 2:
                *buffer_size = (unsigned long)((float)m_pRenderer->GetPeriod() / 65536.0f
                                               * (float)(info->rate * info->channels) * 0.5f);
                break;
            case 3:
                *buffer_size = STREAM_FORMAT_OGG_BUFFER;
                break;
            }
        }
        long id = input->id;
        QuitCriticalSectionTool();
        return id;
    }
    QuitCriticalSectionTool();
    return -1;
}

// SndManager::RemoveStream: ends a stream of the game
void SndManager::RemoveStream(long id)
{
    ENTER_MANAGER(0xe6);
    if (!initialized) {
        QuitCriticalSectionTool();
        return;
    }
    StreamInput *input = FindStream(id);
    if (input) {
        CloseStream(input);
        DestroyStreamSource(&input->source);
        LinkedList<StreamInput>::Unlink(input);
        SND_fn_vFreeSnd(input);
    }
    QuitCriticalSectionTool();
}

// SndManager::SetOutputMode: changes the speaker layout
int SndManager::SetOutputMode(long mode)
{
    ENTER_MANAGER(0x173);
    if (!initialized) {
        QuitCriticalSectionTool();
        return 0;
    }
    if (!m_pRenderer) {
        QuitCriticalSectionTool();
        return 0;
    }
    if (!m_pRenderer->SetOutputMode(mode)) {
        QuitCriticalSectionTool();
        return 0;
    }
    if (!SetSpeakers(m_pRenderer->GetOutputMode())) {
        QuitCriticalSectionTool();
        return 0;
    }
    output_mode = mode;
    QuitCriticalSectionTool();
    return 1;
}

// SndManager::SupportsOutputMode: whether the renderer knows the speaker layout
int SndManager::SupportsOutputMode(long mode)
{
    ENTER_MANAGER(0x1ad);
    if (!initialized) {
        QuitCriticalSectionTool();
        return 0;
    }
    if (!m_pRenderer) {
        QuitCriticalSectionTool();
        return 0;
    }
    int supported = m_pRenderer->SupportsOutputMode(mode);
    QuitCriticalSectionTool();
    return supported;
}

// SndManager::Init: makes the renderer and the mixers
int SndManager::Init(MixFormat *settings, const SoundSettings *renderer_settings)
{
    ENTER_MANAGER(0x1e6);
    if (initialized) {
        QuitCriticalSectionTool();
        return -1;
    }
    voices.first = 0;
    voices.last = 0;
    voices.count = 0;
    streams.first = 0;
    streams.last = 0;
    streams.count = 0;
    if (!m_pRenderer) {
        if (OpenRenderer((RDSound3D **)&m_pRenderer, settings, renderer_settings)) {
            m_pRenderer = 0;
            QuitCriticalSectionTool();
            return -1;
        }
    }
    if (!samples.Init(&calls, GetRendererVoiceCount())) {
        CloseRenderer((RDSound3D **)&m_pRenderer);
        QuitCriticalSectionTool();
        return -1;
    }
    rate = settings->rate;
    m_pRenderer->GetFormat(&format);
    if (CreateRateConverter(&output, &format)) {
        DestroyRateConverter(&output);
        CloseRenderer((RDSound3D **)&m_pRenderer);
        QuitCriticalSectionTool();
        return -1;
    }
    if (CreateSoftwareMixer(&mixer, &format) == 0) {
        mixer_index = m_pRenderer->Open(output);
        if (mixer_index != NO_MIXER_INDEX && output->Open(mixer) != NO_MIXER_INDEX) {
            SetSpeakers(m_pRenderer->GetOutputMode());
            initialized = 1;
            QuitCriticalSectionTool();
            return 0;
        }
    }
    DestroySoftwareMixer(&mixer);
    DestroyRateConverter(&output);
    CloseRenderer((RDSound3D **)&m_pRenderer);
    QuitCriticalSectionTool();
    return -1;
}

// SndManager::NewVoice: makes the voice of a resource
SoundVoice * SndManager::NewVoice(tdstBlockResourceMem *resource, const VoiceParam *param, void *owner)
{
    SoundVoice *voice = (SoundVoice *)SND_fn_pvMallocSnd(sizeof(SoundVoice));

    if (voice) {
        voice->is_source = IsSourceResource(resource);
        voice->sample_voice = NO_SAMPLE_VOICE;
        if (voice->is_source) {
            switch (resource->eType) {
            case TYPE_SYNTH:
                voice->track.type = TRACK_SYNTH;
                break;
            case TYPE_THEME:
                voice->track.type = TRACK_THEME;
                break;
            case TYPE_SAMPLE:
            case TYPE_MULTITRACK:
            case TYPE_SILENCE:
                voice->track.type = IsResourceLooped(resource) ? TRACK_LOOPED : TRACK_ONE_SHOT;
                break;
            default:
                return 0;
            }
            voice->track.state = TRACK_STOPPED;
            voice->track.paused = 0;
            voice->track.is_mixed = CanUseHardwareStream(resource, param) == 0;
            voice->track.index = voice->track.is_mixed ? NO_MIXER_INDEX : NO_HARDWARE_INDEX;
            voice->track.source = 0;
            SND_fn_vMemsetSnd(voice->track.occlusion, 0, sizeof(voice->track.occlusion));
        }
        voice->next = 0;
        voice->previous = 0;
        voice->list = 0;
        APPEND_TO_LIST(voices, voice);
    }
    return voice;
}

// SndManager::CreateSource: makes the source of a sample
int SndManager::CreateSource(SourceTrack *track, tdstBlockResourceMem **resource, VoiceParam *param)
{
    MixFormat source_format;

    if (track->is_mixed) {
        source_format = format;
        CopyOcclusion(track->occlusion, param);
    } else {
        source_format.type = 1;
        GetResourceFormat(*resource, (PcmFormat *)&source_format.bits);
        param->rVol_dB = 0;
        param->Freq = 0x10000;
        param->ucPan = 0x40;
        param->iFlags = 1;
    }
    switch (track->type) {
    case TRACK_ONE_SHOT:
        return CreateOneShotSource(track, resource, &source_format, param);
    case TRACK_LOOPED:
        return CreateLoopedSource(track, resource, &source_format, param);
    }
    return 0;
}

// SndManager::SetFormat: sets the format the mixers work in
int SndManager::SetFormat(const MixFormat *new_format)
{
    if (!IsFormatSupported(new_format)) {
        return 0;
    }
    format = *new_format;
    return 1;
}

// CanSampleVoiceWait: whether a voice may start later when no place is free; only one that repeats may
int CanSampleVoiceWait(void *owner, Sample **sample)
{
    SoundVoice *voice = (SoundVoice *)owner;

    ENTER_MANAGER(0x7f4);
    int can_wait = 0;
    if (voice && voice->is_source) {
        switch (voice->track.type) {
        case TRACK_ONE_SHOT:
        case TRACK_LOOPED:
        case TRACK_THEME:
            can_wait = IsResourceLooped((tdstBlockResourceMem *)*sample);
            break;
        case TRACK_SYNTH:
            can_wait = 1;
            break;
        }
    } else {
        can_wait = IsResourceLooped((tdstBlockResourceMem *)*sample);
    }
    QuitCriticalSectionTool();
    return can_wait;
}

// SndManager::AddTrackData: gives the data of a track to every source
void SndManager::AddTrackData(void *data, long unk_1, long unk_2, long track, long group)
{
    ENTER_MANAGER(0xeeb);
    if (!initialized) {
        QuitCriticalSectionTool();
        return;
    }
    StoreTrackData(data, track, group);
    for (SoundVoice *voice = voices.first; voice; voice = voice->next) {
        if (voice->is_source && voice->track.source) {
            voice->track.source->SetTrackVolume((long)data, unk_1, unk_2, track, group);
        }
    }
    QuitCriticalSectionTool();
}

// SndManager::RestoreOutput: gives every voice its place on the renderer again
int SndManager::RestoreOutput()
{
    ENTER_MANAGER(0xf72);
    if (!initialized) {
        QuitCriticalSectionTool();
        return 0;
    }
    long *counts = 0;
    long count;
    m_pRenderer->GetVoiceCounts(&counts, &count);
    samples.SetLimits(GetRendererVoiceCount(), counts, count);
    int restored = 0;
    if (CheckOutput() && m_pRenderer && m_pRenderer->IsAvailable() == 1) {
        restored = 1;
    }
    QuitCriticalSectionTool();
    return restored;
}

// SndManager::ReleaseTrack: deletes the source of a track
void SndManager::ReleaseTrack(SourceTrack *track)
{
    SoundSource **source = &track->source;

    if (*source) {
        if (track->type == TRACK_THEME) {
            remove_mixer_callbacks(((ThemeSource *)*source)->user);
        }
        if (IsAttached(track)) {
            DetachTrack(track);
        }
        switch (track->type) {
        case TRACK_SYNTH:
            DestroySynthSource((SynthSource **)source);
            break;
        case TRACK_ONE_SHOT:
            DestroyResourceSource((ResourceSource **)source);
            break;
        case TRACK_LOOPED:
            DestroyLoopedSource(source);
            break;
        case TRACK_THEME:
            DestroyThemeSource((ThemeSource **)source);
            break;
        }
        *source = 0;
    }
}

// SndManager::IsTrackActive: whether the source still plays
int SndManager::IsTrackActive(SourceTrack *track)
{
    int active = 1;

    if (!track->state) {
        active = 0;
    } else if (!track->source) {
        active = 0;
    } else if (track->source->HasEnded()) {
        active = 0;
    }
    if (!active) {
        ReleaseTrack(track);
    }
    return active;
}

// StopSampleVoice: stops a voice of the renderer or its source
void StopSampleVoice(Voice *playing, void *owner, int drop)
{
    SoundVoice *voice = (SoundVoice *)owner;

    ENTER_MANAGER(0x721);
    if (voice && voice->is_source) {
        if (drop) {
            GSndManager.ReleaseTrack(&voice->track);
        } else {
            voice->track.state = TRACK_CLOSING;
            voice->track.source->closing = 1;
            if (GSndManager.IsAttached(&voice->track)) {
                GSndManager.DetachTrack(&voice->track);
            }
        }
    } else if (playing != (Voice *)-2) {
        StopVoiceHandle((VoiceHandle *)playing);
    }
    QuitCriticalSectionTool();
}

// IsSampleVoiceActive: whether a voice of the renderer or its source still plays
int IsSampleVoiceActive(Voice *playing, void *owner)
{
    SoundVoice *voice = (SoundVoice *)owner;

    ENTER_MANAGER(0x7d1);
    int active;
    if (voice && voice->is_source) {
        active = GSndManager.IsTrackActive(&voice->track);
    } else {
        active = IsVoiceHandleActive((VoiceHandle *)playing);
    }
    QuitCriticalSectionTool();
    return active;
}

// SndManager::GetSynthTime: a time of a synth sound
long SndManager::GetSynthTime(SoundVoice *voice, long kind)
{
    ENTER_MANAGER(0x944);
    if (!initialized) {
        QuitCriticalSectionTool();
        return NO_TIME;
    }
    long time = NO_TIME;
    if (IsTrackActive(&voice->track)) {
        SynthSource *synth = (SynthSource *)voice->track.source;
        switch (kind) {
        case 0:
            time = synth->GetImpactTime();
            break;
        case 1:
            time = synth->GetRollingTime();
            break;
        case 2:
            time = synth->GetScrapingTime();
            break;
        }
    }
    QuitCriticalSectionTool();
    return time;
}

// SndManager::IsSynthImpactPlaying: whether an impact can still be heard
int SndManager::IsSynthImpactPlaying(SoundVoice *voice)
{
    ENTER_MANAGER(0x967);
    if (!initialized) {
        QuitCriticalSectionTool();
        return 0;
    }
    int result = IsTrackActive(&voice->track) ? ((SynthSource *)voice->track.source)->IsImpactPlaying() : 0;
    QuitCriticalSectionTool();
    return result;
}

// SndManager::IsSynthRollingPlaying: whether an object still rolls
int SndManager::IsSynthRollingPlaying(SoundVoice *voice)
{
    ENTER_MANAGER(0x976);
    if (!initialized) {
        QuitCriticalSectionTool();
        return 0;
    }
    int result = IsTrackActive(&voice->track) ? ((SynthSource *)voice->track.source)->IsRollingPlaying() : 0;
    QuitCriticalSectionTool();
    return result;
}

// SndManager::IsSynthScrapingPlaying: whether an object still scrapes
int SndManager::IsSynthScrapingPlaying(SoundVoice *voice)
{
    ENTER_MANAGER(0x985);
    if (!initialized) {
        QuitCriticalSectionTool();
        return 0;
    }
    int result = IsTrackActive(&voice->track) ? ((SynthSource *)voice->track.source)->IsScrapingPlaying() : 0;
    QuitCriticalSectionTool();
    return result;
}

// SndManager::DeleteVoice: deletes a voice and its source
void SndManager::DeleteVoice(SoundVoice **voice)
{
    SoundVoice *deleted = *voice;

    LinkedList<SoundVoice>::Unlink(deleted);
    if (deleted->is_source) {
        ReleaseTrack(&deleted->track);
    }
    SND_fn_vFreeSnd(deleted);
}

// SndManager::StartMixing: joins the source to the mixer
int SndManager::StartMixing(SourceTrack *track, tdstBlockResourceMem **resource, long priority)
{
    if (track->source) {
        if (AttachTrack(track, resource, priority)) {
            track->state = TRACK_PLAYING;
            return 1;
        }
        ReleaseTrack(track);
    }
    return 0;
}

// SndManager::UpdateTrack: gives the source its parameters and tells whether it still plays
int SndManager::UpdateTrack(SourceTrack *track, const VoiceParam *param)
{
    int active = IsTrackActive(track);

    if (active) {
        if (track->is_mixed) {
            CopyOcclusion(track->occlusion, param);
            track->source->SetParam(param);
        } else {
            active = UpdateHardwareStream(track->index, param);
        }
    } else if (track->type == TRACK_THEME && track->source) {
        remove_mixer_callbacks(((ThemeSource *)track->source)->user);
    }
    return active;
}

// SndManager::IsVoiceActive: whether a voice still plays; deletes it when it does not
int SndManager::IsVoiceActive(SoundVoice *voice)
{
    ENTER_MANAGER(0x6aa);
    if (!initialized) {
        QuitCriticalSectionTool();
        return 0;
    }
    SoundVoice *checked = voice;
    int active = 0;
    if (checked) {
        if (checked->is_source && checked->track.is_mixed) {
            active = IsTrackActive(&checked->track);
        } else {
            active = samples.IsVoiceActive(checked->sample_voice);
        }
        if (!active) {
            DeleteVoice(&checked);
        }
    }
    QuitCriticalSectionTool();
    return active;
}

// SndManager::UpdateVoice: gives a voice its parameters and tells whether it still plays; deletes it when it does not
int SndManager::UpdateVoice(SoundVoice *voice, const VoiceParam *param)
{
    ENTER_MANAGER(0x6ce);
    if (!initialized) {
        QuitCriticalSectionTool();
        return 0;
    }
    SoundVoice *updated = voice;
    int active = 0;
    if (updated) {
        if (updated->is_source && updated->track.is_mixed) {
            active = UpdateTrack(&updated->track, param);
        } else {
            active = samples.UpdateVoice(updated->sample_voice, param);
        }
        if (!active) {
            DeleteVoice(&updated);
        }
    }
    QuitCriticalSectionTool();
    return active;
}

// PlaySampleVoice: starts a voice of the renderer or its source
Voice *PlaySampleVoice(void *owner, Sample **sample, const VoiceParam *param, long priority, long unknown)
{
    SoundVoice *voice = (SoundVoice *)owner;

    ENTER_MANAGER(0x6fa);
    Voice *playing = (Voice *)-1;
    if (voice && voice->is_source) {
        voice->track.source->closing = 0;
        if (GSndManager.StartMixing(&voice->track, (tdstBlockResourceMem **)sample, priority)) {
            playing = (Voice *)voice;
        }
    } else {
        playing = (Voice *)CreateVoiceHandle(*sample, param, priority, unknown);
    }
    QuitCriticalSectionTool();
    return playing;
}

// UpdateSampleVoice: gives a voice of the renderer or its source its parameters
int UpdateSampleVoice(Voice *playing, void *owner, const VoiceParam *param)
{
    SoundVoice *voice = (SoundVoice *)owner;

    ENTER_MANAGER(0x74c);
    int active;
    if (voice && voice->is_source) {
        active = GSndManager.UpdateTrack(&voice->track, param);
    } else {
        active = UpdateVoiceHandle((VoiceHandle *)playing, param);
    }
    QuitCriticalSectionTool();
    return active;
}

// SndManager::PlaySynth: makes the voice of a synth sound
SoundVoice * SndManager::PlaySynth(tdstBlockResourceMem **resource, VoiceParam *param, void *owner)
{
    MixFormat source_format;
    SynthSource *source;
    SoundVoice *voice = NewVoice(*resource, param, owner);

    if (voice) {
        if (voice->track.type != TRACK_SYNTH) {
            DeleteVoice(&voice);
            return 0;
        }
        if (voice->track.is_mixed) {
            source_format = format;
        } else {
            source_format.type = 1;
            GetResourceFormat(*resource, (PcmFormat *)&source_format.bits);
            param->rVol_dB = 0;
            param->Freq = 0x10000;
            param->ucPan = 0x40;
            param->iFlags = 1;
        }
        source = 0;
        if (::CreateSynthSource(&source, &source_format, *resource, param) == 0) {
            voice->track.source = source;
            return voice;
        }
        if (source) {
            DestroySynthSource(&source);
            voice->track.source = 0;
        }
        DeleteVoice(&voice);
    }
    return 0;
}

// SndManager::StartSynth: starts a synth sound or gives a playing one a new command
SoundVoice *SndManager::StartSynth(SoundVoice *voice, tdstBlockResourceMem **resource, void *owner,
                                   const VoiceParam *param, const SynthCommand *command, long priority)
{
    ENTER_MANAGER(0x8d7);
    if (initialized) {
        VoiceParam voice_param = *param;
        SoundVoice *played;
        SoundVoice *synth_voice = voice;
        if (voice == NO_SOUND_VOICE) {
            played = PlaySynth(resource, &voice_param, owner);
            if (!played) {
                QuitCriticalSectionTool();
                return NO_SOUND_VOICE;
            }
            synth_voice = played;
        } else {
            voice_param = *param;
            played = voice;
            if (!voice->track.is_mixed) {
                voice_param.rVol_dB = 0;
                voice_param.Freq = 0x10000;
                voice_param.ucPan = 0x40;
                voice_param.iFlags = 1;
            }
        }
        if (synth_voice != NO_SOUND_VOICE) {
            SynthSource *source = (SynthSource *)synth_voice->track.source;
            int done = 0;
            played = synth_voice;
            source->SetParam(&voice_param);
            switch (command->kind) {
            case SYNTH_START_IMPACT:
                done = source->StartImpact((const ContactParam *)command->values);
                break;
            case SYNTH_START_ROLLING:
                done = source->StartRolling((const RollingParam *)command->values);
                break;
            case SYNTH_START_SCRAPING:
                done = source->StartScraping((const ContactParam *)command->values);
                break;
            }
            if (!done) {
                if (voice == NO_SOUND_VOICE) {
                    DeleteVoice(&played);
                }
                QuitCriticalSectionTool();
                return NO_SOUND_VOICE;
            }
        }
        if (voice == NO_SOUND_VOICE) {
            int started;
            if (played->track.is_mixed) {
                started = StartMixing(&played->track, resource, (long)owner);
            } else {
                played->sample_voice = samples.CreateVoice((Sample *)*resource, played, param, (long)owner, priority);
                started = played->sample_voice != NO_SAMPLE_VOICE;
            }
            if (!started) {
                DeleteVoice(&played);
                QuitCriticalSectionTool();
                return NO_SOUND_VOICE;
            }
        }
        QuitCriticalSectionTool();
        return played;
    }
    QuitCriticalSectionTool();
    return NO_SOUND_VOICE;
}

// SndManager::StopSynth: ends a synth sound in one of three ways and tells whether it still plays
int SndManager::StopSynth(SoundVoice *voice, long how)
{
    ENTER_MANAGER(0x92a);
    if (!initialized) {
        QuitCriticalSectionTool();
        return 0;
    }
    SynthSource *source = (SynthSource *)voice->track.source;
    switch (how) {
    case 0:
        source->StopImpact();
        break;
    case 1:
        source->StopRolling();
        break;
    case 2:
        source->StopScraping();
        break;
    }
    if (source->HasEnded()) {
        StopVoice(voice);
        QuitCriticalSectionTool();
        return 0;
    }
    QuitCriticalSectionTool();
    return 1;
}

// SndManager::UpdateSynthRolling: tells how an object rolls now
int SndManager::UpdateSynthRolling(SoundVoice *voice, const void *values)
{
    ENTER_MANAGER(0x994);
    if (!initialized) {
        QuitCriticalSectionTool();
        return 0;
    }
    SoundVoice *played = voice;
    int active = 0;
    if (played) {
        active = IsTrackActive(&played->track);
        if (active) {
            ((SynthSource *)played->track.source)->UpdateRolling((const RollingParam *)values);
        } else {
            DeleteVoice(&played);
        }
    }
    QuitCriticalSectionTool();
    return active;
}

// SndManager::UpdateSynthScraping: tells how an object scrapes now
int SndManager::UpdateSynthScraping(SoundVoice *voice, const void *values)
{
    ENTER_MANAGER(0x9aa);
    if (!initialized) {
        QuitCriticalSectionTool();
        return 0;
    }
    SoundVoice *played = voice;
    int active = 0;
    if (played) {
        active = IsTrackActive(&played->track);
        if (active) {
            ((SynthSource *)played->track.source)->UpdateScraping((const ContactParam *)values);
        } else {
            DeleteVoice(&played);
        }
    }
    QuitCriticalSectionTool();
    return active;
}

// SndManager::StartThemeVoice: makes the source of a theme and plays it
__forceinline int SndManager::StartThemeVoice(SoundVoice *voice, ThemeResource **theme, tdstBlockResourceMem **first,
                                              tdstBlockResourceMem **following, const VoiceParam *param, void *owner,
                                              long priority, void *user)
{
    if (CreateThemeSource(&voice->track, theme, first, following, param, user)) {
        if (voice->track.is_mixed) {
            return StartMixing(&voice->track, first, (long)owner);
        }
        voice->sample_voice = samples.CreateVoice((Sample *)*theme, voice, param, (long)owner, priority);
        return voice->sample_voice != NO_SAMPLE_VOICE;
    }
    return 0;
}

// SndManager::PlayTheme: starts a theme with its first part
SoundVoice *SndManager::PlayTheme(ThemeResource **theme, tdstBlockResourceMem **first, tdstBlockResourceMem **following,
                                  const VoiceParam *param, void *owner, long priority, void *user)
{
    char message[1024];

    ENTER_MANAGER(0xa98);
    if (!initialized || !*first) {
        QuitCriticalSectionTool();
        return NO_SOUND_VOICE;
    }
    if ((*first)->eType == TYPE_SAMPLE && !(*first)->uRes.stSample.owned) {
        sprintf(message,
                "Theme only support resource part using tool software mixing, hardware resources are not supported."
                "(resource %d from the group %d)",
                (*first)->Id & 0xffff, (*first)->Id >> 16);
        SND_fn_vDisplayError(E_uwSndSystemError, message);
        QuitCriticalSectionTool();
        return NO_SOUND_VOICE;
    }
    if (*following && (*following)->eType == TYPE_SAMPLE && !(*following)->uRes.stSample.owned) {
        sprintf(message,
                "Theme only support resource part using tool software mixing, hardware resources are not supported. "
                "(resource %d from the group %d)",
                (*following)->Id & 0xffff, (*following)->Id >> 16);
        SND_fn_vDisplayError(E_uwSndSystemError, message);
        QuitCriticalSectionTool();
        return NO_SOUND_VOICE;
    }
    SoundVoice *failed;
    SoundVoice *voice = NewVoice((tdstBlockResourceMem *)*theme, param, owner);
    failed = voice;
    if (!voice) {
        QuitCriticalSectionTool();
        return NO_SOUND_VOICE;
    }
    if (!StartThemeVoice(voice, theme, first, following, param, owner, priority, user)) {
        DeleteVoice(&failed);
        QuitCriticalSectionTool();
        return NO_SOUND_VOICE;
    }
    QuitCriticalSectionTool();
    return voice;
}

// SndManager::IsThemeActive: whether the voice of a theme still plays
int SndManager::IsThemeActive(SoundVoice *voice)
{
    return IsVoiceActive(voice);
}

// SndManager::SndManager: nothing plays yet
SndManager::SndManager()
{
    initialized = 0;
    m_pRenderer = 0;
    output = 0;
    mixer = 0;
    next_stream_id = 0;
    rate = 0;
    position_format = 0;
    unk_94 = 1;
    output_mode = 1;
    mixer_pitch = 0x10000;
    calls.create = PlaySampleVoice;
    calls.stop = StopSampleVoice;
    calls.update = UpdateSampleVoice;
    calls.pause = PauseSampleVoice;
    calls.resume = ResumeSampleVoice;
    calls.get_time = GetSampleVoiceTime;
    calls.is_active = IsSampleVoiceActive;
    calls.can_wait = CanSampleVoiceWait;
    calls.get_group = GetSampleVoiceGroup;
}
