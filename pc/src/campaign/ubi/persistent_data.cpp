// persistent_data.cpp -- the answers of the ubi.com service that stores data

#include "services.h"

// ServiceClient::ReadPersistentSize: takes the next answer to a read and gives the size of its data.
bool ServiceClient::ReadPersistentSize( int* Size )
{
    clDataList Values;
    clDataList Fields;

    TakeMessage( MessagePersistentRead );
    if ( Message == 0 ) {
        return false;
    }
    if ( !Message->Data->GetList( &Values, 1 ) ) {
        return false;
    }
    if ( !Values.GetList( &Fields, 1 ) ) {
        return false;
    }
    if ( !Fields.GetNumber( Size, 1 ) ) {
        return false;
    }
    return true;
}

// ServiceClient::ReadPersistentStored: takes the next answer to a request that stores data.
bool ServiceClient::ReadPersistentStored( unsigned char* Result, int* Error, unsigned int* RequestId )
{
    clDataList Values;
    clDataList Fields;

    TakeMessage( MessagePersistentStored );
    if ( Message == 0 ) {
        return false;
    }
    if ( !ReadResult( MessagePersistentStored, Result, Error ) ) {
        return false;
    }
    if ( !Message->Data->GetList( &Values, 1 ) ) {
        return false;
    }
    if ( !Values.GetList( &Fields, 1 ) ) {
        return false;
    }
    if ( !Values.GetNumber( RequestId, 2 ) ) {
        return false;
    }
    return true;
}

// ServiceClient::ReadPersistentData: the result, the request and the data of the current answer.
bool ServiceClient::ReadPersistentData( unsigned char* Result, int* Error, unsigned int* RequestId,
    char* Data, int* Size )
{
    clDataList Values;
    clDataList Fields;

    if ( !ReadResult( MessagePersistentRead, Result, Error ) ) {
        return false;
    }
    if ( !Message->Data->GetList( &Values, 1 ) ) {
        return false;
    }
    if ( !Values.GetList( &Fields, 1 ) ) {
        return false;
    }
    if ( !Values.GetNumber( RequestId, 2 ) ) {
        return false;
    }
    if ( *Result == MESSAGE_SUCCESS && *Size != 0 ) {
        if ( !Fields.GetBytes( Data, *Size, 0 ) ) {
            return false;
        }
    }
    return true;
}

// ServiceClient::SetPersistentCallbacks: replaces the callbacks; the default ones are deleted.
bool ServiceClient::SetPersistentCallbacks( clPersistentCB* InCallbacks )
{
    if ( !bUserPersistentCallbacks ) {
        delete PersistentCallbacks;
    }
    bUserPersistentCallbacks = true;
    PersistentCallbacks = InCallbacks;
    return true;
}

// ServiceClient::HandlePersistentStored: takes an answer to a store and passes it to the callbacks.
bool ServiceClient::HandlePersistentStored()
{
    unsigned int RequestId = 0;
    int Error = 0;
    unsigned char Result = 0;

    if ( ReadPersistentStored( &Result, &Error, &RequestId ) ) {
        PersistentCallbacks->OnStored( Result, Error, RequestId );
        return true;
    }
    return false;
}

// ServiceClient::HandlePersistentRead: takes an answer to a read and passes it to the callbacks.
bool ServiceClient::HandlePersistentRead()
{
    unsigned int RequestId = 0;
    int Error = 0;
    unsigned char Result = 0;
    int Size = 0;
    char* Data;

    ReadPersistentSize( &Size );
    if ( Size != 0 ) {
        Data = (char*)UbiAllocate( Size + 1 );
        memset( Data, 0, Size + 1 );
    } else {
        Data = 0;
    }
    if ( ReadPersistentData( &Result, &Error, &RequestId, Data, &Size ) ) {
        PersistentCallbacks->OnRead( Result, Error, RequestId, Data, Size );
        if ( Data != 0 ) {
            UbiRelease( Data );
        }
        return true;
    }
    if ( Data != 0 ) {
        UbiRelease( Data );
    }
    return false;
}
