// lin_interpol.h -- FLinInterpol, a value on its way to a target
#ifndef CAMPAIGN_MATH_LIN_INTERPOL_H
#define CAMPAIGN_MATH_LIN_INTERPOL_H

#include "../../unreal_types.h"

// Core.Object.LinInterpol: 0x10 bytes. The names of the functions are invented.
struct FLinInterpol {
    FLOAT m_startValue;  // 0x0
    FLOAT m_target;  // 0x4
    FLOAT m_time;  // 0x8
    FLOAT m_elapsed;  // 0xc

    // Every constructor of an actor class has these four values.
    FLinInterpol() : m_startValue(0), m_target(0), m_time(1.e-8f), m_elapsed(0) {}

    void Start(FLOAT From, FLOAT To, FLOAT Time, FLOAT Delay);  // 0x5a4f0
    FLOAT GetValue();                                           // 0x90fb0
    FLOAT Advance(FLOAT DeltaTime);                             // 0xc7ab0
};

#endif // CAMPAIGN_MATH_LIN_INTERPOL_H
