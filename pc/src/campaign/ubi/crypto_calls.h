// crypto_calls.h -- the calls of the digests, generators and ciphers as the rest of the ubi.com
// library uses them
//
// The names are invented.
#ifndef CAMPAIGN_UBI_CRYPTO_CALLS_H
#define CAMPAIGN_UBI_CRYPTO_CALLS_H

#include "crypto_api.h"

namespace UbiCrypto {
    bool __stdcall HashData( HashAlgorithm::Kind Kind, const unsigned char* Data,
        unsigned int Size, unsigned char* Digest, unsigned int Count );
    bool __stdcall HashDataText( HashAlgorithm::Kind Kind, const unsigned char* Data,
        unsigned int Size, char* Text, unsigned int Count );
    HashAlgorithm* __stdcall CreateHash( HashAlgorithm::Kind Kind );
    bool __stdcall UpdateHash( HashAlgorithm* Hash, const unsigned char* Data,
        unsigned int Size, unsigned int Count );
    bool __stdcall FinishHash( HashAlgorithm* Hash, unsigned char* Digest );
    bool __stdcall FinishHashText( HashAlgorithm* Hash, char* Text );
    bool __stdcall ResetHash( HashAlgorithm* Hash );
    void __stdcall DestroyHash( HashAlgorithm* Hash );
    PRNGAlgorithm* __stdcall CreateRandom( PRNGAlgorithm::Kind Kind,
        HashAlgorithm::Kind HashKind, const unsigned char* Seed, unsigned int SeedSize );
    void __stdcall DestroyRandom( PRNGAlgorithm* Random );
    unsigned char __stdcall GetRandomBit( PRNGAlgorithm* Random );
    unsigned char __stdcall GetRandomByte( PRNGAlgorithm* Random );
    unsigned __int64 __stdcall GetRandomInRange( PRNGAlgorithm* Random, unsigned __int64 High,
        unsigned __int64 Low );
    CryptoAlgorithm* __stdcall CreateCipher( CryptoAlgorithm::Kind Kind,
        const unsigned char* Key, unsigned int KeySize ) throw();
    void __stdcall DestroyCipher( CryptoAlgorithm* Cipher ) throw();
    bool __stdcall SetCipherKey( CryptoAlgorithm* Cipher, const unsigned char* Key,
        unsigned int KeySize );
    bool __stdcall Encrypt( CryptoAlgorithm* Cipher, const unsigned char* Data,
        unsigned int Size, unsigned char* Output, unsigned int* OutputSize );
    bool __stdcall Decrypt( CryptoAlgorithm* Cipher, const unsigned char* Data,
        unsigned int Size, unsigned char* Output, unsigned int* OutputSize );
    PKCAlgorithm* __stdcall CreatePublicKeyCipher( PKCAlgorithm::Kind Kind );
    void __stdcall DestroyPublicKeyCipher( PKCAlgorithm* Cipher );
    bool __stdcall PublicEncrypt( PKCAlgorithm* Cipher, const unsigned char* Data,
        unsigned int Size, unsigned char* Output, unsigned int* OutputSize, UbiRsaPublicKey* Key,
        UbiRandomState* Random );
    bool __stdcall PrivateEncrypt( PKCAlgorithm* Cipher, const unsigned char* Data,
        unsigned int Size, unsigned char* Output, unsigned int* OutputSize, UbiRsaPrivateKey* Key );
    bool __stdcall PublicDecrypt( PKCAlgorithm* Cipher, const unsigned char* Data,
        unsigned int Size, unsigned char* Output, unsigned int* OutputSize, UbiRsaPublicKey* Key );
    bool __stdcall PrivateDecrypt( PKCAlgorithm* Cipher, const unsigned char* Data,
        unsigned int Size, unsigned char* Output, unsigned int* OutputSize, UbiRsaPrivateKey* Key );
    unsigned char __stdcall InitRandom( PKCAlgorithm* Cipher, UbiRandomState* Random );
    unsigned char __stdcall AddRandom( PKCAlgorithm* Cipher, UbiRandomState* Random,
        unsigned char* Data, unsigned int Size );
    bool __stdcall ClearRandom( PKCAlgorithm* Cipher, UbiRandomState* Random );
    int __stdcall GetRandomBytesNeeded( PKCAlgorithm* Cipher, unsigned int* BytesNeeded,
        UbiRandomState* Random );
    void __stdcall GetRandomBytes( PRNGAlgorithm* Random, unsigned char* Output,
        unsigned int Size );
    unsigned char __stdcall GenerateKeys( PKCAlgorithm* Cipher, UbiRsaPublicKey* PublicKey,
        UbiRsaPrivateKey* PrivateKey, UbiRsaKeyRequest* Request, UbiRandomState* Random );
}

#endif
