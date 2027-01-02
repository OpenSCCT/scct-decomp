// keyed_checksum.cpp -- checksums that need a key, among them the keyed MD5 digest of RFC 2104
#include <string.h>

#include "checksum_algorithm.h"
#include "md5_digest.h"

namespace Quazal {

// KeyedChecksumAlgorithm::KeyedChecksumAlgorithm -- an algorithm without a key yet.
KeyedChecksumAlgorithm::KeyedChecksumAlgorithm(unsigned int minimum, unsigned int maximum)
    : m_minimum(minimum), m_maximum(maximum)
{
}

// KeyedChecksumAlgorithm::~KeyedChecksumAlgorithm -- releases the key.
KeyedChecksumAlgorithm::~KeyedChecksumAlgorithm()
{
}

// KeyedChecksumAlgorithm::SetKey -- false for a key of the wrong size. The name is invented.
bool KeyedChecksumAlgorithm::SetKey(const EncryptionKey &key)
{
    if (key.GetSize() >= m_minimum && key.GetSize() <= m_maximum) {
        m_key = key;
        OnKeyChange();
        return true;
    }
    return false;
}

// KeyedChecksumAlgorithm::IsKeyValid -- whether the key has a size that the algorithm takes. The name is invented.
bool KeyedChecksumAlgorithm::IsKeyValid() const
{
    return m_key.GetSize() >= m_minimum && m_key.GetSize() <= m_maximum;
}

// KeyedMD5Checksum::OnKeyChange -- makes the two blocks that go in front of the data. The name is invented.
void KeyedMD5Checksum::OnKeyChange()
{
    const unsigned char *key = m_key.GetData();
    int size = m_key.GetSize();
    if (size > BLOCK_SIZE) {
        MD5 md5;
        md5.update(key, size);
        md5.finalize();
        key = md5.GetDigest();
        size = MD5::DIGEST_SIZE;
    }
    memset(m_inner, 0, sizeof(m_inner));
    memset(m_outer, 0, sizeof(m_outer));
    memcpy(m_inner, key, size);
    memcpy(m_outer, key, size);
    for (int i = 0; i < BLOCK_SIZE; i++) {
        m_inner[i] ^= 0x36;
        m_outer[i] ^= 0x5c;
    }
}

// KeyedMD5Checksum::Compute -- a digest of the second block and of the digest of the first block and the data.
bool KeyedMD5Checksum::Compute(const Buffer *data, Buffer *digest)
{
    MD5 inner;
    inner.update(m_inner, BLOCK_SIZE);
    inner.update(data->GetData(), data->GetSize());
    inner.finalize();
    MD5 outer;
    outer.update(m_outer, BLOCK_SIZE);
    outer.update(inner.GetDigest(), MD5::DIGEST_SIZE);
    outer.finalize();
    digest->Append(outer.GetDigest(), MD5::DIGEST_SIZE, Buffer::AT_END);
    return true;
}

// KeyedMD5Checksum::GetDigestSize -- the name is invented.
unsigned char KeyedMD5Checksum::GetDigestSize()
{
    return MD5::DIGEST_SIZE;
}

} // namespace Quazal
