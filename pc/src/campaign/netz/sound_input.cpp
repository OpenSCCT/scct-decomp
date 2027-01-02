// sound_input.cpp -- how loud the surroundings of a player of a co-op session are in each step
#include "input_steps.h"

namespace Quazal {

// SoundInput::Describe -- writes a member as text. The strings name the members.
bool SoundInput::Describe(NameQuery *member, String *text)
{
    if (member->GetName() == L"masking") {
        return DescribeValue(m_masking.m_value, text);
    }
    if (member->GetName() == L"nonmasking") {
        return DescribeValue(m_nonmasking.m_value, text);
    }
    return false;
}

// SoundInput::Write -- puts the members into a message. Named after the other data sets.
void SoundInput::Write(Message *message, Time, bool)
{
    WriteValue(message, m_masking.m_value);
    WriteValue(message, m_nonmasking.m_value);
}

// SoundInput::GetMask -- a bit for each member that has a value in a step. The name is invented.
unsigned int SoundInput::GetMask(unsigned int step)
{
    unsigned int mask = 0;
    mask |= HasMasking(step) ? 1 : 0;
    mask |= HasNonmasking(step) ? 2 : 0;
    return mask;
}

// SoundInput::WriteStep -- puts the values of a step into a message. The name is invented.
void SoundInput::WriteStep(Message *message, unsigned int step)
{
    float value;
    if (GetMasking(value, step)) {
        WriteValue(message, value);
    }
    if (GetNonmasking(value, step)) {
        WriteValue(message, value);
    }
}

// SoundInput::ReadStep -- takes the values of a step from a message. The name is invented.
void SoundInput::ReadStep(Message *message, unsigned int mask, unsigned int step)
{
    if (mask & 1) {
        float value;
        ReadValue(message, value);
        SetMasking(value, step);
    }
    if (mask & 2) {
        float value;
        ReadValue(message, value);
        SetNonmasking(value, step);
    }
}

// SoundInput::PlayStep -- makes the values of a step the current ones, true when all were there. The name
// is invented.
bool SoundInput::PlayStep(unsigned int step)
{
    bool played = true;
    played &= PlayMasking(step);
    played &= PlayNonmasking(step);
    return played;
}

} // namespace Quazal
