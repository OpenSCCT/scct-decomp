// versus_ubi_message_queue_take.cpp -- the ubi.com library: taking a message of one type from a queue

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
