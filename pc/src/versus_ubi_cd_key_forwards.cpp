// versus_ubi_cd_key_forwards.cpp -- the CD key requests as the game calls them
//
// Each hands its arguments on to the function of the same task in versus_ubi_cd_key_api.cpp. The
// names are invented.

#include "versus_ubi_cd_key_process.h"

int __stdcall UbiRequestCdKeyValidation( CCDKeyProcess* Process, const UbiAddress* To,
    const unsigned char* AuthorizationId, const char* Name, unsigned short Timeout );
int __stdcall UbiRequestCdKeyActivation( CCDKeyProcess* Process, const UbiAddress* To,
    const CdKeyText* Key, unsigned short Timeout );
int __stdcall UbiRequestCdKeyAuthorization( CCDKeyProcess* Process, const UbiAddress* To,
    const CdKeyActivation* Activation, unsigned short Timeout );

// UbiCdKeyValidate
int __stdcall UbiCdKeyValidate( CCDKeyProcess* Process, const UbiAddress* To,
    const unsigned char* AuthorizationId, const char* Name, unsigned short Timeout )
{
    return UbiRequestCdKeyValidation( Process, To, AuthorizationId, Name, Timeout );
}

// UbiCdKeyActivate
int __stdcall UbiCdKeyActivate( CCDKeyProcess* Process, const UbiAddress* To,
    const CdKeyText* Key, unsigned short Timeout )
{
    return UbiRequestCdKeyActivation( Process, To, Key, Timeout );
}

// UbiCdKeyAuthorize
int __stdcall UbiCdKeyAuthorize( CCDKeyProcess* Process, const UbiAddress* To,
    const CdKeyActivation* Activation, unsigned short Timeout )
{
    return UbiRequestCdKeyAuthorization( Process, To, Activation, Timeout );
}
