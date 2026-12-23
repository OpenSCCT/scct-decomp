// versus_ubi_address_connection_request.cpp -- asks the ubi.com address server for a token
//
// The compiler gives the lists of a function more exception states when no earlier function of
// the file has a base of the same class to destroy, so this function has a file of its own.

#include "versus_ubi_address_service.h"

// The kind of the request.
extern const int TOKEN_REQUEST = 1;

// UbiAddressConnection::RequestToken
bool UbiAddressConnection::RequestToken( unsigned char Handle )
{
    if ( !Link->IsConnected() && !Connect() ) {
        return false;
    }

    clDataList Message;
    clDataList Values;

    Message.Add( TOKEN_REQUEST );
    Values.Add( (int)Handle );
    Values.Add( User );
    Values.Add( Game );
    Values.Add( Version );
    Message.Add( Values );
    return Link->SendInOrder( MESSAGE_ADDRESS_SERVICE, &Message );
}
