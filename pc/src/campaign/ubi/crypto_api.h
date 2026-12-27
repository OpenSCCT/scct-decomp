// crypto_api.h -- the plain functions through which the ubi.com online library hands out and
// uses its digests, generators and ciphers
//
// The names of the functions are invented.
#ifndef CAMPAIGN_UBI_CRYPTO_API_H
#define CAMPAIGN_UBI_CRYPTO_API_H

#include "rsa.h"

HashAlgorithm* __stdcall UbiCreateHash( HashAlgorithm::Kind Kind );
void __stdcall UbiReleaseHash( HashAlgorithm* Hash );
void UbiReleaseHashes();
PRNGAlgorithm* __stdcall UbiCreateRandom( PRNGAlgorithm::Kind Kind,
    HashAlgorithm::Kind HashKind, const unsigned char* Seed, unsigned int SeedSize );
void __stdcall UbiReleaseRandom( PRNGAlgorithm* Random );
void UbiReleaseRandoms();
CryptoAlgorithm* __stdcall UbiCreateCipher( CryptoAlgorithm::Kind Kind,
    const unsigned char* Key, unsigned int KeySize );
void __stdcall UbiReleaseCipher( CryptoAlgorithm* Cipher );
void UbiReleaseCiphers();
PKCAlgorithm* __stdcall UbiCreatePublicKeyCipher( PKCAlgorithm::Kind Kind );
void __stdcall UbiReleasePublicKeyCipher( PKCAlgorithm* Cipher );
void UbiReleasePublicKeyCiphers();
bool __stdcall UbiFinishHash( HashAlgorithm* Hash, unsigned char* Digest );
bool __stdcall UbiFinishHashText( HashAlgorithm* Hash, char* Text );
bool __stdcall UbiResetHash( HashAlgorithm* Hash );
unsigned char __stdcall UbiInitRandom( PKCAlgorithm* Cipher, UbiRandomState* Random );
unsigned char __stdcall UbiAddRandom( PKCAlgorithm* Cipher, UbiRandomState* Random,
    const unsigned char* Data, unsigned int Size );
bool __stdcall UbiClearRandom( PKCAlgorithm* Cipher, UbiRandomState* Random );
bool __stdcall UbiUpdateHash( HashAlgorithm* Hash, const unsigned char* Data, unsigned int Size,
    unsigned int Count );
void __stdcall UbiGetRandomBytes( PRNGAlgorithm* Random, unsigned char* Output,
    unsigned int Size );
unsigned char __stdcall UbiGetRandomBit( PRNGAlgorithm* Random );
unsigned char __stdcall UbiGetRandomByte( PRNGAlgorithm* Random );
unsigned __int64 __stdcall UbiGetRandomInRange( PRNGAlgorithm* Random, unsigned __int64 High,
    unsigned __int64 Low );
bool __stdcall UbiSetCipherKey( CryptoAlgorithm* Cipher, const unsigned char* Key,
    unsigned int KeySize );
bool __stdcall UbiEncrypt( CryptoAlgorithm* Cipher, const unsigned char* Data, unsigned int Size,
    unsigned char* Output, unsigned int* OutputSize );
bool __stdcall UbiDecrypt( CryptoAlgorithm* Cipher, const unsigned char* Data, unsigned int Size,
    unsigned char* Output, unsigned int* OutputSize );
unsigned char __stdcall UbiGenerateKeys( PKCAlgorithm* Cipher, UbiRsaPublicKey* PublicKey,
    UbiRsaPrivateKey* PrivateKey, UbiRsaKeyRequest* Request, UbiRandomState* Random );
bool __stdcall UbiPublicEncrypt( PKCAlgorithm* Cipher, const unsigned char* Data,
    unsigned int Size, unsigned char* Output, unsigned int* OutputSize, UbiRsaPublicKey* Key,
    UbiRandomState* Random );
bool __stdcall UbiPrivateEncrypt( PKCAlgorithm* Cipher, const unsigned char* Data,
    unsigned int Size, unsigned char* Output, unsigned int* OutputSize, UbiRsaPrivateKey* Key );
bool __stdcall UbiPublicDecrypt( PKCAlgorithm* Cipher, const unsigned char* Data,
    unsigned int Size, unsigned char* Output, unsigned int* OutputSize, UbiRsaPublicKey* Key );
bool __stdcall UbiPrivateDecrypt( PKCAlgorithm* Cipher, const unsigned char* Data,
    unsigned int Size, unsigned char* Output, unsigned int* OutputSize, UbiRsaPrivateKey* Key );
unsigned char __stdcall UbiGetRandomBytesNeeded( PKCAlgorithm* Cipher, unsigned int* BytesNeeded,
    UbiRandomState* Random );

#endif
