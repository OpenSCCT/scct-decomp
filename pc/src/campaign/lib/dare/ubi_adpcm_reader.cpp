// ubi_adpcm_reader.cpp -- the function of UbiAdpcmDecoder that decodes the blocks of a sound
#include "decode_ubi_adpcm.h"
#include "rdsound3d.h"
#include <stdio.h>
#include <string.h>

extern "C" {
#include "sndreal.h"
}

void DestroyUbiAdpcmDecoder(TDecoder **decoder);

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
        switch (source_result) {
        case MIX_DATA:
        case MIX_PART_END:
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
            break;
        default:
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
        long block = skipped_samples * code->channels / code->block_samples;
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
        skipped_samples = skipped_samples - code->block_samples * block / code->channels;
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
