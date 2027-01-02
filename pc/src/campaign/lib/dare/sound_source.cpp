// sound_source.cpp -- what the sources of the software mixer have in common

#include "sound_source.h"

// SoundSource::HasEnded: whether the last stage has played everything
int SoundSource::HasEnded()
{
    MixSource *output = GetOutput();
    if (output) {
        return output->HasEnded();
    }
    return 0;
}

// SoundSource::IsValidFormat: whether the mixer can work with a format
int SoundSource::IsValidFormat(MixFormat *new_format)
{
    if (new_format->type != MIX_FORMAT_PCM) {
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

// SoundSource::SetFormat: takes the format of the mixer
int SoundSource::SetFormat(MixFormat *new_format)
{
    if (!IsValidFormat(new_format)) {
        return 0;
    }
    format = *new_format;
    return 1;
}
