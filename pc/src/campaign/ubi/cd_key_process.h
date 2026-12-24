// cd_key_process.h -- the ubi.com library's CD key requests to the CD key server
//
// CCDKeyProcess is named by the type information of the image. The names of its members are
// invented after what they do.

#ifndef CAMPAIGN_UBI_CD_KEY_PROCESS_H
#define CAMPAIGN_UBI_CD_KEY_PROCESS_H

#include <time.h>

#include "message_buffer.h"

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
    unsigned Request;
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

typedef void ( __stdcall* ActivationCallback )(
    const CdKeyResult&, const UbiAddress*, const unsigned char*, const unsigned char* );
typedef void ( __stdcall* AuthorizationCallback )(
    const CdKeyResult&, const UbiAddress*, const unsigned char* );
typedef void ( __stdcall* ValidationCallback )( const CdKeyResult&, const UbiAddress*,
    const unsigned char*, unsigned long, const unsigned char* );
typedef void ( __stdcall* StatusCallback )( const UbiAddress*, const unsigned char* );

// CCDKeyProcess: asks the CD key server about keys and the users that hold them.
class CCDKeyProcess : public clExtalloc_Override_Baseclass {
public:
    CCDKeyProcess( unsigned short InPort );
    virtual ~CCDKeyProcess();

    bool Tick( unsigned long Budget );
    unsigned RequestValidation( const UbiAddress* To, const unsigned char* AuthorizationId,
        const char* Name, unsigned short Timeout );
    unsigned RequestDisconnection( const UbiAddress* To, const unsigned char* AuthorizationId );
    unsigned AnswerStatus(
        const UbiAddress* To, unsigned char* AuthorizationId, unsigned long Status );
    unsigned RequestActivation( const UbiAddress* To, const CdKeyText* InKey, unsigned short Timeout );
    unsigned RequestAuthorization( const UbiAddress* To, const CdKeyActivation* InActivation,
        unsigned short Timeout );
    void SetActivationCallback( ActivationCallback InCallback );
    void SetAuthorizationCallback( AuthorizationCallback InCallback );
    void SetValidationCallback( ValidationCallback InCallback );
    void SetStatusCallback( StatusCallback InCallback );
    bool HandleMessage( const char* Host, unsigned short InPort, clDataList& Message );
    void HandleChallenge( unsigned Request, const UbiAddress* From, clDataList& Message );
    void HandleActivation( unsigned Request, const UbiAddress* From, clDataList& Message );
    void HandleAuthorization( unsigned Request, const UbiAddress* From, clDataList& Message );
    void HandleValidation( unsigned Request, const UbiAddress* From, clDataList& Message );
    void HandleStatusQuestion( unsigned Request, const UbiAddress* From, clDataList& Message );

    void SendChallenge( unsigned Request, const UbiAddress* To, unsigned short Kind,
        unsigned short Timeout );
    void SendActivation( unsigned Request, const UbiAddress* To, const unsigned char* KeyDigest,
        const unsigned char* ChallengeDigest );
    void SendAuthorization( unsigned Request, const UbiAddress* To,
        const unsigned char* ActivationId, const unsigned char* ChallengeDigest );
    void OnSent( unsigned Request );

    void AddRequest( unsigned Request, unsigned short Kind, unsigned short Timeout,
        const char* Host, unsigned short Port );
    void RemoveRequest( unsigned Request );
    void CheckTimeouts();
    void SendKeepAlives();

    unsigned short TakeChallengeKind( unsigned Request );
    void AddChallengeKind( unsigned Request, unsigned short Kind );
    bool TakeAuthorizationId( unsigned Request, unsigned char* AuthorizationId );
    void AddAuthorizationId( unsigned Request, const unsigned char* AuthorizationId );
    unsigned TakeStatusRequest( unsigned char* AuthorizationId );
    void AddStatusRequest( unsigned Request, const unsigned char* AuthorizationId );

    void SendFailure( const UbiAddress* To, unsigned Request, unsigned short Kind,
        unsigned short Error );
    bool Hash( const void* First, unsigned FirstSize, const void* Second, unsigned SecondSize,
        unsigned char* Digest );

    void OnActivation( const CdKeyResult& Result, const UbiAddress* From,
        const unsigned char* ActivationId, const unsigned char* GlobalId );
    void OnAuthorization( const CdKeyResult& Result, const UbiAddress* From,
        const unsigned char* AuthorizationId );
    void OnValidation( const CdKeyResult& Result, const UbiAddress* From,
        const unsigned char* AuthorizationId, int Status, const unsigned char* GlobalId );
    void OnStatusQuestion( const UbiAddress* From, const unsigned char* AuthorizationId );

    ExtAlloc::map<unsigned, CdKeyRequest> Requests;
    ExtAlloc::map<unsigned, unsigned short> ChallengeKinds;
    ExtAlloc::map<unsigned, unsigned char*> AuthorizationIds;
    ExtAlloc::map<unsigned char*, unsigned, AuthorizationIdLess> StatusRequests;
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
    StatusCallback StatusAsked;
    long KeepAliveTime;
};

#endif
