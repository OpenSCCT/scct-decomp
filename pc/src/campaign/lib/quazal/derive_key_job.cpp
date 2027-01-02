// derive_key_job.cpp -- makes a key from a secret, a few rounds at a time
#include "derive_key_job.h"

#include "checksum_algorithm.h"
#include "encryption_key.h"
#include "job_scheduler.h"

namespace Quazal {

// JobDeriveKey::IsTimeOver -- whether the job has to let others run. The name is invented.
inline bool JobDeriveKey::IsTimeOver() const
{
    // FAKEMATCH: the last member of Job, which job_base.h keeps to itself
    return GetTimeLeft(*(const Time *)((const char *)this + 0x5c)) == 0;
}

// JobDeriveKey::JobDeriveKey -- a job that owns the algorithm and writes to a key of its caller.
JobDeriveKey::JobDeriveKey(unsigned int callId, ChecksumAlgorithm *algorithm, const Buffer &secret,
    unsigned int rounds, EncryptionKey *key)
    : Job(L"DeriveKey"), m_callId(callId), m_pAlgorithm(algorithm), m_data(0x400), m_round(0), m_rounds(rounds),
      m_pKey(key)
{
    m_data = secret;
}

// JobDeriveKey::~JobDeriveKey -- deletes the algorithm.
JobDeriveKey::~JobDeriveKey()
{
    delete m_pAlgorithm;
}

// JobDeriveKey::EndCall -- hands over the key if the call is still known. The name is invented.
void JobDeriveKey::EndCall(CallContext::State state, Result result, const EncryptionKey &key)
{
    CallContext *context = Core::GetInstance()->GetCallContextRegister()->Find(m_callId);
    if (context != 0) {
        *m_pKey = key;
        context->SetState(state, result, true);
    }
    SetState(Complete);
}

// JobDeriveKey::Prepare -- as many rounds as the time allows.
void JobDeriveKey::Prepare()
{
    while (m_round < m_rounds && !IsTimeOver()) {
        Buffer digest(m_pAlgorithm->GetDigestSize());
        m_pAlgorithm->Compute(&m_data, &digest);
        m_data = digest;
        ++m_round;
    }
    if (m_round == m_rounds) {
        EncryptionKey key(m_data.GetData(), m_data.GetSize());
        EndCall(CallContext::CallSuccess, Result(RESULT_SUCCESS), key);
    } else {
        SetState(Ready);
    }
}

} // namespace Quazal
