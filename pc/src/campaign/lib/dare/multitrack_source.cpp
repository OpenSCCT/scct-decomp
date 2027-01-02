// multitrack_source.cpp -- plays a resource of several tracks through the software mixer

#include <string.h>

#include "multitrack_source.h"
#include "project_info.h"
#include "sound_manager.h"
#include "volume_tables.h"

// Gives an array of the source as many elements as there are tracks.
#define GROW_TRACK_ARRAY(array, type, old_count)                                     \
    if (!(array)) {                                                                  \
        (array) = (type)SND_fn_pvMallocSnd(track_count * sizeof(*(array)));          \
    } else if ((old_count) != track_count) {                                         \
        (array) = (type)SND_fn_pvReAllocSnd((array), track_count * sizeof(*(array))); \
    }

// MultiTrackSource::~MultiTrackSource
MultiTrackSource::~MultiTrackSource()
{
}

// MultiTrackSource::AllocateTracks: makes room for the tracks of the resource
void MultiTrackSource::AllocateTracks()
{
    unsigned long old_count = track_count;
    track_count = ((MultiTrackResource *)resource)->track_count;
    GROW_TRACK_ARRAY(is_new, int *, old_count);
    GROW_TRACK_ARRAY(chains, MixChain **, old_count);
    GROW_TRACK_ARRAY(splitter_inputs, int *, old_count);
    GROW_TRACK_ARRAY(track_fades, FadeFilter **, old_count);
    GROW_TRACK_ARRAY(chain_inputs, int *, old_count);
    GROW_TRACK_ARRAY(track_inputs, int *, old_count);
    for (unsigned long i = old_count; i < track_count; i++) {
        is_new[i] = 1;
        chains[i] = 0;
        track_fades[i] = 0;
        track_inputs[i] = MIX_NO_INPUT;
        splitter_inputs[i] = MIX_NO_INPUT;
        chain_inputs[i] = MIX_NO_INPUT;
    }
}

// MultiTrackSource::BuildSource: opens the data
int MultiTrackSource::BuildSource(tdstBlockResourceMem *new_resource)
{
    if (!source && CreateDataSource(&source, &data, new_resource)) {
        return 0;
    }
    return 1;
}

// MultiTrackSource::BuildChains: makes the stages of each track
int MultiTrackSource::BuildChains()
{
    MixFormat input_format;
    MixFormat output_format;
    input_format.type = MIX_FORMAT_PCM;
    output_format.type = MIX_FORMAT_PCM;
    TrackLayout *track = ((MultiTrackResource *)resource)->tracks;
    for (long i = 0; i < ((MultiTrackResource *)resource)->count; i++, track++) {
        input_format.rate = track->rate;
        input_format.bits = track->bits;
        input_format.channels = track->channels;
        output_format.rate = track->rate;
        output_format.bits = track->bits;
        output_format.channels = format.channels;
        if (track->rate != rate) {
            output_format.rate = rate;
        }
        if (!chains) {
            return 0;
        }
        if (!chains[i]) {
            if (CreateMixChain(&chains[i], &input_format, &output_format, track->decoder_type, resource)) {
                return 0;
            }
        } else if (!chains[i]->SetFormats(&input_format, &output_format, track->decoder_type, resource)) {
            return 0;
        }
        splitter_inputs[i] = chains[i]->Open(splitter);
        if (splitter_inputs[i]) {
            return 0;
        }
    }
    return 1;
}

// MultiTrackSource::BuildFades: makes the stages that fade each track
int MultiTrackSource::BuildFades()
{
    MixFormat track_format;
    track_format.type = MIX_FORMAT_PCM;
    for (unsigned long i = 0; i < track_count; i++) {
        chains[i]->GetOutput()->GetFormat(&track_format);
        if (!track_fades[i]) {
            if (CreateFadeFilter(&track_fades[i], &track_format)) {
                return 0;
            }
        } else {
            track_fades[i]->SetFormat(&track_format);
        }
        chain_inputs[i] = track_fades[i]->Open(chains[i]->GetOutput());
        if (chain_inputs[i]) {
            return 0;
        }
    }
    return 1;
}

