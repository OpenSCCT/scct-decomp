// eax_reverb.cpp -- blends two EAX reverbs

#include "eax_reverb.h"
#include <math.h>

// CheckReverb: says whether every value of the reverb is in its range
bool CheckReverb(const EAXLISTENERPROPERTIES *reverb)
{
    if (reverb->lRoom < -10000 || reverb->lRoom > 0) {
        return false;
    }
    if (reverb->lRoomHF < -10000 || reverb->lRoomHF > 0) {
        return false;
    }
    if (reverb->lRoomLF < -10000 || reverb->lRoomLF > 0) {
        return false;
    }
    if (reverb->ulEnvironment > 26) {
        return false;
    }
    if (reverb->flEnvironmentSize < 1.0f || reverb->flEnvironmentSize > 100.0f) {
        return false;
    }
    if (reverb->flEnvironmentDiffusion < 0.0f || reverb->flEnvironmentDiffusion > 1.0f) {
        return false;
    }
    if (reverb->flDecayTime < 0.1f || reverb->flDecayTime > 20.0f) {
        return false;
    }
    if (reverb->flDecayHFRatio < 0.1f || reverb->flDecayHFRatio > 2.0f) {
        return false;
    }
    if (reverb->flDecayLFRatio < 0.1f || reverb->flDecayLFRatio > 2.0f) {
        return false;
    }
    if (reverb->lReflections < -10000 || reverb->lReflections > 1000) {
        return false;
    }
    if (reverb->flReflectionsDelay < 0.0f || reverb->flReflectionsDelay > 0.3f) {
        return false;
    }
    if (reverb->lReverb < -10000 || reverb->lReverb > 2000) {
        return false;
    }
    if (reverb->flReverbDelay < 0.0f || reverb->flReverbDelay > 0.1f) {
        return false;
    }
    if (reverb->flEchoTime < 0.075f || reverb->flEchoTime > 0.25f) {
        return false;
    }
    if (reverb->flEchoDepth < 0.0f || reverb->flEchoDepth > 1.0f) {
        return false;
    }
    if (reverb->flModulationTime < 0.04f || reverb->flModulationTime > 4.0f) {
        return false;
    }
    if (reverb->flModulationDepth < 0.0f || reverb->flModulationDepth > 1.0f) {
        return false;
    }
    if (reverb->flAirAbsorptionHF < -100.0f || reverb->flAirAbsorptionHF > 0.0f) {
        return false;
    }
    if (reverb->flHFReference < 1000.0f || reverb->flHFReference > 20000.0f) {
        return false;
    }
    if (reverb->flLFReference < 20.0f || reverb->flLFReference > 1000.0f) {
        return false;
    }
    if (reverb->flRoomRolloffFactor < 0.0f || reverb->flRoomRolloffFactor > 10.0f) {
        return false;
    }
    if (reverb->ulFlags & 0xffffff00) {
        return false;
    }
    return true;
}

// LimitVector: shortens the vector to length 1 if it is longer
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

// InterpolateReverb: the times and frequencies are blended by their logarithms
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
        result->flEnvironmentDiffusion = from->flEnvironmentDiffusion * inverse + to->flEnvironmentDiffusion * ratio;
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
        result->flModulationDepth = to->flModulationDepth * ratio + from->flModulationDepth * inverse;
    }
    if (from->flAirAbsorptionHF == to->flAirAbsorptionHF) {
        result->flAirAbsorptionHF = from->flAirAbsorptionHF;
    } else {
        result->flAirAbsorptionHF = from->flAirAbsorptionHF * inverse + to->flAirAbsorptionHF * ratio;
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
