// mix_chain.cpp -- the stages a sound goes through before the mixer adds it to the others

#include "mix_chain.h"

#include "volume_tables.h"

extern "C" {
#include "sndspace.h"
}

long GetRendererLatency();

// MixChain::operator new
void *MixChain::operator new(unsigned int size)
{
    return SND_fn_pvMallocSnd(size);
}

// MixChain::operator delete
void MixChain::operator delete(void *memory)
{
    SND_fn_vFreeSnd(memory);
}

// MixChain::MixChain
MixChain::MixChain()
{
    fade = 0;
    pan = 0;
    converter = 0;
    decoder = 0;
    fade_input = MIX_NO_INPUT;
    converter_input = MIX_NO_INPUT;
    pan_input = MIX_NO_INPUT;
    dolby_angle = 0;
    latency = GetRendererLatency();
}

// MixChain::~MixChain: the stages are freed before
MixChain::~MixChain()
{
}

// MixChain::SetParam: passes the volume, the position and the pitch to the stages
void MixChain::SetParam(const PrivateSoundParam *param)
{
    if (param) {
        if (pan) {
            long left = 0;
            long right = 0;
            if (output_format.channels == 1) {
                left = right = ConvertDecibelToLinear(param->volume);
            } else {
                switch (param->format) {
                case 0: {
                    SndReal left_volume;
                    SndReal right_volume;
                    SND_fn_vVolPanToVolLR(param->volume, param->position.channels.pan, &left_volume, &right_volume);
                    left = ConvertDecibelToLinear(left_volume);
                    right = ConvertDecibelToLinear(right_volume);
                    break;
                }
                case 2: {
                    dolby_angle = SND_fn_lSoundAngleToDolbyAngle(dolby_angle, param->position.angle);
                    float left_factor = SND_fn_fGetDolbyLtCoef(dolby_angle);
                    float right_factor = SND_fn_fGetDolbyRtCoef(dolby_angle);
                    long volume = ConvertDecibelToLinear(param->volume);
                    left = SND_fn_rMulRealRealSnd((long)(left_factor * 65536.0f), volume);
                    right = SND_fn_rMulRealRealSnd((long)(right_factor * 65536.0f), volume);
                    break;
                }
                }
            }
            pan->SetVolumes(left, right);
        }
        converter->SetPitch(param->pitch);
    }
}

