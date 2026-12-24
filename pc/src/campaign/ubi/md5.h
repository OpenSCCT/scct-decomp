#ifndef CAMPAIGN_UBI_MD5_H
#define CAMPAIGN_UBI_MD5_H

#include "cl_extalloc.h"

// MD5: the MD5 digest. The class name and its base are in the type information; the names of the
// members are invented.
class MD5 : public clExtalloc_Override_Baseclass {
public:
    enum { BlockSize = 64, DigestSize = 16 };

    MD5();
    virtual ~MD5();
    void Init();
    void Update(const unsigned char *Input, unsigned long Length);
    void Final(unsigned char *Output);

private:
    unsigned long State[4];
    unsigned long Count[2];
    unsigned char Buffer[BlockSize];
    unsigned char Digest[DigestSize];
    bool Finalized;

    void Transform(const unsigned char *Block);
    static void __stdcall Encode(unsigned char *Output, const unsigned long *Input,
        unsigned long Length);
    static void __stdcall Decode(unsigned long *Output, const unsigned char *Input,
        unsigned long Length);
    static inline void __stdcall II(unsigned long &A, unsigned long B, unsigned long C,
        unsigned long D, unsigned long Word, unsigned long Shift, unsigned long Constant);
};
#endif
