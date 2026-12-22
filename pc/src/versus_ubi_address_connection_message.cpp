// versus_ubi_address_connection_message.cpp -- takes a message of the ubi.com address server
//
// The compiler gives the lists of a function more exception states when no earlier function of
// the file has a base of the same class to destroy, so this function has a file of its own.

#include "versus_ubi_address_service.h"

// The kinds of answers.
static const int TOKEN_ANSWER = 2;
static const int ADDRESS_ANSWER = 3;

// UbiAddressConnection::HandleMessage
void UbiAddressConnection::HandleMessage( const clDataList* Message )
{
    int Kind;
    clDataList Values;

    Message->GetNumber( &Kind, 0 );
    Message->GetList( &Values, 1 );
    switch ( Kind ) {
    case TOKEN_ANSWER:
        HandleToken( &Values );
        return;
    case ADDRESS_ANSWER:
        HandleAddress( &Values );
        break;
    }
}
