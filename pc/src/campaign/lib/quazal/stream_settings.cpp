// stream_settings.cpp -- what an application may set for the connections of a stream
#include "stream_settings.h"

namespace Quazal {

// StreamSettings::Reset -- the values that hold from the start. The name is invented.
void StreamSettings::Reset()
{
    unk_00 = 20;
    m_maximumSilence = 5000;
    m_keepAlive = 1000;
    unk_0c = 8;
}

// StreamSettings::Set106 -- the name is invented.
Result StreamSettings::Set106(unsigned int value)
{
    unk_0c = value;
    return Result(RESULT_SUCCESS);
}

// StreamSettings::Set101 -- the name is invented.
Result StreamSettings::Set101(unsigned int value)
{
    unk_00 = value;
    return Result(RESULT_SUCCESS);
}

// StreamSettings::SetKeepAlive -- the name is invented.
Result StreamSettings::SetKeepAlive(unsigned int milliseconds)
{
    m_keepAlive = milliseconds;
    return Result(RESULT_SUCCESS);
}

// StreamSettings::SetMaximumSilence -- the name is invented.
Result StreamSettings::SetMaximumSilence(unsigned int milliseconds)
{
    m_maximumSilence = milliseconds;
    return Result(RESULT_SUCCESS);
}

// StreamSettings::SetOption -- fails for a number that no value has. The name is invented.
Result StreamSettings::SetOption(int option, const unsigned int *value)
{
    switch (option) {
    case OPTION_101:
        return Set101(*value);
    case OPTION_MAXIMUM_SILENCE:
        return SetMaximumSilence(*value);
    case OPTION_KEEP_ALIVE:
        return SetKeepAlive(*value);
    case OPTION_106:
        return Set106(*value);
    default:
        return Result(RESULT_FAILURE);
    }
}

// StreamSettings::StreamSettings -- the values that hold from the start.
StreamSettings::StreamSettings()
{
    Reset();
}

// StreamSettings::GetOption -- fails for a number that no value has. The name is invented.
Result StreamSettings::GetOption(int option, unsigned int *value) const
{
    switch (option) {
    case OPTION_101:
        *value = unk_00;
        break;
    case OPTION_MAXIMUM_SILENCE:
        *value = m_maximumSilence;
        break;
    case OPTION_KEEP_ALIVE:
        *value = m_keepAlive;
        break;
    case OPTION_106:
        *value = unk_0c;
        break;
    default:
        return Result(RESULT_FAILURE);
    }
    return Result(RESULT_SUCCESS);
}

} // namespace Quazal