// MultiTrackSource::BuildMixer: makes the stage that adds the tracks
int MultiTrackSource::BuildMixer()
{
    MixFormat mixer_format = format;
    mixer_format.rate = rate;
    if (!mixer) {
        if (CreateSoftwareMixer(&mixer, &mixer_format)) {
            return 0;
        }
    } else {
        mixer->SetFormat(&mixer_format);
    }
    for (unsigned long i = 0; i < track_count; i++) {
        track_inputs[i] = mixer->Open(track_fades[i]);
        if (track_inputs[i] == MIX_NO_INPUT) {
            return 0;
        }
    }
    return 1;
}

// MultiTrackSource::BuildFade: makes the stage that fades the whole
int MultiTrackSource::BuildFade()
{
    if (!fade && pan && CreateFadeFilter(&fade, &format)) {
        return 0;
    }
    pan_input = fade->Open(pan);
    return pan_input != MIX_NO_INPUT;
}

// MultiTrackSource::BuildPan: makes the stage for the volume of the two speakers
int MultiTrackSource::BuildPan()
{
    if (!pan && CreatePanFilter(&pan, &format)) {
        return 0;
    }
    if (converter) {
        converter_input = pan->Open(converter);
        if (converter_input == MIX_NO_INPUT) {
            return 0;
        }
    } else if (mixer) {
        converter_input = pan->Open(mixer);
        if (converter_input == MIX_NO_INPUT) {
            return 0;
        }
    }
    return 1;
}

// MultiTrackSource::BuildConverter: makes the stage for the pitch
int MultiTrackSource::BuildConverter()
{
    if (!converter && CreateRateConverter(&converter, &format)) {
        return 0;
    }
    mixer_input = converter->Open(mixer);
    return mixer_input != MIX_NO_INPUT;
}

// MultiTrackSource::AddReaders: tells the splitter which decoder reads which track
int MultiTrackSource::AddReaders()
{
    for (unsigned long i = 0; i < track_count; i++) {
        if (!splitter->AddReader(chains[i]->GetDecoder(), i)) {
            return 0;
        }
    }
    return 1;
}

// MultiTrackSource::RemoveReaders: takes the decoders from the splitter
int MultiTrackSource::RemoveReaders()
{
    for (unsigned long i = 0; i < track_count; i++) {
        if (!splitter->RemoveReader(chains[i]->GetDecoder())) {
            return 0;
        }
    }
    return 1;
}

// MultiTrackSource::FreeStages
void MultiTrackSource::FreeStages()
{
    if (source) {
        DestroyDataSource(&source);
    }
    if (next_source) {
        DestroyDataSource(&next_source);
    }
    if (splitter) {
        DestroyTrackSplitter(&splitter);
    }
    if (chains) {
        for (long i = 0; i < ((MultiTrackResource *)resource)->count; i++) {
            if (chains[i]) {
                DestroyMixChain(&chains[i]);
            }
        }
        SND_fn_vFreeSnd(chains);
    }
    if (track_fades) {
        for (long i = 0; i < ((MultiTrackResource *)resource)->count; i++) {
            if (track_fades[i]) {
                DestroyFadeFilter(&track_fades[i]);
            }
        }
        SND_fn_vFreeSnd(track_fades);
    }
    if (is_new) {
        SND_fn_vFreeSnd(is_new);
    }
    if (mixer) {
        DestroySoftwareMixer(&mixer);
    }
    if (converter) {
        DestroyRateConverter(&converter);
    }
    if (pan) {
        DestroyPanFilter(&pan);
    }
    if (fade) {
        DestroyFadeFilter(&fade);
    }
    if (splitter_inputs) {
        SND_fn_vFreeSnd(splitter_inputs);
        splitter_inputs = 0;
    }
    if (chain_inputs) {
        SND_fn_vFreeSnd(chain_inputs);
        chain_inputs = 0;
    }
    if (track_inputs) {
        SND_fn_vFreeSnd(track_inputs);
        track_inputs = 0;
    }
}

