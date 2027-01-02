// misc_input.cpp -- whether the streamer of a player of a co-op session loads in a step
#include "input_steps.h"

namespace Quazal {

// MiscSteps::Describe -- writes a member as text. The strings name the members.
bool MiscSteps::Describe(NameQuery *member, String *text)
{
    if (member->GetName() == L"Streaming") {
        return DescribeValue(m_streaming.m_value, text);
    }
    return false;
}

// MiscSteps::Write -- puts the members into a message. Named after the other data sets.
void MiscSteps::Write(Message *message, Time, bool)
{
    WriteValue(message, m_streaming.m_value);
}

// MiscSteps::GetMask -- a bit for each member that has a value in a step. The name is invented.
unsigned int MiscSteps::GetMask(unsigned int step)
{
    unsigned int mask = 0;
    mask |= HasStreaming(step) ? 1 : 0;
    return mask;
}

// MiscSteps::WriteStep -- puts the values of a step into a message. The name is invented.
void MiscSteps::WriteStep(Message *message, unsigned int step)
{
    unsigned int value;
    if (GetStreaming(value, step)) {
        WriteValue(message, value);
    }
}

// MiscSteps::ReadStep -- takes the values of a step from a message. The name is invented.
void MiscSteps::ReadStep(Message *message, unsigned int mask, unsigned int step)
{
    if (mask & 1) {
        unsigned int value;
        ReadValue(message, value);
        SetStreaming(value, step);
    }
}

// MiscSteps::PlayStep -- makes the values of a step the current ones, true when all were there. The name
// is invented.
bool MiscSteps::PlayStep(unsigned int step)
{
    bool played = true;
    played &= PlayStreaming(step);
    return played;
}

} // namespace Quazal
