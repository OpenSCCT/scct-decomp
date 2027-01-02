// decode_ubi_adpcm.cpp -- the decoder of samples in the publisher's own ADPCM format

#include "decode_ubi_adpcm.h"
#include "rdsound3d.h"
#include <stdio.h>
#include <string.h>

extern "C" {
#include "sndreal.h"
}

void DestroyUbiAdpcmDecoder(TDecoder **decoder);

// UbiAdpcmDecoder::UbiAdpcmDecoder
UbiAdpcmDecoder::UbiAdpcmDecoder()
{
    state = STATE_PLAYING;
    source = 0;
    unk_60 = 0;
    sample_size = 0;
    is_started = 0;
    has_state = 0;
    unk_74 = 0;
    unk_7c = 0;
    kept = 0;
    input.data = 0;
    decoded = 0;
    block_index = 0;
    unk_80 = 0;
    unk_78 = 0;
    input.samples = 0;
    kept_size = 0;
    played_samples = 0;
    is_seeking = 0;
    skipped_samples = 0;
    block_in_state = 0;
    last_result = 0;
    code = (CodeInfo *)SND_fn_pvMallocSnd(sizeof(CodeInfo));
    channels = 0;
    destroy = DestroyUbiAdpcmDecoder;
}

// UbiAdpcmDecoder::GetPosition: not known
long UbiAdpcmDecoder::GetPosition()
{
    return 0;
}

// UbiAdpcmDecoder::AllocateKept: makes room for the part of a state that has been read
int UbiAdpcmDecoder::AllocateKept()
{
    kept = (char *)SND_fn_pvMallocSnd(KEPT_SIZE);
    return kept != 0;
}

// UbiAdpcmDecoder::SetFormat: gives samples of 16 bits
int UbiAdpcmDecoder::SetFormat(MixFormat *new_format)
{
    int result = TDecoder::SetFormat(new_format);
    if (result) {
        if (new_format->bits == 16) {
            sample_size = new_format->channels * sizeof(short);
        } else {
            result = 0;
        }
        channels = (AdpcmState *)SND_fn_pvMallocSnd(new_format->channels * sizeof(AdpcmState));
    }
    return result;
}

// UbiAdpcmDecoder::Open: takes a source of bytes
int UbiAdpcmDecoder::Open(MixSource *new_source)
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

// UbiAdpcmDecoder::Reopen: takes another source and keeps the old one when that fails
int UbiAdpcmDecoder::Reopen(MixSource *new_source, int input)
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

// UbiAdpcmDecoder::Close: lets go of the source
int UbiAdpcmDecoder::Close(int input)
{
    if (input_count && input == 0) {
        input_count--;
        source = 0;
        return 1;
    }
    return 0;
}

// UbiAdpcmDecoder::SupportsFormat: the source gives bytes
int UbiAdpcmDecoder::SupportsFormat(MixFormat *other)
{
    return other->type == MIX_FORMAT_BYTES;
}

// UbiAdpcmDecoder::Reset: gets ready for another source
void UbiAdpcmDecoder::Reset()
{
    state = STATE_PLAYING;
    source = 0;
    unk_60 = 0;
    sample_size = 0;
    is_started = 0;
    has_state = 0;
    block_index = 0;
    kept_size = 0;
    played_samples = 0;
    is_seeking = 0;
    skipped_samples = 0;
    block_in_state = 0;
    last_result = 0;
}

// UbiAdpcmDecoder::StartBlocks: makes room for a block and clears what is remembered of the channels
int UbiAdpcmDecoder::StartBlocks()
{
    code->bits = CODED_BITS;
    code->channels = 1;
    code->version = 1;
    is_started = 1;
    unsigned long count = code->block_samples * 8 / code->bits;
    if (input.samples != count) {
        input.samples = count;
        if (!input.data) {
            input.data = (char *)SND_fn_pvMallocSnd(input.samples);
        } else {
            input.data = (char *)SND_fn_pvReAllocSnd(input.data, input.samples);
        }
        if (!input.data) {
            SND_fn_vDisplayError(E_uwSndMemoryAllocError, "Memory Full");
            return 0;
        }
        decoded_samples = 0;
        if (!decoded) {
            decoded = (char *)SND_fn_pvMallocSnd(input.samples * 8 / code->bits * sample_size + 8);
        } else {
            decoded = (char *)SND_fn_pvReAllocSnd(decoded, input.samples * 8 / code->bits * sample_size + 8);
        }
        if (!decoded) {
            SND_fn_vDisplayError(E_uwSndMemoryAllocError, "Memory Full");
            return 0;
        }
    }
    for (unsigned long i = 0; i < format.channels; i++) {
        for (int k = 0; k < 5; k++) {
            channels[i].samples[k] = 0;
            channels[i].differences[k] = 0;
            channels[i].zeros[k] = 0;
        }
        channels[i].step = 5;
        channels[i].poles[0] = 0;
        channels[i].poles[1] = 0;
        channels[i].sums[0] = 0;
        channels[i].sums[1] = 0;
    }
    return 1;
}

