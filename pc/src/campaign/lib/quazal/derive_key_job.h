// derive_key_job.h -- the job that makes a key from a secret, a few rounds at a time
#ifndef CAMPAIGN_QUAZAL_DERIVE_KEY_JOB_H
#define CAMPAIGN_QUAZAL_DERIVE_KEY_JOB_H

#include "buffer.h"
#include "call_context.h"
#include "job_base.h"

namespace Quazal {

class ChecksumAlgorithm;
class EncryptionKey;

#pragma pack(push, 4)

// The name of the class follows the job's name in the log. The names of its members are invented.
class JobDeriveKey : public Job {
public:
    JobDeriveKey(unsigned int callId, ChecksumAlgorithm *algorithm, const Buffer &secret, unsigned int rounds,
        EncryptionKey *key);                                                                // 0x4ea7b0
    virtual ~JobDeriveKey();                                                                // slot 0: 0x4ea830
    virtual void Prepare();                                                                 // slot 3: 0x4ea920

private:
    bool IsTimeOver() const;                                                                // 0x4ea790
    void EndCall(CallContext::State state, Result result, const EncryptionKey &key);        // 0x4ea8a0

    unsigned int m_callId;          // +0x64
    ChecksumAlgorithm *m_pAlgorithm;    // +0x68
    Buffer m_data;                  // +0x6c
    unsigned int m_round;           // +0x80
    unsigned int m_rounds;          // +0x84
    EncryptionKey *m_pKey;          // +0x88
};

#pragma pack(pop)

// GetTimeLeft -- how many milliseconds it is until then. The name is invented.
unsigned int GetTimeLeft(Time deadline);                                                    // 0x496320

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_DERIVE_KEY_JOB_H
