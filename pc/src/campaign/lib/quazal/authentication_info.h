// authentication_info.h -- what a station that wants to join tells about its program
#ifndef CAMPAIGN_QUAZAL_AUTHENTICATION_INFO_H
#define CAMPAIGN_QUAZAL_AUTHENTICATION_INFO_H

#include "message.h"
#include "quazal_string.h"
#include "root_object.h"

namespace Quazal {

// A log line speaks of the authentication info. The names are invented.
class AuthenticationInfo : public RootObject {
public:
    enum {
        FLAG_ANY_PROGRAM = 2,
        FLAG_4 = 4
    };

    AuthenticationInfo();                                                               // 0x4b7a90
    ~AuthenticationInfo();                                                              // 0x4b7920

    void SetVersion(unsigned int version, unsigned int build);                          // 0x4b7930
    void IgnoreVersion();                                                               // 0x4b7950
    void Read(Message *message, bool trace, String *text);                              // 0x4b7960
    static void SetProgramName(const wchar_t *name);                                    // 0x4b7a20
    static const wchar_t *GetProgramName();                                             // 0x4b7a30

    // GetChecksum -- the sum of the characters of a text. The name is invented.
    static unsigned int GetChecksum(const wchar_t *text)                                // 0x4b7a40
    {
        const wchar_t *character = text;
        unsigned int sum = 0;
        if (character != 0) {
            while (*character != 0) {
                sum += *character;
                ++character;
            }
        }
        return sum;
    }

    void unk_4b7a70(int unread);                                                        // 0x4b7a70
    bool HasFlag4() const;                                                              // 0x4b7a80
    void SetChecksum();                                                                 // 0x4b7b00
    void Write(Message *message);                                                       // 0x4b7b40
    bool Accepts(const AuthenticationInfo *other);                                      // 0x4b7be0

private:
    unsigned char m_majorProtocol;  // +0x00
    unsigned char m_minorProtocol;  // +0x01
    unsigned char unk_02;           // +0x02
    unsigned int m_version;         // +0x04
    unsigned int m_build;           // +0x08
    unsigned int m_flags;           // +0x0c
    unsigned int m_checksum;        // +0x10: of the name of the program
    unsigned int unk_14;            // +0x14
    bool m_bComparesVersion;        // +0x18

    static const wchar_t *s_pProgramName;                                               // 0x111cd798
};

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_AUTHENTICATION_INFO_H
