// versus_ubi_query_replies.cpp -- the query client hands messages to the game's callbacks

#include "versus_ubi_query_client.h"

// QueryClient::OnMessage4e
bool QueryClient::OnMessage4e()
{
    unsigned char Result;
    int Error;

    if ( ReadReply4e( &Result, &Error ) ) {
        Callbacks->OnFriends00( Result, Error );
        return true;
    }
    return false;
}

// QueryClient::OnMessage4b
bool QueryClient::OnMessage4b()
{
    unsigned char Result;
    int Error;
    char Text[0x10];

    if ( ReadReply4b( &Result, &Error, Text ) ) {
        Callbacks->OnFriends01( Result, Error, Text );
        return true;
    }
    return false;
}

// QueryClient::OnMessage4c
bool QueryClient::OnMessage4c()
{
    unsigned char Result;
    int Error;
    char Text[0x10];

    if ( ReadReply4c( &Result, &Error, Text ) ) {
        Callbacks->OnFriends02( Result, Error, Text );
        return true;
    }
    return false;
}

// QueryClient::OnMessage65. The compiler puts the smallest buffer first: the third one holds 13 to
// 15 characters, not 16.
bool QueryClient::OnMessage65()
{
    char FirstText[0x10];
    char SecondText[0x401];
    char ThirdText[0xd];

    if ( ReadMessage65( FirstText, SecondText, ThirdText ) ) {
        Callbacks->OnFriends07( FirstText, SecondText, ThirdText );
        return true;
    }
    return false;
}

// QueryClient::OnMessage58
bool QueryClient::OnMessage58()
{
    unsigned char Result;
    int Error;
    char Text[0x10];

    if ( ReadReply58( &Result, &Error, Text ) ) {
        Callbacks->OnFriends08( Result, Error, Text );
        return true;
    }
    return false;
}

// QueryClient::OnMessage5b
bool QueryClient::OnMessage5b()
{
    unsigned char Result;
    int Error;
    char Text[0x10];

    if ( ReadReply5b( &Result, &Error, Text ) ) {
        Callbacks->OnFriends10( Result, Error, Text );
        return true;
    }
    return false;
}

// QueryClient::OnMessage85
bool QueryClient::OnMessage85()
{
    unsigned char Result;
    int Error;

    if ( ReadReply85( &Result, &Error ) ) {
        Callbacks->OnFriends11( Result, Error );
        return true;
    }
    return false;
}

// QueryClient::OnMessage51
bool QueryClient::OnMessage51()
{
    unsigned char Result;
    int Error;

    if ( ReadReply51( &Result, &Error ) ) {
        Callbacks->OnFriends12( Result, Error );
        return true;
    }
    return false;
}

// QueryClient::OnMessage4a
bool QueryClient::OnMessage4a()
{
    char FirstText[0x10];
    int First;
    char SecondText[0x21];
    int Second;
    int Third;
    char ThirdText[0x81];

    if ( ReadMessage4a( FirstText, &First, SecondText, &Second, &Third, ThirdText ) ) {
        Callbacks->OnFriends13( FirstText, First, SecondText, Second, Third, ThirdText );
        return true;
    }
    return false;
}

// QueryClient::OnMessage08
bool QueryClient::OnMessage08()
{
    unsigned char Result;
    int Error;
    char FirstText[0x10];
    int Number;
    char SecondText[0x81];

    if ( ReadReply08( &Result, &Error, FirstText, &Number, SecondText ) ) {
        Callbacks->OnFriends14( Result, Error, FirstText, Number, SecondText );
        return true;
    }
    return false;
}

// QueryClient::OnMessage98
bool QueryClient::OnMessage98()
{
    unsigned char Result;
    int Error;
    char FirstText[0x10];
    char SecondText[0x21];
    char ThirdText[0x400];

    if ( ReadReply98( &Result, &Error, FirstText, SecondText, ThirdText ) ) {
        Callbacks->OnFriends15( Result, Error, FirstText, SecondText, ThirdText );
        return true;
    }
    return false;
}

// QueryClient::OnMessage4f
bool QueryClient::OnMessage4f()
{
    int Number;
    char Text[0x10];

    if ( ReadReply4f( &Number, Text ) ) {
        Callbacks->OnFriends03( Number, Text );
        return true;
    }
    return false;
}

// QueryClient::OnMessage50
bool QueryClient::OnMessage50()
{
    int Number;
    char Text[0x10];

    if ( ReadReply50( &Number, Text ) ) {
        Callbacks->OnFriends04( Number, Text );
        return true;
    }
    return false;
}

// QueryClient::OnMessage54
bool QueryClient::OnMessage54()
{
    int Number;

    if ( ReadReply54( &Number ) ) {
        Callbacks->OnFriends05( Number );
        return true;
    }
    return false;
}

// QueryClient::OnMessage55
bool QueryClient::OnMessage55()
{
    char Text[0x10];

    if ( ReadReply55( Text ) ) {
        Callbacks->OnFriends06( Text );
        return true;
    }
    return false;
}
