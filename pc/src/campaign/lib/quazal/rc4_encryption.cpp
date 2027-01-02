// rc4_encryption.cpp -- encrypts packets with the published RC4 algorithm
#include "critical_section_object.h"

#include <string.h>

#include "encryption_algorithm.h"

namespace Quazal {

// RC4Encryption::GetDefaultKey -- the key that is used until another one is set. The name is invented.
inline EncryptionKey RC4Encryption::GetDefaultKey()
{
    unsigned char key[5];
    key[0] = 'C';
    key[1] = 'D';
    key[2] = '&';
    key[3] = 'M';
    key[4] = 'L';
    return EncryptionKey(key, sizeof(key));
}

// RC4Encryption::Swap -- exchanges two bytes. The name is invented.
inline void RC4Encryption::Swap(unsigned char *left, unsigned char *right)
{
    unsigned char value = *left;
    *left = *right;
    *right = value;
}

// RC4Encryption::Reset -- goes back to the state that the key gives. The name is invented.
inline void RC4Encryption::Reset()
{
    m_x = m_y = 0;
    memcpy(m_state, m_start, sizeof(m_state));
}

// RC4Encryption::ScheduleKey -- mixes the key into the first state. The name is invented.
void RC4Encryption::ScheduleKey()
{
    unsigned int i;
    for (i = 0; i < STATE_SIZE; i++) {
        m_start[i] = (unsigned char)i;
    }
    m_x = m_y = 0;
    unsigned char keyIndex = 0;
    unsigned char j = 0;
    for (i = 0; i < STATE_SIZE; i++) {
        unsigned int size = m_key.GetSize();
        j = (unsigned char)((m_key.GetData()[keyIndex] + j + m_start[i]) % 256);
        Swap(&m_start[i], &m_start[j]);
        keyIndex = (unsigned char)((keyIndex + 1) % size);
    }
}

// RC4Encryption::RC4Encryption -- the algorithm with the default key.
RC4Encryption::RC4Encryption() : EncryptionAlgorithm(5, 0x40)
{
    m_pLock = new (L"RC4Encryption.cpp", 0x1a) CriticalSection;
    SetKey(GetDefaultKey());
}

// RC4Encryption::~RC4Encryption -- deletes the lock.
RC4Encryption::~RC4Encryption()
{
    delete m_pLock;
}

// RC4Encryption::OnKeyChange -- the name is invented.
void RC4Encryption::OnKeyChange()
{
    ScheduleKey();
}

// RC4Encryption::Apply -- encrypts or decrypts: both are the same. The name is invented.
void RC4Encryption::Apply(unsigned char *data, unsigned int size)
{
    ScopedLock lock(*m_pLock);
    if (m_key.GetSize() == 0) {
        return;
    }
    Reset();
    unsigned char x = m_x;
    unsigned char y = m_y;
    for (unsigned int i = 0; i < size; i++) {
        x = (unsigned char)((x + 1) % 256);
        y = (unsigned char)((y + m_state[x]) % 256);
        Swap(&m_state[x], &m_state[y]);
        data[i] ^= m_state[(unsigned char)((m_state[x] + m_state[y]) % 256)];
    }
    m_x = x;
    m_y = y;
}

// RC4Encryption::Encrypt -- the name is invented.
void RC4Encryption::Encrypt(unsigned char *data, unsigned int size)
{
    Apply(data, size);
}

// RC4Encryption::Decrypt -- the name is invented.
void RC4Encryption::Decrypt(unsigned char *data, unsigned int size)
{
    Apply(data, size);
}

// RC4Encryption::Encrypt -- encrypts in place.
int RC4Encryption::Encrypt(Buffer *data)
{
    unsigned char *bytes = data->GetData();
    unsigned int size = data->GetSize();
    Encrypt(bytes, size);
    return 0;
}

// RC4Encryption::Decrypt -- decrypts in place.
int RC4Encryption::Decrypt(Buffer *data)
{
    unsigned char *bytes = data->GetData();
    unsigned int size = data->GetSize();
    Decrypt(bytes, size);
    return 0;
}

// RC4Encryption::Encrypt -- encrypts a copy.
int RC4Encryption::Encrypt(const Buffer &plain, Buffer *encrypted)
{
    *encrypted = plain;
    Encrypt(encrypted);
    return 0;
}

// RC4Encryption::Decrypt -- decrypts a copy.
int RC4Encryption::Decrypt(const Buffer &encrypted, Buffer *plain)
{
    *plain = encrypted;
    Decrypt(plain);
    return 0;
}

} // namespace Quazal
