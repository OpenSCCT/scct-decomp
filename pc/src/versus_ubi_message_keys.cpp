// versus_ubi_message_keys.cpp -- the keys a connection of the ubi.com library enciphers its
// messages with
//
// The names are invented.

#include "versus_ubi_empty_text.h"
#include "versus_ubi_message_keys.h"
#include "versus_ubi_rsa.h"

#include <string.h>
#include <time.h>

extern "C" int __cdecl _snprintf( char* Text, size_t Size, const char* Format, ... );

void __cdecl UbiDebugPrint( const char* Format, ... );
__int64 __cdecl UbiGetMilliseconds();

// The functions at file offsets 0x262970 to 0x262aa0, each of which goes on to the function of
// the library that does the work.
namespace UbiCrypto {
    PRNGAlgorithm* __stdcall CreateRandom( PRNGAlgorithm::Kind Kind,
        HashAlgorithm::Kind HashKind, const unsigned char* Seed, unsigned int SeedSize );
    void __stdcall DestroyRandom( PRNGAlgorithm* Random );
    void __stdcall GetRandomBytes( PRNGAlgorithm* Random, unsigned char* Output,
        unsigned int Size );
    CryptoAlgorithm* __stdcall CreateCipher( CryptoAlgorithm::Kind Kind,
        const unsigned char* Key, unsigned int KeySize );
    void __stdcall DestroyCipher( CryptoAlgorithm* Cipher );
    bool __stdcall Encrypt( CryptoAlgorithm* Cipher, const unsigned char* Data,
        unsigned int Size, unsigned char* Output, unsigned int* OutputSize );
    bool __stdcall Decrypt( CryptoAlgorithm* Cipher, const unsigned char* Data,
        unsigned int Size, unsigned char* Output, unsigned int* OutputSize );
    PKCAlgorithm* __stdcall CreatePublicKeyCipher( PKCAlgorithm::Kind Kind );
    void __stdcall DestroyPublicKeyCipher( PKCAlgorithm* Cipher );
    bool __stdcall GenerateKeys( PKCAlgorithm* Cipher, UbiRsaPublicKey* PublicKey,
        UbiRsaPrivateKey* PrivateKey, UbiRsaKeyRequest* Request, UbiRandomState* Random );
    bool __stdcall PublicEncrypt( PKCAlgorithm* Cipher, const unsigned char* Data,
        unsigned int Size, unsigned char* Output, unsigned int* OutputSize,
        UbiRsaPublicKey* Key, UbiRandomState* Random );
    bool __stdcall PrivateDecrypt( PKCAlgorithm* Cipher, const unsigned char* Data,
        unsigned int Size, unsigned char* Output, unsigned int* OutputSize,
        UbiRsaPrivateKey* Key );
    bool __stdcall InitRandom( PKCAlgorithm* Cipher, UbiRandomState* Random );
    bool __stdcall AddRandom( PKCAlgorithm* Cipher, UbiRandomState* Random,
        unsigned char* Data, unsigned int Size );
    bool __stdcall ClearRandom( PKCAlgorithm* Cipher, UbiRandomState* Random );
    int __stdcall GetRandomBytesNeeded( PKCAlgorithm* Cipher, unsigned int* BytesNeeded,
        UbiRandomState* Random );
}

