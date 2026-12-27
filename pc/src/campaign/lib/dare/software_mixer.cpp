// software_mixer.cpp -- adds up what several stages give

#include "software_mixer.h"

extern "C" {
void *__stdcall SND_fn_pvMallocSndAligned(unsigned long size, unsigned long alignment);
void *__stdcall SND_fn_pvReAllocSndAligned(void *memory, unsigned long size, unsigned long alignment);
void __stdcall SND_fn_vFreeSndAligned(void *memory, unsigned long alignment);
}

#define SUM_ALIGNMENT 8

// Goes through the inputs. The loop may free the input it is at.
#define FOR_EACH_INPUT(input, next)                                                                \
    for (Input *input = inputs.first, *next = input ? input->next : 0; input;                      \
         input = next, next = input ? input->next : 0)

// SoftwareMixer::ClearBuffers: starts without memory for the samples
void SoftwareMixer::ClearBuffers()
{
    input_block.samples = 0;
    input_block.data = 0;
    sum_block.samples = 0;
    sum_block.data = 0;
    input_block_size = 0;
    sum_block_size = 0;
}

// SoftwareMixer::SupportsFormat: whether a format is the one of the mixer
int SoftwareMixer::SupportsFormat(MixFormat *other)
{
    if (other->type != format.type) {
        return 0;
    }
    if (other->bits != format.bits) {
        return 0;
    }
    if (other->rate != format.rate) {
        return 0;
    }
    return 1;
}

// SoftwareMixer::SetFormat: takes a format and works out the size of a sample
int SoftwareMixer::SetFormat(MixFormat *new_format)
{
    int is_valid = MixSource::SetFormat(new_format);
    if (is_valid) {
        if (new_format->bits == 16) {
            channels = new_format->channels;
        } else {
            is_valid = 0;
        }
        block_size = new_format->channels * 2;
    }
    return is_valid;
}

// SoftwareMixer::ReadInput: reads from one input and joins its result with those of the inputs before it. Returns
// whether the input gave nothing to hear.
int SoftwareMixer::ReadInput(Input *input, MixBlock *block, unsigned long *written, int *result)
{
    switch (input->source->Read(block, written, this)) {
    case MIX_PART_END:
        *result = MIX_PART_END;
        return 0;
    case MIX_ERROR:
        *result = MIX_ERROR;
        return 0;
    case MIX_FINISHED:
        if (*result == MIX_PAUSED) {
            *result = MIX_FINISHED;
            return 0;
        }
        break;
    case MIX_PART_START:
        if (*result == MIX_PAUSED || *result == MIX_ENDED) {
            *result = MIX_PART_START;
            return 0;
        }
        break;
    case MIX_ENDED:
        if (*result == MIX_PAUSED) {
            *result = MIX_ENDED;
            return 0;
        }
        break;
    case MIX_SILENT_PART_END:
        *result = MIX_PART_END;
        return 1;
    case MIX_SILENT_PART_START:
        if (*result == MIX_PAUSED || *result == MIX_ENDED) {
            *result = MIX_PART_START;
        }
        return 1;
    case MIX_SILENCE:
        *result = MIX_DATA;
        return 1;
    case MIX_DATA:
    case MIX_PAUSED:
        if (*result != MIX_PART_END && *result != MIX_ERROR) {
            *result = MIX_DATA;
        }
        break;
    }
    return 0;
}

// SoftwareMixer::ReadOne: reads while there is at most one input
int SoftwareMixer::ReadOne(MixBlock *block, unsigned long *written, void *owner)
{
    int result = MIX_PAUSED;
    Input *input = inputs.first;
    if (!input) {
        *written = block->samples;
        return MIX_SILENCE;
    }
    if (input->format.channels != format.channels) {
        return MIX_ERROR;
    }
    if (ReadInput(input, block, written, &result)) {
        *written = block->samples;
        return MIX_SILENCE;
    }
    if (*written < block->samples) {
        SND_fn_vMemsetSnd((char *)block->data + *written * block_size, 0, (block->samples - *written) * block_size);
    }
    return result;
}

