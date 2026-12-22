// versus_blowfish.h -- the Blowfish block cipher of the Versus save files and messages
#ifndef VERSUS_BLOWFISH_H
#define VERSUS_BLOWFISH_H

typedef int INT;
typedef unsigned long DWORD;
typedef unsigned short WORD;
typedef unsigned char BYTE;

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
