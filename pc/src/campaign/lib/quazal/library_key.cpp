// library_key.cpp -- reads the key of a program that uses the library and compares it with the library
#include <stdlib.h>
#include <string.h>

#include "checksum_algorithm.h"
#include "encryption_algorithm.h"
#include "last_error.h"
#include "root_object.h"

// VIEW: a time of the system as Windows gives it, to be joined with platform_api.h
struct SystemTimeFields {
    unsigned short year;            // +0x00
    unsigned short month;           // +0x02
    unsigned short dayOfWeek;       // +0x04
    unsigned short day;             // +0x06
    unsigned short rest[4];         // +0x08: hour, minute, second and millisecond
};

extern "C" __declspec(dllimport) void __stdcall GetSystemTime(SystemTimeFields *time);

namespace Quazal {

// A key after its decryption. The names are invented.
struct DecodedKey {
    unsigned char unk_0[4];
    unsigned short product;         // +0x04: the format in the upper four bits
    unsigned char year;             // +0x06: after 2000
    unsigned char month;            // +0x07
    unsigned char day;              // +0x08
    unsigned char targets;          // +0x09: for which the date counts
    unsigned char features;         // +0x0a: one bit for each
    unsigned char checksum;         // +0x0b
};

// VIEW: what the key reads in LibraryVersion, to be joined with library_version.h. The names are invented.
class LibraryIdentity {
public:
    unsigned int GetBuild() const;                                                      // 0x4b77e0
    unsigned char GetTarget() const;                                                    // 0x4b7800
};

int GetKeyFormat();                                                                     // 0x4b7620

// VIEW: all of the class whose constructor is in product_key.cpp. The names are invented.
class LibraryKey : public RootObject {
public:
    enum {
        TEXT_LENGTH = 0x18,
        KEY_LENGTH = 12,
        ANY_PRODUCT = 0xe67c
    };
    enum Target {
        TARGET_1 = 1,
        TARGET_2 = 2,
        TARGET_4 = 4
    };

    virtual ~LibraryKey();

