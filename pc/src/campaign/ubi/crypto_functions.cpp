// crypto_functions.cpp -- the calls of the digests, generators and ciphers as the rest of the
// ubi.com library uses them
//
// Each hands its arguments on to the function of the same task in ubi/crypto_api.cpp or
// ubi/crypto_create.cpp. The names are invented.

#include "crypto_calls.h"

// UbiCrypto::HashData: the digest of some bytes.
bool __stdcall UbiCrypto::HashData( HashAlgorithm::Kind Kind, const unsigned char* Data,
    unsigned int Size, unsigned char* Digest, unsigned int Count )
{
    HashAlgorithm* Hash = CreateHash( Kind );

    if ( Hash != 0 && UpdateHash( Hash, Data, Size, Count ) && FinishHash( Hash, Digest ) ) {
        DestroyHash( Hash );
        return true;
    }
    return false;
}

// UbiCrypto::HashDataText: the digest of some bytes as a text.
bool __stdcall UbiCrypto::HashDataText( HashAlgorithm::Kind Kind, const unsigned char* Data,
    unsigned int Size, char* Text, unsigned int Count )
{
    HashAlgorithm* Hash = CreateHash( Kind );

    if ( Hash != 0 && UpdateHash( Hash, Data, Size, Count ) && FinishHashText( Hash, Text ) ) {
        DestroyHash( Hash );
        return true;
    }
    return false;
}

// UbiCrypto::CreateHash
HashAlgorithm* __stdcall UbiCrypto::CreateHash( HashAlgorithm::Kind Kind )
{
    return UbiCreateHash( Kind );
}

// UbiCrypto::UpdateHash
bool __stdcall UbiCrypto::UpdateHash( HashAlgorithm* Hash, const unsigned char* Data,
    unsigned int Size, unsigned int Count )
{
    return UbiUpdateHash( Hash, Data, Size, Count );
}

// UbiCrypto::FinishHash
bool __stdcall UbiCrypto::FinishHash( HashAlgorithm* Hash, unsigned char* Digest )
{
    return UbiFinishHash( Hash, Digest );
}

// UbiCrypto::FinishHashText
bool __stdcall UbiCrypto::FinishHashText( HashAlgorithm* Hash, char* Text )
{
    return UbiFinishHashText( Hash, Text );
}

// UbiCrypto::ResetHash
bool __stdcall UbiCrypto::ResetHash( HashAlgorithm* Hash )
{
    return UbiResetHash( Hash );
}

// UbiCrypto::DestroyHash: all of them when none is named.
void __stdcall UbiCrypto::DestroyHash( HashAlgorithm* Hash )
{
    if ( Hash == 0 ) {
        UbiReleaseHashes();
        return;
    }
    UbiReleaseHash( Hash );
}

// UbiCrypto::CreateRandom
PRNGAlgorithm* __stdcall UbiCrypto::CreateRandom( PRNGAlgorithm::Kind Kind,
    HashAlgorithm::Kind HashKind, const unsigned char* Seed, unsigned int SeedSize )
{
    return UbiCreateRandom( Kind, HashKind, Seed, SeedSize );
}

// UbiCrypto::DestroyRandom: all of them when none is named.
void __stdcall UbiCrypto::DestroyRandom( PRNGAlgorithm* Random )
{
    if ( Random == 0 ) {
        UbiReleaseRandoms();
        return;
    }
    UbiReleaseRandom( Random );
}

// UbiCrypto::GetRandomBit
unsigned char __stdcall UbiCrypto::GetRandomBit( PRNGAlgorithm* Random )
{
    return UbiGetRandomBit( Random );
}

// UbiCrypto::GetRandomByte
unsigned char __stdcall UbiCrypto::GetRandomByte( PRNGAlgorithm* Random )
{
    return UbiGetRandomByte( Random );
}

// UbiCrypto::GetRandomInRange
unsigned __int64 __stdcall UbiCrypto::GetRandomInRange( PRNGAlgorithm* Random,
    unsigned __int64 High, unsigned __int64 Low )
{
    return UbiGetRandomInRange( Random, High, Low );
}

// UbiCrypto::GetRandomBytes
void __stdcall UbiCrypto::GetRandomBytes( PRNGAlgorithm* Random, unsigned char* Output,
    unsigned int Size )
{
    UbiGetRandomBytes( Random, Output, Size );
}

// UbiCrypto::CreateCipher
CryptoAlgorithm* __stdcall UbiCrypto::CreateCipher( CryptoAlgorithm::Kind Kind,
    const unsigned char* Key, unsigned int KeySize )
{
    return UbiCreateCipher( Kind, Key, KeySize );
}

// UbiCrypto::DestroyCipher: all of them when none is named.
void __stdcall UbiCrypto::DestroyCipher( CryptoAlgorithm* Cipher )
{
    if ( Cipher == 0 ) {
        UbiReleaseCiphers();
        return;
    }
    UbiReleaseCipher( Cipher );
}

