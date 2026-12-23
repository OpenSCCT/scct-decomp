#include "versus_md5.h"

extern "C" void *__cdecl memcpy(void *, const void *, unsigned int);
extern "C" void *__cdecl memset(void *, int, unsigned int);
#pragma intrinsic(memcpy, memset)

static unsigned char Padding[64] = {0x80};

MD5::MD5()
{
    Init();
}

void MD5::Init()
{
    Finalized = false;
    Count[0] = 0;
    Count[1] = 0;
    memset(Buffer, 0, sizeof(Buffer));
    memset(Digest, 0, sizeof(Digest));
    State[0] = 0x67452301;
    State[1] = 0xefcdab89;
    State[2] = 0x98badcfe;
    State[3] = 0x10325476;
}

void MD5::Update(const unsigned char *Input, unsigned long Length)
{
    if (Finalized)
        return;

    unsigned long Used = (Count[0] >> 3) & (BlockSize - 1);
    if ((Count[0] += Length << 3) < (Length << 3))
        ++Count[1];
    Count[1] += Length >> 29;

    unsigned long Free = BlockSize - Used;
    unsigned long Consumed;
    if (Length >= Free) {
        memcpy(Buffer + Used, Input, Free);
        Transform(Buffer);
        for (Consumed = Free; Consumed + BlockSize - 1 < Length; Consumed += BlockSize)
            Transform(Input + Consumed);
        Used = 0;
    } else {
        Consumed = 0;
    }
    memcpy(Buffer + Used, Input + Consumed, Length - Consumed);
}

void MD5::Final(unsigned char *Output)
{
    if (Finalized)
        return;

    unsigned char LengthBytes[8];
    Encode(LengthBytes, Count, sizeof(LengthBytes));
    unsigned long Used = (Count[0] >> 3) & (BlockSize - 1);
    unsigned long PaddingLength = (Used < 56) ? (56 - Used) : (120 - Used);
    Update(Padding, PaddingLength);
    Update(LengthBytes, sizeof(LengthBytes));
    Encode(Digest, State, DigestSize);
    Finalized = true;
    memcpy(Output, Digest, DigestSize);
    // The retail finalizer clears the first byte of each internal byte array.
    memset(Buffer, 0, sizeof(*Buffer));
    memset(Digest, 0, sizeof(*Digest));
}

void __stdcall MD5::Encode(unsigned char *Output, const unsigned long *Input, unsigned long Length)
{
    for (unsigned long Word = 0, Byte = 0; Byte < Length; ++Word, Byte += 4) {
        Output[Byte] = (unsigned char)(Input[Word] & 0xff);
        Output[Byte + 1] = (unsigned char)((Input[Word] >> 8) & 0xff);
        Output[Byte + 2] = (unsigned char)((Input[Word] >> 16) & 0xff);
        Output[Byte + 3] = (unsigned char)((Input[Word] >> 24) & 0xff);
    }
}

void __stdcall MD5::Decode(unsigned long *Output, const unsigned char *Input, unsigned long Length)
{
    for (unsigned long Word = 0, Byte = 0; Byte < Length; ++Word, Byte += 4) {
        Output[Word] = (unsigned long)Input[Byte] |
                       ((unsigned long)Input[Byte + 1] << 8) |
                       ((unsigned long)Input[Byte + 2] << 16) |
                       ((unsigned long)Input[Byte + 3] << 24);
    }
}
