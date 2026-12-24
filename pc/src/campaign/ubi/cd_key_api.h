// cd_key_api.h -- the plain functions through which a game uses CCDKeyProcess
//
// The names of the functions are invented.
#ifndef CAMPAIGN_UBI_CD_KEY_API_H
#define CAMPAIGN_UBI_CD_KEY_API_H

#include "cd_key_process.h"

bool __stdcall UbiTickCdKeyProcess( CCDKeyProcess* Process, unsigned long Budget );
unsigned __stdcall UbiAnswerCdKeyStatus( CCDKeyProcess* Process, const UbiAddress* To,
    unsigned char* AuthorizationId, unsigned long Status );
unsigned __stdcall UbiRequestCdKeyActivation( CCDKeyProcess* Process, const UbiAddress* To,
    const CdKeyText* Key, unsigned short Timeout );
unsigned __stdcall UbiRequestCdKeyAuthorization( CCDKeyProcess* Process, const UbiAddress* To,
    const CdKeyActivation* Activation, unsigned short Timeout );
bool __stdcall UbiSetCdKeyActivationCallback( CCDKeyProcess* Process,
    ActivationCallback Callback );
bool __stdcall UbiSetCdKeyAuthorizationCallback( CCDKeyProcess* Process,
    AuthorizationCallback Callback );
bool __stdcall UbiSetCdKeyValidationCallback( CCDKeyProcess* Process,
    ValidationCallback Callback );
bool __stdcall UbiSetCdKeyStatusCallback( CCDKeyProcess* Process,
    StatusCallback Callback );
CCDKeyProcess* __stdcall UbiStartCdKeyProcess( unsigned short Port );
unsigned __stdcall UbiRequestCdKeyValidation( CCDKeyProcess* Process, const UbiAddress* To,
    const unsigned char* AuthorizationId, const char* Name, unsigned short Timeout );
unsigned __stdcall UbiRequestCdKeyDisconnection( CCDKeyProcess* Process, const UbiAddress* To,
    const unsigned char* AuthorizationId );
CCDKeyProcess* __stdcall UbiCreateCdKeyProcess( unsigned short Port );
void __stdcall UbiReleaseCdKeyProcess( CCDKeyProcess* Process );
void UbiReleaseCdKeyProcesses();
unsigned char __stdcall UbiHasCdKeySocket( CCDKeyProcess* Process );

// The same as the game calls them.
void __stdcall UbiCdKeyRelease( CCDKeyProcess* Process );
bool __stdcall UbiCdKeyTick( CCDKeyProcess* Process, unsigned long Budget );
unsigned __stdcall UbiCdKeyValidate( CCDKeyProcess* Process, const UbiAddress* To,
    const unsigned char* AuthorizationId, const char* Name, unsigned short Timeout );
unsigned __stdcall UbiCdKeyDisconnect( CCDKeyProcess* Process, const UbiAddress* To,
    const unsigned char* AuthorizationId );
unsigned __stdcall UbiCdKeyAnswerStatus( CCDKeyProcess* Process, const UbiAddress* To,
    unsigned char* AuthorizationId, unsigned long Status );
unsigned __stdcall UbiCdKeyActivate( CCDKeyProcess* Process, const UbiAddress* To,
    const CdKeyText* Key, unsigned short Timeout );
unsigned __stdcall UbiCdKeyAuthorize( CCDKeyProcess* Process, const UbiAddress* To,
    const CdKeyActivation* Activation, unsigned short Timeout );
bool __stdcall UbiCdKeySetActivationCallback( CCDKeyProcess* Process,
    ActivationCallback Callback );
bool __stdcall UbiCdKeySetAuthorizationCallback( CCDKeyProcess* Process,
    AuthorizationCallback Callback );
bool __stdcall UbiCdKeySetValidationCallback( CCDKeyProcess* Process,
    ValidationCallback Callback );
bool __stdcall UbiCdKeySetStatusCallback( CCDKeyProcess* Process,
    StatusCallback Callback );

#endif