// MultiTrackSource::GetTime: the time of the first track
long MultiTrackSource::GetTime()
{
    if (chains && chains[0]) {
        return chains[0]->GetTime();
    }
    return MIX_NO_TIME;
}

// MultiTrackSource::SetTime: the position of the tracks cannot be set
void MultiTrackSource::SetTime(long time)
{
}

// MultiTrackSource::UpdateVolumes: works out the volumes of the two speakers
void MultiTrackSource::UpdateVolumes()
{
    long left = 0;
    long right = 0;
    if (pan) {
        long volume = sound_param.volume;
        if (((MultiTrackResource *)resource)->volume) {
            volume += ((MultiTrackResource *)resource)->volume;
        }
        if (volume < SILENCE_VOLUME) {
            volume = SILENCE_VOLUME;
        }
        if (format.channels == 1) {
            left = right = ConvertDecibelToLinear(volume);
        } else {
            switch (sound_param.format) {
            case 0: {
                SndReal left_volume = 0;
                SndReal right_volume = 0;
                unsigned char position;
                if (SND_fn_ulGetResourceNbChannel(resource) > 1) {
                    position = 64;
                } else {
                    position = sound_param.position.channels.pan;
                }
                SND_fn_vVolPanToVolLR(volume, position, &left_volume, &right_volume);
                left = ConvertDecibelToLinear(left_volume);
                right = ConvertDecibelToLinear(right_volume);
                break;
            }
            case 2: {
                dolby_angle = SND_fn_lSoundAngleToDolbyAngle(dolby_angle, sound_param.position.angle);
                float left_factor = SND_fn_fGetDolbyLtCoef(dolby_angle);
                float right_factor = SND_fn_fGetDolbyRtCoef(dolby_angle);
                long linear_volume = ConvertDecibelToLinear(volume);
                left = SND_fn_rMulRealRealSnd((long)(left_factor * 65536.0f), linear_volume);
                right = SND_fn_rMulRealRealSnd((long)(right_factor * 65536.0f), linear_volume);
                break;
            }
            }
        }
        pan->SetVolumes(left, right);
    }
}

// MultiTrackSource::UpdateTracks: gives each track its own volume
void MultiTrackSource::UpdateTracks()
{
    PrivateSoundParam track_param;
    memset(&track_param, 0, sizeof(track_param));
    track_param.pitch = 1 << 16;
    track_param.volume = 0;
    track_param.format = 0;
    track_param.position.channels.pan = 64;
    TrackLayout *track = ((MultiTrackResource *)resource)->tracks;
    for (long i = 0; i < ((MultiTrackResource *)resource)->count; i++, track++) {
        if (chains[i]) {
            track_param.volume = track->volume;
            chains[i]->SetParam(&track_param);
        }
    }
}

// MultiTrackSource::GetVolumes: the mean volume of the tracks
void MultiTrackSource::GetVolumes(long *left, long *right)
{
    long left_sum = 0;
    long right_sum = 0;
    long pan_left = 0;
    long pan_right = 0;
    *left = 0;
    *right = 0;
    for (unsigned long i = 0; i < track_count; i++) {
        if (!chains[i]) {
            *left = 0;
            *right = 0;
            return;
        }
        chains[i]->GetVolumes(left, right);
        left_sum += *left;
        right_sum += *right;
    }
    *left = left_sum / track_count;
    *right = right_sum / track_count;
    pan->GetVolumes(&pan_left, &pan_right);
    *left = SND_fn_rMulRealRealSnd(pan_left, *left);
    *right = SND_fn_rMulRealRealSnd(pan_right, *right);
}

// MultiTrackSource::Fade: fades the whole
void MultiTrackSource::Fade(long time, long shape, long volume, FadeCallback callback, void *callback_user)
{
    if (fade) {
        fade->Fade(time, shape, volume);
    }
}

