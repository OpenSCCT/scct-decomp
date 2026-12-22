// versus_ubi_cd_key_first_requests.cpp -- CCDKeyProcess: the requests that start with a challenge

#include "versus_ubi_cd_key_client.h"

#include <ctype.h>

extern int GCdKeyRequest;       // 0x10c74e88: the number of the last request

namespace _STL {
    // transform: writes what a function makes of each element of a range.
    template <class I, class O, class F>
    inline O transform( I First, I Last, O Result, F Function )
    {
        for ( ; First != Last; ++First, ++Result ) {
            *Result = Function( *First );
        }
        return Result;
    }
}

// CCDKeyProcess::RequestActivation: starts the activation of a CD key.
int CCDKeyProcess::RequestActivation( const UbiAddress* To, const CdKeyText* InKey,
    unsigned short Timeout )
{
    int Request = ++GCdKeyRequest;

    AddChallengeKind( Request, 2 );
    _STL::transform( InKey->Key, InKey->Key + 32, Key.Key, toupper );
    _STL::transform( InKey->Game, InKey->Game + 23, Key.Game, toupper );
    SendChallenge( Request, To, 2, Timeout );
    return Request;
}

// CCDKeyProcess::RequestAuthorization: starts the authorization of an activated key.
int CCDKeyProcess::RequestAuthorization( const UbiAddress* To, const CdKeyActivation* InActivation,
    unsigned short Timeout )
{
    int Request = ++GCdKeyRequest;

    AddChallengeKind( Request, 3 );
    memcpy( Activation.Id, InActivation->Id, sizeof( Activation.Id ) );
    _STL::transform( InActivation->Text, InActivation->Text + 23, Activation.Text, toupper );
    SendChallenge( Request, To, 3, Timeout );
    return Request;
}
