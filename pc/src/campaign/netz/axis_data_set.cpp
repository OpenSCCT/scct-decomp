// axis_data_set.cpp -- how the sticks of a player of a co-op session begin
#include "input_steps.h"

namespace Quazal {

// AxisInput::AxisInput -- the sticks are in the middle
AxisInput::AxisInput()
{
    m_strafe.m_value = 0.0f;
    m_forward.m_value = 0.0f;
    m_turn.m_value = 0.0f;
    m_lookUp.m_value = 0.0f;
    m_r.m_value = 0.0f;
    m_u.m_value = 0.0f;
}

} // namespace Quazal
