// crypto_maps.cpp -- the maps that own the digests, the generators and the ciphers the
// ubi.com library hands out

#include "rsa.h"
#include "pointer_map_range.h"
#include "crypto_globals.h"
#include <string.h>

// An algorithm is handled by its address. Every algorithm that was handed out is kept in a map
// that owns it. The names of the functions are invented. guess: the two inline helpers
// are read from how the stack slots are shared.

// CreateMap: makes a map on its first use.
template <class M>
inline void CreateMap( M*& Map )
{
    if ( Map == 0 ) {
        Map = new M;
    }
}

// KeepAlgorithm: enters an algorithm under its own address and gives it back.
template <class M, class T>
inline T* KeepAlgorithm( M*& Map, T* Algorithm )
{
    CreateMap( Map );
    Map->insert( _STL::pair<void* const, T*>( Algorithm, Algorithm ) );
    return Algorithm;
}

// UbiCreateHash
HashAlgorithm* __stdcall UbiCreateHash( HashAlgorithm::Kind Kind )
{
    HashAlgorithm* Hash = 0;

    switch ( Kind ) {
    case HashAlgorithm::Md5:
        Hash = new HashModule_MD5;
        break;
    case HashAlgorithm::Sha1:
        Hash = new HashModule_SHA1;
        break;
    }
    if ( Hash == 0 ) {
        return 0;
    }
    return KeepAlgorithm( GUbiHashes, Hash );
}

// UbiReleaseHash: deletes one that was handed out, and the map with the last of them.
void __stdcall UbiReleaseHash( HashAlgorithm* Hash )
{
    if ( GUbiHashes != 0 ) {
        GUbiHashes->Erase( Hash );
        if ( GUbiHashes->size() == 0 ) {
            delete GUbiHashes;
            GUbiHashes = 0;
        }
    }
}

// UbiReleaseHashes: deletes the map with all of them.
void UbiReleaseHashes()
{
    if ( GUbiHashes != 0 ) {
        delete GUbiHashes;
        GUbiHashes = 0;
    }
}

// UbiFinishHash: ends a digest that is not ended yet and gives it out.
bool __stdcall UbiFinishHash( HashAlgorithm* Hash, unsigned char* Digest )
{
    if ( Hash == 0 || Hash->bFinal == true ) {
        return false;
    }
    Hash->Final();
    return Hash->GetDigest( Digest );
}

// UbiFinishHashText: the same as a text.
bool __stdcall UbiFinishHashText( HashAlgorithm* Hash, char* Text )
{
    if ( Hash == 0 || Hash->bFinal == true ) {
        return false;
    }
    Hash->Final();
    return Hash->GetDigestText( Text );
}

// UbiResetHash
bool __stdcall UbiResetHash( HashAlgorithm* Hash )
{
    if ( Hash == 0 ) {
        return false;
    }
    Hash->Reset();
    return true;
}

// UbiCreateRandom
PRNGAlgorithm* __stdcall UbiCreateRandom( PRNGAlgorithm::Kind Kind,
    HashAlgorithm::Kind HashKind, const unsigned char* Seed, unsigned int SeedSize )
{
    PRNGAlgorithm* Random = 0;

    switch ( Kind ) {
    case PRNGAlgorithm::Mgf1:
        Random = new PRNGModule_MGF1( HashKind, Seed, SeedSize );
        break;
    }
    if ( Random == 0 ) {
        return 0;
    }
    return KeepAlgorithm( GUbiRandoms, Random );
}

// UbiReleaseRandom: deletes one that was handed out, and the map with the last of them.
void __stdcall UbiReleaseRandom( PRNGAlgorithm* Random )
{
    if ( GUbiRandoms != 0 ) {
        GUbiRandoms->Erase( Random );
        if ( GUbiRandoms->size() == 0 ) {
            delete GUbiRandoms;
            GUbiRandoms = 0;
        }
    }
}

// UbiReleaseRandoms: deletes the map with all of them.
void UbiReleaseRandoms()
{
    if ( GUbiRandoms != 0 ) {
        delete GUbiRandoms;
        GUbiRandoms = 0;
    }
}

// UbiCreateCipher
CryptoAlgorithm* __stdcall UbiCreateCipher( CryptoAlgorithm::Kind Kind,
    const unsigned char* Key, unsigned int KeySize )
{
    CryptoAlgorithm* Cipher = 0;

    switch ( Kind ) {
    case CryptoAlgorithm::Blowfish:
        Cipher = new CipherModule_Blowfish( Key, KeySize );
        break;
    case CryptoAlgorithm::GSXor:
        Cipher = new CipherModule_GSXor( Key, KeySize );
        break;
    }
    if ( Cipher == 0 ) {
        return 0;
    }
    return KeepAlgorithm( GUbiCiphers, Cipher );
}

