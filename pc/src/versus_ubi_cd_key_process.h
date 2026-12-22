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
    RequestChallenge = 1,
    RequestActivation = 2,
    RequestAuthorization = 3,
    RequestValidation = 4,
    RequestStatus = 5,
    RequestKeepAlive = 7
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

// What the caller's callbacks are told of a finished request.
struct CdKeyResult {
    unsigned long Request;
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

// guess: the library's hash interface; the first argument is the state it works on.
void __stdcall BeginHash( void* State );
bool __stdcall AddToHash( void* State, const void* Data, unsigned Size, int unk_arg4 );
bool __stdcall FinishHash( void* State, unsigned char* Digest );
void __stdcall EndHash( void* State );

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

    unsigned long SendDisconnection(
        const UbiAddress* To, unsigned char* AuthorizationId, unsigned long Reason );
    bool HandleMessage( const char* Host, unsigned short InPort, clDataList& Message );
    void HandleChallenge( unsigned long Request, const UbiAddress* From, clDataList& Message );
    void HandleActivation( unsigned long Request, const UbiAddress* From, clDataList& Message );
    void HandleAuthorization( unsigned long Request, const UbiAddress* From, clDataList& Message );
    void HandleValidation( unsigned long Request, const UbiAddress* From, clDataList& Message );
    void HandleDisconnection( unsigned long Request, const UbiAddress* From, clDataList& Message );

    void SendChallenge( unsigned long Request, const UbiAddress* To, unsigned short Kind,
        unsigned short Timeout );
    void SendActivation( unsigned long Request, const UbiAddress* To, const unsigned char* unk_arg3,
        const unsigned char* unk_arg4 );
    void SendAuthorization( unsigned long Request, const UbiAddress* To,
        const unsigned char* ActivationId, const unsigned char* unk_arg4 );
    void OnSent( unsigned long Request );

    void AddRequest( unsigned long Request, unsigned short Kind, unsigned short Timeout,
        const char* Host, unsigned short Port );
    void RemoveRequest( unsigned long Request );
    void CheckTimeouts();
    void SendKeepAlives();

    unsigned short TakeChallengeKind( unsigned long Request );
    void AddChallengeKind( unsigned long Request, unsigned short Kind );
    bool TakeAuthorizationId( unsigned long Request, unsigned char* AuthorizationId );
    void AddAuthorizationId( unsigned long Request, const unsigned char* AuthorizationId );
    unsigned long TakeUser( unsigned char* AuthorizationId );
    void AddUser( unsigned long User, const unsigned char* AuthorizationId );

    void SendFailure( const UbiAddress* To, unsigned long Request, unsigned short Kind,
        unsigned short Error );
    bool Hash( const void* First, unsigned FirstSize, const void* Second, unsigned SecondSize,
        unsigned char* Digest );

    void OnActivation( const CdKeyResult& Result, const UbiAddress* From,
        const unsigned char* unk_arg3, const unsigned char* unk_arg4 );
    void OnAuthorization( const CdKeyResult& Result, const UbiAddress* From,
        const unsigned char* AuthorizationId );
    void OnValidation( const CdKeyResult& Result, const UbiAddress* From,
        const unsigned char* AuthorizationId, unsigned long User, const unsigned char* unk_arg5 );
    void OnDisconnection( const UbiAddress* From, const unsigned char* AuthorizationId );

    ExtAlloc::map<unsigned long, CdKeyRequest> Requests;
    ExtAlloc::map<unsigned long, unsigned short> ChallengeKinds;
    ExtAlloc::map<unsigned long, unsigned char*> AuthorizationIds;
    ExtAlloc::map<unsigned char*, unsigned long, AuthorizationIdLess> Users;
    ExtAlloc::map<clDataText, unsigned short> Servers;
    CMessageBuffer* Socket;
    unsigned short Port;
    bool bKeepAlive;
    void* HashState;
    char unk_64[33];
    char unk_85[24];
    unsigned char unk_9d[16];
    char unk_ad[24];
    ActivationCallback Activated;
    AuthorizationCallback Authorized;
    ValidationCallback Validated;
    DisconnectCallback Disconnected;
    long KeepAliveTime;
};

#endif
