// station_data_sets.cpp -- the data sets of a station as text and in messages
#include "station_class.h"

#include "do_class.h"
#include "message.h"
#include "quazal_string.h"

namespace Quazal {

Message &operator<<(Message &message, const String &text);                              // 0x4a4530

// DescribeValue -- the text of a text. The name is invented.
inline bool DescribeValue(const String &value, String *text)
{
    String::Format(text, L"%s", value.GetText() != 0 ? value.GetText() : L"");
    return true;
}

// DescribeValue -- the text of a number. The name is invented.
inline bool DescribeValue(const unsigned int &value, String *text)
{
    String::Format(text, L"%d", value);
    return true;
}

// StationIdentification::Describe -- the text of one of the members. The name is invented.
bool StationIdentification::Describe(NameQuery *member, String *text)
{
    const String &name = member->GetName();
    if (name == L"m_strIdentificationToken") {
        return DescribeValue(m_token, text);
    }
    if (name == L"m_strProcessName") {
        return DescribeValue(m_name, text);
    }
    if (name == L"m_uiProcessType") {
        return DescribeValue(m_processType, text);
    }
    if (name == L"m_uiProductVersion") {
        return DescribeValue(m_productVersion, text);
    }
    return false;
}

// StationIdentification::Write -- appends the members to a message. The name is invented.
void StationIdentification::Write(Message *message, unsigned __int64, bool)
{
    *message << m_token;
    *message << m_name;
    *message << m_processType;
    *message << m_productVersion;
}

// StationConnectionInfo::Describe -- the text of one of the members. The name is invented.
bool StationConnectionInfo::Describe(NameQuery *member, String *text)
{
    const String &name = member->GetName();
    if (name == L"m_strStationURL1") {
        return DescribeValue(m_url0, text);
    }
    if (name == L"m_strStationURL2") {
        return DescribeValue(m_url1, text);
    }
    if (name == L"m_strStationURL3") {
        return DescribeValue(m_url2, text);
    }
    if (name == L"m_strStationURL4") {
        return DescribeValue(m_url3, text);
    }
    if (name == L"m_strStationURL5") {
        return DescribeValue(m_url4, text);
    }
    if (name == L"m_uiInputBandwidth") {
        return DescribeValue(m_inputBandwidth, text);
    }
    if (name == L"m_uiInputLatency") {
        return DescribeValue(m_inputLatency, text);
    }
    if (name == L"m_uiOutputBandwidth") {
        return DescribeValue(m_outputBandwidth, text);
    }
    if (name == L"m_uiOutputLatency") {
        return DescribeValue(m_outputLatency, text);
    }
    return false;
}

// StationConnectionInfo::Write -- appends the members to a message. The name is invented.
void StationConnectionInfo::Write(Message *message, unsigned __int64, bool)
{
    *message << m_url0;
    *message << m_url1;
    *message << m_url2;
    *message << m_url3;
    *message << m_url4;
    *message << m_inputBandwidth;
    *message << m_inputLatency;
    *message << m_outputBandwidth;
    *message << m_outputLatency;
}

} // namespace Quazal
