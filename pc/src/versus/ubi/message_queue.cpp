// message_queue.cpp -- the ubi.com library's queue of received messages

#include <string.h>

#include "connection.h"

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

// FAKEMATCH: the original is CMsgQueue::Take, which stands here in the image and owns a
// clDataList. The compiler lays out the first function of a file that destroys them differently
// from all later ones. This empty one takes that place.
void UseDataLists()
{
    clDataList First;
    clDataList Second;
    clDataList Third;
}

// CMsgQueue::GetFirstType
unsigned short CMsgQueue::GetFirstType()
{
    unsigned short LobbyType = 0;
    unsigned short AnsweredType = 0;

    if ( WaitForSingleObject( Mutex, WAIT_FOREVER ) == 0 ) {
        ExtAlloc::list<CCurMessage*>::iterator It = Messages.begin();

        if ( It != Messages.end() ) {
            CCurMessage* Message = *It;

            if ( Message->Type == MESSAGE_LOBBY || Message->Type == MESSAGE_SERVICE ) {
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
