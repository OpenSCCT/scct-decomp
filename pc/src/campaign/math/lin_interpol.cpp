// lin_interpol.cpp -- FLinInterpol, a value on its way to a target
#include "lin_interpol.h"

// FLinInterpol::Start: goes from one value to another within a time that begins after a delay. The name is invented.
void FLinInterpol::Start(FLOAT From, FLOAT To, FLOAT Time, FLOAT Delay)
{
    m_startValue = From;
    m_target = To;
    m_time = Time == 0.0 ? 1e-8 : Time;
    m_elapsed = -Delay;
}

// FLinInterpol::GetValue: the value now. The name is invented.
FLOAT FLinInterpol::GetValue()
{
    DOUBLE Alpha = m_elapsed / m_time;
    if (Alpha > 1.0) {
        Alpha = 1.0;
    } else if (Alpha < 0.0) {
        Alpha = 0.0;
    }
    return m_startValue + Alpha * (m_target - m_startValue);
}

// FLinInterpol::Advance: lets time pass and returns the value then. The name is invented.
FLOAT FLinInterpol::Advance(FLOAT DeltaTime)
{
    m_elapsed += DeltaTime;
    return GetValue();
}