// SoftwareMixer::ReadTwo: reads the first input into the block and adds the others to it
int SoftwareMixer::ReadTwo(MixBlock *block, unsigned long *written, void *owner)
{
    int result = MIX_PAUSED;
    int is_first = 1;
    unsigned long read = 0;
    *written = 0;
    if (input_block_size < block->samples * block_size) {
        input_block_size = block->samples * block_size;
        if (input_block.data) {
            input_block.data = SND_fn_pvReAllocSndAligned(input_block.data, input_block_size, SUM_ALIGNMENT);
            if (!input_block.data) {
                return MIX_ERROR;
            }
        } else {
            input_block.data = SND_fn_pvMallocSndAligned(input_block_size, SUM_ALIGNMENT);
            if (!input_block.data) {
                return MIX_ERROR;
            }
        }
    }
    input_block.samples = block->samples;
    MixBlock *target = block;
    for (Input *input = inputs.first; input; input = input->next) {
        if (input->source) {
            if (input->format.channels != format.channels) {
                return MIX_ERROR;
            }
            int is_silent = ReadInput(input, target, &read, &result);
            if (read && !is_silent) {
                if (is_first) {
                    if (read < block->samples) {
                        SND_fn_vMemsetSnd((char *)block->data + read * block_size, 0,
                                          (block->samples - read) * block_size);
                    }
                    target = &input_block;
                    *written = read;
                    is_first = 0;
                } else {
                    AddSamples(block->data, input_block.data, read * block_size);
                    if (read > *written) {
                        *written = read;
                    }
                }
            }
        }
    }
    if (is_first) {
        *written = block->samples;
        result = MIX_SILENCE;
    }
    return result;
}

// SoftwareMixer::ReadMany: adds all inputs in 32 bits and cuts the sum down at the end
int SoftwareMixer::ReadMany(MixBlock *block, unsigned long *written, void *owner)
{
    int is_first = 1;
    int result = MIX_PAUSED;
    unsigned long read = 0;
    *written = 0;
    if (input_block_size < block->samples * block_size) {
        input_block_size = block->samples * block_size;
        if (input_block.data) {
            input_block.data = SND_fn_pvReAllocSndAligned(input_block.data, input_block_size, SUM_ALIGNMENT);
            if (!input_block.data) {
                return MIX_ERROR;
            }
        } else {
            input_block.data = SND_fn_pvMallocSndAligned(input_block_size, SUM_ALIGNMENT);
            if (!input_block.data) {
                return MIX_ERROR;
            }
        }
    }
    input_block.samples = block->samples;
    if (sum_block_size < input_block_size * 2) {
        sum_block_size = input_block_size * 2;
        if (sum_block.data) {
            sum_block.data = SND_fn_pvReAllocSndAligned(sum_block.data, sum_block_size, SUM_ALIGNMENT);
            if (!sum_block.data) {
                return MIX_ERROR;
            }
        } else {
            sum_block.data = SND_fn_pvMallocSndAligned(sum_block_size, SUM_ALIGNMENT);
            if (!sum_block.data) {
                return MIX_ERROR;
            }
        }
    }
    sum_block.samples = block->samples;
    for (Input *input = inputs.first; input; input = input->next) {
        if (input->source) {
            if (input->format.channels != format.channels) {
                return MIX_ERROR;
            }
            int is_silent = ReadInput(input, &input_block, &read, &result);
            if (read && !is_silent) {
                if (is_first) {
                    CopyToSum(sum_block.data, input_block.data, read * block_size);
                    if (read < sum_block.samples) {
                        SND_fn_vMemsetSnd((char *)sum_block.data + read * block_size * 2, 0,
                                          (sum_block.samples - read) * block_size * 2);
                    }
                    *written = read;
                    is_first = 0;
                } else {
                    AddToSum(sum_block.data, input_block.data, read * block_size);
                    if (read > *written) {
                        *written = read;
                    }
                }
            }
        }
    }
    if (is_first) {
        *written = block->samples;
        result = MIX_SILENCE;
    } else {
        PackSum(block->data, sum_block.data, *written * block_size);
        if (*written < block->samples) {
            SND_fn_vMemsetSnd((char *)block->data + *written * block_size, 0, (block->samples - *written) * block_size);
        }
    }
    return result;
}

