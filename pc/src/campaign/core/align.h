// align.h -- rounding up to a multiple of a power of two
#ifndef CAMPAIGN_CORE_ALIGN_H
#define CAMPAIGN_CORE_ALIGN_H

#include "../../unreal_types.h"

inline INT Align(INT Value, INT Alignment)
{
    return (Value + Alignment - 1) & ~(Alignment - 1);
}

#endif // CAMPAIGN_CORE_ALIGN_H
