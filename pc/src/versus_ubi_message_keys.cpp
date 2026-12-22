// versus_ubi_message_keys.cpp -- the keys a connection of the ubi.com library enciphers its
// messages with
//
// The names are invented. The class is the one that versus_global_buffers.cpp knows by its
// address, 0x261b90; the two files share its layout and the globals from 0x10c74f18 on.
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
    void __stdcall GetRandomBytes( PRNGAlgorithm* Random, unsigned char* Output,
        unsigned int Size );
    CryptoAlgorithm* __stdcall CreateCipher( CryptoAlgorithm::Kind Kind,
        const unsigned char* Key, unsigned int KeySize );
    bool __stdcall Encrypt( CryptoAlgorithm* Cipher, const unsigned char* Data,
        unsigned int Size, unsigned char* Output, unsigned int* OutputSize );
    bool __stdcall Decrypt( CryptoAlgorithm* Cipher, const unsigned char* Data,
        unsigned int Size, unsigned char* Output, unsigned int* OutputSize );
    PKCAlgorithm* __stdcall CreatePublicKeyCipher( PKCAlgorithm::Kind Kind );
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

class UbiMessageKeys : public virtual ExtAlloc::OverrideAllocOperators {
public:
    enum Mode { SharedKey, OwnKey };
    enum KeyChoice { DefaultKey, UseSharedKey, UseOwnKey };

    UbiMessageKeys( int InMode );

    bool EncryptWithPublicKey( UbiRsaPublicKey* Key, const unsigned char* Data,
        unsigned int Size, unsigned char* Output, unsigned int* OutputSize );
    bool DecryptWithPrivateKey( const unsigned char* Data, unsigned int Size,
        unsigned char* Output, unsigned int* OutputSize );
    bool Encrypt( const unsigned char* Data, unsigned int Size, unsigned char* Output,
        unsigned int* OutputSize, int Choice );
    bool Decrypt( const unsigned char* Data, unsigned int Size, unsigned char* Output,
        unsigned int* OutputSize, int Choice );
    void GetPublicKey( UbiRsaPublicKey* Key );
    bool AllocateBuffers();
    bool MakeKey( unsigned int Size );
    bool GenerateKeys();
    void FeedRandom();

    // SelectCipher: the cipher a caller asks for, or the one that goes with the mode.
    CryptoAlgorithm* SelectCipher( int Choice )
    {
        CryptoAlgorithm* Selected;

        switch ( Choice ) {
        case DefaultKey:
            Selected = 0;
            break;
        case UseSharedKey:
            Selected = GSharedCipher;
            break;
        case UseOwnKey:
            Selected = Cipher;
            break;
        default:
            Selected = GSharedCipher;
            break;
        }
        if ( Selected == 0 ) {
            switch ( GMode ) {
            case SharedKey:
                Selected = GSharedCipher;
                break;
            case OwnKey:
                Selected = Cipher;
                break;
            default:
                Selected = GSharedCipher;
                break;
            }
        }
        return Selected;
    }

    CryptoAlgorithm* Cipher;
    unsigned char* Key;
    unsigned int KeySize;

    static unsigned char GSharedKey[];
    static PKCAlgorithm* GPublicKeyCipher;
    static PRNGAlgorithm* GRandom;
    static CryptoAlgorithm* GSharedCipher;
    static int GUsers;
    static UbiRandomState* GRandomState;
    static UbiRsaPublicKey* GPublicKey;
    static UbiRsaPrivateKey* GPrivateKey;
    static UbiRsaKeyRequest* GKeyRequest;
    static int GMode;
};

// UbiMessageKeys::UbiMessageKeys: the first object also makes what all of them share.
UbiMessageKeys::UbiMessageKeys( int InMode )
{
    GMode = InMode;
    Key = 0;
    KeySize = 0;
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
        GSharedCipher = UbiCrypto::CreateCipher( CryptoAlgorithm::GSXor, GSharedKey, 0 );
        AllocateBuffers();
    }
    Cipher = 0;
    switch ( GMode ) {
    case OwnKey:
        MakeKey( 16 );
        Cipher = UbiCrypto::CreateCipher( CryptoAlgorithm::Blowfish, Key, KeySize );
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
