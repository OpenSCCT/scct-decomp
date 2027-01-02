// decode_ima_adpcm.cpp -- the decoder of samples in the IMA-ADPCM format

#include <stdio.h>

#include "decode_ima_adpcm.h"

extern "C" {
#include "sndreal.h"
}

// DestroyImaAdpcmDecoder
void DestroyImaAdpcmDecoder(TDecoder **decoder)
{
    if (*decoder) {
        delete *decoder;
        *decoder = 0;
    }
}

// TImaAdpcm::TImaAdpcm
TImaAdpcm::TImaAdpcm()
{
    source = 0;
    shift = 0;
    played_samples = 0;
    input_size = 0;
    input = 0;
    destroy = DestroyImaAdpcmDecoder;
    SND_fn_vMemsetSnd(states, 0, sizeof(states));
    is_finishing = 0;
    has_pending_sample = 0;
    is_header_read = 0;
    lead_samples = LEAD_SAMPLES;
}

// TImaAdpcm::GetPosition: not known
long TImaAdpcm::GetPosition()
{
    return 0;
}

// TImaAdpcm::AllocateInput: makes room for the bytes of 1024 samples
int TImaAdpcm::AllocateInput()
{
    input = (char *)SND_fn_pvMallocSnd((1024 << shift) / 4);
    input_size = (1024 << shift) / 4;
    return input != 0;
}

// TImaAdpcm::~TImaAdpcm
TImaAdpcm::~TImaAdpcm()
{
    if (input) {
        SND_fn_vFreeSnd(input);
    }
    input = 0;
}

// TImaAdpcm::SetFormat: gives samples of 16 bits
int TImaAdpcm::SetFormat(MixFormat *new_format)
{
    int result = TDecoder::SetFormat(new_format);
    if (result) {
        if (new_format->bits != 16) {
            return 0;
        }
        shift = new_format->channels;
        is_stereo = new_format->channels != 1;
    }
    return result;
}

// TImaAdpcm::Open: takes a source of bytes
int TImaAdpcm::Open(MixSource *new_source)
{
    MixFormat source_format;
    if (input_count) {
        return MIX_NO_INPUT;
    }
    new_source->GetFormat(&source_format);
    if (!SupportsFormat(&source_format)) {
        return MIX_NO_INPUT;
    }
    source = new_source;
    input_count++;
    return 0;
}

// TImaAdpcm::Reopen: takes another source and keeps the old one when that fails
int TImaAdpcm::Reopen(MixSource *new_source, int input)
{
    MixSource *old_source = source;
    if (!Close(input)) {
        return 0;
    }
    if (Open(new_source) == MIX_NO_INPUT) {
        Open(old_source);
        return 0;
    }
    return 1;
}

// TImaAdpcm::Close: lets go of the source
int TImaAdpcm::Close(int input)
{
    if (input_count && input == 0) {
        input_count--;
        source = 0;
        return 1;
    }
    return 0;
}

// TImaAdpcm::SupportsFormat: the source gives bytes
int TImaAdpcm::SupportsFormat(MixFormat *other)
{
    return other->type == MIX_FORMAT_BYTES;
}

// TImaAdpcm::Reset: gets ready for another source
void TImaAdpcm::Reset()
{
    state = STATE_PLAYING;
    source = 0;
    input_count = 0;
    shift = 0;
    played_samples = 0;
    is_finishing = 0;
    has_pending_sample = 0;
    is_header_read = 0;
    lead_samples = LEAD_SAMPLES;
}

// TImaAdpcm::SetTime: the decoder can only go on
void TImaAdpcm::SetTime(long time)
{
}

// TImaAdpcm::GetTime: the time that has been read
long TImaAdpcm::GetTime()
{
    if (state == STATE_ENDED) {
        return -2 << 16;
    }
    return SND_fn_rDivRealRealSnd(played_samples, format.rate);
}

