// cd_key_challenge_answer.cpp -- CCDKeyProcess: what it does with a server's challenge
//
// The bytes of a challenge and their size are members of one structure: the compiler gives the
// size a place of its own in the frame, which two separate locals never get. The names of the
// structure and of its members are invented.

#include "cd_key_process.h"
#include "message_types.h"

// The bytes a server sends to be hashed with the key.
struct ChallengeData {
    void* Data;
    unsigned Size;
};

// CCDKeyProcess::AnswerStatus: tells the server how far the check of a player has come.
// The same as in cd_key_messages.cpp: the first function that makes a clDataList decides how the
// compiler builds the ones after it.
unsigned CCDKeyProcess::AnswerStatus(
    const UbiAddress* To, unsigned char* AuthorizationId, unsigned long Status )
{
    unsigned Request = 0;

    Request = TakeStatusRequest( AuthorizationId );
    if ( Request == 0 ) {
        return 0;
    }

    clDataList Answer;
    clDataList Values;
    clDataList Message;

    Message.Add( Request );
    Message.Add( KindStatus );
    Message.Add( 1 );
    Values.Add( (int)Status );
    Answer.Add( MESSAGE_SUCCESS );
    Answer.Add( Values );
    Message.Add( Answer );
    Socket->Post( To->Host, To->Port, Message );
    return Request;
}

// CCDKeyProcess::HandleChallenge: answers a challenge with the request it was asked for.
void CCDKeyProcess::HandleChallenge(
    unsigned Request, const UbiAddress* From, clDataList& Message )
{
    unsigned char Answer = 0;
    unsigned short Error = 0;
    clDataList Fields;
    unsigned char ActivationId[ActivationIdSize];
    unsigned char AuthorizationId[AuthorizationIdSize];
    unsigned char GlobalId[ActivationIdSize];
    unsigned char ChallengeDigest[20];
    unsigned char KeyDigest[20];
    CdKeyResult Result;
    ChallengeData Challenge;

    Challenge.Data = 0;
    Result.Request = Request;
    memset( ActivationId, 0, sizeof( ActivationId ) );
    memset( AuthorizationId, 0, sizeof( AuthorizationId ) );
    memset( GlobalId, 0, sizeof( GlobalId ) );
    memset( ChallengeDigest, 0, sizeof( ChallengeDigest ) );
    memset( KeyDigest, 0, sizeof( KeyDigest ) );
    if ( !Message.GetNumber( &Answer, 0 ) || !Message.GetList( &Fields, 1 ) ) {
        return;
    }

    unsigned short Kind = TakeChallengeKind( Request );

    switch ( Kind ) {
    case KindActivation:
        if ( Answer == AnswerFailure ) {
            Result.bSuccess = false;
            Fields.GetNumber( &Error, 0 );
            Result.Error = Error;
            OnActivation( Result, From, ActivationId, GlobalId );
            RemoveRequest( Request );
        } else {
            Result.bSuccess = true;
            Challenge.Size = Fields.Find( 0 )->ByteSize();
            Challenge.Data = UbiAllocate( Challenge.Size );
            if ( !Fields.GetBytes( Challenge.Data, Challenge.Size, 0 ) ) {
                return;
            }
            if ( Hash( Challenge.Data, Challenge.Size, Key.Game, strlen( Key.Game ),
                    ChallengeDigest ) && Hash( Key.Key, strlen( Key.Key ), Key.Game,
                    strlen( Key.Game ), KeyDigest ) ) {
                SendActivation( Request, From, KeyDigest, ChallengeDigest );
            } else {
                Result.bSuccess = false;
                Result.Error = ErrorBadAnswer;
                OnActivation( Result, From, ActivationId, GlobalId );
                RemoveRequest( Request );
            }
        }
        break;
    case KindAuthorization:
        if ( Answer == AnswerFailure ) {
            Result.bSuccess = false;
            Fields.GetNumber( &Error, 0 );
            Result.Error = Error;
            OnAuthorization( Result, From, AuthorizationId );
            RemoveRequest( Request );
        } else {
            Result.bSuccess = true;
            Challenge.Size = Fields.Find( 0 )->ByteSize();
            Challenge.Data = UbiAllocate( Challenge.Size );
            if ( !Fields.GetBytes( Challenge.Data, Challenge.Size, 0 ) ) {
                return;
            }
            if ( !Hash( Challenge.Data, Challenge.Size, Activation.Text, strlen( Activation.Text ),
                ChallengeDigest ) ) {
                Result.bSuccess = false;
                Result.Error = ErrorBadAnswer;
                OnAuthorization( Result, From, AuthorizationId );
                RemoveRequest( Request );
            } else {
                SendAuthorization( Request, From, Activation.Id, ChallengeDigest );
            }
        }
        break;
    }
    if ( Challenge.Data ) {
        UbiRelease( Challenge.Data );
    }
}
