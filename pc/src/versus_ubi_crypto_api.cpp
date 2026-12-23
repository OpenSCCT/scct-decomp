// versus_ubi_crypto_api.cpp -- the plain functions through which the ubi.com online library
// uses a digest, a generator or a cipher it handed out
//
// The names of the functions are invented.
#include "versus_ubi_rsa.h"

#include <string.h>

// UbiUpdateHash: puts the same data into a digest a number of times.
bool __stdcall UbiUpdateHash( HashAlgorithm* Hash, const unsigned char* Data, unsigned int Size,
    unsigned int Count )
{
    unsigned int i;

    if ( Hash == 0 || Hash->bFinal == true ) {
        return false;
    }
    for ( i = 0; i < Count; i++ ) {
        Hash->Update( Data, Size );
    }
    return true;
}

// UbiGetRandomBytes
void __stdcall UbiGetRandomBytes( PRNGAlgorithm* Random, unsigned char* Output,
    unsigned int Size )
{
    memset( Output, 0, Size );
    if ( Random != 0 ) {
        Random->GetBytes( Output, Size );
    }
}

// UbiEncrypt
bool __stdcall UbiEncrypt( CryptoAlgorithm* Cipher, const unsigned char* Data, unsigned int Size,
    unsigned char* Output, unsigned int* OutputSize )
{
    if ( Cipher == 0 ) {
        return false;
    }
    return Cipher->Encrypt( Data, Size, Output, OutputSize );
}

// UbiDecrypt
bool __stdcall UbiDecrypt( CryptoAlgorithm* Cipher, const unsigned char* Data, unsigned int Size,
    unsigned char* Output, unsigned int* OutputSize )
{
    if ( Cipher == 0 ) {
        return false;
    }
    return Cipher->Decrypt( Data, Size, Output, OutputSize );
}

// UbiGenerateKeys: makes a pair of keys.
unsigned char __stdcall UbiGenerateKeys( PKCAlgorithm* Cipher, UbiRsaPublicKey* PublicKey,
    UbiRsaPrivateKey* PrivateKey, UbiRsaKeyRequest* Request, UbiRandomState* Random )
{
    if ( Cipher == 0 ) {
        return 0;
    }
    return Cipher->GenerateKeys( PublicKey, PrivateKey, Request, Random );
}

// UbiPublicEncrypt
bool __stdcall UbiPublicEncrypt( PKCAlgorithm* Cipher, const unsigned char* Data,
    unsigned int Size, unsigned char* Output, unsigned int* OutputSize, UbiRsaPublicKey* Key,
    UbiRandomState* Random )
{
    if ( Cipher == 0 ) {
        return false;
    }
    return Cipher->PublicEncrypt( Data, Size, Output, OutputSize, Key, Random );
}

// UbiPrivateDecrypt
bool __stdcall UbiPrivateDecrypt( PKCAlgorithm* Cipher, const unsigned char* Data,
    unsigned int Size, unsigned char* Output, unsigned int* OutputSize, UbiRsaPrivateKey* Key )
{
    if ( Cipher == 0 ) {
        return false;
    }
    return Cipher->PrivateDecrypt( Data, Size, Output, OutputSize, Key );
}

// UbiGetRandomBytesNeeded: how much random data a generator still has to be fed with.
unsigned char __stdcall UbiGetRandomBytesNeeded( PKCAlgorithm* Cipher, unsigned int* BytesNeeded,
    UbiRandomState* Random )
{
    if ( Cipher == 0 ) {
        return 0;
    }
    return (unsigned char)Cipher->GetRandomBytesNeeded( BytesNeeded, Random );
}
