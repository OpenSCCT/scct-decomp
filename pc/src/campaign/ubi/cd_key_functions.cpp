// cd_key_functions.cpp -- the plain functions through which a game uses CCDKeyProcess
//
// The names of the functions are invented.

#include "cd_key_api.h"

// UbiStartCdKeyProcess
CCDKeyProcess* __stdcall UbiStartCdKeyProcess( unsigned short Port )
{
    CCDKeyProcess* Process = UbiCreateCdKeyProcess( Port );

    if ( Process != 0 && UbiHasCdKeySocket( Process ) ) {
        return Process;
    }
    return 0;
}

// UbiTickCdKeyProcess: serves a process for a number of milliseconds.
bool __stdcall UbiTickCdKeyProcess( CCDKeyProcess* Process, unsigned long Budget )
{
    if ( Process != 0 ) {
        return Process->Tick( Budget );
    }
    return false;
}

// UbiRequestCdKeyValidation
unsigned __stdcall UbiRequestCdKeyValidation( CCDKeyProcess* Process, const UbiAddress* To,
    const unsigned char* AuthorizationId, const char* Name, unsigned short Timeout )
{
    if ( Process != 0 ) {
        return Process->RequestValidation( To, AuthorizationId, Name, Timeout );
    }
    return 0;
}

// UbiRequestCdKeyDisconnection
unsigned __stdcall UbiRequestCdKeyDisconnection( CCDKeyProcess* Process, const UbiAddress* To,
    const unsigned char* AuthorizationId )
{
    if ( Process != 0 ) {
        return Process->RequestDisconnection( To, AuthorizationId );
    }
    return 0;
}

// UbiAnswerCdKeyStatus
unsigned __stdcall UbiAnswerCdKeyStatus( CCDKeyProcess* Process, const UbiAddress* To,
    unsigned char* AuthorizationId, unsigned long Status )
{
    if ( Process != 0 ) {
        return Process->AnswerStatus( To, AuthorizationId, Status );
    }
    return 0;
}

// UbiRequestCdKeyActivation
unsigned __stdcall UbiRequestCdKeyActivation( CCDKeyProcess* Process, const UbiAddress* To,
    const CdKeyText* Key, unsigned short Timeout )
{
    if ( Process != 0 ) {
        return Process->RequestActivation( To, Key, Timeout );
    }
    return 0;
}

// UbiRequestCdKeyAuthorization
unsigned __stdcall UbiRequestCdKeyAuthorization( CCDKeyProcess* Process, const UbiAddress* To,
    const CdKeyActivation* Activation, unsigned short Timeout )
{
    if ( Process != 0 ) {
        return Process->RequestAuthorization( To, Activation, Timeout );
    }
    return 0;
}

// UbiSetCdKeyActivationCallback
bool __stdcall UbiSetCdKeyActivationCallback( CCDKeyProcess* Process,
    ActivationCallback Callback )
{
    if ( Process != 0 ) {
        Process->SetActivationCallback( Callback );
        return true;
    }
    return false;
}

// UbiSetCdKeyAuthorizationCallback
bool __stdcall UbiSetCdKeyAuthorizationCallback( CCDKeyProcess* Process,
    AuthorizationCallback Callback )
{
    if ( Process != 0 ) {
        Process->SetAuthorizationCallback( Callback );
        return true;
    }
    return false;
}

// UbiSetCdKeyValidationCallback
bool __stdcall UbiSetCdKeyValidationCallback( CCDKeyProcess* Process,
    ValidationCallback Callback )
{
    if ( Process != 0 ) {
        Process->SetValidationCallback( Callback );
        return true;
    }
    return false;
}

// UbiSetCdKeyStatusCallback
bool __stdcall UbiSetCdKeyStatusCallback( CCDKeyProcess* Process,
    StatusCallback Callback )
{
    if ( Process != 0 ) {
        Process->SetStatusCallback( Callback );
        return true;
    }
    return false;
}
