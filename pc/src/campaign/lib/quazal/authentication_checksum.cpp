// authentication_checksum.cpp -- a number that stands for the name of the program
#include "authentication_info.h"

namespace Quazal {

// GetTextChecksum -- the sum of the letters. The name is invented.
inline unsigned int GetTextChecksum(const wchar_t *text)
{
    if (text == 0) {
        return 0;
    }
    unsigned int sum = 0;
    for (const wchar_t *c = text; *c != 0; ++c) {
        sum += *c;
    }
    return sum;
}

// AuthenticationInfo::SetChecksum -- takes the name of this program. The name is invented.
void AuthenticationInfo::SetChecksum()
{
    m_checksum = GetTextChecksum(s_pProgramName);
}

} // namespace Quazal
