// md5_digest.h -- the MD5 digest of the Quazal Net-Z library, from MD5.cpp
#ifndef CAMPAIGN_QUAZAL_MD5_DIGEST_H
#define CAMPAIGN_QUAZAL_MD5_DIGEST_H

#include <stdio.h>

// The texts name the class and its functions update, raw_digest and hex_digest. The other names follow RFC 1321,
// which describes the algorithm.
class MD5 {
public:
    MD5();                                                                                  // 0x4ead10
    MD5(FILE *file);                                                                        // 0x4eb8f0
    void update(const unsigned char *input, unsigned int length);                           // 0x4eb6f0
    void update(FILE *file);                                                                // 0x4eb7d0
    void finalize();                                                                        // 0x4eb840
    unsigned char *raw_digest();                                                            // 0x4ead40
    char *hex_digest();                                                                     // 0x4ead80
    const unsigned char *GetDigest() const { return m_digest; }                             // 0x4e03f0

    enum { DIGEST_SIZE = 16 };

private:
    void Init();                                                                            // 0x4eaa20
    void Transform(const unsigned char *block);                                             // 0x4eae00
    static void Encode(unsigned char *output, const unsigned int *input, unsigned int length);      // 0x4eaa50
    static void Decode(unsigned int *output, const unsigned char *input, unsigned int length);      // 0x4eaaa0
    static void Copy(unsigned char *output, const unsigned char *input, unsigned int length);       // 0x4eaaf0
    static void Fill(unsigned char *output, unsigned char value, unsigned int length);              // 0x4eab10

    static unsigned int RotateLeft(unsigned int value, unsigned int shift);                 // 0x4eab40
    static unsigned int F(unsigned int x, unsigned int y, unsigned int z);                  // 0x4eab60
    static unsigned int G(unsigned int x, unsigned int y, unsigned int z);                  // 0x4eab80
    static unsigned int H(unsigned int x, unsigned int y, unsigned int z);                  // 0x4eaba0
    static unsigned int I(unsigned int x, unsigned int y, unsigned int z);                  // 0x4eabb0
    static void StepF(unsigned int &a, unsigned int b, unsigned int c, unsigned int d, unsigned int word,
        unsigned int shift, unsigned int constant);                                         // 0x4eabd0
    static void StepG(unsigned int &a, unsigned int b, unsigned int c, unsigned int d, unsigned int word,
        unsigned int shift, unsigned int constant);                                         // 0x4eac20
    static void StepH(unsigned int &a, unsigned int b, unsigned int c, unsigned int d, unsigned int word,
        unsigned int shift, unsigned int constant);                                         // 0x4eac70
    static void StepI(unsigned int &a, unsigned int b, unsigned int c, unsigned int d, unsigned int word,
        unsigned int shift, unsigned int constant);                                         // 0x4eacc0

    unsigned int m_state[4];        // +0x00
    unsigned int m_count[2];        // +0x10: bits, the lower half first
    unsigned char m_buffer[64];     // +0x18
    unsigned char m_digest[16];     // +0x58
    bool m_bFinalized;              // +0x68
};

#endif // CAMPAIGN_QUAZAL_MD5_DIGEST_H
