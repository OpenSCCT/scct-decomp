// versus_ubi_crypto_create.cpp -- the functions through which the ubi.com online library hands
// out its digests, generators and ciphers
//
// An algorithm is handled by its address. Every algorithm that was handed out is kept in a map
// that owns it. The names of the functions are invented. guess: the inline helpers, a map made
// on first use and passed on in one expression, are read from how the stack slots are shared.
#include "versus_ubi_pointer_map.h"
#include "versus_ubi_rsa.h"

typedef clPointerMap<void*, HashAlgorithm*> UbiHashMap;
typedef clPointerMap<void*, PRNGAlgorithm*> UbiRandomMap;
typedef clPointerMap<void*, CryptoAlgorithm*> UbiCipherMap;
typedef clPointerMap<void*, PKCAlgorithm*> UbiPublicKeyMap;

extern UbiHashMap* GUbiHashes;
extern UbiRandomMap* GUbiRandoms;
extern UbiCipherMap* GUbiCiphers;
extern UbiPublicKeyMap* GUbiPublicKeyCiphers;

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
