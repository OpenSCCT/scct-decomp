// versus_ubi_account_replies.cpp -- the account client hands messages to the game's callbacks

#include "versus_ubi_account_client.h"

// AccountClient::OnMessage5d
bool AccountClient::OnMessage5d()
{
    unsigned char Result;
    char Text[0x81];
    int Number;
    int Error;

    if ( ReadReply5d( &Result, Text, &Number, &Error ) ) {
        Callbacks->OnLogin01( Result, Text, Number, Error );
        return true;
    }
    return false;
}

// AccountClient::OnMessage66
bool AccountClient::OnMessage66()
{
    unsigned char Result;
    int Error;

    if ( ReadReply66( &Result, &Error ) ) {
        Callbacks->OnLogin02( Result, Error );
        return true;
    }
    return false;
}

// AccountClient::OnMessage4d
bool AccountClient::OnMessage4d()
{
    unsigned char Result;
    int Error;

    if ( ReadReply4d( &Result, &Error ) ) {
        Callbacks->OnLogin03( Result, Error );
        return true;
    }
    return false;
}

// AccountClient::OnMessageb5
bool AccountClient::OnMessageb5()
{
    int Number;
    char Text[0x401];

    if ( ReadMessageb5( &Number, Text ) ) {
        Callbacks->OnLogin04( Number, Text );
        return true;
    }
    return false;
}

// AccountClient::OnMessage01
bool AccountClient::OnMessage01()
{
    unsigned char Result;
    int Error;

    if ( ReadReply01( &Result, &Error ) ) {
        Callbacks->OnLogin06( Result, Error );
        return true;
    }
    return false;
}

// AccountClient::OnMessage62
bool AccountClient::OnMessage62()
{
    unsigned char Result;
    int Error;

    if ( ReadReply62( &Result, &Error ) ) {
        Callbacks->OnLogin07( Result, Error );
        return true;
    }
    return false;
}

// AccountClient::OnMessagede
bool AccountClient::OnMessagede()
{
    unsigned char Result;
    char FirstText[0x201];
    char SecondText[0x201];
    int Error;

    if ( ReadReplyde( &Result, FirstText, SecondText, &Error ) ) {
        Callbacks->OnLogin08( Result, FirstText, SecondText, Error );
        return true;
    }
    return false;
}
