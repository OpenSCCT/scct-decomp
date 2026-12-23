// versus_ubi_session_key_receive.cpp -- how a connection of the ubi.com library takes a session key
//
// HandleKeyMessage stands in front as it does in the image: the compiler unwinds the list of
// HandleSessionKey the way retail does only when it destroyed another list before.

#include "versus_ubi_connect_elem.h"

// The steps of the exchange of keys.
enum {
    KEYS_PUBLIC_KEY = 1,
    KEYS_SESSION_KEY = 2,
    KEYS_CLEAR = 3
};

// clConnectElem::HandleKeyMessage: a step of the exchange of keys.
void clConnectElem::HandleKeyMessage( const clDataList* Data )
{
    clDataList Body;
    unsigned short Step;

    if ( !Data->GetNumber( &Step, 0 ) ) {
        return;
    }
    if ( !Data->GetList( &Body, 1 ) ) {
        return;
    }
    switch ( Step ) {
    case KEYS_PUBLIC_KEY:
        HandlePublicKey( &Body );
        break;
    case KEYS_SESSION_KEY:
        HandleSessionKey( &Body );
        break;
    case KEYS_CLEAR:
        ClearSecure();
        break;
    }
}

// clConnectElem::HandleSessionKey: takes the session key the other end made.
void clConnectElem::HandleSessionKey( const clDataList* Data )
{
    clDataList Unused;   // NOTE: original constructs this and never uses it
    int Step = 0;
    unsigned InputSize;

    if ( !Data->GetNumber( &Step, 0 ) ) {
        return;
    }
    if ( !Data->GetNumber( (int*)&InputSize, 1 ) ) {
        return;
    }

    unsigned char* Input = (unsigned char*)UbiAllocate( InputSize );

    if ( !Data->GetBytes( Input, InputSize, 2 ) ) {
        UbiRelease( Input );
        return;
    }

    UbiSessionKey SessionKey;

    Keys->DecryptWithPrivateKey( Input, InputSize, 0, &SessionKey.Size );

    unsigned char* Output = (unsigned char*)UbiAllocate( SessionKey.Size );

    SessionKey.Bytes = Output;
    Keys->DecryptWithPrivateKey( Input, InputSize, SessionKey.Bytes, &SessionKey.Size );
    Keys->SetSessionKey( &SessionKey );
    UbiRelease( SessionKey.Bytes );
    UbiRelease( Input );
    bSecure = true;
}