// UbiMessageKeys::UbiMessageKeys: the first object also makes what all of them share.
UbiMessageKeys::UbiMessageKeys( int InMode )
{
    GMode = InMode;
    SessionKey.Bytes = 0;
    SessionKey.Size = 0;
    if ( GUsers == 0 ) {
        UbiDebugPrint( "Global initialization.\n" );

        char Seed[32];

        unsigned __int64 Now;

        memset( Seed, 0, sizeof( Seed ) );
        Now = (unsigned long)time( 0 );
        _snprintf( Seed, sizeof( Seed ) - 1, "%lld", Now + 1 );
        GRandom = UbiCrypto::CreateRandom( PRNGAlgorithm::Mgf1, HashAlgorithm::Sha1,
            (unsigned char*)Seed, strlen( Seed ) );
        GPublicKeyCipher = UbiCrypto::CreatePublicKeyCipher( PKCAlgorithm::Rsa );
        GSharedCipher = UbiCrypto::CreateCipher( CryptoAlgorithm::GSXor, (const unsigned char*)GUbiEmptyText, 0 );
        AllocateBuffers();
    }
    Cipher = 0;
    switch ( GMode ) {
    case OwnKey:
        MakeKey( 16 );
        Cipher = UbiCrypto::CreateCipher( CryptoAlgorithm::Blowfish, SessionKey.Bytes,
            SessionKey.Size );
        if ( GUsers == 0 ) {
            FeedRandom();
            GKeyRequest->Bits = 512;
            GKeyRequest->bLargeExponent = 0;
            GenerateKeys();
        }
        break;
    }
    GUsers++;
}

// UbiMessageKeys::~UbiMessageKeys: the last object also releases what all of them share.
UbiMessageKeys::~UbiMessageKeys()
{
    GUsers--;
    if ( SessionKey.Bytes ) {
        UbiRelease( SessionKey.Bytes );
    }
    SessionKey.Bytes = 0;
    SessionKey.Size = 0;
    if ( Cipher ) {
        UbiCrypto::DestroyCipher( Cipher );
    }
    if ( GUsers == 0 ) {
        UbiDebugPrint( "Global uninitialization.\n" );
        ReleaseBuffers();
        UbiCrypto::DestroyCipher( GSharedCipher );
        UbiCrypto::DestroyPublicKeyCipher( GPublicKeyCipher );
        UbiCrypto::DestroyRandom( GRandom );
    }
}

// UbiMessageKeys::EncryptWithPublicKey
bool UbiMessageKeys::EncryptWithPublicKey( UbiRsaPublicKey* Key, const unsigned char* Data,
    unsigned int Size, unsigned char* Output, unsigned int* OutputSize )
{
    FeedRandom();
    return UbiCrypto::PublicEncrypt( GPublicKeyCipher, Data, Size, Output, OutputSize, Key,
        GRandomState );
}

// UbiMessageKeys::DecryptWithPrivateKey
bool UbiMessageKeys::DecryptWithPrivateKey( const unsigned char* Data, unsigned int Size,
    unsigned char* Output, unsigned int* OutputSize )
{
    return UbiCrypto::PrivateDecrypt( GPublicKeyCipher, Data, Size, Output, OutputSize,
        GPrivateKey );
}

// UbiMessageKeys::Encrypt
bool UbiMessageKeys::Encrypt( const unsigned char* Data, unsigned int Size,
    unsigned char* Output, unsigned int* OutputSize, int Choice )
{
    return UbiCrypto::Encrypt( SelectCipher( Choice ), Data, Size, Output, OutputSize );
}

// UbiMessageKeys::Decrypt
bool UbiMessageKeys::Decrypt( const unsigned char* Data, unsigned int Size,
    unsigned char* Output, unsigned int* OutputSize, int Choice )
{
    return UbiCrypto::Decrypt( SelectCipher( Choice ), Data, Size, Output, OutputSize );
}

// UbiMessageKeys::GetPublicKey
void UbiMessageKeys::GetPublicKey( UbiRsaPublicKey* Key )
{
    *Key = *GPublicKey;
}

// UbiMessageKeys::SetSessionKey: keeps a copy of the key, and enciphers with it if every object
// has its own key.
void UbiMessageKeys::SetSessionKey( const UbiSessionKey* InKey )
{
    if ( SessionKey.Bytes ) {
        UbiRelease( SessionKey.Bytes );
    }
    SessionKey.Size = InKey->Size;
    SessionKey.Bytes = (unsigned char*)UbiAllocate( SessionKey.Size );
    memcpy( SessionKey.Bytes, InKey->Bytes, SessionKey.Size );
    switch ( GMode ) {
    case OwnKey:
        UbiCrypto::DestroyCipher( Cipher );
        Cipher = UbiCrypto::CreateCipher( CryptoAlgorithm::Blowfish, SessionKey.Bytes,
            SessionKey.Size );
        break;
    }
}