// MultiTrackSource::SetVolume: ends a fade of the whole at a volume
void MultiTrackSource::SetVolume(long volume)
{
    if (fade) {
        fade->SetFixedVolume(volume);
    }
}

// MultiTrackSource::Pause: pauses every stage
void MultiTrackSource::Pause()
{
    unsigned long i;
    if (pan) {
        pan->Pause();
    }
    if (fade) {
        fade->Pause();
    }
    if (converter) {
        converter->Pause();
    }
    if (mixer) {
        mixer->Pause();
    }
    if (chains) {
        for (i = 0; i < track_count; i++) {
            if (chains[i]) {
                chains[i]->Pause();
            }
        }
    }
    if (track_fades) {
        for (i = 0; i < track_count; i++) {
            if (track_fades[i]) {
                track_fades[i]->Pause();
            }
        }
    }
    if (splitter) {
        splitter->Pause();
    }
    if (source) {
        source->Pause();
    }
}

// MultiTrackSource::Resume: lets every stage go on
void MultiTrackSource::Resume()
{
    unsigned long i;
    if (source) {
        source->Resume();
    }
    if (splitter) {
        splitter->Resume();
    }
    if (chains) {
        for (i = 0; i < track_count; i++) {
            if (chains[i]) {
                chains[i]->Resume();
            }
        }
    }
    if (track_fades) {
        for (i = 0; i < track_count; i++) {
            if (track_fades[i]) {
                track_fades[i]->Resume();
            }
        }
    }
    if (mixer) {
        mixer->Resume();
    }
    if (converter) {
        converter->Resume();
    }
    if (pan) {
        pan->Resume();
    }
    if (fade) {
        fade->Resume();
    }
}

// MultiTrackSource::GetOutput: the last stage
MixSource *MultiTrackSource::GetOutput()
{
    return fade;
}

// MultiTrackSource::SetTrackVolume: moves the volume of a track that the game sets
void MultiTrackSource::SetTrackVolume(long volume, long time, long shape, long track, long track_group)
{
    if (track >= 0 && track < (long)track_count && chains[track] && group == track_group) {
        chains[track]->Fade(time, shape, volume);
    }
}

// MultiTrackSource::FadeTrackVolume: fades a track on top of the volume that the game sets
void MultiTrackSource::FadeTrackVolume(long volume, long time, long shape, long track, long track_group)
{
    if (track >= 0 && track < (long)track_count && chains[track] && group == track_group) {
        track_fades[track]->Fade(time, shape, volume);
    }
}

// MultiTrackSource::GetTrackVolume: the volume that the game sets for a track
long MultiTrackSource::GetTrackVolume(unsigned long track)
{
    TrackDataList *list = FindTrackData(group);
    if (!list || track >= (unsigned long)list->count) {
        return 0;
    } else {
        return (long)list->items[track];
    }
}

// MultiTrackSource::FindRate: the tracks are mixed at the highest rate of them
void MultiTrackSource::FindRate(tdstBlockResourceMem *new_resource)
{
    TrackLayout *track = ((MultiTrackResource *)new_resource)->tracks;
    for (long i = 0; i < ((MultiTrackResource *)new_resource)->count; i++, track++) {
        unsigned long track_rate = track->rate;
        if (i == 0 || track_rate > rate) {
            rate = track_rate;
        }
    }
}

// MultiTrackSource::SetNextData: opens what is to be played after this
int MultiTrackSource::SetNextData(const SourceData *next_data, tdstBlockResourceMem *next_resource)
{
    if (next_data->is_external == data.is_external) {
        return source->OpenData(next_data);
    }
    return CreateDataSource(&next_source, next_data, next_resource) == 0;
}