// UbiAdpcmDecoder::GetTime: the time that has been read
long UbiAdpcmDecoder::GetTime()
{
    if (state != STATE_ENDED && played_samples <= sample_size * header.total_samples) {
        return SND_fn_rDivRealRealSnd(played_samples, format.rate);
    }
    return -2 << 16;
}

// UbiAdpcmDecoder::Read: decodes blocks until there are enough samples
int UbiAdpcmDecoder::Read(MixBlock *target, unsigned long *written, void *owner)
{
    unsigned long left = target->samples;
    unsigned long read = 0;
    int source_result = MIX_ERROR;
    long first_samples[MAX_CHANNELS] = { NO_SAMPLE, NO_SAMPLE, NO_SAMPLE, NO_SAMPLE, NO_SAMPLE, NO_SAMPLE };
    int result = MIX_ERROR;

    if (state == STATE_ENDED) {
        *written = 0;
        return MIX_ENDED;
    }
    if (state == STATE_PAUSED) {
        *written = 0;
        return MIX_PAUSED;
    }
    if (!is_started) {
        Chunk chunk;
        MixBlock block;

        block.data = &chunk;
        block.samples = sizeof(Chunk);
        result = source->ReadBytes(&block, &read, this);
        if (result != MIX_DATA && result != MIX_PART_END) {
            *written = 0;
            return result;
        }
        block.data = &header;
        block.samples = sizeof(FileHeader);
        source_result = source->ReadBytes(&block, &read, this);
        if (result == MIX_PART_END) {
            if (source_result != MIX_PART_START) {
                source_result = MIX_PART_END;
            }
        } else {
            result = source_result;
        }
        if (source_result == MIX_DATA || source_result == MIX_PART_END) {
            if (header.version != HEADER_VERSION) {
                char name[256] = "unknown";
                char message[1024];

                if (resource->eType == TYPE_SAMPLE && ((Sample *)resource)->streamed) {
                    strcpy(name, (char *)((Sample *)resource)->stream_data);
                }
                if (resource->eType == TYPE_MULTITRACK && resource->uRes.stMultiTrack.use_external) {
                    strcpy(name, (char *)resource->uRes.stMultiTrack.data);
                }
                sprintf(message,
                        "ADPCM file used by ResId %x (file=%s) is too old.\n\n"
                        " Please recompress the original wave file with SoundEditor",
                        resource->Id, name);
                SND_fn_vDisplayError(E_uwSndErrorReadingFile, message);
                state = STATE_ENDED;
                *written = 0;
                return MIX_ENDED;
            }
        } else {
            *written = 0;
            return source_result;
        }
        code->block_samples = header.block_samples;
        if (!StartBlocks()) {
            state = STATE_ENDED;
            *written = 0;
            return MIX_ENDED;
        }
        code->channels = header.channels;
        code->bits = header.bits;
        code->kind = header.kind;
        code->version = header.version;
        code->unk_10 = header.unk_1c;
        code->blocks_per_state = header.blocks_per_state;
        block_in_state = code->blocks_per_state;
        if (code->channels != 1 && code->channels != 2 && code->channels != 4 && code->channels != 6) {
            SND_fn_vDisplayError(E_uwSndFatalErr, "Adpcm allows only sound files with 1, 2, 4 and 6 channels");
            *written = 0;
            return MIX_ERROR;
        }
        if (code->channels > 2 && (code->kind != 1 || code->unk_10 != 0)) {
            SND_fn_vDisplayError(E_uwSndFatalErr,
                                 "Only adpcm 4 Bits Separate work with sounds having more than 2 channels");
            *written = 0;
            return MIX_ERROR;
        }
        has_state = 0;
    }
    if (is_seeking) {
        unsigned long position = skipped_samples;
        long block = position * code->channels / code->block_samples;
        if (block % 2) {
            block--;
        }
        long offset = ((code->bits * code->block_samples >> 3) + 1) * block
                      + block / code->blocks_per_state * code->channels * sizeof(AdpcmState) + sizeof(FileHeader);
        block_index = block;
        if (block >= header.block_count) {
            block_index = header.block_count - 2;
        }
        if (block - block / code->blocks_per_state * code->blocks_per_state) {
            offset -= (code->block_samples * code->bits >> 3) + 1;
        }
        skipped_samples = position - code->block_samples * block / code->channels;
        source->SetPosByte(offset);
        decoded_samples = 0;
        is_seeking = 0;
    }
    if (left > decoded_samples) {
        if (decoded_samples) {
            SND_fn_vMemCopySnd(target->data, decoded, decoded_samples * sample_size);
            if (last_result == MIX_PART_START) {
                *written = decoded_samples;
                state = STATE_ENDED;
            }
            played_samples += decoded_samples;
            left -= decoded_samples;
            decoded_samples = 0;
        }
        while (left) {
            if (state == STATE_ENDED) {
                break;
            }
            if (block_in_state == code->blocks_per_state) {
                input.samples = code->channels * sizeof(AdpcmState);
                int state_result = source->ReadBytes(&input, &read, this);
                if (result == MIX_PART_END) {
                    if (state_result != MIX_PART_START) {
                        state_result = MIX_PART_END;
                    }
                }
                result = state_result;
                if (state_result != MIX_DATA && state_result != MIX_PART_END) {
                    SND_fn_vMemCopySnd(kept + kept_size, input.data, read);
                    kept_size += read;
                    *written = 0;
                    return state_result;
                }
                if (kept_size) {
                    SND_fn_vMemCopySnd(kept + kept_size, input.data, input.samples);
                    kept_size += input.samples;
                    SND_fn_vMemCopySnd(input.data, kept, kept_size);
                    input.samples = kept_size;
                    kept_size = 0;
                }
                if (!has_state) {
                    switch (code->kind) {
                    case 1:
                    case 3:
                        SND_fn_vMemCopySnd(channels, input.data, code->channels * sizeof(AdpcmState));
                        break;
                    }
                    for (int i = 0; i < (int)code->channels; i++) {
                        first_samples[i] = channels[i].sums[0];
                    }
                }
                has_state = 1;
                block_in_state = 0;
            }
            block_in_state++;
            block_index++;
            if (block_index < header.block_count) {
                input.samples = (code->block_samples * code->bits >> 3) + 1;
                source_result = source->ReadBytes(&input, &read, this);
                if (result == MIX_PART_END) {
                    if (source_result != MIX_PART_START) {
                        source_result = MIX_PART_END;
                    }
                }
                result = source_result;
                if (source_result != MIX_DATA && source_result != MIX_PART_END) {
                    block_index--;
                    block_in_state--;
                    *written = 0;
                    return source_result;
                }
                decoded_samples = code->block_samples / code->channels;
                code->sample_count = code->block_samples;
            } else if (block_index == header.block_count) {
                input.samples = (code->bits * header.last_block_samples >> 3) + 1;
                source_result = source->ReadBytes(&input, &read, this);
                if (result == MIX_PART_END) {
                    if (source_result != MIX_PART_START) {
                        source_result = MIX_PART_END;
                    }
                }
                result = source_result;
                if (source_result == MIX_FINISHED) {
                    block_index--;
                    block_in_state--;
                    *written = 0;
                    return MIX_FINISHED;
                }
                if (source_result == MIX_ENDED) {
                    *written = target->samples - left;
                    state = STATE_ENDED;
                    return MIX_ENDED;
                }
                decoded_samples = header.last_block_samples / code->channels;
                code->sample_count = header.last_block_samples;
            } else {
                state = STATE_ENDED;
                *written = 0;
                return MIX_ERROR;
            }
            if (!DecodeBlock(read)) {
                state = STATE_ENDED;
                *written = 0;
                return MIX_ERROR;
            }
            if (first_samples[0] != NO_SAMPLE) {
                for (int i = 0; i < (int)code->channels; i++) {
                    ((short *)decoded)[i] = (short)first_samples[i];
                }
            }
            if ((long)(decoded_samples - skipped_samples) < 0) {
                skipped_samples -= decoded_samples;
                decoded_samples = 0;
            } else {
                if (decoded_samples - skipped_samples <= left) {
                    SND_fn_vMemCopySnd((char *)target->data + (target->samples - left) * sample_size,
                                       (short *)decoded + skipped_samples, (decoded_samples - skipped_samples) * sample_size);
                    played_samples += decoded_samples - skipped_samples;
                    left += skipped_samples - decoded_samples;
                    skipped_samples = 0;
                    decoded_samples = 0;
                } else {
                    SND_fn_vMemCopySnd((char *)target->data + (target->samples - left) * sample_size,
                                       (short *)decoded + skipped_samples, left * sample_size);
                    played_samples += skipped_samples + left;
                    SND_fn_vMemMoveSnd(decoded, decoded + (skipped_samples + left) * sample_size,
                                       (decoded_samples - skipped_samples - left) * sample_size);
                    decoded_samples -= skipped_samples + left;
                    left = 0;
                    skipped_samples = 0;
                }
                if (source_result == MIX_PART_START) {
                    if (decoded_samples > 0) {
                        block_index--;
                        source_result = MIX_DATA;
                        block_in_state = 0;
                        last_result = MIX_PART_START;
                    } else {
                        state = STATE_ENDED;
                    }
                }
            }
        }
    } else {
        SND_fn_vMemCopySnd((char *)target->data + (target->samples - left) * sample_size, decoded,
                           left * sample_size);
        played_samples += left;
        *written = target->samples;
        SND_fn_vMemCopySnd(decoded, decoded + left * sample_size, (decoded_samples - left) * sample_size);
        decoded_samples -= left;
        left = 0;
        if (decoded_samples == 0 && last_result == MIX_PART_START) {
            source_result = MIX_PART_START;
        } else {
            source_result = MIX_DATA;
        }
    }
    *written = target->samples - left;
    if (state != STATE_ENDED && *written != 0) {
        if (source_result == MIX_PART_START) {
            state = STATE_ENDED;
        }
        return source_result;
    }
    state = STATE_ENDED;
    return MIX_PART_START;
}
