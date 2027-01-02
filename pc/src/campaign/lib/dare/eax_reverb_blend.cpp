// eax_reverb_blend.cpp -- blends two EAX reverbs
#include "eax_reverb.h"
#include <math.h>

// LimitVector: shortens the vector to length 1 if it is longer. VIEW: the function of eax_reverb.cpp, whose body the
// compiler has to see here. To be joined with that file.
void LimitVector(EAXVECTOR *vector)
{
    float length = (float)sqrt(vector->x * vector->x + vector->y * vector->y + vector->z * vector->z);

    if (length <= 1.0f) {
        return;
    }
    float scale = 1.0f / length;
    vector->x *= scale;
    vector->y *= scale;
    vector->z *= scale;
}

// InterpolateReverb: the times and frequencies are blended by their logarithms. The casts of single products decide the
// order of the operands.
bool InterpolateReverb(const EAXLISTENERPROPERTIES *from, const EAXLISTENERPROPERTIES *to, float ratio,
                       EAXLISTENERPROPERTIES *result, bool check)
{
    EAXVECTOR from_pan;
    EAXVECTOR to_pan;
    float inverse;

    if (check) {
        if (!CheckReverb(from) || !CheckReverb(to)) {
            return false;
        }
    }
    if (ratio >= 1.0f) {
        *result = *to;
        return true;
    }
    if (ratio <= 0.0f) {
        *result = *from;
        return true;
    }
    inverse = 1.0f - ratio;
    result->ulEnvironment = 26;
    if (from->flEnvironmentSize == to->flEnvironmentSize) {
        result->flEnvironmentSize = from->flEnvironmentSize;
    } else {
        result->flEnvironmentSize = exp(log(from->flEnvironmentSize) * inverse + log(to->flEnvironmentSize) * ratio);
    }
    if (from->flEnvironmentDiffusion == to->flEnvironmentDiffusion) {
        result->flEnvironmentDiffusion = from->flEnvironmentDiffusion;
    } else {
        result->flEnvironmentDiffusion = (float)(from->flEnvironmentDiffusion * inverse) + (float)(to->flEnvironmentDiffusion * ratio);
    }
    if (from->lRoom == to->lRoom) {
        result->lRoom = from->lRoom;
    } else {
        result->lRoom = (long)(from->lRoom * inverse + to->lRoom * ratio);
    }
    if (from->lRoomHF == to->lRoomHF) {
        result->lRoomHF = from->lRoomHF;
    } else {
        result->lRoomHF = (long)(from->lRoomHF * inverse + to->lRoomHF * ratio);
    }
    if (from->lRoomLF == to->lRoomLF) {
        result->lRoomLF = from->lRoomLF;
    } else {
        result->lRoomLF = (long)(from->lRoomLF * inverse + to->lRoomLF * ratio);
    }
    if (from->flDecayTime == to->flDecayTime) {
        result->flDecayTime = from->flDecayTime;
    } else {
        result->flDecayTime = exp(log(from->flDecayTime) * inverse + log(to->flDecayTime) * ratio);
    }
    if (from->flDecayHFRatio == to->flDecayHFRatio) {
        result->flDecayHFRatio = from->flDecayHFRatio;
    } else {
        result->flDecayHFRatio = exp(log(from->flDecayHFRatio) * inverse + log(to->flDecayHFRatio) * ratio);
    }
    if (from->flDecayLFRatio == to->flDecayLFRatio) {
        result->flDecayLFRatio = from->flDecayLFRatio;
    } else {
        result->flDecayLFRatio = exp(log(from->flDecayLFRatio) * inverse + log(to->flDecayLFRatio) * ratio);
    }
    if (from->lReflections == to->lReflections) {
        result->lReflections = from->lReflections;
    } else {
        result->lReflections = (long)(from->lReflections * inverse + to->lReflections * ratio);
    }
    if (from->flReflectionsDelay == to->flReflectionsDelay) {
        result->flReflectionsDelay = from->flReflectionsDelay;
    } else {
        result->flReflectionsDelay = (float)exp(log(from->flReflectionsDelay + 0.0001) * inverse + log(to->flReflectionsDelay + 0.0001) * ratio);
    }
    from_pan = from->vReflectionsPan;
    to_pan = to->vReflectionsPan;
    LimitVector(&from_pan);
    LimitVector(&to_pan);
    if (from->vReflectionsPan.x == to->vReflectionsPan.x) {
        result->vReflectionsPan.x = from->vReflectionsPan.x;
    } else {
        result->vReflectionsPan.x = (from_pan.x - to_pan.x) * inverse + to_pan.x;
    }
    if (from->vReflectionsPan.y == to->vReflectionsPan.y) {
        result->vReflectionsPan.y = from->vReflectionsPan.y;
    } else {
        result->vReflectionsPan.y = (from_pan.y - to_pan.y) * inverse + to_pan.y;
    }
    if (from->vReflectionsPan.z == to->vReflectionsPan.z) {
        result->vReflectionsPan.z = from->vReflectionsPan.z;
    } else {
        result->vReflectionsPan.z = (from_pan.z - to_pan.z) * inverse + to_pan.z;
    }
    if (from->lReverb == to->lReverb) {
        result->lReverb = from->lReverb;
    } else {
        result->lReverb = (long)(from->lReverb * inverse + to->lReverb * ratio);
    }
    if (from->flReverbDelay == to->flReverbDelay) {
        result->flReverbDelay = from->flReverbDelay;
    } else {
        result->flReverbDelay = (float)exp(log(from->flReverbDelay + 0.0001) * inverse + log(to->flReverbDelay + 0.0001) * ratio);
    }
    from_pan = from->vReverbPan;
    to_pan = to->vReverbPan;
    LimitVector(&from_pan);
    LimitVector(&to_pan);
    if (from->vReverbPan.x == to->vReverbPan.x) {
        result->vReverbPan.x = from->vReverbPan.x;
    } else {
        result->vReverbPan.x = (from_pan.x - to_pan.x) * inverse + to_pan.x;
    }
    if (from->vReverbPan.y == to->vReverbPan.y) {
        result->vReverbPan.y = from->vReverbPan.y;
    } else {
        result->vReverbPan.y = (from_pan.y - to_pan.y) * inverse + to_pan.y;
    }
    if (from->vReverbPan.z == to->vReverbPan.z) {
        result->vReverbPan.z = from->vReverbPan.z;
    } else {
        result->vReverbPan.z = (from_pan.z - to_pan.z) * inverse + to_pan.z;
    }
    if (from->flEchoTime == to->flEchoTime) {
        result->flEchoTime = from->flEchoTime;
    } else {
        result->flEchoTime = exp(log(from->flEchoTime) * inverse + log(to->flEchoTime) * ratio);
    }
    if (from->flEchoDepth == to->flEchoDepth) {
        result->flEchoDepth = from->flEchoDepth;
    } else {
        result->flEchoDepth = from->flEchoDepth * inverse + to->flEchoDepth * ratio;
    }
    if (from->flModulationTime == to->flModulationTime) {
        result->flModulationTime = from->flModulationTime;
    } else {
        result->flModulationTime = exp(log(from->flModulationTime) * inverse + log(to->flModulationTime) * ratio);
    }
    if (from->flModulationDepth == to->flModulationDepth) {
        result->flModulationDepth = from->flModulationDepth;
    } else {
        result->flModulationDepth = (float)(from->flModulationDepth * inverse) + (float)(to->flModulationDepth * ratio);
    }
    if (from->flAirAbsorptionHF == to->flAirAbsorptionHF) {
        result->flAirAbsorptionHF = from->flAirAbsorptionHF;
    } else {
        result->flAirAbsorptionHF = (float)(from->flAirAbsorptionHF * inverse) + (float)(to->flAirAbsorptionHF * ratio);
    }
    if (from->flHFReference == to->flHFReference) {
        result->flHFReference = from->flHFReference;
    } else {
        result->flHFReference = exp(log(from->flHFReference) * inverse + log(to->flHFReference) * ratio);
    }
    if (from->flLFReference == to->flLFReference) {
        result->flLFReference = from->flLFReference;
    } else {
        result->flLFReference = exp(log(from->flLFReference) * inverse + log(to->flLFReference) * ratio);
    }
    if (from->flRoomRolloffFactor == to->flRoomRolloffFactor) {
        result->flRoomRolloffFactor = from->flRoomRolloffFactor;
    } else {
        result->flRoomRolloffFactor = to->flRoomRolloffFactor * ratio + from->flRoomRolloffFactor * inverse;
    }
    result->ulFlags = from->ulFlags & to->ulFlags;
    if (result->flReflectionsDelay > 0.3f) {
        result->flReflectionsDelay = 0.3f;
    }
    if (result->flReverbDelay > 0.1f) {
        result->flReverbDelay = 0.1f;
    }
    return true;
}
