// Versus RTTI names this class and both allocator bases. Method names describe their SHA-1 operations.
#ifndef CAMPAIGN_UBI_SECURE_HASH_ALGORITHM_1_H
#define CAMPAIGN_UBI_SECURE_HASH_ALGORITHM_1_H

#include "cl_extalloc.h"

// SecureHashAlgorithm1: the SHA-1 digest.
class SecureHashAlgorithm1 : public clExtalloc_Override_Baseclass {
public:
    enum { DigestSize = 20 };

    SecureHashAlgorithm1();
    virtual ~SecureHashAlgorithm1();
    void Init();
    void Update(const unsigned char *Input, unsigned long Length);
    void Final(unsigned char *Digest);

private:
    union Block {
        enum { Size = 64 };
        unsigned char Bytes[Size];
        unsigned long Words[Size / sizeof(unsigned long)];
    };
    enum { BlockSize = sizeof(Block) };
    struct {
        unsigned long State[5];
        unsigned long Count[2];
        Block Buffer;
    } Context;

    void Transform(unsigned long *State, const unsigned long *Data);
    void ByteReverse(unsigned long *Data, unsigned long Length);
    void CopyDigest(unsigned char *Output, const unsigned long *Words, unsigned long Length);
};
#endif
