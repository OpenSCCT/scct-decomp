// volume_tables.cpp -- converts volumes between decibels and factors through tables of straight lines

#include "volume_tables.h"
#include "project_info.h"
#include "sound_library.h"

extern "C" {
#include "sndvolume.h"
}

#define SEGMENT_COUNT 128

// FindDecibelLine: finds the line for a volume in decibels
static long FindDecibelLine(long volume)
{
    long low = 0;
    long high = SEGMENT_COUNT - 1;

    do {
        long middle = low + (high - low) / 2;
        if (GDecibelLimits[middle] < volume) {
            high = middle;
        } else {
            low = middle;
        }
    } while (high - low > 1);
    return low;
}

// ConvertDecibelToFactor: the factor as a fixed point number
static long ConvertDecibelToFactor(long volume)
{
    long line = FindDecibelLine(volume);

    return SND_fn_rMulRealRealSnd(GDecibelLines[line].slope, volume) + GDecibelLines[line].offset;
}

// SND_fn_lConvertDb2LinearVolume: the factor with the given number of bits
long SND_fn_lConvertDb2LinearVolume(long volume, long bits)
{
    return ConvertDecibelToFactor(volume) >> (25 - bits);
}

// ConvertDecibelToLinear: the factor with 17 bits
long ConvertDecibelToLinear(long volume)
{
    return ConvertDecibelToFactor(volume) >> 8;
}

// FindFactorLine: finds the line for a factor
static long FindFactorLine(long factor)
{
    long low = 0;
    long high = SEGMENT_COUNT;

    do {
        long middle = low + (high - low) / 2;
        if (GFactorLimits[middle] <= factor) {
            high = middle;
        } else {
            low = middle;
        }
    } while (high - low > 1);
    return low;
}

// ConvertFactorToDecibel: the volume in decibels
static long ConvertFactorToDecibel(long factor)
{
    long line = FindFactorLine(factor);
    long volume = SND_fn_rMulRealRealSnd(GFactorLines[line].slope, factor) + GFactorLines[line].offset;

    if (volume < SND_VOLUME_MIN_DB) {
        volume = SND_VOLUME_MIN_DB;
    }
    return volume;
}

// ConvertLinearToDecibel: the volume in decibels
long ConvertLinearToDecibel(long factor)
{
    return ConvertFactorToDecibel(factor);
}

// OcclusionParam::operator==: whether both have the same ways and obstruction. It compares the addresses of the lists
// of ways, not what is in them, so ways are never equal.
int OcclusionParam::operator==(const OcclusionParam &other) const
{
    if (other.path_count != path_count) {
        return 0;
    }
    if (other.obstruction != obstruction) {
        return 0;
    }
    for (unsigned long i = 0; i < path_count; i++) {
        if (paths != other.paths) {
            return 0;
        }
    }
    return 1;
}

// OcclusionParam::operator!=: the opposite of ==
int OcclusionParam::operator!=(const OcclusionParam &other) const
{
    return !(*this == other);
}

// GetOcclusionVolume: how many decibels the materials and the obstruction take
float GetOcclusionVolume(const OcclusionParam *param)
{
    float volume = 0.0f;
    unsigned long material_count = 0;
    OcclusionValues sums[2];

    if (!param) {
        return 0.0f;
    }
    for (unsigned long i = 0; i < param->path_count; i++) {
        material_count += param->paths[i].material_count;
        unsigned long count = param->paths[i].material_count;
        sums[i].volume = 0.0f;
        for (unsigned long j = 0; j < count; j++) {
            if (param->paths[i].materials[j].id) {
                OcclusionValues *material = GetOcclusionMaterial(param->paths[i].materials[j].id);
                if (!material) {
                    SND_fn_vDisplayError(E_uwSndGenericWarning, "Invalid occlusion material Id.");
                    return 0.0f;
                }
                sums[i].volume += param->paths[i].materials[j].thickness * material->volume;
            }
        }
        sums[i].volume *= param->paths[i].weight;
        volume += sums[i].volume;
    }
    volume += *(rFade_Lin - -(long)((1.0f - param->obstruction) * 128.0f + -1.0f)) / 65536.0f;
    if (volume < -96.0f) {
        return -96.0f;
    }
    if (volume > 0.0f) {
        volume = 0.0f;
    }
    return volume;
}

// InterpolateVolume: the volume in decibels at a position from 0 to 1 between two volumes
long InterpolateVolume(long position, long shape, long start, long end)
{
    long weight;
    long factor;

    if (end == start) {
        return end;
    }
    if (start < end) {
        weight = fn_rGetVolFadeAttenuation(position, (SND_tdeFadeType)shape);
    } else {
        weight = fn_rGetVolFadeAttenuation((1 << 16) - position, (SND_tdeFadeType)shape);
    }
    weight = ConvertDecibelToLinear(weight);
    long start_factor = ConvertDecibelToLinear(start);
    long end_factor = ConvertDecibelToLinear(end);
    if (start < end) {
        factor = SND_fn_rMulRealRealSnd(weight, end_factor - start_factor) + start_factor;
    } else {
        factor = SND_fn_rMulRealRealSnd(weight, start_factor - end_factor) + end_factor;
    }
    if (factor < 0) {
        factor = 0;
    } else if (factor > 1 << 16) {
        factor = 1 << 16;
    }
    return ConvertFactorToDecibel(factor * 100);
}

// SetOcclusionState: lowers the volume of a sound by what the materials on its way take
void SetOcclusionState(OcclusionState *state, VoiceParam *param)
{
    if (!(param->iFlags & 1)) {
        if (state->param != param->occlusion) {
            state->volume = (long)(GetOcclusionVolume(&param->occlusion) * 65536.0f);
            SND_fn_vMemCopySnd(&state->param, &param->occlusion, sizeof(OcclusionParam));
        }
        param->rVol_dB += state->volume;
    }
}