// TImaAdpcm::Read: decodes the bytes of the source
int TImaAdpcm::Read(MixBlock *target, unsigned long *written, void *owner)
{
    *written = 0;
    if (state == STATE_ENDED) {
        return state;
    }
    if (state == STATE_PAUSED) {
        return state;
    }
    if (target->samples == 0) {
        return MIX_DATA;
    }
    if (is_finishing) {
        short *out = (short *)target->data;
        if (has_pending_sample) {
            has_pending_sample = 0;
            *out++ = pending_sample;
            (*written)++;
        }
        if (header.has_last_sample == 1) {
            if (*written + 1 > target->samples) {
                return MIX_DATA;
            }
            *out = header.last_sample;
            (*written)++;
        }
        state = STATE_ENDED;
        is_finishing = 0;
        return MIX_PART_START;
    }
    int has_odd_sample = 0;
    long coded_samples = target->samples - (has_pending_sample != 0) - lead_samples;
    coded_samples = coded_samples > 0 ? coded_samples : 0;
    if (!is_stereo && (coded_samples & 1)) {
        coded_samples++;
        has_odd_sample = 1;
    }
    unsigned long coded_size = (unsigned long)(coded_samples << shift) >> 2;
    unsigned long lead = target->samples > lead_samples ? lead_samples : target->samples;
    unsigned long lead_size = lead << shift;
    unsigned long header_size = is_header_read ? 0 : sizeof(FileHeader);
    unsigned long total_size = header_size + lead_size + coded_size;
    if (total_size > input_size) {
        input = (char *)SND_fn_pvReAllocSnd(input, total_size);
        input_size = total_size;
    }
    if (!input) {
        SND_fn_vDisplayError(E_uwSndMemoryAllocError, "IMA input buffer is not valid.");
        state = STATE_ENDED;
        return MIX_ERROR;
    }
    char *out = (char *)target->data;
    MixBlock block;
    block.data = input;
    char *in = input;
    block.samples = total_size;
    unsigned long read = 0;
    int result = MIX_DATA;
    if (total_size) {
        result = source->ReadBytes(&block, &read, this);
        switch (result) {
        case MIX_DATA:
        case MIX_PART_END:
            if (!is_header_read) {
                SND_fn_vMemCopySnd(&header, in, header_size);
                if (header.version != IMA_ADPCM_VERSION) {
                    char message[1024];
                    sprintf(message, "TImaAdpcm: IMA-ADPCM version seems to be too old (res id 0x%x).", resource->Id);
                    SND_fn_vDisplayError(E_uwSndGenericWarning, message);
                    state = STATE_ENDED;
                    return MIX_ERROR;
                }
                if (header.is_stereo != (is_stereo == 1)) {
                    char message[1024];
                    sprintf(message, "TImaAdpcm: Incoherency in IMA-ADPCM resource header (res id 0x%x).",
                            resource->Id);
                    SND_fn_vDisplayError(E_uwSndGenericWarning, message);
                    state = STATE_ENDED;
                    return MIX_ERROR;
                }
                states[0].step_index = header.states[0].step_index;
                states[0].previous_value = header.states[0].previous_value;
                states[1].step_index = header.states[1].step_index;
                states[1].previous_value = header.states[1].previous_value;
                is_header_read = 1;
                in += header_size;
            }
            if (lead) {
                SND_fn_vMemCopySnd(out, in, lead_size);
                *written += lead;
                lead_samples -= lead;
                in += lead_size;
                out += lead_size;
            }
            break;
        case MIX_ERROR:
        case MIX_PAUSED:
        case MIX_ENDED:
        case MIX_SILENCE:
        case MIX_PART_START:
        case MIX_SILENT_PART_START:
        case MIX_SILENT_PART_END:
            state = STATE_ENDED;
            break;
        case MIX_FINISHED:
            break;
        }
    }
    if (result == MIX_DATA || result == MIX_PART_END || result == MIX_PART_START) {
        if (has_pending_sample) {
            *(short *)out = pending_sample;
            out += sizeof(short);
            (*written)++;
        }
        if (read > header_size + lead_size) {
            unsigned long size = read - header_size - lead_size;
            if (size) {
                if (has_odd_sample) {
                    size--;
                }
                unsigned long count = size * 4 >> shift;
                if (count) {
                    ima_adpcm_decode((signed char *)in, (short *)out, count, is_stereo, states);
                    in += size;
                    out += count << shift;
                    *written += count;
                }
                has_pending_sample = has_odd_sample;
                if (has_odd_sample) {
                    short pair[2];
                    ima_adpcm_decode((signed char *)in, pair, 2, is_stereo, states);
                    *(short *)out = pair[0];
                    out += sizeof(short);
                    (*written)++;
                    pending_sample = pair[1];
                }
            }
        }
        if (result == MIX_PART_START) {
            if (has_pending_sample) {
                if (*written + 1 <= target->samples) {
                    *(short *)out = pending_sample;
                    out += sizeof(short);
                    (*written)++;
                    has_pending_sample = 0;
                } else {
                    result = MIX_DATA;
                    state = STATE_PLAYING;
                    is_finishing = 1;
                }
            }
            if (header.has_last_sample == 1) {
                if (*written + 1 <= target->samples) {
                    *(short *)out = header.last_sample;
                    (*written)++;
                } else {
                    result = MIX_DATA;
                    state = STATE_PLAYING;
                    is_finishing = 1;
                }
            }
        }
    }
    played_samples += *written;
    return result;
}

// CreateImaAdpcmDecoder: makes a decoder that gives samples in a format
int CreateImaAdpcmDecoder(TDecoder **decoder, MixFormat *format, tdstBlockResourceMem *resource)
{
    TImaAdpcm *new_decoder = new TImaAdpcm;
    if (!new_decoder) {
        return -1;
    }
    new_decoder->resource = resource;
    if (!new_decoder->SetFormat(format)) {
        delete new_decoder;
        return -1;
    }
    if (!new_decoder->AllocateInput()) {
        delete new_decoder;
        return -1;
    }
    *decoder = new_decoder;
    return 0;
}