    bool IsChecksumValid(unsigned char computed, unsigned char stored);                 // 0x4c4410
    bool HasFeature(unsigned char features, int feature);                               // 0x4c4440
    bool IsPast(unsigned char year, unsigned char month, unsigned char day);            // 0x4c44c0
    bool IsForProduct(unsigned short product, unsigned int build);                      // 0x4c4530
    unsigned char Sum(const unsigned char *data, unsigned int size);                    // 0x4c4590
    unsigned char ReadLetter(char letter);                                              // 0x4c45b0
    unsigned char ReadByte(const char *text);                                           // 0x4c4600
    void Decode(unsigned char *key);                                                    // 0x4c4680
    void Decrypt(unsigned char *key, unsigned int size);                                // 0x4c46d0
    bool HasExpired(unsigned char target, unsigned char targets, unsigned char year, unsigned char month,
        unsigned char day);                                                             // 0x4c4770
    bool IsValid(const LibraryIdentity *library, int feature);                          // 0x4c47f0

private:
    char m_text[0x40];              // +0x04
};

// VIEW: MakeDefaultKey in checksum_algorithm.h. The name is invented.
inline EncryptionKey MakeKey(const char *secret, unsigned int rounds)
{
    MD5Checksum checksum;
    return checksum.DeriveKey(secret, rounds);
}

// LibraryKey::IsChecksumValid -- compares the two checksums. The name is invented.
bool LibraryKey::IsChecksumValid(unsigned char computed, unsigned char stored)
{
    if (computed != stored) {
        SignalError(0, 0, 0xe0000018, 0);
        return false;
    }
    return true;
}

// LibraryKey::HasFeature -- whether the key allows something. The name is invented.
bool LibraryKey::HasFeature(unsigned char features, int feature)
{
    switch (feature) {
    case 1:
        return (features & 1) != 0;
    case 0:
        return (features & 2) != 0;
    case 5:
        return (features & 4) != 0;
    case 2:
        return (features & 8) != 0;
    case 3:
        return (features & 0x10) != 0;
    }
    return false;
}

// LibraryKey::IsPast -- whether the day lies behind us. All zeros mean no day. The name is invented.
bool LibraryKey::IsPast(unsigned char year, unsigned char month, unsigned char day)
{
    if (year + month + day == 0) {
        return false;
    }
    SystemTimeFields now;
    GetSystemTime(&now);
    unsigned int today = ((((now.year - 2000) << 8) | now.month) << 8) | now.day;
    unsigned int last = (((year << 8) | month) << 8) | day;
    return last < today;
}

// LibraryKey::IsForProduct -- whether the key is for this build of the library. The name is invented.
bool LibraryKey::IsForProduct(unsigned short product, unsigned int build)
{
    if (product == ANY_PRODUCT) {
        return true;
    }
    unsigned short number = product & 0xfff;
    if ((product >> 12) != GetKeyFormat()) {
        SignalError(0, 0, 0xe0000018, 0);
        return false;
    }
    if (number != build && number != 0) {
        SignalError(0, 0, 0xe0000018, 0);
        return false;
    }
    return true;
}

// LibraryKey::Sum -- adds the bytes. The name is invented.
unsigned char LibraryKey::Sum(const unsigned char *data, unsigned int size)
{
    unsigned char sum = 0;
    for (unsigned int i = 0; i < size; i++) {
        sum += data[i];
    }
    return sum;
}

// LibraryKey::ReadLetter -- the value of a hexadecimal digit above 9. The name is invented.
unsigned char LibraryKey::ReadLetter(char letter)
{
    switch (letter) {
    case 'A':
        return 10;
    case 'B':
        return 11;
    case 'C':
        return 12;
    case 'D':
        return 13;
    case 'E':
        return 14;
    case 'F':
        return 15;
    }
    return 0;
}

// LibraryKey::ReadByte -- reads two hexadecimal digits. The name is invented.
unsigned char LibraryKey::ReadByte(const char *text)
{
    char digit[2];
    digit[1] = 0;
    strncpy(digit, text, 1);
    unsigned char value = (unsigned char)atoi(digit);
    if (value == 0) {
        value = ReadLetter(digit[0]);
    }
    unsigned char high = (unsigned char)(value << 4);
    strncpy(digit, text + 1, 1);
    value = (unsigned char)atoi(digit);
    if (value == 0) {
        value = ReadLetter(digit[0]);
    }
    high |= value;
    return high;
}

// LibraryKey::Decode -- reads the bytes of the key. The name is invented.
void LibraryKey::Decode(unsigned char *key)
{
    char pair[3];
    pair[2] = 0;
    for (unsigned int i = 0; i < KEY_LENGTH; i++) {
        strncpy(pair, m_text + i * 2, 2);
        key[i] = ReadByte(pair);
    }
}

// LibraryKey::Decrypt -- decrypts the bytes of the key. The name is invented.
void LibraryKey::Decrypt(unsigned char *key, unsigned int size)
{
    RC4Encryption encryption;
    EncryptionKey secret = MakeKey("KAKbFLfQ", 0x1020);
    encryption.SetKey(secret);
    encryption.Decrypt(key, size);
}

// LibraryKey::HasExpired -- whether the date of the key has passed for this target. The name is invented.
bool LibraryKey::HasExpired(unsigned char target, unsigned char targets, unsigned char year, unsigned char month,
    unsigned char day)
{
    bool isPast = IsPast(year, month, day);
    switch (target) {
    case TARGET_1:
        if ((targets & TARGET_1) && isPast) {
            SignalError(0, 0, 0xe0000011, 0);
            return true;
        }
        break;
    case TARGET_2:
        if ((targets & TARGET_2) && isPast) {
            SignalError(0, 0, 0xe0000011, 0);
            return true;
        }
        break;
    case TARGET_4:
        if ((targets & TARGET_4) && isPast) {
            SignalError(0, 0, 0xe0000011, 0);
            return true;
        }
        break;
    default:
        SignalError(0, 0, 0xe0000016, 0);
        return true;
    }
    return false;
}

// LibraryKey::IsValid -- whether the program may use the library. The name is invented.
bool LibraryKey::IsValid(const LibraryIdentity *library, int feature)
{
    DecodedKey key;
    memset(&key, 0, sizeof(key));
    if (strlen(m_text) != TEXT_LENGTH) {
        SignalError(0, 0, 0xe0000018, 0);
        return false;
    }
    Decode((unsigned char *)&key);
    Decrypt((unsigned char *)&key, sizeof(key));
    if (Sum((unsigned char *)&key, sizeof(key) - 1) != key.checksum) {
        SignalError(0, 0, 0xe0000018, 0);
        return false;
    }
    if (!IsForProduct(key.product, library->GetBuild() >> 16)) {
        return false;
    }
    if (HasExpired(library->GetTarget(), key.targets, key.year, key.month, key.day)) {
        return false;
    }
    return HasFeature(key.features, feature) ? true : false;
}

} // namespace Quazal