// UbiReleaseCipher: deletes one that was handed out, and the map with the last of them.
void __stdcall UbiReleaseCipher( CryptoAlgorithm* Cipher )
{
    if ( GUbiCiphers != 0 ) {
        GUbiCiphers->Erase( Cipher );
        if ( GUbiCiphers->size() == 0 ) {
            delete GUbiCiphers;
            GUbiCiphers = 0;
        }
    }
}

// UbiReleaseCiphers: deletes the map with all of them.
void UbiReleaseCiphers()
{
    if ( GUbiCiphers != 0 ) {
        delete GUbiCiphers;
        GUbiCiphers = 0;
    }
}

// UbiCreatePublicKeyCipher
PKCAlgorithm* __stdcall UbiCreatePublicKeyCipher( PKCAlgorithm::Kind Kind )
{
    PKCAlgorithm* Cipher = 0;

    switch ( Kind ) {
    case PKCAlgorithm::Rsa:
        Cipher = new PKCModule_RSA;
        break;
    }
    if ( Cipher == 0 ) {
        return 0;
    }
    return KeepAlgorithm( GUbiPublicKeyCiphers, Cipher );
}

// UbiReleasePublicKeyCipher: deletes one that was handed out, and the map with the last of them.
void __stdcall UbiReleasePublicKeyCipher( PKCAlgorithm* Cipher )
{
    if ( GUbiPublicKeyCiphers != 0 ) {
        GUbiPublicKeyCiphers->Erase( Cipher );
        if ( GUbiPublicKeyCiphers->size() == 0 ) {
            delete GUbiPublicKeyCiphers;
            GUbiPublicKeyCiphers = 0;
        }
    }
}

// UbiReleasePublicKeyCiphers: deletes the map with all of them.
void UbiReleasePublicKeyCiphers()
{
    if ( GUbiPublicKeyCiphers != 0 ) {
        delete GUbiPublicKeyCiphers;
        GUbiPublicKeyCiphers = 0;
    }
}

// The names of the functions are invented.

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

// UbiGetRandomBit
unsigned char __stdcall UbiGetRandomBit( PRNGAlgorithm* Random )
{
    if ( Random == 0 ) {
        return 0;
    }
    return Random->GetBit();
}

// UbiGetRandomByte
unsigned char __stdcall UbiGetRandomByte( PRNGAlgorithm* Random )
{
    if ( Random == 0 ) {
        return 0;
    }
    return Random->GetByte();
}

// UbiGetRandomInRange
unsigned __int64 __stdcall UbiGetRandomInRange( PRNGAlgorithm* Random, unsigned __int64 High,
    unsigned __int64 Low )
{
    if ( Random == 0 ) {
        return 0;
    }
    return Random->GetRange( High, Low );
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

// UbiSetCipherKey
bool __stdcall UbiSetCipherKey( CryptoAlgorithm* Cipher, const unsigned char* Key,
    unsigned int KeySize )
{
    if ( Cipher == 0 ) {
        return false;
    }
    Cipher->Reset();
    return Cipher->SetKey( Key, KeySize );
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

// UbiPrivateEncrypt
bool __stdcall UbiPrivateEncrypt( PKCAlgorithm* Cipher, const unsigned char* Data,
    unsigned int Size, unsigned char* Output, unsigned int* OutputSize, UbiRsaPrivateKey* Key )
{
    if ( Cipher == 0 ) {
        return false;
    }
    return Cipher->PrivateEncrypt( Data, Size, Output, OutputSize, Key );
}

// UbiPublicDecrypt
bool __stdcall UbiPublicDecrypt( PKCAlgorithm* Cipher, const unsigned char* Data,
    unsigned int Size, unsigned char* Output, unsigned int* OutputSize, UbiRsaPublicKey* Key )
{
    if ( Cipher == 0 ) {
        return false;
    }
    return Cipher->PublicDecrypt( Data, Size, Output, OutputSize, Key );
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

// UbiInitRandom: empties the random data of a public key cipher.
unsigned char __stdcall UbiInitRandom( PKCAlgorithm* Cipher, UbiRandomState* Random )
{
    if ( Cipher == 0 ) {
        return false;
    }
    return Cipher->InitRandom( Random );
}

// UbiAddRandom: feeds random data to a public key cipher.
unsigned char __stdcall UbiAddRandom( PKCAlgorithm* Cipher, UbiRandomState* Random,
    const unsigned char* Data, unsigned int Size )
{
    if ( Cipher == 0 ) {
        return false;
    }
    return Cipher->AddRandom( Random, Data, Size );
}

// UbiClearRandom
bool __stdcall UbiClearRandom( PKCAlgorithm* Cipher, UbiRandomState* Random )
{
    if ( Cipher == 0 ) {
        return false;
    }
    Cipher->ClearRandom( Random );
    return true;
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

template class clPointerMap<void*, HashAlgorithm*>;
template class clPointerMap<void*, PRNGAlgorithm*>;
template class clPointerMap<void*, CryptoAlgorithm*>;
template class clPointerMap<void*, PKCAlgorithm*>;
