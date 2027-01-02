// scale_steps.h -- reading a value between two steps of a size, color or noise scale
#ifndef CAMPAIGN_PARTICLES_SCALE_STEPS_H
#define CAMPAIGN_PARTICLES_SCALE_STEPS_H

// Lerp: the value between A and B at Alpha, for floats at 0x11c0d0 and for bytes at 0x11c0f0. The
// name is not proved.
template<class T> inline T Lerp(const T &A, const T &B, FLOAT Alpha)
{
    return (T)(A + Alpha * (B - A));
}

// StepAlpha: how far Phase lies between two steps of a scale. A second step at time 0 counts as
// reached. The name is invented.
inline FLOAT StepAlpha(FLOAT Phase, FLOAT Time1, FLOAT Time2)
{
    if (Time2 != 0.f)
        return (Phase - Time1) / (Time2 - Time1);
    return 1.f;
}

#endif // CAMPAIGN_PARTICLES_SCALE_STEPS_H
