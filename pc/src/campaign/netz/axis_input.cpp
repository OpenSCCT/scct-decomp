// axis_input.cpp -- the sticks of a player: their values for the last forty steps
#include "player_input_steps_views.h"

namespace Quazal {

// AxisInput::Describe -- writes one of the sticks as text. The strings name the members, the other names are
// invented.
bool AxisInput::Describe(NameQuery *member, String *text)
{
    if (member->GetName() == L"Forward") {
        String::Format(text, L"%f", m_forward.m_value);
        return true;
    }
    if (member->GetName() == L"LookUp") {
        String::Format(text, L"%f", m_lookUp.m_value);
        return true;
    }
    if (member->GetName() == L"R") {
        String::Format(text, L"%f", m_r.m_value);
        return true;
    }
    if (member->GetName() == L"Strafe") {
        return DescribeValue(&m_strafe, text);
    }
    if (member->GetName() == L"Turn") {
        return DescribeValue(&m_turn, text);
    }
    if (member->GetName() == L"U") {
        return DescribeValue(&m_u, text);
    }
    return false;
}

// AxisInput::GetForward -- the value of the stick in a step, when there is one. The name is invented.
bool AxisInput::GetForward(float *value, unsigned int step)
{
    return m_forward.Get(value, step);
}

// AxisInput::TakeForward -- makes the value of a step the current one and forgets an old step. The name is invented.
bool AxisInput::TakeForward(unsigned int step)
{
    return m_forward.Take(step);
}

// AxisInput::HasForward -- whether the stick has a value in a step. The name is invented.
bool AxisInput::HasForward(unsigned int step)
{
    return m_forward.IsUsed(step);
}

// AxisInput::GetLookUp -- the value of the stick in a step, when there is one. The name is invented.
bool AxisInput::GetLookUp(float *value, unsigned int step)
{
    return m_lookUp.Get(value, step);
}

// AxisInput::HasLookUp -- whether the stick has a value in a step. The name is invented.
bool AxisInput::HasLookUp(unsigned int step)
{
    return m_lookUp.IsUsed(step);
}

// AxisInput::GetR -- the value of the stick in a step, when there is one. The name is invented.
bool AxisInput::GetR(float *value, unsigned int step)
{
    return m_r.Get(value, step);
}

// AxisInput::HasR -- whether the stick has a value in a step. The name is invented.
bool AxisInput::HasR(unsigned int step)
{
    return m_r.IsUsed(step);
}

// AxisInput::GetStrafe -- the value of the stick in a step, when there is one. The name is invented.
bool AxisInput::GetStrafe(float *value, unsigned int step)
{
    return m_strafe.Get(value, step);
}

// AxisInput::HasStrafe -- whether the stick has a value in a step. The name is invented.
bool AxisInput::HasStrafe(unsigned int step)
{
    return m_strafe.IsUsed(step);
}

// AxisInput::GetTurn -- the value of the stick in a step, when there is one. The name is invented.
bool AxisInput::GetTurn(float *value, unsigned int step)
{
    return m_turn.Get(value, step);
}

// AxisInput::HasTurn -- whether the stick has a value in a step. The name is invented.
bool AxisInput::HasTurn(unsigned int step)
{
    return m_turn.IsUsed(step);
}

// AxisInput::GetU -- the value of the stick in a step, when there is one. The name is invented.
bool AxisInput::GetU(float *value, unsigned int step)
{
    return m_u.Get(value, step);
}

// AxisInput::HasU -- whether the stick has a value in a step. The name is invented.
bool AxisInput::HasU(unsigned int step)
{
    return m_u.IsUsed(step);
}

// AxisInput::GetUsed -- one bit for every stick that has a value in a step. The name is invented.
unsigned int AxisInput::GetUsed(unsigned int step)
{
    unsigned int used = m_strafe.GetFlag(step, 1);
    used |= m_forward.GetFlag(step, 2);
    used |= m_turn.GetFlag(step, 4);
    used |= m_lookUp.GetFlag(step, 8);
    used |= m_r.GetFlag(step, 16);
    used |= m_u.GetFlag(step, 32);
    return used;
}

// AxisInput::WriteStep -- appends the values of a step to a message. The name is invented.
void AxisInput::WriteStep(Message *message, unsigned int step)
{
    float value;

    if (m_strafe.Get(&value, step)) {
        *message << value;
    }
    if (m_forward.Get(&value, step)) {
        *message << value;
    }
    if (m_turn.Get(&value, step)) {
        *message << value;
    }
    if (m_lookUp.Get(&value, step)) {
        *message << value;
    }
    if (m_r.Get(&value, step)) {
        *message << value;
    }
    if (m_u.Get(&value, step)) {
        *message << value;
    }
}

// AxisInput::ReadStep -- takes the values of a step from a message. The name is invented.
void AxisInput::ReadStep(Message *message, unsigned char used, unsigned int step)
{
    float value;

    if (used & 1) {
        *message >> value;
        SetStrafe(value, step);
    }
    if (used & 2) {
        *message >> value;
        SetForward(value, step);
    }
    if (used & 4) {
        *message >> value;
        SetTurn(value, step);
    }
    if (used & 8) {
        *message >> value;
        SetLookUp(value, step);
    }
    if (used & 16) {
        *message >> value;
        SetR(value, step);
    }
    if (used & 32) {
        *message >> value;
        SetU(value, step);
    }
}

// AxisInput::TakeStep -- makes the values of a step the current ones, true when all were there. The name is
// invented.
bool AxisInput::TakeStep(unsigned int step)
{
    bool bAll = true;
    bAll &= TakeStrafe(step);
    bAll &= TakeForward(step);
    bAll &= TakeTurn(step);
    bAll &= TakeLookUp(step);
    bAll &= TakeR(step);
    bAll &= TakeU(step);
    return bAll;
}

} // namespace Quazal