// UbiMessageKeys::AllocateBuffers: makes room for the shared keys and tells whether it is there.
bool UbiMessageKeys::AllocateBuffers()
{
    ReleaseBuffers();
    GRandomState = (UbiRandomState*)UbiAllocate( sizeof( UbiRandomState ) );
    GPublicKey = (UbiRsaPublicKey*)UbiAllocate( sizeof( UbiRsaPublicKey ) );
    GPrivateKey = (UbiRsaPrivateKey*)UbiAllocate( sizeof( UbiRsaPrivateKey ) );
    GKeyRequest = (UbiRsaKeyRequest*)UbiAllocate( sizeof( UbiRsaKeyRequest ) );
    if ( GRandomState && GPublicKey && GPrivateKey && GKeyRequest ) {
        return true;
    }
    return false;
}

// UbiMessageKeys::ReleaseBuffers
void UbiMessageKeys::ReleaseBuffers()
{
    if ( GRandomState ) {
        UbiRelease( GRandomState );
    }
    if ( GPublicKey ) {
        UbiRelease( GPublicKey );
    }
    if ( GPrivateKey ) {
        UbiRelease( GPrivateKey );
    }
    if ( GKeyRequest ) {
        UbiRelease( GKeyRequest );
    }
    GRandomState = 0;
    GPublicKey = 0;
    GPrivateKey = 0;
    GKeyRequest = 0;
}

// UbiMessageKeys::MakeKey: a random session key of at least 16 bytes.
bool UbiMessageKeys::MakeKey( unsigned int Size )
{
    UbiGetMilliseconds();
    if ( Size < 16 ) {
        return false;
    }
    if ( SessionKey.Bytes ) {
        UbiRelease( SessionKey.Bytes );
    }
    SessionKey.Bytes = (unsigned char*)UbiAllocate( Size );
    SessionKey.Size = Size;
    UbiCrypto::GetRandomBytes( GRandom, SessionKey.Bytes, Size );
    UbiGetMilliseconds();
    return true;
}

// UbiMessageKeys::GenerateKeys
bool UbiMessageKeys::GenerateKeys()
{
    bool bGenerated;

    UbiGetMilliseconds();
    bGenerated = UbiCrypto::GenerateKeys( GPublicKeyCipher, GPublicKey, GPrivateKey,
        GKeyRequest, GRandomState );
    UbiCrypto::ClearRandom( GPublicKeyCipher, GRandomState );
    UbiGetMilliseconds();
    return bGenerated;
}

// UbiMessageKeys::FeedRandom: gives the public key cipher the random bytes it asks for.
void UbiMessageKeys::FeedRandom()
{
    unsigned int BytesNeeded;

    UbiGetMilliseconds();
    UbiCrypto::InitRandom( GPublicKeyCipher, GRandomState );
    BytesNeeded = 0;
    UbiCrypto::GetRandomBytesNeeded( GPublicKeyCipher, &BytesNeeded, GRandomState );
    while ( BytesNeeded != 0 ) {
        unsigned char* Bytes = (unsigned char*)UbiAllocate( BytesNeeded );

        UbiCrypto::GetRandomBytes( GRandom, Bytes, BytesNeeded );
        UbiCrypto::AddRandom( GPublicKeyCipher, GRandomState, Bytes, BytesNeeded );
        UbiCrypto::GetRandomBytesNeeded( GPublicKeyCipher, &BytesNeeded, GRandomState );
        UbiRelease( Bytes );
    }
    UbiGetMilliseconds();
}
