// md5_checksum.cpp -- an MD5 digest as the checksum of a packet
#include "critical_section_object.h"

#include "checksum_algorithm.h"
#include "md5_digest.h"

namespace Quazal {

// MD5Checksum::MD5Checksum -- the algorithm with a lock that no function of it takes.
MD5Checksum::MD5Checksum()
{
    m_pLock = new (L"MD5Checksum.cpp", 0x18) CriticalSection;
}

// MD5Checksum::~MD5Checksum -- deletes the lock.
MD5Checksum::~MD5Checksum()
{
    delete m_pLock;
}

// MD5Checksum::Compute -- the 16 bytes of the digest. The name is invented.
bool MD5Checksum::Compute(const Buffer *data, Buffer *digest)
{
    MD5 md5;
    md5.update(data->GetData(), data->GetSize());
    md5.finalize();
    digest->Append(md5.GetDigest(), MD5::DIGEST_SIZE, Buffer::AT_END);
    return true;
}

// MD5Checksum::GetDigestSize -- the name is invented.
unsigned char MD5Checksum::GetDigestSize()
{
    return MD5::DIGEST_SIZE;
}

} // namespace Quazal
