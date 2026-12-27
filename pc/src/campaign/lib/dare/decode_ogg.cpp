// decode_ogg.cpp -- the decoder of samples in the Ogg Vorbis format

#include <stdio.h>
#include <string.h>

#include "decode_ogg.h"

extern "C" {
#include "sndreal.h"
int __stdcall SND_Is_SSE_Supported();
}

// DestroyOggDecoder
void DestroyOggDecoder(TDecoder **decoder)
{
    if (*decoder) {
        delete *decoder;
        *decoder = 0;
    }
}

// OggDecoder::OggDecoder
OggDecoder::OggDecoder()
{
    source = 0;
    is_open = 0;
    is_opening = 0;
    part_end = END_NONE;
    stream_end = END_NONE;
    read_size = 0;
    state = STATE_PLAYING;
    decoded_samples = 0;
    played_samples = 0;
    packet_result = 0;
    destroy = DestroyOggDecoder;
    memset(&sync, 0, sizeof(sync));
    memset(&stream, 0, sizeof(stream));
    memset(&page, 0, sizeof(page));
    memset(&packet, 0, sizeof(packet));
    memset(&info, 0, sizeof(info));
    memset(&comment, 0, sizeof(comment));
    memset(&dsp, 0, sizeof(dsp));
    memset(&decoder_block, 0, sizeof(decoder_block));
}

// OggDecoder::GetPosition: not known
long OggDecoder::GetPosition()
{
    return 0;
}

// OggDecoder::ReadHeaders: reads the three headers of the stream
int OggDecoder::ReadHeaders()
{
    char message[1024];
    unsigned long read = 0;
    decoded_samples = 0;
    played_samples = 0;
    packet_result = 0;
    if (!is_opening) {
        ogg_sync_init(&sync);
        block.data = ogg_sync_buffer(&sync, READ_SIZE);
    }
    is_opening = 1;
    block.samples = READ_SIZE;
    int result = source->ReadBytes(&block, &read, this);
    read_size += read;
    if (result == MIX_FINISHED) {
        return 1;
    }
    if (result == MIX_PART_END) {
        part_end = END_REACHED;
    } else if (result == MIX_PART_START) {
        if (part_end != END_REACHED && part_end != END_TOLD) {
            part_end = END_TOLD;
        }
        stream_end = END_REACHED;
    }
    is_open = 1;
    ogg_sync_wrote(&sync, read);
    if (ogg_sync_pageout(&sync, &page) != 1) {
        if (read >= READ_SIZE) {
            SND_fn_vDisplayError(E_uwSndErrorReadingFile, "Input does not appear to be an Ogg bitstream.");
        }
        return 0;
    }
    ogg_stream_init(&stream, ogg_page_serialno(&page));
    vorbis_info_init(&info);
    vorbis_comment_init(&comment);
    if (ogg_stream_pagein(&stream, &page) < 0) {
        SND_fn_vDisplayError(E_uwSndErrorReadingFile, "Error reading first page of Ogg bitstream data.");
        return 0;
    }
    if (ogg_stream_packetout(&stream, &packet) != 1) {
        SND_fn_vDisplayError(E_uwSndErrorReadingFile, "Error reading initial header packet.");
        return 0;
    }
    if (vorbis_synthesis_headerin(&info, &comment, &packet) < 0) {
        SND_fn_vDisplayError(E_uwSndErrorReadingFile, "This Ogg bitstream does not contain Vorbis audio data.");
        return 0;
    }
    int headers = 0;
    while (headers < 2) {
        while (headers < 2) {
            result = ogg_sync_pageout(&sync, &page);
            if (result == 0) {
                break;
            }
            if (result == 1) {
                ogg_stream_pagein(&stream, &page);
                while (headers < 2) {
                    result = ogg_stream_packetout(&stream, &packet);
                    if (result == 0) {
                        break;
                    }
                    if (result < 0) {
                        sprintf(message, "Corrupt secondary header in OggVorbis resource 0x%x.", resource->Id);
                        SND_fn_vDisplayError(E_uwSndErrorReadingFile, message);
                        return 0;
                    }
                    vorbis_synthesis_headerin(&info, &comment, &packet);
                    headers++;
                }
            }
        }
        block.data = ogg_sync_buffer(&sync, READ_SIZE);
        result = source->ReadBytes(&block, &read, this);
        read_size += read;
        if (result == MIX_FINISHED) {
            is_opening = 1;
            return 1;
        }
        if (result == MIX_PART_END) {
            part_end = END_REACHED;
        } else if (result == MIX_PART_START) {
            if (part_end != END_REACHED && part_end != END_TOLD) {
                part_end = END_TOLD;
            }
            stream_end = END_REACHED;
        }
        if (read == 0 && headers < 2) {
            SND_fn_vDisplayError(E_uwSndErrorReadingFile, "End of file before finding all Vorbis headers!");
            return 0;
        }
        ogg_sync_wrote(&sync, read);
    }
    vorbis_synthesis_init(&dsp, &info);
    vorbis_block_init(&dsp, &decoder_block);
    is_open = 1;
    state = STATE_PLAYING;
    is_opening = 0;
    return 1;
}

