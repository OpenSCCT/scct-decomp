// encryption_algorithm.h -- how the Quazal Net-Z library encrypts its packets
#ifndef CAMPAIGN_QUAZAL_ENCRYPTION_ALGORITHM_H
#define CAMPAIGN_QUAZAL_ENCRYPTION_ALGORITHM_H

#include "algorithm_base.h"
#include "buffer.h"
#include "encryption_key.h"

namespace Quazal {

class CriticalSection;

// The name of the class follows from RC4Encryption.cpp. The names of its members are invented.
class EncryptionAlgorithm : public AlgorithmBase {
public:
    EncryptionAlgorithm(unsigned int minimum, unsigned int maximum);                        // 0x4e0cd0
    virtual ~EncryptionAlgorithm();                                                         // slot 0: 0x4e0d10
    virtual int Encrypt(const Buffer &plain, Buffer *encrypted) = 0;                        // slot 2
    virtual int Encrypt(Buffer *data);                                                      // slot 1: 0x4e0d70
    virtual int Decrypt(const Buffer &encrypted, Buffer *plain) = 0;                        // slot 4
    virtual int Decrypt(Buffer *data);                                                      // slot 3: 0x4e0dc0
    virtual bool GetErrorText(int error, wchar_t *text, unsigned int length);               // slot 5: 0x4e0e10
    virtual void OnKeyChange();                                                             // slot 6: 0x4e0d00

    bool SetKey(const EncryptionKey &key);                                                  // 0x4e0d30

protected:
    EncryptionKey m_key;            // +0x08
    unsigned int m_minimum;         // +0x24: size of the key in bytes
    unsigned int m_maximum;         // +0x28
};

// RC4Encryption.cpp names the class. The names of its members are invented.
class RC4Encryption : public EncryptionAlgorithm {
public:
    enum { STATE_SIZE = 256 };

    RC4Encryption();                                                                        // 0x4e1000
    virtual ~RC4Encryption();                                                               // slot 0: 0x4e1080
    virtual int Encrypt(Buffer *data);                                                      // slot 1: 0x4e1280
    virtual int Encrypt(const Buffer &plain, Buffer *encrypted);                            // slot 2: 0x4e0fa0
    virtual int Decrypt(Buffer *data);                                                      // slot 3: 0x4e12b0
    virtual int Decrypt(const Buffer &encrypted, Buffer *plain);                            // slot 4: 0x4e0fd0
    virtual void OnKeyChange();                                                             // slot 6: 0x4e10b0

    static EncryptionKey GetDefaultKey();                                                   // 0x4e0e80
    void Encrypt(unsigned char *data, unsigned int size);                                   // 0x4e1260
    void Decrypt(unsigned char *data, unsigned int size);                                   // 0x4e1270

private:
    void Swap(unsigned char *left, unsigned char *right);                                   // 0x4e0ec0
    void Reset();                                                                           // 0x4e0ee0
    void ScheduleKey();                                                                     // 0x4e0f10
    void Apply(unsigned char *data, unsigned int size);                                     // 0x4e10c0

    unsigned char m_start[STATE_SIZE];      // +0x2c: as the key leaves it
    unsigned char m_state[STATE_SIZE];      // +0x12c
    unsigned char m_x;                      // +0x22c
    unsigned char m_y;                      // +0x22d
    CriticalSection *m_pLock;               // +0x230
};

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_ENCRYPTION_ALGORITHM_H
