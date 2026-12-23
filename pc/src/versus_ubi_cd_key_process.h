// versus_ubi_cd_key_process.h -- the ubi.com library's CD key requests to the CD key server
//
// CCDKeyProcess is named by the type information of the image. The names of its members are
// invented after what they do.

#ifndef VERSUS_UBI_CD_KEY_PROCESS_H
#define VERSUS_UBI_CD_KEY_PROCESS_H

#include <time.h>

#include "versus_ubi_message_buffer.h"

// The two answers a server gives to a request.
enum {
    AnswerSuccess = 0x26,
    AnswerFailure = 0x27
};

// The kinds of request, the first number of a message.
enum {
    KindChallenge = 1,
    KindActivation = 2,
    KindAuthorization = 3,
    KindValidation = 4,
    KindStatus = 5,
    KindDisconnection = 6,
    KindKeepAlive = 7
};

enum {
    ActivationIdSize = 16,
    AuthorizationIdSize = 20,
    ErrorBadAnswer = 5
};

// A host name with a port.
struct UbiAddress {
    char Host[129];
    unsigned short Port;
};

// A CD key as the caller gives it. guess: the second text names the game.
struct CdKeyText {
    char Key[33];
    char Game[24];
};

// What an activation gives: an identity and a text that goes with it.
struct CdKeyActivation {
    unsigned char Id[16];
    char Text[24];
};

// What the caller's callbacks are told of a finished request.
struct CdKeyResult {
    int Request;
    bool bSuccess;
    unsigned short Error;
};

// A request that waits for its answer.
struct CdKeyRequest {
    unsigned short Kind;
    long SentTime;
    unsigned short Timeout;
    _STL::string Host;
    unsigned short Port;
};

// Orders authorization ids, 20 bytes each, by their bytes.
struct AuthorizationIdLess {
    bool operator()( const unsigned char* First, const unsigned char* Second ) const
    {
        return memcmp( First, Second, AuthorizationIdSize ) < 0;
    }
};

class HashAlgorithm;

// guess: the library's hash interface; the first argument is the digest it works on.
void __stdcall BeginHash( HashAlgorithm* Hash );
bool __stdcall AddToHash( HashAlgorithm* Hash, const void* Data, unsigned Size, int unk_arg4 );
bool __stdcall FinishHash( HashAlgorithm* Hash, unsigned char* Digest );
void __stdcall EndHash( HashAlgorithm* Hash );

typedef void ( *ActivationCallback )(
    const CdKeyResult&, const UbiAddress*, const unsigned char*, const unsigned char* );
typedef void ( *AuthorizationCallback )(
    const CdKeyResult&, const UbiAddress*, const unsigned char* );
typedef void ( *ValidationCallback )( const CdKeyResult&, const UbiAddress*, const unsigned char*,
    unsigned long, const unsigned char* );
typedef void ( *DisconnectCallback )( const UbiAddress*, const unsigned char* );

// CCDKeyProcess: asks the CD key server about keys and the users that hold them.
class CCDKeyProcess : public clExtalloc_Override_Baseclass {
public:
    CCDKeyProcess( unsigned short InPort );
    virtual ~CCDKeyProcess();

    bool Tick( unsigned long Budget );
    int RequestValidation( const UbiAddress* To, const unsigned char* AuthorizationId,
        const char* Name, unsigned short Timeout );
    int RequestDisconnection( const UbiAddress* To, const unsigned char* AuthorizationId );
    int AnswerStatus(
        const UbiAddress* To, unsigned char* AuthorizationId, unsigned long Status );
    int RequestActivation( const UbiAddress* To, const CdKeyText* InKey, unsigned short Timeout );
    int RequestAuthorization( const UbiAddress* To, const CdKeyActivation* InActivation,
        unsigned short Timeout );
    bool HandleMessage( const char* Host, unsigned short InPort, clDataList& Message );
    void HandleChallenge( int Request, const UbiAddress* From, clDataList& Message );
    void HandleActivation( int Request, const UbiAddress* From, clDataList& Message );
    void HandleAuthorization( int Request, const UbiAddress* From, clDataList& Message );
    void HandleValidation( int Request, const UbiAddress* From, clDataList& Message );
    void HandleDisconnection( int Request, const UbiAddress* From, clDataList& Message );

    void SendChallenge( int Request, const UbiAddress* To, unsigned short Kind,
        unsigned short Timeout );
    void SendActivation( int Request, const UbiAddress* To, const unsigned char* unk_arg3,
        const unsigned char* unk_arg4 );
    void SendAuthorization( int Request, const UbiAddress* To,
        const unsigned char* ActivationId, const unsigned char* unk_arg4 );
    void OnSent( int Request );

    void AddRequest( int Request, unsigned short Kind, unsigned short Timeout,
        const char* Host, unsigned short Port );
    void RemoveRequest( unsigned long Request );
    void CheckTimeouts();
    void SendKeepAlives();

    unsigned short TakeChallengeKind( unsigned long Request );
    void AddChallengeKind( int Request, unsigned short Kind );
    bool TakeAuthorizationId( unsigned long Request, unsigned char* AuthorizationId );
    void AddAuthorizationId( int Request, const unsigned char* AuthorizationId );
    int TakeUser( unsigned char* AuthorizationId );
    void AddUser( int User, const unsigned char* AuthorizationId );

    void SendFailure( const UbiAddress* To, int Request, unsigned short Kind,
        unsigned short Error );
    bool Hash( const void* First, unsigned FirstSize, const void* Second, unsigned SecondSize,
        unsigned char* Digest );

    void OnActivation( const CdKeyResult& Result, const UbiAddress* From,
        const unsigned char* unk_arg3, const unsigned char* unk_arg4 );
    void OnAuthorization( const CdKeyResult& Result, const UbiAddress* From,
        const unsigned char* AuthorizationId );
    void OnValidation( const CdKeyResult& Result, const UbiAddress* From,
        const unsigned char* AuthorizationId, int User, const unsigned char* unk_arg5 );
    void OnDisconnection( const UbiAddress* From, const unsigned char* AuthorizationId );

    ExtAlloc::map<unsigned long, CdKeyRequest> Requests;
    ExtAlloc::map<unsigned long, unsigned short> ChallengeKinds;
    ExtAlloc::map<unsigned long, unsigned char*> AuthorizationIds;
    ExtAlloc::map<unsigned char*, unsigned long, AuthorizationIdLess> Users;
    ExtAlloc::map<clDataText, unsigned short> Servers;
    CMessageBuffer* Socket;
    unsigned short Port;
    bool bKeepAlive;
    HashAlgorithm* Hasher;
    CdKeyText Key;              // in capitals
    CdKeyActivation Activation;
    ActivationCallback Activated;
    AuthorizationCallback Authorized;
    ValidationCallback Validated;
    DisconnectCallback Disconnected;
    long KeepAliveTime;
};

#endif
