// versus_ubi_persistent_client.cpp -- the answers of the ubi.com service that stores data

#include "versus_ubi_persistent_client.h"

extern "C" void* __cdecl memset( void* Target, int Value, size_t Size );

// PersistentClient::ReadSize: takes the next answer to a read and gives the size of its data.
bool PersistentClient::ReadSize( int* Size )
{
    clDataList Values;
    clDataList Fields;

    TakeMessage( MessageRead );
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

// PersistentClient::ReadStored: takes the next answer to a request that stores data.
bool PersistentClient::ReadStored( unsigned char* Result, int* Error, int* RequestId )
{
    clDataList Values;
    clDataList Fields;

    TakeMessage( MessageStored );
    if ( Message == 0 ) {
        return false;
    }
    if ( !ReadResult( MessageStored, Result, Error ) ) {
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

// PersistentClient::ReadData: the result, the request and the data of the current answer.
bool PersistentClient::ReadData( unsigned char* Result, int* Error, int* RequestId, char* Data,
    int* Size )
{
    clDataList Values;
    clDataList Fields;

    if ( !ReadResult( MessageRead, Result, Error ) ) {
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
    if ( *Result == ResultOk && *Size != 0 ) {
        if ( !Fields.GetBytes( Data, *Size, 0 ) ) {
            return false;
        }
    }
    return true;
}

// PersistentClient::SetCallbacks: replaces the callbacks; the default ones are deleted.
bool PersistentClient::SetCallbacks( clPersistentCB* InCallbacks )
{
    if ( !bUserCallbacks ) {
        delete Callbacks;
    }
    bUserCallbacks = true;
    Callbacks = InCallbacks;
    return true;
}

// PersistentClient::HandleRead: takes an answer to a read and passes it to the callbacks.
bool PersistentClient::HandleRead()
{
    int RequestId = 0;
    int Error = 0;
    unsigned char Result = 0;
    int Size = 0;
    char* Data;

    ReadSize( &Size );
    if ( Size != 0 ) {
        Data = (char*)UbiAllocate( Size + 1 );
        memset( Data, 0, Size + 1 );
    } else {
        Data = 0;
    }
    if ( ReadData( &Result, &Error, &RequestId, Data, &Size ) ) {
        Callbacks->OnRead( Result, Error, RequestId, Data, Size );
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
