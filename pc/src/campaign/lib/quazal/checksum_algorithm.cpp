// checksum_algorithm.cpp -- appends and checks the checksum of a packet and makes keys from secrets
#include "checksum_algorithm.h"

#include <string.h>

#include "call_context.h"
#include "derive_key_job.h"
#include "job_scheduler.h"
#include "critical_section.h"

namespace Quazal {

// ChecksumAlgorithm::ChecksumAlgorithm -- an algorithm that sends the whole digest.
ChecksumAlgorithm::ChecksumAlgorithm() : m_size(0)
{
}

// ChecksumAlgorithm::~ChecksumAlgorithm -- nothing to release.
ChecksumAlgorithm::~ChecksumAlgorithm()
{
}

// ChecksumAlgorithm::SetSize -- how many bytes of a digest to send, 0 for all. The name is invented.
unsigned char ChecksumAlgorithm::SetSize(unsigned char size)
{
    m_size = size;
    if (size == 0) {
        m_size = GetDigestSize();
    }
    if (m_size > GetDigestSize()) {
        m_size = GetDigestSize();
    }
    return m_size;
}

// ChecksumAlgorithm::Shorten -- mixes the bytes that are not sent into the last one that is. The name is invented.
void ChecksumAlgorithm::Shorten(Buffer *digest)
{
    unsigned int i = m_size;
    unsigned int size = GetDigestSize();
    for (; i < size; i++) {
        (*digest)[m_size - 1] ^= (*digest)[i];
    }
    digest->SetSize(m_size);
}

// ChecksumAlgorithm::DeriveKey -- the digest of the digest and so on of a secret. The log names a job DeriveKey.
EncryptionKey ChecksumAlgorithm::DeriveKey(const Buffer &secret, unsigned int rounds)
{
    Buffer data(secret);
    for (unsigned int i = 0; i < rounds; i++) {
        Buffer digest(GetDigestSize());
        Compute(&data, &digest);
        data = digest;
    }
    return EncryptionKey(data.GetData(), data.GetSize());
}

// ChecksumAlgorithm::DeriveKey -- the same for a text.
EncryptionKey ChecksumAlgorithm::DeriveKey(const char *secret, unsigned int rounds)
{
    Buffer data(0x400);
    data.Append(secret, strlen(secret), Buffer::AT_END);
    return DeriveKey(data, rounds);
}

// ChecksumAlgorithm::Append -- puts the checksum behind the data. The name is invented.
bool ChecksumAlgorithm::Append(Buffer *data)
{
    if (!IsAvailable()) {
        return false;
    }
    if (m_size == 0) {
        m_size = GetDigestSize();
    }
    Buffer digest(GetDigestSize());
    Compute(data, &digest);
    if (m_size < GetDigestSize()) {
        Shorten(&digest);
    }
    data->Append(digest.GetData(), digest.GetSize(), Buffer::AT_END);
    return true;
}

// ChecksumAlgorithm::Check -- takes the checksum from the data and compares it. The name is invented.
bool ChecksumAlgorithm::Check(Buffer *data)
{
    if (!IsAvailable()) {
        return false;
    }
    if (m_size == 0) {
        m_size = GetDigestSize();
    }
    if (data->GetSize() < m_size) {
        return false;
    }
    Buffer received(0x400);
    data->SetSize(data->GetSize() - m_size);
    received.Append(data->GetData() + data->GetSize(), m_size, Buffer::AT_END);
    Buffer digest(GetDigestSize());
    Compute(data, &digest);
    if (m_size < GetDigestSize()) {
        Shorten(&digest);
    }
    if (received == digest) {
        return true;
    }
    return false;
}

// ChecksumAlgorithm::DeriveKey -- lets a job make the key. The job deletes the algorithm.
bool ChecksumAlgorithm::DeriveKey(CallContext *context, ChecksumAlgorithm *algorithm, const Buffer &secret,
    unsigned int rounds, EncryptionKey *key, unsigned int)
{
    ScopedLock lock(Scheduler::GetDispatchLock());
    if (!context->Begin()) {
        return false;
    }
    context->Register();
    Buffer data(secret);
    Scheduler::GetInstance()->Queue(new (L"ChecksumAlgorithm.cpp", 0xa1) JobDeriveKey(context->GetRegisterId(),
        algorithm, data, rounds, key), false);
    return true;
}

// ChecksumAlgorithm::DeriveKey -- the same for a text.
bool ChecksumAlgorithm::DeriveKey(CallContext *context, ChecksumAlgorithm *algorithm, const char *secret,
    unsigned int rounds, EncryptionKey *key, unsigned int unused)
{
    Buffer data(0x400);
    data.Append(secret, strlen(secret), Buffer::AT_END);
    return DeriveKey(context, algorithm, data, rounds, key, unused);
}

} // namespace Quazal
