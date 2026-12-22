// versus_ubi_cd_key_challenge_answer.cpp -- CCDKeyProcess: what it does with a server's challenge
//
// The bytes of a challenge and their size are members of one structure: the compiler gives the
// size a place of its own in the frame, which two separate locals never get. The names of the
// structure and of its members are invented.

#include "versus_ubi_cd_key_process.h"

// The bytes a server sends to be hashed with the key.
struct ChallengeData {
    void* Data;
    unsigned Size;
};

// CCDKeyProcess::SendDisconnection: tells a server that a user it knows has left.
// Its own record is AnswerStatus in versus_ubi_cd_key_requests.cpp. It stands here too because the
// first function that makes a clDataList decides how the compiler builds the ones after it.
unsigned long CCDKeyProcess::SendDisconnection(
    const UbiAddress* To, unsigned char* AuthorizationId, unsigned long Reason )
{
    unsigned long User = 0;

    User = TakeUser( AuthorizationId );
    if ( User == 0 ) {
        return 0;
    }

    clDataList Fields;
    clDataList Status;
    clDataList Message;

    Message.AddNumber( User );
    Message.AddNumber( RequestStatus );
    Message.AddNumber( 1 );
    Status.AddNumber( Reason );
    Fields.AddNumber( 38 );
    Fields.AddList( Status );
    Message.AddList( Fields );
    Socket->Post( To->Host, To->Port, Message );
    return User;
}

// CCDKeyProcess::HandleChallenge: answers a challenge with the request it was asked for.
void CCDKeyProcess::HandleChallenge(
    unsigned long Request, const UbiAddress* From, clDataList& Message )
{
    unsigned char Answer = 0;
    unsigned short Error = 0;
    clDataList Fields;
    unsigned char ActivationId[ActivationIdSize];
    unsigned char AuthorizationId[AuthorizationIdSize];
    unsigned char Second[ActivationIdSize];
    unsigned char Digest[20];
    unsigned char KeyDigest[20];
    CdKeyResult Result;
    ChallengeData Challenge;

    Challenge.Data = 0;
    Result.Request = Request;
    memset( ActivationId, 0, sizeof( ActivationId ) );
    memset( AuthorizationId, 0, sizeof( AuthorizationId ) );
    memset( Second, 0, sizeof( Second ) );
    memset( Digest, 0, sizeof( Digest ) );
    memset( KeyDigest, 0, sizeof( KeyDigest ) );
    if ( !Message.GetByte( Answer, 0 ) || !Message.GetList( Fields, 1 ) ) {
        return;
    }

    unsigned short Kind = TakeChallengeKind( Request );

    switch ( Kind ) {
    case RequestActivation:
        if ( Answer == AnswerFailure ) {
            Result.bSuccess = false;
            Fields.GetShort( Error, 0 );
            Result.Error = Error;
            OnActivation( Result, From, ActivationId, Second );
            RemoveRequest( Request );
        } else {
            Result.bSuccess = true;
            Challenge.Size = Fields.GetData( 0 )->ByteSize();
            Challenge.Data = UbiAllocate( Challenge.Size );
            if ( !Fields.GetBytes( Challenge.Data, Challenge.Size, 0 ) ) {
                return;
            }
            if ( Hash( Challenge.Data, Challenge.Size, unk_85, strlen( unk_85 ), Digest )
                && Hash( unk_64, strlen( unk_64 ), unk_85, strlen( unk_85 ), KeyDigest ) ) {
                SendActivation( Request, From, KeyDigest, Digest );
            } else {
                Result.bSuccess = false;
                Result.Error = ErrorBadAnswer;
                OnActivation( Result, From, ActivationId, Second );
                RemoveRequest( Request );
            }
        }
        break;
    case RequestAuthorization:
        if ( Answer == AnswerFailure ) {
            Result.bSuccess = false;
            Fields.GetShort( Error, 0 );
            Result.Error = Error;
            OnAuthorization( Result, From, AuthorizationId );
            RemoveRequest( Request );
        } else {
            Result.bSuccess = true;
            Challenge.Size = Fields.GetData( 0 )->ByteSize();
            Challenge.Data = UbiAllocate( Challenge.Size );
            if ( !Fields.GetBytes( Challenge.Data, Challenge.Size, 0 ) ) {
                return;
            }
            if ( !Hash( Challenge.Data, Challenge.Size, unk_ad, strlen( unk_ad ), Digest ) ) {
                Result.bSuccess = false;
                Result.Error = ErrorBadAnswer;
                OnAuthorization( Result, From, AuthorizationId );
                RemoveRequest( Request );
            } else {
                SendAuthorization( Request, From, unk_9d, Digest );
            }
        }
        break;
    }
    if ( Challenge.Data ) {
        UbiRelease( Challenge.Data );
    }
}
