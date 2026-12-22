// versus_ubi_cd_key_client.h -- CCDKeyProcess, the ubi.com library's CD key requests, for the
// functions that start, stop and poll it
//
// CCDKeyProcess, CMessageBuffer and clExtalloc_Override_Baseclass are named by the type
// information of the image. The names of their members are invented after what they do.

#ifndef VERSUS_UBI_CD_KEY_CLIENT_H
#define VERSUS_UBI_CD_KEY_CLIENT_H

#include <string.h>

#include "versus_ubi_message_data.h"

class HashAlgorithm;

// clExtalloc_Override_Baseclass: a base that only sends new and delete to the allocator.
class clExtalloc_Override_Baseclass : public virtual ExtAlloc::OverrideAllocOperators {
public:
    clExtalloc_Override_Baseclass()
    {
    }

    virtual ~clExtalloc_Override_Baseclass()
    {
    }
};

// A host name with a port.
struct UbiAddress {
    char Host[129];
    unsigned short Port;
};

enum {
    AuthorizationIdSize = 20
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

// A request that waits for its answer.
struct CdKeyRequest {
    unsigned short Kind;
    long SentTime;
    unsigned short Timeout;
    clDataText Host;
    unsigned short Port;
};

// Orders authorization ids by their bytes.
struct AuthorizationIdLess {
    bool operator()( const unsigned char* First, const unsigned char* Second ) const
    {
        return memcmp( First, Second, AuthorizationIdSize ) < 0;
    }
};

// CMessageBuffer: the socket the requests use.
class CMessageBuffer : public clExtalloc_Override_Baseclass {
public:
    CMessageBuffer( unsigned short InPort );
    virtual ~CMessageBuffer();

    bool Send();
    bool Receive( UbiAddress* From, unsigned long* Port, clDataList* Message );
    bool Post( const UbiAddress* To, unsigned short Port, const clDataList& Message );

    unsigned char unk_04[0x18];
};

class CCDKeyProcess : public clExtalloc_Override_Baseclass {
public:
    CCDKeyProcess( unsigned short InPort );
    virtual ~CCDKeyProcess();

    bool Tick( unsigned long Budget );
    int RequestValidation( const UbiAddress* To, const unsigned char* AuthorizationId,
        const char* Name, unsigned short Timeout );
    int RequestDisconnection( const UbiAddress* To, const unsigned char* AuthorizationId );
    int AnswerStatus( const UbiAddress* To, unsigned char* AuthorizationId,
        unsigned long Status );
    int RequestActivation( const UbiAddress* To, const CdKeyText* InKey, unsigned short Timeout );
    int RequestAuthorization( const UbiAddress* To, const CdKeyActivation* InActivation,
        unsigned short Timeout );

private:
    bool HandleMessage( const UbiAddress* From, unsigned long InPort, clDataList& Message );
    void CheckTimeouts();
    void SendKeepAlives();
    void AddRequest( int Request, unsigned short Kind, unsigned short Timeout,
        const UbiAddress* To, unsigned short InPort );
    void AddChallengeKind( int Request, unsigned short Kind );
    void AddAuthorizationId( int Request, const unsigned char* AuthorizationId );
    int TakeUser( unsigned char* AuthorizationId );
    void SendChallenge( int Request, const UbiAddress* To, unsigned short Kind,
        unsigned short Timeout );

    ExtAlloc::map<unsigned long, CdKeyRequest, _STL::less<unsigned long> > Requests;
    ExtAlloc::map<unsigned long, unsigned short, _STL::less<unsigned long> > ChallengeKinds;
    ExtAlloc::map<unsigned long, unsigned char*, _STL::less<unsigned long> > AuthorizationIds;
    ExtAlloc::map<unsigned char*, unsigned long, AuthorizationIdLess> Users;
    ExtAlloc::map<clDataText, unsigned short, _STL::less<clDataText> > Servers;
    CMessageBuffer* Socket;
    unsigned short Port;
    bool bKeepAlive;
    HashAlgorithm* Hash;
    CdKeyText Key;              // in capitals
    CdKeyActivation Activation;
    void* Activated;
    void* Authorized;
    void* Validated;
    void* Disconnected;
    long KeepAliveTime;
};

#endif