// OggDecoder::SetFormat
int OggDecoder::SetFormat(MixFormat *new_format)
{
    return TDecoder::SetFormat(new_format);
}

// OggDecoder::Open: takes a source of bytes
int OggDecoder::Open(MixSource *new_source)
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

// OggDecoder::Reopen: takes another source and keeps the old one when that fails
int OggDecoder::Reopen(MixSource *new_source, int input)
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

// OggDecoder::Close: lets go of the source
int OggDecoder::Close(int input)
{
    if (input_count && input == 0) {
        input_count--;
        source = 0;
        return 1;
    }
    return 0;
}

// OggDecoder::SupportsFormat: the source gives bytes
int OggDecoder::SupportsFormat(MixFormat *other)
{
    return other->type == MIX_FORMAT_BYTES;
}

// OggDecoder::FreeStream: frees the memory of the library
void OggDecoder::FreeStream()
{
    ogg_stream_clear(&stream);
    ogg_sync_clear(&sync);
    vorbis_block_clear(&decoder_block);
    vorbis_comment_clear(&comment);
    vorbis_dsp_clear(&dsp);
    vorbis_info_clear(&info);
}

// OggDecoder::SetTime: the decoder can only start again
void OggDecoder::SetTime(long time)
{
    source->SetPosByte(0);
}

// OggDecoder::GetTime: the time that has been read
long OggDecoder::GetTime()
{
    if (state == STATE_ENDED) {
        return -2 << 16;
    }
    return SND_fn_rDivRealRealSnd(played_samples, format.rate);
}

// OggDecoder::CheckProcessor: finds out which instructions the processor has
int OggDecoder::CheckProcessor()
{
    GHasSse = SND_Is_SSE_Supported();
    return 1;
}

// CreateOggDecoder: makes a decoder that gives samples in a format
int CreateOggDecoder(TDecoder **decoder, MixFormat *format, tdstBlockResourceMem *resource)
{
    OggDecoder *new_decoder = new OggDecoder;
    if (!new_decoder) {
        return -1;
    }
    new_decoder->resource = resource;
    if (!new_decoder->SetFormat(format)) {
        delete new_decoder;
        return -1;
    }
    *decoder = new_decoder;
    GHasSse = SND_Is_SSE_Supported();
    return 0;
}

// OggDecoder::~OggDecoder
OggDecoder::~OggDecoder()
{
    if (is_open) {
        FreeStream();
    }
}

// OggDecoder::Reset: gets ready for another source
void OggDecoder::Reset()
{
    source = 0;
    is_open = 0;
    is_opening = 0;
    part_end = END_NONE;
    stream_end = END_NONE;
    read_size = 0;
    played_samples = 0;
    state = STATE_PLAYING;
    ogg_stream_clear(&stream);
    ogg_sync_clear(&sync);
    vorbis_block_clear(&decoder_block);
    vorbis_comment_clear(&comment);
    vorbis_dsp_clear(&dsp);
    vorbis_info_clear(&info);
}
