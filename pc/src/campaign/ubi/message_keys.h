// message_keys.h -- the keys a connection of the ubi.com library enciphers its messages
// with
//
// The names are invented; the offsets are the binary's.

#ifndef CAMPAIGN_UBI_MESSAGE_KEYS_H
#define CAMPAIGN_UBI_MESSAGE_KEYS_H

#include "allocation.h"
#include "rsa_keys.h"

class CryptoAlgorithm;
class PKCAlgorithm;
class PRNGAlgorithm;
struct UbiRandomState;
struct UbiRsaKeyRequest;
struct UbiRsaPrivateKey;

// UbiSessionKey: the bytes of the key both ends of a connection share.
struct UbiSessionKey {
    unsigned char* Bytes;
    unsigned Size;
};

// UbiMessageKeys: the keys a connection enciphers its messages with. All of them share the ciphers
// and the pair of RSA keys.
class UbiMessageKeys : public virtual ExtAlloc::OverrideAllocOperators {
public:
    enum Mode { SharedKey, OwnKey };
    enum KeyChoice { DefaultKey, UseSharedKey, UseOwnKey };

    UbiMessageKeys( int InMode );
    ~UbiMessageKeys();

    bool EncryptWithPublicKey( UbiRsaPublicKey* Key, const unsigned char* Data,
        unsigned int Size, unsigned char* Output, unsigned int* OutputSize );
    bool DecryptWithPrivateKey( const unsigned char* Data, unsigned int Size,
        unsigned char* Output, unsigned int* OutputSize );
    bool Encrypt( const unsigned char* Data, unsigned int Size, unsigned char* Output,
        unsigned int* OutputSize, int Choice );
    bool Decrypt( const unsigned char* Data, unsigned int Size, unsigned char* Output,
        unsigned int* OutputSize, int Choice );
    void GetPublicKey( UbiRsaPublicKey* Key );
    void SetSessionKey( const UbiSessionKey* InKey );
    bool AllocateBuffers();
    void ReleaseBuffers();
    bool MakeKey( unsigned int Size );
    unsigned char GenerateKeys();
    void FeedRandom();
    void PrintKey( const UbiSessionKey* InKey );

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
    UbiSessionKey SessionKey;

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

#endif
