// cd_key_calls.cpp -- the CD key requests as the game calls them
//
// Each hands its arguments on to the function of the same task in ubi/cd_key_api.cpp. The
// names are invented.

#include "cd_key_api.h"

// UbiCdKeySetActivationCallback
bool __stdcall UbiCdKeySetActivationCallback( CCDKeyProcess* Process,
    ActivationCallback Callback )
{
    return UbiSetCdKeyActivationCallback( Process, Callback );
}

// UbiCdKeySetAuthorizationCallback
bool __stdcall UbiCdKeySetAuthorizationCallback( CCDKeyProcess* Process,
    AuthorizationCallback Callback )
{
    return UbiSetCdKeyAuthorizationCallback( Process, Callback );
}

// UbiCdKeySetValidationCallback
bool __stdcall UbiCdKeySetValidationCallback( CCDKeyProcess* Process,
    ValidationCallback Callback )
{
    return UbiSetCdKeyValidationCallback( Process, Callback );
}

// UbiCdKeySetStatusCallback
bool __stdcall UbiCdKeySetStatusCallback( CCDKeyProcess* Process,
    StatusCallback Callback )
{
    return UbiSetCdKeyStatusCallback( Process, Callback );
}
