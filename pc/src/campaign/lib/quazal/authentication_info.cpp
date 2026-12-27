// authentication_info.cpp -- what a station that wants to join tells about its program
#include "authentication_info.h"

#include "library_version.h"
#include "obj_dup_protocol.h"

#include <stdio.h>

namespace Quazal {

// ObjDupProtocol::GetFlags -- the name is invented.
unsigned int ObjDupProtocol::GetFlags() const
{
    return m_flags;
}

// ObjDupProtocol::HasRequiredFlags -- whether all these flags are allowed. The name is invented.
bool ObjDupProtocol::HasRequiredFlags(unsigned int flags) const
{
    return (m_requiredFlags & flags) == flags;
}

// AuthenticationInfo::~AuthenticationInfo -- has nothing to do.
AuthenticationInfo::~AuthenticationInfo()
{
}

// AuthenticationInfo::SetVersion -- the name is invented.
void AuthenticationInfo::SetVersion(unsigned int version, unsigned int build)
{
    m_version = version;
    m_build = build;
}

// AuthenticationInfo::IgnoreVersion -- accepts every version from now on. The name is invented.
void AuthenticationInfo::IgnoreVersion()
{
    m_bComparesVersion = false;
}

// AuthenticationInfo::Read -- takes the values from a message.
void AuthenticationInfo::Read(Message *message, bool trace, String *text)
{
    message->Extract(&m_majorProtocol, 1);
    message->Extract(&m_minorProtocol, 1);
    message->Extract(&unk_02, 1);
    message->Extract(&m_version, 1);
    message->Extract(&m_build, 1);
    message->Extract(&m_checksum, 1);
    *message >> m_flags;
    if (trace) {
        wchar_t buffer[300];
        swprintf(buffer, L"Authentication info: %d,%d,%d,%d,%d,%d", m_majorProtocol, m_minorProtocol, unk_02,
            m_version, m_build, m_checksum);
        *text = buffer;
    }
}

// AuthenticationInfo::SetProgramName -- the name is invented.
void AuthenticationInfo::SetProgramName(const wchar_t *name)
{
    s_pProgramName = name;
}

// AuthenticationInfo::GetProgramName -- the name is invented.
const wchar_t *AuthenticationInfo::GetProgramName()
{
    return s_pProgramName;
}

// AuthenticationInfo::unk_4b7a70 -- does nothing.
void AuthenticationInfo::unk_4b7a70(int)
{
}

// AuthenticationInfo::HasFlag4 -- the name is invented.
bool AuthenticationInfo::HasFlag4() const
{
    return (m_flags & FLAG_4) != 0;
}

// AuthenticationInfo::AuthenticationInfo -- the values of this program.
AuthenticationInfo::AuthenticationInfo()
{
    m_majorProtocol = 2;
    m_minorProtocol = 2;
    LibraryVersion version;
    SetVersion(version.GetVersion(), version.GetBuild());
    unk_02 = 20;
    m_checksum = 0;
    m_bComparesVersion = true;
    m_flags = ObjDupProtocol::GetInstance()->GetFlags();
}

// AuthenticationInfo::SetChecksum -- takes the name of this program. The name is invented.
void AuthenticationInfo::SetChecksum()
{
    m_checksum = GetChecksum(s_pProgramName);
}

// AuthenticationInfo::Write -- puts the values into a message.
void AuthenticationInfo::Write(Message *message)
{
    m_checksum = GetChecksum(s_pProgramName);
    message->Append(&m_majorProtocol, 1);
    message->Append(&m_minorProtocol, 1);
    message->Append(&unk_02, 1);
    message->Append(&m_version, 1);
    message->Append(&m_build, 1);
    message->Append(&m_checksum, 1);
    *message << m_flags;
}

// AuthenticationInfo::Accepts -- whether a station with these values may join. The name is invented.
bool AuthenticationInfo::Accepts(const AuthenticationInfo *other)
{
    m_checksum = GetChecksum(s_pProgramName);
    if (m_bComparesVersion) {
        if (!m_majorProtocol == other->m_majorProtocol) {
            return false;
        }
        if (m_minorProtocol != other->m_minorProtocol || m_version != other->m_version
            || ((other->m_build ^ m_build) & 0xffff0000) != 0) {
            return false;
        }
    }
    if (!ObjDupProtocol::GetInstance()->HasRequiredFlags(other->m_flags)) {
        return false;
    }
    if ((other->m_flags & FLAG_ANY_PROGRAM) == 0 && m_checksum != other->m_checksum) {
        return false;
    }
    return true;
}

} // namespace Quazal
