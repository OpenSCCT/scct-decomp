// versus_ubi_crypto_create.cpp -- the functions through which the ubi.com online library hands
// out its digests, generators and ciphers
//
// An algorithm is handled by its address. Every algorithm that was handed out is kept in a map
// that owns it. The names of the functions are invented. guess: the inline helpers, a map made
// on first use and passed on in one expression, are read from how the stack slots are shared.
#include "versus_ubi_crypto_globals.h"

// OwnedMap: the map an algorithm is entered in.
// FAKEMATCH: the original has one more level of inlining where a map is made or returned. This
// function stands for it; what it was is not known.
template <class M>
inline M*& OwnedMap( M*& Map )
{
    return Map;
}

// CreatedMap: the same, made on first use.
template <class M>
inline M*& CreatedMap( M*& Map )
{
    if ( Map == 0 ) {
        Map = new M;
    }
    return OwnedMap( Map );
}

// KeepAlgorithm: enters an algorithm under its own address.
template <class M, class T>
inline void KeepAlgorithm( M*& Map, T* Algorithm )
{
    Map->insert( _STL::pair<void* const, T*>( Algorithm, Algorithm ) );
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
    KeepAlgorithm( CreatedMap( GUbiHashes ), Hash );
    return Hash;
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
    KeepAlgorithm( CreatedMap( GUbiRandoms ), Random );
    return Random;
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
    KeepAlgorithm( CreatedMap( GUbiCiphers ), Cipher );
    return Cipher;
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
    KeepAlgorithm( CreatedMap( GUbiPublicKeyCiphers ), Cipher );
    return Cipher;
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
