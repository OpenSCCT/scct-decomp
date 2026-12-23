// versus_ubi_cd_key_api.cpp -- the plain functions through which a game uses CCDKeyProcess
//
// The names of the functions are invented.

#include "versus_ubi_cd_key_process.h"

// UbiHasCdKeySocket: whether the socket of a process could be opened.
unsigned char __stdcall UbiHasCdKeySocket( CCDKeyProcess* Process );

// UbiCreateCdKeyProcess: makes a process and puts it into the map of processes.
CCDKeyProcess* __stdcall UbiCreateCdKeyProcess( unsigned short Port );

// UbiStartCdKeyProcess
CCDKeyProcess* __stdcall UbiStartCdKeyProcess( unsigned short Port )
{
    CCDKeyProcess* Process = UbiCreateCdKeyProcess( Port );

    if ( Process != 0 && UbiHasCdKeySocket( Process ) ) {
        return Process;
    }
    return 0;
}

// UbiRequestCdKeyValidation
int __stdcall UbiRequestCdKeyValidation( CCDKeyProcess* Process, const UbiAddress* To,
    const unsigned char* AuthorizationId, const char* Name, unsigned short Timeout )
{
    if ( Process != 0 ) {
        return Process->RequestValidation( To, AuthorizationId, Name, Timeout );
    }
    return 0;
}

// UbiRequestCdKeyDisconnection
int __stdcall UbiRequestCdKeyDisconnection( CCDKeyProcess* Process, const UbiAddress* To,
    const unsigned char* AuthorizationId )
{
    if ( Process != 0 ) {
        return Process->RequestDisconnection( To, AuthorizationId );
    }
    return 0;
}
