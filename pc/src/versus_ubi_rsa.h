// versus_ubi_rsa.h -- the RSA cipher of the ubi.com online library
//
// RSA, PKCModule_RSA and PKCAlgorithm are names from the run-time type information of the image.
// Every other name is invented; the offsets and the sizes are the binary's.

#ifndef VERSUS_UBI_RSA_H
#define VERSUS_UBI_RSA_H

#include "versus_ubi_crypto.h"
#include "versus_ubi_big_number.h"
#include "versus_ubi_rsa_keys.h"

enum {
    RSA_MIN_BITS = 508,
    RSA_MAX_BITS = 1024,
    RSA_MAX_PRIME_BYTES = 64,
    RSA_PADDING = 11,               // bytes a block needs beside the data
    RSA_MAX_DIGITS = 33             // the digits of a modulus and one more
};

// UbiRandomState: a generator of random bytes that first has to be fed with random data.
struct UbiRandomState {
    unsigned int BytesNeeded;
    unsigned char State[16];
    unsigned int OutputAvailable;
    unsigned char Output[16];
};

struct UbiRsaPrivateKey {
    unsigned int Bits;
    unsigned char Modulus[RSA_MAX_BYTES];
    unsigned char PublicExponent[RSA_MAX_BYTES];
    unsigned char Exponent[RSA_MAX_BYTES];
    unsigned char Prime[2][RSA_MAX_PRIME_BYTES];
    unsigned char PrimeExponent[2][RSA_MAX_PRIME_BYTES];
    unsigned char Coefficient[RSA_MAX_PRIME_BYTES];
};

// What a new pair of keys is to look like.
struct UbiRsaKeyRequest {
    unsigned int Bits;
    int bLargeExponent;             // 65537 in place of 3
};

class RSA : public clExtalloc_Override_Baseclass {
public:
    RSA();
    unsigned char GenerateKeys( UbiRsaPublicKey* PublicKey, UbiRsaPrivateKey* PrivateKey,
        UbiRsaKeyRequest* Request, UbiRandomState* Random );
    bool PublicEncrypt( const unsigned char* Data, unsigned int Size, unsigned char* Output,
        unsigned int* OutputSize, UbiRsaPublicKey* Key, UbiRandomState* Random );
    bool PrivateEncrypt( const unsigned char* Data, unsigned int Size, unsigned char* Output,
        unsigned int* OutputSize, UbiRsaPrivateKey* Key );
    bool PublicDecrypt( const unsigned char* Data, unsigned int Size, unsigned char* Output,
        unsigned int* OutputSize, UbiRsaPublicKey* Key );
    bool PrivateDecrypt( const unsigned char* Data, unsigned int Size, unsigned char* Output,
        unsigned int* OutputSize, UbiRsaPrivateKey* Key );
    int InitRandom( UbiRandomState* Random );
    int AddRandom( UbiRandomState* Random, const unsigned char* Data, unsigned int Size );
    int ClearRandom( UbiRandomState* Random );
    int GetRandomBytesNeeded( unsigned int* BytesNeeded, UbiRandomState* Random );

private:
    int RandomBytes( unsigned char* Output, unsigned int Size, UbiRandomState* Random );
    int RandomNumber( unsigned long* Output, unsigned int Digits, UbiRandomState* Random );
    void FindPrime( unsigned long* Output, unsigned int Bits, const unsigned long* Start,
        unsigned int Digits, const unsigned long* Exponent, unsigned int ExponentDigits );
    int IsUsablePrime( const unsigned long* Number, unsigned int Digits,
        const unsigned long* Exponent, unsigned int ExponentDigits );
    int IsProbablePrime( const unsigned long* Number, unsigned int Digits );
    int HasSmallFactor( const unsigned long* Number, unsigned int Digits );
    int PassesFermatTest( const unsigned long* Number, unsigned int Digits );
    int IsRelativelyPrime( const unsigned long* A, unsigned int ADigits, const unsigned long* B,
        unsigned int BDigits );
    bool PublicBlock( unsigned char* Output, unsigned int* OutputSize,
        const unsigned char* Input, unsigned int InputSize, UbiRsaPublicKey* Key );
    bool PrivateBlock( unsigned char* Output, unsigned int* OutputSize,
        const unsigned char* Input, unsigned int InputSize, UbiRsaPrivateKey* Key );

    UbiBigNumber Math;
};

// PKCAlgorithm: a cipher with a public and a private key behind a common interface.
class PKCAlgorithm : public clExtalloc_Override_Baseclass {
public:
    enum Kind { Rsa };

    PKCAlgorithm( Kind InKind )
        : Type( InKind )
    {
    }

    virtual unsigned char GenerateKeys( UbiRsaPublicKey* PublicKey, UbiRsaPrivateKey* PrivateKey,
        UbiRsaKeyRequest* Request, UbiRandomState* Random ) = 0;
    virtual bool PublicEncrypt( const unsigned char* Data, unsigned int Size,
        unsigned char* Output, unsigned int* OutputSize, UbiRsaPublicKey* Key,
        UbiRandomState* Random ) = 0;
    virtual bool PrivateEncrypt( const unsigned char* Data, unsigned int Size,
        unsigned char* Output, unsigned int* OutputSize, UbiRsaPrivateKey* Key ) = 0;
    virtual bool PublicDecrypt( const unsigned char* Data, unsigned int Size,
        unsigned char* Output, unsigned int* OutputSize, UbiRsaPublicKey* Key ) = 0;
    virtual bool PrivateDecrypt( const unsigned char* Data, unsigned int Size,
        unsigned char* Output, unsigned int* OutputSize, UbiRsaPrivateKey* Key ) = 0;
    virtual int InitRandom( UbiRandomState* Random ) = 0;
    virtual int AddRandom( UbiRandomState* Random, const unsigned char* Data,
        unsigned int Size ) = 0;
    virtual int ClearRandom( UbiRandomState* Random ) = 0;
    virtual int GetRandomBytesNeeded( unsigned int* BytesNeeded, UbiRandomState* Random ) = 0;

    Kind Type;
};

class PKCModule_RSA : public PKCAlgorithm {
public:
    PKCModule_RSA();
    virtual ~PKCModule_RSA();
    virtual unsigned char GenerateKeys( UbiRsaPublicKey* PublicKey, UbiRsaPrivateKey* PrivateKey,
        UbiRsaKeyRequest* Request, UbiRandomState* Random );
    virtual bool PublicEncrypt( const unsigned char* Data, unsigned int Size,
        unsigned char* Output, unsigned int* OutputSize, UbiRsaPublicKey* Key,
        UbiRandomState* Random );
    virtual bool PrivateEncrypt( const unsigned char* Data, unsigned int Size,
        unsigned char* Output, unsigned int* OutputSize, UbiRsaPrivateKey* Key );
    virtual bool PublicDecrypt( const unsigned char* Data, unsigned int Size,
        unsigned char* Output, unsigned int* OutputSize, UbiRsaPublicKey* Key );
    virtual bool PrivateDecrypt( const unsigned char* Data, unsigned int Size,
        unsigned char* Output, unsigned int* OutputSize, UbiRsaPrivateKey* Key );
    virtual int InitRandom( UbiRandomState* Random );
    virtual int AddRandom( UbiRandomState* Random, const unsigned char* Data,
        unsigned int Size );
    virtual int ClearRandom( UbiRandomState* Random );
    virtual int GetRandomBytesNeeded( unsigned int* BytesNeeded, UbiRandomState* Random );

private:
    RSA* Cipher;
};

#endif
