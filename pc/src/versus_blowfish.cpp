// versus_blowfish.cpp -- the Blowfish block cipher of the Versus save files and messages
#include "versus_blowfish.h"

extern "C" void *__cdecl _alloca(unsigned int Size);
extern "C" void *__cdecl memcpy(void *Dest, const void *Src, unsigned int Count);
#pragma intrinsic(memcpy)

inline void *appMemcpy(void *Dest, const void *Src, INT Count)
{
    return memcpy(Dest, Src, Count);
}

// The round function.
inline DWORD BlowfishRound(const FBlowfish *Cipher, DWORD Value)
{
    WORD D = (WORD)(Value & 0xff);
    Value >>= 8;
    WORD C = (WORD)(Value & 0xff);
    Value >>= 8;
    WORD B = (WORD)(Value & 0xff);
    Value >>= 8;
    WORD A = (WORD)(Value & 0xff);

    DWORD Mixed = Cipher->S[0][A] + Cipher->S[1][B];
    Mixed = Mixed ^ Cipher->S[2][C];
    Mixed = Mixed + Cipher->S[3][D];
    return Mixed;
}

// BlowfishEncryptBlock
void BlowfishEncryptBlock(FBlowfish *Cipher, DWORD *Left, DWORD *Right)
{
    DWORD L = *Left;
    DWORD R = *Right;
    DWORD Swap;
    for (INT Round = 0; Round < BLOWFISH_ROUNDS; ++Round) {
        L = L ^ Cipher->P[Round];
        R = BlowfishRound(Cipher, L) ^ R;
        Swap = L;
        L = R;
        R = Swap;
    }
    Swap = L;
    L = R;
    R = Swap;
    R = R ^ Cipher->P[BLOWFISH_ROUNDS];
    L = L ^ Cipher->P[BLOWFISH_ROUNDS + 1];
    *Left = L;
    *Right = R;
}

// BlowfishDecryptBlock
void BlowfishDecryptBlock(FBlowfish *Cipher, DWORD *Left, DWORD *Right)
{
    DWORD L = *Left;
    DWORD R = *Right;
    DWORD Swap;
    for (INT Round = BLOWFISH_ROUNDS + 1; Round > 1; --Round) {
        L = L ^ Cipher->P[Round];
        R = BlowfishRound(Cipher, L) ^ R;
        Swap = L;
        L = R;
        R = Swap;
    }
    Swap = L;
    L = R;
    R = Swap;
    R = R ^ Cipher->P[1];
    L = L ^ Cipher->P[0];
    *Left = L;
    *Right = R;
}

// BlowfishInit
void BlowfishInit(FBlowfish *Cipher, const BYTE *Key, INT KeyLen)
{
    memcpy(Cipher->S, GBlowfishS, sizeof(Cipher->S));

    INT KeyIndex = 0;
    INT i;
    for (i = 0; i < BLOWFISH_ROUNDS + 2; ++i) {
        DWORD Data = 0;
        for (INT k = 0; k < 4; ++k) {
            Data = (Data << 8) | Key[KeyIndex];
            KeyIndex = KeyIndex + 1;
            if (KeyIndex >= KeyLen)
                KeyIndex = 0;
        }
        Cipher->P[i] = GBlowfishP[i] ^ Data;
    }

    DWORD L = 0;
    DWORD R = 0;
    for (i = 0; i < BLOWFISH_ROUNDS + 2; i += 2) {
        BlowfishEncryptBlock(Cipher, &L, &R);
        Cipher->P[i] = L;
        Cipher->P[i + 1] = R;
    }
    for (i = 0; i < 4; ++i) {
        for (INT j = 0; j < 256; j += 2) {
            BlowfishEncryptBlock(Cipher, &L, &R);
            Cipher->S[i][j] = L;
            Cipher->S[i][j + 1] = R;
        }
    }
}

// BlowfishHashKey: encrypts the first 448 bits of a key with the key itself.
void BlowfishHashKey(BYTE *Key, INT KeyLen)
{
    FBlowfish Cipher;
    BlowfishInit(&Cipher, Key, KeyLen);
    DWORD L = *(DWORD *)Key;
    DWORD R = *(DWORD *)(Key + 4);
    for (INT i = 0; i < BLOWFISH_STRONG_KEY; i += 8) {
        BlowfishEncryptBlock(&Cipher, &L, &R);
        appMemcpy(Key + i, &L, sizeof(DWORD));
        appMemcpy(Key + i + 4, &R, sizeof(DWORD));
    }
}

// BlowfishSetKey
void BlowfishSetKey(FBlowfish *Cipher, const void *Key, INT KeyLen)
{
    if (KeyLen > BLOWFISH_MAX_KEY)
        KeyLen = BLOWFISH_MAX_KEY;
    BYTE *Hashed = (BYTE *)_alloca(KeyLen);
    memcpy(Hashed, Key, KeyLen);
    BlowfishHashKey(Hashed, KeyLen);
    BlowfishInit(Cipher, Hashed, BLOWFISH_STRONG_KEY);
}

// BlowfishEncrypt: whole blocks are enciphered, the rest is masked with the bytes before it.
void BlowfishEncrypt(FBlowfish *Cipher, const BYTE *In, INT Length, BYTE *Out)
{
    INT i = 0;
    INT Whole = Length & ~7;
    if ((Length & ~7) > 0) {
        for (; i < Whole; i += 8) {
            DWORD L, R;
            appMemcpy(&L, In + i, sizeof(DWORD));
            appMemcpy(&R, In + i + 4, sizeof(DWORD));
            BlowfishEncryptBlock(Cipher, &L, &R);
            appMemcpy(Out + i, &L, sizeof(DWORD));
            appMemcpy(Out + i + 4, &R, sizeof(DWORD));
        }
    } else {
        memcpy(Out, In, Length);
        In = (const BYTE *)Cipher;
    }
    for (INT Mask = 0; i < Length; ++i, ++Mask)
        Out[i] = In[i] ^ Out[Mask];
}

// BlowfishDecrypt
void BlowfishDecrypt(FBlowfish *Cipher, BYTE *Data, INT Length)
{
    INT Whole = Length & ~7;
    const BYTE *Mask = Data;
    if (!Whole)
        Mask = (const BYTE *)Cipher;
    INT i;
    for (i = Whole; i < Length; ++i)
        Data[i] ^= Mask[i - Whole];
    for (i = 0; i < Whole; i += 8) {
        DWORD L = *(DWORD *)(Data + i);
        DWORD R = *(DWORD *)(Data + i + 4);
        BlowfishDecryptBlock(Cipher, &L, &R);
        *(DWORD *)(Data + i) = L;
        *(DWORD *)(Data + i + 4) = R;
    }
}

// Scaffolding for the link, not part of the unit.
void Driver_blowfish(FBlowfish *Ciphers, const BYTE **In, BYTE **Out, INT *Lengths)
{
    BlowfishSetKey(&Ciphers[0], In[0], Lengths[0]);
    BlowfishSetKey(&Ciphers[1], In[1], Lengths[1]);
    BlowfishEncrypt(&Ciphers[0], In[0], Lengths[0], Out[0]);
    BlowfishEncrypt(&Ciphers[1], In[1], Lengths[1], Out[1]);
    BlowfishDecrypt(&Ciphers[0], Out[0], Lengths[0]);
    BlowfishDecrypt(&Ciphers[1], Out[1], Lengths[1]);
}
