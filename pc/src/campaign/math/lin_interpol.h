// lin_interpol.h -- FLinInterpol, a value on its way to a target
#ifndef CAMPAIGN_MATH_LIN_INTERPOL_H
#define CAMPAIGN_MATH_LIN_INTERPOL_H

#include "../../unreal_types.h"

// Core.Object.LinInterpol: 0x10 bytes
struct FLinInterpol {
    FLOAT m_startValue;  // 0x0
    FLOAT m_target;  // 0x4
    FLOAT m_time;  // 0x8
    FLOAT m_elapsed;  // 0xc
};

#endif // CAMPAIGN_MATH_LIN_INTERPOL_H
