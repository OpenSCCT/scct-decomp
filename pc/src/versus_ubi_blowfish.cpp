// versus_ubi_blowfish.cpp -- the Blowfish block cipher of the ubi.com online library
#include "versus_ubi_crypto.h"

#include <string.h>

// The digits of pi the cipher starts from, at 0x10c39b48 and 0x10c39b90.
extern unsigned long GUbiBlowfishP[CBlowFish::Rounds + 2];
extern unsigned long GUbiBlowfishS[CBlowFish::SBoxes][CBlowFish::SBoxSize];

// CBlowFish::CBlowFish: keeps a copy of the first subkeys and boxes.
CBlowFish::CBlowFish()
{
    int i;
    int j;

    for ( i = 0; i < Rounds + 2; i++ ) {
        InitialP[i] = GUbiBlowfishP[i];
    }
    for ( i = 0; i < SBoxes; i++ ) {
        for ( j = 0; j < SBoxSize; j++ ) {
            InitialS[i][j] = GUbiBlowfishS[i][j];
        }
    }
}

// CBlowFish::~CBlowFish: forgets the key.
CBlowFish::~CBlowFish()
{
    Clear();
}

// CBlowFish::Round: the round function.
unsigned long CBlowFish::Round( unsigned long Value )
{
    unsigned short D = (unsigned short)( Value & 0xff );
    Value >>= 8;
    unsigned short C = (unsigned short)( Value & 0xff );
    Value >>= 8;
    unsigned short B = (unsigned short)( Value & 0xff );
    Value >>= 8;
    unsigned short A = (unsigned short)( Value & 0xff );
    unsigned long Mixed = S[0][A] + S[1][B];

    Mixed = Mixed ^ S[2][C];
    Mixed = Mixed + S[3][D];
    return Mixed;
}

// CBlowFish::EncryptBlock: enciphers one block of two words.
void CBlowFish::EncryptBlock( unsigned long* Left, unsigned long* Right )
{
    unsigned long L = *Left;
    unsigned long R = *Right;
    unsigned long Swap;
    int i;

    for ( i = 0; i < Rounds; i++ ) {
        L = L ^ P[i];
        R = Round( L ) ^ R;
        Swap = L;
        L = R;
        R = Swap;
    }
    Swap = L;
    L = R;
    R = Swap;
    R = R ^ P[Rounds];
    L = L ^ P[Rounds + 1];
    *Left = L;
    *Right = R;
}

// CBlowFish::DecryptBlock: deciphers one block of two words.
void CBlowFish::DecryptBlock( unsigned long* Left, unsigned long* Right )
{
    unsigned long L = *Left;
    unsigned long R = *Right;
    unsigned long Swap;
    int i;

    for ( i = Rounds + 1; i > 1; i-- ) {
        L = L ^ P[i];
        R = Round( L ) ^ R;
        Swap = L;
        L = R;
        R = Swap;
    }
    Swap = L;
    L = R;
    R = Swap;
    R = R ^ P[1];
    L = L ^ P[0];
    *Left = L;
    *Right = R;
}

// CBlowFish::SetKey: expands a key into the subkeys and the boxes.
void CBlowFish::SetKey( const unsigned char* Key, unsigned int Length )
{
    int i;
    int j;
    int k;
    unsigned long Data;
    unsigned long L;
    unsigned long R;

    for ( i = 0; i < SBoxes; i++ ) {
        for ( j = 0; j < SBoxSize; j++ ) {
            S[i][j] = InitialS[i][j];
        }
    }
    j = 0;
    for ( i = 0; i < Rounds + 2; i++ ) {
        Data = 0;
        for ( k = 0; k < 4; k++ ) {
            Data = ( Data << 8 ) | Key[j];
            j = j + 1;
            if ( j >= Length ) {
                j = 0;
            }
        }
        P[i] = InitialP[i] ^ Data;
    }
    L = 0;
    R = 0;
    for ( i = 0; i < Rounds + 2; i += 2 ) {
        EncryptBlock( &L, &R );
        P[i] = L;
        P[i + 1] = R;
    }
    for ( i = 0; i < SBoxes; i++ ) {
        for ( j = 0; j < SBoxSize; j += 2 ) {
            EncryptBlock( &L, &R );
            S[i][j] = L;
            S[i][j + 1] = R;
        }
    }
}