// MultiTrackSource::Start: sets the volumes of the new tracks
void MultiTrackSource::Start()
{
    unsigned long i;
    UpdateVolumes();
    for (i = 0; i < track_count; i++) {
        if (chains && is_new[i]) {
            chains[i]->SetFixedVolume(GetTrackVolume(i));
            track_fades[i]->SetFixedVolume(0);
        }
    }
    UpdateTracks();
    for (i = 0; i < track_count; i++) {
        is_new[i] = 0;
    }
}

// MultiTrackSource::SetFirstParam: takes the pitch, the volume and the position before anything plays
void MultiTrackSource::SetFirstParam(const VoiceParam *new_param)
{
    SND_fn_vBestConvertionForSndParToPrivSndPar(*new_param, &sound_param,
                                                SndManager::GetInstance()->GetPositionFormat(), resource);
    if (sound_param.pitch > 1 << 16) {
        SND_fn_vDisplayErrorEx(E_uwSndInvalidDynParamForResource,
                               "Pitch factor cannot be greater than 1.0 for MultiTrack resources.\n"
                               "Pitch ratio will be clamped to 1.0", 3);
        sound_param.pitch = 1 << 16;
    }
    SetVolume(0);
}

// MultiTrackSource::SetParam: passes the pitch, the volume and the position to the stages
void MultiTrackSource::SetParam(const VoiceParam *param)
{
    SND_fn_vBestConvertionForSndParToPrivSndPar(*param, &sound_param, SndManager::GetInstance()->GetPositionFormat(),
                                                resource);
    if (sound_param.pitch > 1 << 16) {
        SND_fn_vDisplayErrorEx(E_uwSndInvalidDynParamForResource,
                               "Pitch factor cannot be greater than 1.0 for MultiTrack resources.\n"
                               "Pitch ratio will be clamped to 1.0", 3);
        sound_param.pitch = 1 << 16;
    }
    if (converter) {
        converter->SetPitch(sound_param.pitch);
    }
    UpdateVolumes();
}

// MultiTrackSource::GetFadeState: tells where the fade of the whole stands
void MultiTrackSource::GetFadeState(FadeState *state)
{
    fade->GetState(state);
}

// MultiTrackSource::SetFadeState: goes on with the fade of another sound
void MultiTrackSource::SetFadeState(const FadeState *state)
{
    fade->SetState(state);
}

// MultiTrackSource::MultiTrackSource
MultiTrackSource::MultiTrackSource()
{
    source_input = MIX_NO_INPUT;
    mixer_input = MIX_NO_INPUT;
    converter_input = MIX_NO_INPUT;
    track_count = 0;
    rate = 0;
    converter = 0;
    source = 0;
    next_source = 0;
    splitter = 0;
    chains = 0;
    track_fades = 0;
    mixer = 0;
    pan = 0;
    fade = 0;
    is_new = 0;
    track_inputs = 0;
    splitter_inputs = 0;
    chain_inputs = 0;
    destroy = DestroyMultiTrackSource;
    resource = 0;
    memset(&sound_param, 0, sizeof(sound_param));
    sound_param.format = 0;
    sound_param.volume = 0;
    sound_param.position.channels.pan = 64;
    sound_param.pitch = 1 << 16;
}

// DestroyMultiTrackSource
void DestroyMultiTrackSource(ResourceSource **source)
{
    MultiTrackSource *old_source = (MultiTrackSource *)*source;
    if (old_source) {
        old_source->FreeStages();
        delete old_source;
        *source = 0;
    }
}

// MultiTrackSource::Build: makes the stages and joins them
int MultiTrackSource::Build(tdstBlockResourceMem *new_resource)
{
    if (!BuildSplitter(new_resource) || !BuildChains() || !BuildFades() || !BuildMixer() || !BuildConverter()
        || !BuildPan() || !BuildFade() || !AddReaders()) {
        return 0;
    }
    Start();
    return 1;
}

