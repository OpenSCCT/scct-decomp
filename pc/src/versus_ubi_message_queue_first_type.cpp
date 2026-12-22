// versus_ubi_message_queue_first_type.cpp -- the ubi.com library: the type of a queue's first
// message
//
// The unwind section of GetFirstType is recorded from this file. GetFirstType has a record from
// versus_ubi_message_queue.cpp too, without the named iterator that only the unwind code's stack
// slots show. Take stands in front of it in the image; it is repeated here because the compiler
// lays out the first function of a file that destroys a clDataList differently from all later
// ones.

#include <string.h>

#include "versus_ubi_connection.h"

// CMsgQueue::Take: removes the first message of a type and returns it; null when there is none.
CCurMessage* CMsgQueue::Take( unsigned short Type )
{
    if ( WaitForSingleObject( Mutex, WAIT_FOREVER ) == 0 ) {
        for ( ExtAlloc::list<CCurMessage*>::iterator It = Messages.begin(); It != Messages.end();
                ++It ) {
            CCurMessage* Message = *It;

            if ( Message->Type == MESSAGE_LOBBY_SERVER || Message->Type == MESSAGE_LOBBY ) {
                unsigned short LobbyType;

                Message->Data->GetNumber( &LobbyType, 0 );
                if ( LobbyType == Type ) {
                    Messages.erase( It );
                    ReleaseMutex( Mutex );
                    return Message;
                }
                if ( LobbyType == MESSAGE_SUCCESS || LobbyType == MESSAGE_FAILURE ) {
                    clDataList Answer;
                    unsigned short AnsweredType;

                    Message->Data->GetList( &Answer, 1 );
                    Answer.GetNumber( &AnsweredType, 0 );
                    if ( AnsweredType == Type ) {
                        Messages.erase( It );
                        ReleaseMutex( Mutex );
                        return Message;
                    }
                }
            }
            if ( Message->Type == Type ) {
                Messages.erase( It );
                ReleaseMutex( Mutex );
                return Message;
            }
            if ( Message->Type == MESSAGE_SUCCESS || Message->Type == MESSAGE_FAILURE ) {
                unsigned char AnsweredType;

                if ( !Message->Data->GetBytes( &AnsweredType, 1, 0 ) ) {
                    Message->Data->GetNumber( &AnsweredType, 0 );
                }
                if ( AnsweredType == Type ) {
                    Messages.erase( It );
                    ReleaseMutex( Mutex );
                    return Message;
                }
            }
        }
        ReleaseMutex( Mutex );
        return 0;
    } else {
        return 0;
    }
}

// CMsgQueue::GetFirstType: the type the first message carries or answers; zero when there is none.
unsigned short CMsgQueue::GetFirstType()
{
    unsigned short LobbyType = 0;
    unsigned short AnsweredType = 0;

    if ( WaitForSingleObject( Mutex, WAIT_FOREVER ) == 0 ) {
        ExtAlloc::list<CCurMessage*>::iterator It = Messages.begin();

        if ( It != Messages.end() ) {
            CCurMessage* Message = *It;

            if ( Message->Type == MESSAGE_LOBBY_SERVER || Message->Type == MESSAGE_LOBBY ) {
                Message->Data->GetNumber( &LobbyType, 0 );
                if ( LobbyType == MESSAGE_SUCCESS || LobbyType == MESSAGE_FAILURE ) {
                    clDataList Answer;

                    Message->Data->GetList( &Answer, 1 );
                    Answer.GetNumber( &AnsweredType, 0 );
                    ReleaseMutex( Mutex );
                    return AnsweredType;
                }
                ReleaseMutex( Mutex );
                return LobbyType;
            }
            if ( Message->Type == MESSAGE_SUCCESS || Message->Type == MESSAGE_FAILURE ) {
                unsigned char Answered;

                Message->Data->GetBytes( &Answered, 1, 0 );
                ReleaseMutex( Mutex );
                return Answered;
            }
            ReleaseMutex( Mutex );
            return Message->Type;
        }
        ReleaseMutex( Mutex );
    }
    return 0;
}
