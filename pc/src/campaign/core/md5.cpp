// md5.cpp -- the MD5 digest of a piece of memory, after the published algorithm (RFC 1321)
#include "md5.h"
#include "app_memory.h"

// The byte 0x80 and zeros that fill up the last block
static BYTE Padding[64] = { 0x80 };

// The four ways to mix three words, and one step of each round. Rotates left by Shift bits.
#define ROTATE_LEFT(Value, Shift) (((Value) << (Shift)) | ((Value) >> (32 - (Shift))))
#define F(X, Y, Z) (((X) & (Y)) | (~(X) & (Z)))
#define G(X, Y, Z) (((X) & (Z)) | ((Y) & ~(Z)))
#define H(X, Y, Z) ((X) ^ (Y) ^ (Z))
#define I(X, Y, Z) ((Y) ^ ((X) | ~(Z)))
#define STEP(Mix, A, B, C, D, Word, Shift, Constant) \
    { \
        (A) += Mix((B), (C), (D)) + (Word) + (DWORD)(Constant); \
        (A) = ROTATE_LEFT((A), (Shift)); \
        (A) += (B); \
    }
#define FF(A, B, C, D, Word, Shift, Constant) STEP(F, A, B, C, D, Word, Shift, Constant)
#define GG(A, B, C, D, Word, Shift, Constant) STEP(G, A, B, C, D, Word, Shift, Constant)
#define HH(A, B, C, D, Word, Shift, Constant) STEP(H, A, B, C, D, Word, Shift, Constant)
#define II(A, B, C, D, Word, Shift, Constant) STEP(I, A, B, C, D, Word, Shift, Constant)

// appMD5Init: the state before the first byte. The name is invented.
void appMD5Init(FMD5Context *Context)
{
    Context->Count[0] = Context->Count[1] = 0;
    Context->State[0] = 0x67452301;
    Context->State[1] = 0xefcdab89;
    Context->State[2] = 0x98badcfe;
    Context->State[3] = 0x10325476;
}

// appMD5Encode: writes words as bytes, the lowest first. The name is invented.
void appMD5Encode(BYTE *Output, const DWORD *Input, INT Len)
{
    for (INT i = 0, j = 0; j < Len; i++, j += 4) {
        Output[j] = (BYTE)(Input[i] & 0xff);
        Output[j + 1] = (BYTE)((Input[i] >> 8) & 0xff);
        Output[j + 2] = (BYTE)((Input[i] >> 16) & 0xff);
        Output[j + 3] = (BYTE)((Input[i] >> 24) & 0xff);
    }
}

// appMD5Decode: reads words from bytes, the lowest first. The name is invented.
void appMD5Decode(DWORD *Output, const BYTE *Input, INT Len)
{
    for (INT i = 0, j = 0; j < Len; i++, j += 4)
        Output[i] = (DWORD)Input[j] | ((DWORD)Input[j + 1] << 8) | ((DWORD)Input[j + 2] << 16)
            | ((DWORD)Input[j + 3] << 24);
}