// MixChain::FreeStages
void MixChain::FreeStages()
{
    if (decoder) {
        DestroyDecoder(&decoder);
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
}

// MixChain::GetTime: the time that is heard now
long MixChain::GetTime()
{
    if (decoder) {
        long time = decoder->GetTime();
        if (time != MIX_TIME_ENDED && time != MIX_NO_TIME) {
            if (time < latency) {
                return 0;
            }
            return time - latency;
        }
        return time;
    }
    return MIX_NO_TIME;
}

// MixChain::SetTime: moves the reading position
void MixChain::SetTime(long time)
{
    if (decoder) {
        decoder->SetTime(time);
    }
}

// MixChain::IsPcmFormat: whether the stages can work with a format
int MixChain::IsPcmFormat(MixFormat *format)
{
    if (format->type != MIX_FORMAT_PCM) {
        return 0;
    }
    if (format->bits != 16) {
        return 0;
    }
    if (format->channels != 1 && format->channels != 2) {
        return 0;
    }
    return 1;
}

// MixChain::GetVolumes: the volumes of the two speakers
void MixChain::GetVolumes(long *left, long *right)
{
    if (pan) {
        pan->GetVolumes(left, right);
        return;
    }
    *left = VOLUME_ONE;
    *right = VOLUME_ONE;
}

// MixChain::Fade: moves the volume over a time
void MixChain::Fade(long time, long shape, long volume)
{
    if (fade) {
        fade->Fade(time, shape, volume);
    }
}

// MixChain::SetFixedVolume: ends a fade at a volume
void MixChain::SetFixedVolume(long volume)
{
    if (fade) {
        fade->SetFixedVolume(volume);
    }
}

// MixChain::Pause: pauses every stage
void MixChain::Pause()
{
    if (decoder) {
        decoder->Pause();
    }
    if (converter) {
        converter->Pause();
    }
    if (pan) {
        pan->Pause();
    }
    if (fade) {
        fade->Pause();
    }
}

// MixChain::Resume: lets every stage go on
void MixChain::Resume()
{
    if (decoder) {
        decoder->Resume();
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

// MixChain::Open: gives the decoder its source
int MixChain::Open(MixSource *source)
{
    if (decoder) {
        return decoder->Open(source);
    }
    return MIX_NO_INPUT;
}

// MixChain::Close: takes the source of the decoder away
int MixChain::Close(int input)
{
    if (decoder) {
        return decoder->Close(input);
    }
    return 0;
}

// MixChain::GetOutput: the last stage there is
MixSource *MixChain::GetOutput()
{
    if (fade) {
        return fade;
    }
    if (pan) {
        return pan;
    }
    return decoder;
}

// MixChain::GetFadeState: tells where the fade stands
void MixChain::GetFadeState(FadeState *state)
{
    if (fade) {
        fade->GetState(state);
        return;
    }
    state->is_fading = 0;
    state->samples_left = 0;
    state->target_volume = 0;
    state->current_volume = 0;
}

// MixChain::SetFadeState: goes on with the fade of another sound
void MixChain::SetFadeState(const FadeState *state)
{
    if (fade) {
        fade->SetState(state);
    }
}

// DestroyMixChain: frees the stages and the chain
void DestroyMixChain(MixChain **chain)
{
    if (*chain) {
        delete *chain;
        *chain = 0;
    }
}

// MixChain::Build: makes the stages that are missing and joins all of them
int MixChain::Build(tdstBlockResourceMem *resource)
{
    if (!decoder) {
        if (Create_TDecoder(&decoder, &input_format, decoder_type, resource)) {
            return Fail();
        }
    } else if (!decoder->SetFormat(&input_format)) {
        return Fail();
    }
    MixFormat converted = output_format;
    if (input_format.channels != output_format.channels) {
        converted.channels = input_format.channels;
    }
    if (!converter) {
        if (CreateRateConverter(&converter, &converted)) {
            return Fail();
        }
    } else if (!converter->SetFormat(&converted)) {
        return Fail();
    }
    if (!pan) {
        if (CreatePanFilter(&pan, &output_format)) {
            return Fail();
        }
    } else if (!pan->SetFormat(&output_format)) {
        return Fail();
    }
    if (!fade) {
        if (CreateFadeFilter(&fade, &output_format)) {
            return Fail();
        }
    } else if (!fade->SetFormat(&output_format)) {
        return Fail();
    }
    fade_input = fade->Open(pan);
    if (converter) {
        pan_input = pan->Open(converter);
        converter_input = converter->Open(decoder);
        if (fade_input) {
            return Fail();
        }
        if (pan_input) {
            return Fail();
        }
    } else {
        pan_input = pan->Open(decoder);
        if (fade_input) {
            return Fail();
        }
        if (pan_input) {
            return Fail();
        }
    }
    return 1;
}

// MixChain::SetOutputFormat: takes the format of the mixer
int MixChain::SetOutputFormat(MixFormat *format)
{
    if (!IsPcmFormat(format)) {
        return 0;
    }
    output_format = *format;
    return 1;
}

// MixChain::SetFormats: takes both formats and makes the stages
int MixChain::SetFormats(MixFormat *new_input, MixFormat *new_output, int type, tdstBlockResourceMem *resource)
{
    if (!IsPcmFormat(new_input)) {
        return 0;
    }
    input_format = *new_input;
    if (!SetOutputFormat(new_output)) {
        return 0;
    }
    decoder_type = type;
    return Build(resource) != 0;
}

// MixChain::Reopen: takes the stages apart and joins them for another resource
int MixChain::Reopen(MixFormat *new_input, MixFormat *new_output, int type, tdstBlockResourceMem *resource)
{
    if (converter && !converter->Close(converter_input)) {
        goto failed;
    }
    if (pan && !pan->Close(pan_input)) {
        goto failed;
    }
    if (fade && !fade->Close(fade_input)) {
        goto failed;
    }
    converter_input = MIX_NO_INPUT;
    pan_input = MIX_NO_INPUT;
    fade_input = MIX_NO_INPUT;
    if (decoder) {
        decoder->Reset();
        decoder->resource = resource;
    }
    if (converter) {
        converter->Reset();
        converter->resource = resource;
    }
    if (pan) {
        pan->Reset();
        pan->resource = resource;
    }
    if (fade) {
        fade->Reset();
        fade->resource = resource;
    }
    if (decoder_type != type) {
        DestroyDecoder(&decoder);
    }
    if (input_format.channels != new_input->channels && converter) {
        DestroyRateConverter(&converter);
    }
    if (!SetOutputFormat(new_output)) {
        goto failed;
    }
    if (!SetInputFormat(new_input)) {
        goto failed;
    }
    return 1;

failed:
    FreeStages();
    return 0;
}

// CreateMixChain: makes a chain, or gives an old one new formats
int CreateMixChain(MixChain **chain, MixFormat *input, MixFormat *output, int type, tdstBlockResourceMem *resource)
{
    MixChain *new_chain = *chain;
    if (!new_chain) {
        new_chain = new MixChain;
    }
    if (new_chain) {
        if (new_chain->SetFormats(input, output, type, resource)) {
            *chain = new_chain;
            return 0;
        }
        delete new_chain;
    }
    return -1;
}