// SoftwareMixer::Read: reads in the way that suits the number of inputs
int SoftwareMixer::Read(MixBlock *block, unsigned long *written, void *owner)
{
    if (input_count == 0) {
        *written = block->samples;
        return MIX_SILENCE;
    }
    if (state == STATE_ENDED) {
        return MIX_ENDED;
    }
    if (state == STATE_PAUSED) {
        return MIX_PAUSED;
    }
    return (this->*read)(block, written, owner);
}

// SoftwareMixer::SoftwareMixer
SoftwareMixer::SoftwareMixer()
{
    next_index = 1;
    channels = 0;
    block_size = 0;
    read = &SoftwareMixer::ReadOne;
    inputs.first = 0;
    inputs.last = 0;
    inputs.count = 0;
    ClearBuffers();
}

// SoftwareMixer::~SoftwareMixer
SoftwareMixer::~SoftwareMixer()
{
    FOR_EACH_INPUT(input, next) {
        inputs.Unlink(input);
        SND_fn_vFreeSnd(input);
        input_count--;
    }
    if (input_block.data) {
        SND_fn_vFreeSndAligned(input_block.data, SUM_ALIGNMENT);
        input_block.data = 0;
        input_block_size = 0;
    }
    if (sum_block.data) {
        SND_fn_vFreeSndAligned(sum_block.data, SUM_ALIGNMENT);
        sum_block.data = 0;
        sum_block_size = 0;
    }
}

// SoftwareMixer::SelectRead: chooses the read function that suits the number of inputs
void SoftwareMixer::SelectRead()
{
    if (input_count <= 1) {
        read = &SoftwareMixer::ReadOne;
    } else if (input_count == 2) {
        read = &SoftwareMixer::ReadTwo;
    } else {
        read = &SoftwareMixer::ReadMany;
    }
}

// SoftwareMixer::Open: adds an input and returns its number
int SoftwareMixer::Open(MixSource *source)
{
    MixFormat source_format;
    source->GetFormat(&source_format);
    if (!SupportsFormat(&source_format)) {
        return MIX_NO_INPUT;
    }
    Input *input = (Input *)SND_fn_pvMallocSnd(sizeof(Input));
    if (!input) {
        return MIX_NO_INPUT;
    }
    input->index = next_index;
    input->source = source;
    input->format = source_format;
    input->previous = 0;
    input->list = 0;
    input->next = 0;
    input->previous = inputs.last;
    input->list = &inputs;
    if (inputs.first == 0) {
        inputs.first = input;
    } else {
        inputs.last->next = input;
    }
    inputs.last = input;
    inputs.count++;
    input_count++;
    SelectRead();
    return next_index++;
}

// SoftwareMixer::Reopen: gives an input another source
int SoftwareMixer::Reopen(MixSource *source, int index)
{
    MixFormat source_format;
    source->GetFormat(&source_format);
    if (!SupportsFormat(&source_format)) {
        return 0;
    }
    FOR_EACH_INPUT(input, next) {
        if (input->index == index) {
            input->source = source;
            input->format = source_format;
            SelectRead();
            return 1;
        }
    }
    return 0;
}

// SoftwareMixer::Close: removes an input
int SoftwareMixer::Close(int index)
{
    FOR_EACH_INPUT(input, next) {
        if (input->index == index) {
            inputs.Unlink(input);
            SND_fn_vFreeSnd(input);
            input_count--;
            SelectRead();
            return 1;
        }
    }
    return 0;
}

// CreateSoftwareMixer: makes a mixer that gives samples in a format
int CreateSoftwareMixer(SoftwareMixer **mixer, MixFormat *format)
{
    SoftwareMixer *new_mixer = new SoftwareMixer;
    if (new_mixer) {
        *mixer = new_mixer;
        if (!new_mixer->SetFormat(format)) {
            delete new_mixer;
            return -1;
        }
        return 0;
    }
    return -1;
}
