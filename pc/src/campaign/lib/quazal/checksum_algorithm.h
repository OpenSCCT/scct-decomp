// checksum_algorithm.h -- how the Quazal Net-Z library makes the checksums of its packets
#ifndef CAMPAIGN_QUAZAL_CHECKSUM_ALGORITHM_H
#define CAMPAIGN_QUAZAL_CHECKSUM_ALGORITHM_H

#include "algorithm_base.h"
#include "buffer.h"
#include "encryption_key.h"

namespace Quazal {

class CallContext;
class CriticalSection;

// ChecksumAlgorithm.cpp names the class. The names of its members are invented.
class ChecksumAlgorithm : public AlgorithmBase {
public:
    ChecksumAlgorithm();                                                                    // 0x4dfec0
    virtual ~ChecksumAlgorithm();                                                           // slot 0: 0x4dfef0
    virtual bool Compute(const Buffer *data, Buffer *digest) = 0;                           // slot 1
    virtual bool IsAvailable() { return true; }                                             // slot 2: 0x4dfee0
    virtual unsigned char GetDigestSize() = 0;                                              // slot 3

    unsigned char SetSize(unsigned char size);                                              // 0x4dff00
    EncryptionKey DeriveKey(const Buffer &secret, unsigned int rounds);                     // 0x4dffa0
    EncryptionKey DeriveKey(const char *secret, unsigned int rounds);                       // 0x4e0040
    bool Append(Buffer *data);                                                              // 0x4e00c0
    bool Check(Buffer *data);                                                               // 0x4e0160

    static bool DeriveKey(CallContext *context, ChecksumAlgorithm *algorithm, const Buffer &secret,
        unsigned int rounds, EncryptionKey *key, unsigned int unused);                      // 0x4e0270
    static bool DeriveKey(CallContext *context, ChecksumAlgorithm *algorithm, const char *secret,
        unsigned int rounds, EncryptionKey *key, unsigned int unused);                      // 0x4e0380

private:
    void Shorten(Buffer *digest);                                                           // 0x4dff40

    unsigned char m_size;           // +0x08: how much of a digest is sent
};

// MD5Checksum.cpp names the class. The names of its members are invented.
class MD5Checksum : public ChecksumAlgorithm {
public:
    MD5Checksum();                                                                          // 0x4e0400
    virtual ~MD5Checksum();                                                                 // slot 0: 0x4e04c0
    virtual bool Compute(const Buffer *data, Buffer *digest);                               // slot 1: 0x4e0460
    virtual unsigned char GetDigestSize();                                                  // slot 3: 0x4e04b0

private:
    CriticalSection *m_pLock;       // +0x0c
};

// A checksum that only those can make who know a key. The names are invented.
class KeyedChecksumAlgorithm : public ChecksumAlgorithm {
public:
    KeyedChecksumAlgorithm(unsigned int minimum, unsigned int maximum);                     // 0x4ef9d0
    virtual ~KeyedChecksumAlgorithm();                                                      // slot 0: 0x4efa10
    virtual bool IsKeyValid() const;                                                        // slot 4: 0x4efa70
    virtual void OnKeyChange();                                                             // slot 5: 0x4efa00

    bool SetKey(const EncryptionKey &key);                                                  // 0x4efa30

protected:
    EncryptionKey m_key;            // +0x0c
    unsigned int m_minimum;         // +0x28: size of the key in bytes
    unsigned int m_maximum;         // +0x2c
};

// An MD5 digest of a key and the data, as RFC 2104 describes it. The name is invented.
class KeyedMD5Checksum : public KeyedChecksumAlgorithm {
public:
    enum { BLOCK_SIZE = 64 };

    KeyedMD5Checksum();                                                                     // 0x4efad0
    virtual ~KeyedMD5Checksum();                                                            // slot 0: 0x4efaf0
    virtual bool Compute(const Buffer *data, Buffer *digest);                               // slot 1: 0x4efbc0
    virtual unsigned char GetDigestSize();                                                  // slot 3: 0x4efc70
    virtual void OnKeyChange();                                                             // slot 5: 0x4efb00

private:
    unsigned char m_inner[BLOCK_SIZE + 1];      // +0x30
    unsigned char m_outer[BLOCK_SIZE + 1];      // +0x71
};

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_CHECKSUM_ALGORITHM_H
