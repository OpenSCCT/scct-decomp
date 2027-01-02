// encryption_algorithm.cpp -- what the encryption algorithms have in common
#include "encryption_algorithm.h"

#include <wchar.h>

namespace Quazal {

// EncryptionAlgorithm::EncryptionAlgorithm -- an algorithm without a key yet.
EncryptionAlgorithm::EncryptionAlgorithm(unsigned int minimum, unsigned int maximum)
    : m_minimum(minimum), m_maximum(maximum)
{
}

// EncryptionAlgorithm::~EncryptionAlgorithm -- releases the key.
EncryptionAlgorithm::~EncryptionAlgorithm()
{
}

// EncryptionAlgorithm::SetKey -- false for a key of the wrong size. The name is invented.
bool EncryptionAlgorithm::SetKey(const EncryptionKey &key)
{
    if (key.GetSize() >= m_minimum && key.GetSize() <= m_maximum) {
        m_key = key;
        OnKeyChange();
        return true;
    }
    return false;
}

// EncryptionAlgorithm::Encrypt -- encrypts in place by way of a second buffer. The name is invented.
int EncryptionAlgorithm::Encrypt(Buffer *data)
{
    Buffer encrypted(0x400);
    int error = Encrypt(*data, &encrypted);
    if (error == 0) {
        *data = encrypted;
    }
    return error;
}

// EncryptionAlgorithm::Decrypt -- decrypts in place by way of a second buffer. The name is invented.
int EncryptionAlgorithm::Decrypt(Buffer *data)
{
    Buffer plain(0x400);
    int error = Decrypt(*data, &plain);
    if (error == 0) {
        *data = plain;
    }
    return error;
}

// EncryptionAlgorithm::GetErrorText -- the same text for every error. The name is invented.
bool EncryptionAlgorithm::GetErrorText(int, wchar_t *text, unsigned int length)
{
    if (wcslen(L"Encryption Error") >= length) {
        return false;
    }
    wcscpy(text, L"Encryption Error");
    return true;
}

} // namespace Quazal
