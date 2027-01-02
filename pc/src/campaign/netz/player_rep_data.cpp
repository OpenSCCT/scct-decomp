// player_rep_data.cpp -- what every station of a co-op session has to know of a player
#include "../lib/quazal/data_set_operations.h"
#include "../lib/quazal/quazal_string.h"

namespace Quazal {

Message &operator<<(Message &message, const String &text);                      // 0x4a44e0

// A member that a debugging query asks for by name. VIEW: to be joined with lib/quazal/do_class.h
class NameQuery {
public:
    const String &GetName() const { return m_name; }

    unsigned int unk_0;              // +0x00
    unsigned int unk_4;              // +0x04
    String m_name;                   // +0x08
};

// The members of PlayerRepData. Retail has a second copy of its constructor and destructor that nothing calls, which
// gives the base class. The strings name the members from +0x44 on, the name of the class is invented.
class PlayerRepMembers : public DataSet {
public:
    PlayerRepMembers();
    ~PlayerRepMembers();

    int m_statistics[0x11];          // +0x00
    bool m_bCtrlInvertLook;          // +0x44
    bool m_bCtrlInvertLookSide;      // +0x45
    bool m_bCtrlVibration;           // +0x46
    bool m_bHasVoice;                // +0x47
    bool m_bHost;                    // +0x48
    bool m_bIsPaused;                // +0x49
    bool m_bLaunchGame;              // +0x4a
    bool m_bReady;                   // +0x4b
    unsigned char m_uc4c[0x14];      // +0x4c
    unsigned char m_uc60[0x10];      // +0x60
    unsigned char m_byCtrlAimingSensitivity; // +0x70
    unsigned char m_byID;            // +0x71
    int m_iPing;                     // +0x74
    int m_iShaderPreCaching;         // +0x78
    int m_iViewportResX;             // +0x7c
    int m_iViewportResY;             // +0x80
    String m_szAddress;              // +0x84
    String m_szIdentity;             // +0x88
    String m_szName;                 // +0x8c
    bool m_wideScreen;               // +0x90
};

// What every station has to know of a player. VIEW: to be joined with PlayerRepData of
// player_information_definition.h
class PlayerRepData : public PlayerRepMembers {
public:
    PlayerRepData();
    ~PlayerRepData();

    bool Describe(NameQuery *member, String *text);
    void Write(Message *message, unsigned __int64 time, bool complete);
};

// WriteValue -- appends a number to a message. The name is invented.
void WriteValue(Message *message, const int &value)
{
    *message << value;
}

// DescribeValue -- writes a number as text. The name is invented.
bool DescribeValue(const int &value, String *text)
{
    String::Format(text, L"%d", value);
    return true;
}

// DescribeValue -- writes a byte as text. The name is invented.
bool DescribeValue(const unsigned char &value, String *text)
{
    String::Format(text, L"%d", value);
    return true;
}

// WriteValue -- appends a truth value to a message. The name is invented.
void WriteValue(Message *message, const bool &value)
{
    *message << value;
}

// DescribeValue -- writes a truth value as text. The name is invented.
bool DescribeValue(const bool &value, String *text)
{
    String::Format(text, L"%d", value);
    return true;
}

// DescribeValue -- copies a text, an empty one when there is none. The name is invented.
bool DescribeValue(const String &value, String *text)
{
    String::Format(text, L"%s", value.GetText() ? value.GetText() : L"");
    return true;
}

// PlayerRepData::Describe -- writes one of the members as text. The name is invented.
bool PlayerRepData::Describe(NameQuery *member, String *text)
{
    if (member->GetName() == L"m_bCtrlInvertLook") {
        return DescribeValue(m_bCtrlInvertLook, text);
    }
    if (member->GetName() == L"m_bCtrlInvertLookSide") {
        return DescribeValue(m_bCtrlInvertLookSide, text);
    }
    if (member->GetName() == L"m_bCtrlVibration") {
        return DescribeValue(m_bCtrlVibration, text);
    }
    if (member->GetName() == L"m_bHasVoice") {
        return DescribeValue(m_bHasVoice, text);
    }
    if (member->GetName() == L"m_bHost") {
        return DescribeValue(m_bHost, text);
    }
    if (member->GetName() == L"m_bIsPaused") {
        return DescribeValue(m_bIsPaused, text);
    }
    if (member->GetName() == L"m_bLaunchGame") {
        return DescribeValue(m_bLaunchGame, text);
    }
    if (member->GetName() == L"m_bReady") {
        return DescribeValue(m_bReady, text);
    }
    if (member->GetName() == L"m_byCtrlAimingSensitivity") {
        return DescribeValue(m_byCtrlAimingSensitivity, text);
    }
    if (member->GetName() == L"m_byID") {
        return DescribeValue(m_byID, text);
    }
    if (member->GetName() == L"m_iPing") {
        return DescribeValue(m_iPing, text);
    }
    if (member->GetName() == L"m_iShaderPreCaching") {
        return DescribeValue(m_iShaderPreCaching, text);
    }
    if (member->GetName() == L"m_iViewportResX") {
        return DescribeValue(m_iViewportResX, text);
    }
    if (member->GetName() == L"m_iViewportResY") {
        return DescribeValue(m_iViewportResY, text);
    }
    if (member->GetName() == L"m_szAddress") {
        return DescribeValue(m_szAddress, text);
    }
    if (member->GetName() == L"m_szIdentity") {
        return DescribeValue(m_szIdentity, text);
    }
    if (member->GetName() == L"m_szName") {
        return DescribeValue(m_szName, text);
    }
    if (member->GetName() == L"m_wideScreen") {
        return DescribeValue(m_wideScreen, text);
    }
    return false;
}

// PlayerRepData::Write -- appends the members to a message. The name is invented.
void PlayerRepData::Write(Message *message, unsigned __int64, bool)
{
    int i;

    for (i = 0; i < 0x11; i++) {
        *message << m_statistics[i];
    }
    *message << m_bCtrlInvertLook;
    *message << m_bCtrlInvertLookSide;
    *message << m_bCtrlVibration;
    *message << m_bHasVoice;
    *message << m_bHost;
    *message << m_bIsPaused;
    *message << m_bLaunchGame;
    *message << m_bReady;
    for (i = 0; i < 0x14; i++) {
        *message << m_uc4c[i];
    }
    for (i = 0; i < 0x10; i++) {
        *message << m_uc60[i];
    }
    *message << m_byCtrlAimingSensitivity;
    *message << m_byID;
    *message << m_iPing;
    *message << m_iShaderPreCaching;
    *message << m_iViewportResX;
    *message << m_iViewportResY;
    *message << m_szAddress;
    *message << m_szIdentity;
    *message << m_szName;
    *message << m_wideScreen;
}

// PlayerRepMembers::~PlayerRepMembers -- gives the texts back.
PlayerRepMembers::~PlayerRepMembers()
{
}

// PlayerRepMembers::PlayerRepMembers -- starts with empty texts.
PlayerRepMembers::PlayerRepMembers()
{
}

// PlayerRepData::PlayerRepData -- starts with empty texts.
PlayerRepData::PlayerRepData()
{
}

// PlayerRepData::~PlayerRepData -- gives the texts back.
PlayerRepData::~PlayerRepData()
{
}

} // namespace Quazal
