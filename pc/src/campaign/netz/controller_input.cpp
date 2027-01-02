// controller_input.cpp -- the keys that a player of a co-op session pressed and released in each step
#include "input_steps.h"

namespace Quazal {

// ControllerInput::Describe -- writes a member as text. The strings name the members.
bool ControllerInput::Describe(NameQuery *member, String *text)
{
    if (member->GetName() == L"KeyPressState") {
        return DescribeValue(m_keyPressState.m_value, text);
    }
    if (member->GetName() == L"KeyReleaseState") {
        return DescribeValue(m_keyReleaseState.m_value, text);
    }
    return false;
}

// ControllerInput::Write -- puts the members into a message. Named after the other data sets.
void ControllerInput::Write(Message *message, Time, bool)
{
    WriteValue(message, m_keyPressState.m_value);
    WriteValue(message, m_keyReleaseState.m_value);
}

// ControllerInput::GetMask -- a bit for each member that has a value in a step. The name is invented.
unsigned int ControllerInput::GetMask(unsigned int step)
{
    unsigned int mask = 0;
    mask |= HasKeyPressState(step) ? 1 : 0;
    mask |= HasKeyReleaseState(step) ? 2 : 0;
    return mask;
}

// ControllerInput::WriteStep -- puts the values of a step into a message. The name is invented.
void ControllerInput::WriteStep(Message *message, unsigned int step)
{
    unsigned int value;
    if (GetKeyPressState(value, step)) {
        WriteValue(message, value);
    }
    if (GetKeyReleaseState(value, step)) {
        WriteValue(message, value);
    }
}

// ControllerInput::ReadStep -- takes the values of a step from a message. The name is invented.
void ControllerInput::ReadStep(Message *message, unsigned int mask, unsigned int step)
{
    if (mask & 1) {
        unsigned int value;
        ReadValue(message, value);
        SetKeyPressState(value, step);
    }
    if (mask & 2) {
        unsigned int value;
        ReadValue(message, value);
        SetKeyReleaseState(value, step);
    }
}

// ControllerInput::PlayStep -- makes the values of a step the current ones, true when all were there. The name
// is invented.
bool ControllerInput::PlayStep(unsigned int step)
{
    bool played = true;
    played &= PlayKeyPressState(step);
    played &= PlayKeyReleaseState(step);
    return played;
}

} // namespace Quazal
