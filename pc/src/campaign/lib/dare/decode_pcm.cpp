// decode_pcm.cpp -- the decoder of samples that are not compressed

#include "decode_pcm.h"

extern "C" {
#include "sndreal.h"
}

// DestroyPcmDecoder
void DestroyPcmDecoder(TDecoder **decoder)
{
    if (*decoder) {
        delete *decoder;
        *decoder = 0;
    }
}

// PcmDecoder::PcmDecoder
PcmDecoder::PcmDecoder()
{
    destroy = DestroyPcmDecoder;
    source = 0;
    shift = 0;
    block.samples = 0;
    block.data = 0;
}

// PcmDecoder::~PcmDecoder
PcmDecoder::~PcmDecoder()
{
}

// PcmDecoder::SetFormat: takes samples of 16 bits
int PcmDecoder::SetFormat(MixFormat *new_format)
{
    int result = TDecoder::SetFormat(new_format);
    if (result) {
        if (new_format->bits == 16) {
            shift = new_format->channels;
            return result;
        }
        result = 0;
    }
    return result;
}

// PcmDecoder::Open: takes a source of bytes
int PcmDecoder::Open(MixSource *new_source)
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

// PcmDecoder::Reopen: takes another source and keeps the old one when that fails
int PcmDecoder::Reopen(MixSource *new_source, int input)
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

// PcmDecoder::Close: lets go of the source
int PcmDecoder::Close(int input)
{
    if (input_count && input == 0) {
        input_count--;
        source = 0;
        return 1;
    }
    return 0;
}

// PcmDecoder::SupportsFormat: the source gives bytes
int PcmDecoder::SupportsFormat(MixFormat *other)
{
    return other->type == MIX_FORMAT_BYTES;
}

// PcmDecoder::SetTime: moves the source
void PcmDecoder::SetTime(long time)
{
    unsigned long position = SND_fn_rMulRealRealSnd(time, format.rate);
    source->SetPosByte(position << shift);
}

// PcmDecoder::GetTime: the time that has been read
long PcmDecoder::GetTime()
{
    if (state == STATE_ENDED) {
        return -2 << 16;
    }
    long position = source->GetPosByte();
    if (position < 0) {
        return position;
    }
    return SND_fn_rDivRealRealSnd(position >> shift, format.rate);
}

// PcmDecoder::Read: reads the samples of the source
int PcmDecoder::Read(MixBlock *target, unsigned long *written, void *owner)
{
    unsigned long count = 0;
    if (state == STATE_ENDED) {
        *written = 0;
        return MIX_ENDED;
    }
    if (state == STATE_PAUSED) {
        *written = 0;
        return MIX_PAUSED;
    }
    block.samples = target->samples << shift;
    block.data = target->data;
    int result = source->ReadBytes(&block, &count, this);
    *written = count >> shift;
    return result;
}

// CreatePcmDecoder: makes a decoder that gives samples in a format
int CreatePcmDecoder(TDecoder **decoder, MixFormat *format, tdstBlockResourceMem *resource)
{
    PcmDecoder *new_decoder = new PcmDecoder;
    if (!new_decoder) {
        return -1;
    }
    new_decoder->resource = resource;
    if (!new_decoder->SetFormat(format)) {
        delete new_decoder;
        return -1;
    }
    *decoder = new_decoder;
    return 0;
}
