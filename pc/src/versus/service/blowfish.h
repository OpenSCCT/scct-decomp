// blowfish.h -- the Blowfish block cipher of the Versus save files and messages
#ifndef VERSUS_SERVICE_BLOWFISH_H
#define VERSUS_SERVICE_BLOWFISH_H

#include "../build.h"
#include "../../unreal_types.h"

typedef unsigned short WORD;

enum {
    BLOWFISH_ROUNDS = 16,
    BLOWFISH_MAX_KEY = 72,          // more than this never reaches the round keys
    BLOWFISH_STRONG_KEY = 56        // 448 bits
};

// The expanded key. The name is invented.
struct FBlowfish {
    DWORD P[BLOWFISH_ROUNDS + 2];
    DWORD S[4][256];
};

extern const DWORD GBlowfishP[BLOWFISH_ROUNDS + 2];    // the digits of pi
extern const DWORD GBlowfishS[4][256];

// The names of the functions are invented.
void BlowfishEncryptBlock(FBlowfish *Cipher, DWORD *Left, DWORD *Right);
void BlowfishDecryptBlock(FBlowfish *Cipher, DWORD *Left, DWORD *Right);
void BlowfishInit(FBlowfish *Cipher, const BYTE *Key, INT KeyLen);
void BlowfishHashKey(BYTE *Key, INT KeyLen);
void BlowfishSetKey(FBlowfish *Cipher, const void *Key, INT KeyLen);
void BlowfishEncrypt(FBlowfish *Cipher, const BYTE *In, INT Length, BYTE *Out);
void BlowfishDecrypt(FBlowfish *Cipher, BYTE *Data, INT Length);

#endif // VERSUS_BLOWFISH_H
