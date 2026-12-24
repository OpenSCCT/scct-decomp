// eax_reverb.h -- blends two EAX reverbs
#ifndef CAMPAIGN_LIB_DARE_EAX_REVERB_H
#define CAMPAIGN_LIB_DARE_EAX_REVERB_H

#include "eax_properties.h"

// The names are invented.
bool CheckReverb(const EAXLISTENERPROPERTIES *reverb);
void LimitVector(EAXVECTOR *vector);
bool InterpolateReverb(const EAXLISTENERPROPERTIES *from, const EAXLISTENERPROPERTIES *to, float ratio,
                       EAXLISTENERPROPERTIES *result, bool check);

#endif
