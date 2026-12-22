// versus_ubi_message_queue.cpp -- the ubi.com library's queue of received messages

#include <string.h>

#include "versus_ubi_connection.h"

// CMsgQueue::CMsgQueue
CMsgQueue::CMsgQueue()
{
    Mutex = CreateMutexA( 0, 0, 0 );
}

// CMsgQueue::~CMsgQueue
CMsgQueue::~CMsgQueue()
{
    CloseHandle( Mutex );
    for ( ExtAlloc::list<CCurMessage*>::iterator It = Messages.begin(); It != Messages.end();
            ++It ) {
        delete *It;
    }
}

// CMsgQueue::Clear: deletes every message.
void CMsgQueue::Clear()
{
    if ( WaitForSingleObject( Mutex, WAIT_FOREVER ) == 0 ) {
        ExtAlloc::list<CCurMessage*>::iterator It = Messages.begin();

        while ( It != Messages.end() ) {
            delete *It;
            It = Messages.erase( It );
        }
    }
    ReleaseMutex( Mutex );
}

// CMsgQueue::Take
CCurMessage* CMsgQueue::Take( unsigned short Type )
{
    if ( WaitForSingleObject( Mutex, WAIT_FOREVER ) == 0 ) {
        ExtAlloc::list<CCurMessage*>::iterator It;

        for ( It = Messages.begin(); It != Messages.end(); ++It ) {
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
    }
    return 0;
}

// CMsgQueue::GetFirstType
unsigned short CMsgQueue::GetFirstType()
{
    unsigned short LobbyType = 0;
    unsigned short AnsweredType = 0;

    if ( WaitForSingleObject( Mutex, WAIT_FOREVER ) == 0 ) {
        if ( Messages.begin() != Messages.end() ) {
            CCurMessage* Message = *Messages.begin();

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

// CMsgQueue::Add: puts a message at the end.
void CMsgQueue::Add( CCurMessage* Message )
{
    if ( WaitForSingleObject( Mutex, WAIT_FOREVER ) == 0 ) {
        Messages.push_back( Message );
        ReleaseMutex( Mutex );
    }
}
