// versus_ubi_cd_key_unwind.cpp -- CCDKeyProcess: two functions with the locals their unwind code shows
//
// HandleActivation and CheckTimeouts are recorded from versus_ubi_cd_key_process.cpp. Their unwind
// sections put a temporary behind the last local, four bytes further down than that source gives.
// Each has one more local of four bytes, which leaves no trace in the function itself.
// guess: a size that both reads share, and a reference to the request that is overdue.

#include "versus_ubi_cd_key_process.h"

// CCDKeyProcess::AnswerStatus: answers the server's question about a player.
// It is recorded from versus_ubi_cd_key_requests.cpp. It stands here too because the
// first function that makes a clDataList decides how the compiler builds the ones after it.
int CCDKeyProcess::AnswerStatus(
    const UbiAddress* To, unsigned char* AuthorizationId, unsigned long Status )
{
    int User = 0;

    User = TakeUser( AuthorizationId );
    if ( User == 0 ) {
        return 0;
    }

    clDataList Fields;
    clDataList Values;
    clDataList Message;

    Message.Add( User );
    Message.Add( KindStatus );
    Message.Add( 1 );
    Values.Add( (int)Status );
    Fields.Add( 38 );
    Fields.Add( Values );
    Message.Add( Fields );
    Socket->Post( To->Host, To->Port, Message );
    return User;
}

// CCDKeyProcess::HandleActivation: passes the answer to an activation request on.
void CCDKeyProcess::HandleActivation(
    int Request, const UbiAddress* From, clDataList& Message )
{
    unsigned char Answer = 0;
    unsigned short Error = 0;
    clDataList Fields;
    unsigned char First[ActivationIdSize];
    unsigned char Second[ActivationIdSize];
    CdKeyResult Result;

    Result.Request = Request;
    Result.Error = 0;
    memset( First, 0, sizeof( First ) );
    memset( Second, 0, sizeof( Second ) );
    if ( !Message.GetNumber( &Answer, 0 ) || !Message.GetList( &Fields, 1 ) ) {
        return;
    }
    if ( Answer == AnswerFailure ) {
        Result.bSuccess = false;
        Fields.GetNumber( &Error, 0 );
        Result.Error = Error;
        OnActivation( Result, From, First, Second );
    } else {
        unsigned Size = ActivationIdSize;

        if ( !Fields.GetBytes( First, Size, 0 ) || !Fields.GetBytes( Second, Size, 1 ) ) {
            Result.Error = ErrorBadAnswer;
            Result.bSuccess = false;
            OnActivation( Result, From, First, Second );
            return;
        }
        Result.bSuccess = true;
        OnActivation( Result, From, First, Second );
    }
}

// CCDKeyProcess::CheckTimeouts: fails every request whose answer is overdue.
void CCDKeyProcess::CheckTimeouts()
{
    if ( Requests.empty() ) {
        return;
    }

    long Now = time( 0 );
    ExtAlloc::map<unsigned long, CdKeyRequest>::iterator Current = Requests.begin();
    clDataList Answer;
    clDataList Fields;

    Fields.Add( 1 );
    Answer.Add( AnswerFailure );
    Answer.Add( Fields );

    UbiAddress From;

    memset( From.Host, 0, sizeof( From.Host ) );
    From.Port = 0;
    while ( Current != Requests.end() ) {
        if ( Current->second.Timeout != 0
            && difftime( Now, Current->second.SentTime ) > Current->second.Timeout ) {
            const CdKeyRequest& Entry = Current->second;

            strcpy( From.Host, Entry.Host.c_str() );
            From.Port = Entry.Port;
            switch ( Entry.Kind ) {
            case KindChallenge:
                HandleChallenge( Current->first, &From, Answer );
                break;
            case KindActivation:
                HandleActivation( Current->first, &From, Answer );
                break;
            case KindAuthorization:
                HandleAuthorization( Current->first, &From, Answer );
                break;
            case KindValidation:
                HandleValidation( Current->first, &From, Answer );
                break;
            }

            ExtAlloc::map<unsigned long, CdKeyRequest>::iterator Expired = Current;

            ++Current;
            RemoveRequest( Expired->first );
        } else {
            Current++;
        }
    }
}