// MultiTrackSource::Restart: goes on with another resource
int MultiTrackSource::Restart(const SourceData *new_data, tdstBlockResourceMem *new_resource)
{
    unsigned long i;
    MixFormat input_format;
    MixFormat output_format;
    TrackLayout *track;
    if (splitter && !splitter->Close(source_input)) {
        goto failed;
    }
    if (!splitter_inputs || !track_inputs || !chain_inputs) {
        goto failed;
    }
    if (chains) {
        for (i = 0; i < track_count; i++) {
            if (!chains[i]->Close(splitter_inputs[i])) {
                goto failed;
            }
        }
    }
    if (track_fades) {
        for (i = 0; i < track_count; i++) {
            if (!track_fades[i]->Close(chain_inputs[i])) {
                goto failed;
            }
        }
    }
    if (mixer) {
        for (i = 0; i < track_count; i++) {
            if (!mixer->Close(track_inputs[i])) {
                goto failed;
            }
        }
    }
    if (converter && !converter->Close(mixer_input)) {
        goto failed;
    }
    if (pan && !pan->Close(converter_input)) {
        goto failed;
    }
    if (fade && !fade->Close(pan_input)) {
        goto failed;
    }
    source_input = MIX_NO_INPUT;
    mixer_input = MIX_NO_INPUT;
    converter_input = MIX_NO_INPUT;
    for (i = 0; i < track_count; i++) {
        track_inputs[i] = MIX_NO_INPUT;
        splitter_inputs[i] = MIX_NO_INPUT;
        chain_inputs[i] = MIX_NO_INPUT;
    }
    if (splitter) {
        splitter->Reset();
        splitter->resource = new_resource;
    }
    if (mixer) {
        mixer->Reset();
        mixer->resource = new_resource;
    }
    if (converter) {
        converter->Reset();
        converter->resource = new_resource;
    }
    if (pan) {
        pan->Reset();
        pan->resource = new_resource;
    }
    if (fade) {
        fade->Reset();
        fade->resource = new_resource;
    }
    RemoveReaders();
    if (next_source) {
        DestroyDataSource(&source);
        source = next_source;
        next_source = 0;
    }
    source->SetNextData(new_data, new_resource);
    if (!splitter->SetTrackCount(((MultiTrackResource *)new_resource)->track_count)) {
        goto failed;
    }
    FindRate(new_resource);
    SND_fn_vMemCopySnd(&output_format, &format, sizeof(output_format));
    output_format.rate = rate;
    resource = new_resource;
    data = *new_data;
    AllocateTracks();
    track = ((MultiTrackResource *)new_resource)->tracks;
    for (i = 0; (long)i < ((MultiTrackResource *)new_resource)->count; i++, track++) {
        input_format.type = MIX_FORMAT_PCM;
        input_format.rate = track->rate;
        input_format.channels = track->channels;
        input_format.bits = track->bits;
        if (chains[i] && !chains[i]->Reopen(&input_format, &output_format, track->decoder_type, new_resource)) {
            goto failed;
        }
        if (track_fades[i]) {
            track_fades[i]->Reset();
        }
    }
    if (Build(new_resource)) {
        return 1;
    }

failed:
    FreeStages();
    return 0;
}

// CreateMultiTrackSource: makes the source of a resource of 2 to 8 tracks
int CreateMultiTrackSource(ResourceSource **source, const SourceData *data, MixFormat *format,
                           tdstBlockResourceMem *resource, const VoiceParam *param)
{
    if (!resource) {
        return -1;
    }
    unsigned long track_count = ((MultiTrackResource *)resource)->track_count;
    if (track_count < 2 || track_count > 8) {
        return -1;
    }
    MultiTrackSource *new_source = new MultiTrackSource;
    if (new_source) {
        new_source->data = *data;
        new_source->resource = resource;
        new_source->group = ((MultiTrackResource *)resource)->group;
        new_source->FindRate(resource);
        if (new_source->SetFormat(format)) {
            new_source->AllocateTracks();
            if (new_source->Build(resource)) {
                new_source->SetFirstParam(param);
                *source = new_source;
                return 0;
            }
        }
        new_source->FreeStages();
    }
    return -1;
}