// appMD5Transform: takes a block of 64 bytes into the state. The name is invented.
void appMD5Transform(DWORD *State, const BYTE *Block)
{
    DWORD A = State[0];
    DWORD B = State[1];
    DWORD C = State[2];
    DWORD D = State[3];
    DWORD Words[16];
    appMD5Decode(Words, Block, 64);

    // Round 1
    FF(A, B, C, D, Words[0], 7, 0xd76aa478);
    FF(D, A, B, C, Words[1], 12, 0xe8c7b756);
    FF(C, D, A, B, Words[2], 17, 0x242070db);
    FF(B, C, D, A, Words[3], 22, 0xc1bdceee);
    FF(A, B, C, D, Words[4], 7, 0xf57c0faf);
    FF(D, A, B, C, Words[5], 12, 0x4787c62a);
    FF(C, D, A, B, Words[6], 17, 0xa8304613);
    FF(B, C, D, A, Words[7], 22, 0xfd469501);
    FF(A, B, C, D, Words[8], 7, 0x698098d8);
    FF(D, A, B, C, Words[9], 12, 0x8b44f7af);
    FF(C, D, A, B, Words[10], 17, 0xffff5bb1);
    FF(B, C, D, A, Words[11], 22, 0x895cd7be);
    FF(A, B, C, D, Words[12], 7, 0x6b901122);
    FF(D, A, B, C, Words[13], 12, 0xfd987193);
    FF(C, D, A, B, Words[14], 17, 0xa679438e);
    FF(B, C, D, A, Words[15], 22, 0x49b40821);

    // Round 2
    GG(A, B, C, D, Words[1], 5, 0xf61e2562);
    GG(D, A, B, C, Words[6], 9, 0xc040b340);
    GG(C, D, A, B, Words[11], 14, 0x265e5a51);
    GG(B, C, D, A, Words[0], 20, 0xe9b6c7aa);
    GG(A, B, C, D, Words[5], 5, 0xd62f105d);
    GG(D, A, B, C, Words[10], 9, 0x02441453);
    GG(C, D, A, B, Words[15], 14, 0xd8a1e681);
    GG(B, C, D, A, Words[4], 20, 0xe7d3fbc8);
    GG(A, B, C, D, Words[9], 5, 0x21e1cde6);
    GG(D, A, B, C, Words[14], 9, 0xc33707d6);
    GG(C, D, A, B, Words[3], 14, 0xf4d50d87);
    GG(B, C, D, A, Words[8], 20, 0x455a14ed);
    GG(A, B, C, D, Words[13], 5, 0xa9e3e905);
    GG(D, A, B, C, Words[2], 9, 0xfcefa3f8);
    GG(C, D, A, B, Words[7], 14, 0x676f02d9);
    GG(B, C, D, A, Words[12], 20, 0x8d2a4c8a);

    // Round 3
    HH(A, B, C, D, Words[5], 4, 0xfffa3942);
    HH(D, A, B, C, Words[8], 11, 0x8771f681);
    HH(C, D, A, B, Words[11], 16, 0x6d9d6122);
    HH(B, C, D, A, Words[14], 23, 0xfde5380c);
    HH(A, B, C, D, Words[1], 4, 0xa4beea44);
    HH(D, A, B, C, Words[4], 11, 0x4bdecfa9);
    HH(C, D, A, B, Words[7], 16, 0xf6bb4b60);
    HH(B, C, D, A, Words[10], 23, 0xbebfbc70);
    HH(A, B, C, D, Words[13], 4, 0x289b7ec6);
    HH(D, A, B, C, Words[0], 11, 0xeaa127fa);
    HH(C, D, A, B, Words[3], 16, 0xd4ef3085);
    HH(B, C, D, A, Words[6], 23, 0x04881d05);
    HH(A, B, C, D, Words[9], 4, 0xd9d4d039);
    HH(D, A, B, C, Words[12], 11, 0xe6db99e5);
    HH(C, D, A, B, Words[15], 16, 0x1fa27cf8);
    HH(B, C, D, A, Words[2], 23, 0xc4ac5665);

    // Round 4
    II(A, B, C, D, Words[0], 6, 0xf4292244);
    II(D, A, B, C, Words[7], 10, 0x432aff97);
    II(C, D, A, B, Words[14], 15, 0xab9423a7);
    II(B, C, D, A, Words[5], 21, 0xfc93a039);
    II(A, B, C, D, Words[12], 6, 0x655b59c3);
    II(D, A, B, C, Words[3], 10, 0x8f0ccc92);
    II(C, D, A, B, Words[10], 15, 0xffeff47d);
    II(B, C, D, A, Words[1], 21, 0x85845dd1);
    II(A, B, C, D, Words[8], 6, 0x6fa87e4f);
    II(D, A, B, C, Words[15], 10, 0xfe2ce6e0);
    II(C, D, A, B, Words[6], 15, 0xa3014314);
    II(B, C, D, A, Words[13], 21, 0x4e0811a1);
    II(A, B, C, D, Words[4], 6, 0xf7537e82);
    II(D, A, B, C, Words[11], 10, 0xbd3af235);
    II(C, D, A, B, Words[2], 15, 0x2ad7d2bb);
    II(B, C, D, A, Words[9], 21, 0xeb86d391);

    State[0] += A;
    State[1] += B;
    State[2] += C;
    State[3] += D;

    appMemset(Words, 0, sizeof(Words));
}

// appMD5Update: takes InputLen bytes into the digest. The name is invented.
void appMD5Update(FMD5Context *Context, const BYTE *Input, INT InputLen)
{
    INT Index = (INT)((Context->Count[0] >> 3) & 0x3f);
    if ((Context->Count[0] += ((DWORD)InputLen << 3)) < ((DWORD)InputLen << 3))
        Context->Count[1]++;
    Context->Count[1] += ((DWORD)InputLen >> 29);

    INT PartLen = 64 - Index;
    INT i;
    if (InputLen >= PartLen) {
        appMemcpy(&Context->Buffer[Index], Input, PartLen);
        appMD5Transform(Context->State, Context->Buffer);
        for (i = PartLen; i + 63 < InputLen; i += 64)
            appMD5Transform(Context->State, &Input[i]);
        Index = 0;
    } else {
        i = 0;
    }
    appMemcpy(&Context->Buffer[Index], &Input[i], InputLen - i);
}

// appMD5Final: closes the digest, writes its 16 bytes and clears the state. The name is invented.
void appMD5Final(BYTE *Digest, FMD5Context *Context)
{
    BYTE Bits[8];
    appMD5Encode(Bits, Context->Count, 8);
    INT Index = (INT)((Context->Count[0] >> 3) & 0x3f);
    INT PadLen = Index < 56 ? 56 - Index : 120 - Index;
    appMD5Update(Context, Padding, PadLen);
    appMD5Update(Context, Bits, 8);
    appMD5Encode(Digest, Context->State, 16);
    appMemset(Context, 0, sizeof(*Context));
}
