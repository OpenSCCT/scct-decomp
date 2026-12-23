// versus_ubi_crypto_create.cpp -- the functions through which the ubi.com online library hands
// out its digests, generators and ciphers
//
// An algorithm is handled by its address. Every algorithm that was handed out is kept in a map
// that owns it. The names of the functions are invented. guess: the two inline helpers
// are read from how the stack slots are shared.
#include "versus_ubi_crypto_globals.h"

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