// UbiCrypto::SetCipherKey
bool __stdcall UbiCrypto::SetCipherKey( CryptoAlgorithm* Cipher, const unsigned char* Key,
    unsigned int KeySize )
{
    return UbiSetCipherKey( Cipher, Key, KeySize );
}

// UbiCrypto::Encrypt
bool __stdcall UbiCrypto::Encrypt( CryptoAlgorithm* Cipher, const unsigned char* Data,
    unsigned int Size, unsigned char* Output, unsigned int* OutputSize )
{
    return UbiEncrypt( Cipher, Data, Size, Output, OutputSize );
}

// UbiCrypto::Decrypt
bool __stdcall UbiCrypto::Decrypt( CryptoAlgorithm* Cipher, const unsigned char* Data,
    unsigned int Size, unsigned char* Output, unsigned int* OutputSize )
{
    return UbiDecrypt( Cipher, Data, Size, Output, OutputSize );
}

// UbiCrypto::CreatePublicKeyCipher
PKCAlgorithm* __stdcall UbiCrypto::CreatePublicKeyCipher( PKCAlgorithm::Kind Kind )
{
    return UbiCreatePublicKeyCipher( Kind );
}

// UbiCrypto::DestroyPublicKeyCipher: all of them when none is named.
void __stdcall UbiCrypto::DestroyPublicKeyCipher( PKCAlgorithm* Cipher )
{
    if ( Cipher == 0 ) {
        UbiReleasePublicKeyCiphers();
        return;
    }
    UbiReleasePublicKeyCipher( Cipher );
}

// UbiCrypto::GenerateKeys
unsigned char __stdcall UbiCrypto::GenerateKeys( PKCAlgorithm* Cipher, UbiRsaPublicKey* PublicKey,
    UbiRsaPrivateKey* PrivateKey, UbiRsaKeyRequest* Request, UbiRandomState* Random )
{
    return UbiGenerateKeys( Cipher, PublicKey, PrivateKey, Request, Random );
}

// UbiCrypto::PublicEncrypt
bool __stdcall UbiCrypto::PublicEncrypt( PKCAlgorithm* Cipher, const unsigned char* Data,
    unsigned int Size, unsigned char* Output, unsigned int* OutputSize, UbiRsaPublicKey* Key,
    UbiRandomState* Random )
{
    return UbiPublicEncrypt( Cipher, Data, Size, Output, OutputSize, Key, Random );
}

// UbiCrypto::PrivateEncrypt
bool __stdcall UbiCrypto::PrivateEncrypt( PKCAlgorithm* Cipher, const unsigned char* Data,
    unsigned int Size, unsigned char* Output, unsigned int* OutputSize, UbiRsaPrivateKey* Key )
{
    return UbiPrivateEncrypt( Cipher, Data, Size, Output, OutputSize, Key );
}

// UbiCrypto::PublicDecrypt
bool __stdcall UbiCrypto::PublicDecrypt( PKCAlgorithm* Cipher, const unsigned char* Data,
    unsigned int Size, unsigned char* Output, unsigned int* OutputSize, UbiRsaPublicKey* Key )
{
    return UbiPublicDecrypt( Cipher, Data, Size, Output, OutputSize, Key );
}

// UbiCrypto::PrivateDecrypt
bool __stdcall UbiCrypto::PrivateDecrypt( PKCAlgorithm* Cipher, const unsigned char* Data,
    unsigned int Size, unsigned char* Output, unsigned int* OutputSize, UbiRsaPrivateKey* Key )
{
    return UbiPrivateDecrypt( Cipher, Data, Size, Output, OutputSize, Key );
}

// UbiCrypto::InitRandom
unsigned char __stdcall UbiCrypto::InitRandom( PKCAlgorithm* Cipher, UbiRandomState* Random )
{
    return UbiInitRandom( Cipher, Random );
}

// UbiCrypto::AddRandom
unsigned char __stdcall UbiCrypto::AddRandom( PKCAlgorithm* Cipher, UbiRandomState* Random,
    unsigned char* Data, unsigned int Size )
{
    return UbiAddRandom( Cipher, Random, Data, Size );
}

// UbiCrypto::ClearRandom
bool __stdcall UbiCrypto::ClearRandom( PKCAlgorithm* Cipher, UbiRandomState* Random )
{
    return UbiClearRandom( Cipher, Random );
}

// UbiCrypto::GetRandomBytesNeeded
int __stdcall UbiCrypto::GetRandomBytesNeeded( PKCAlgorithm* Cipher, unsigned int* BytesNeeded,
    UbiRandomState* Random )
{
    return UbiGetRandomBytesNeeded( Cipher, BytesNeeded, Random );
}
