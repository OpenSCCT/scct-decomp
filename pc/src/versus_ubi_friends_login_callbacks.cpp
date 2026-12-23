// versus_ubi_friends_login_callbacks.cpp -- the ubi.com library's friends and login callbacks
//
// clFriendsCB and clLoginCB implement the callback interfaces with one optional function each: a
// slot passes its arguments on when the function was given. The class names and their bases come
// from the type information; every other name is invented, and a function is known by its slot.

#include "versus_ubi_callbacks.h"

// clFriendsCB::clFriendsCB: no function is given yet.
clFriendsCB::clFriendsCB()
{
    Friends00 = 0;
    Friends01 = 0;
    Friends02 = 0;
    Friends03 = 0;
    Friends04 = 0;
    Friends05 = 0;
    Friends06 = 0;
    Friends07 = 0;
    Friends08 = 0;
    Friends09 = 0;
    Friends10 = 0;
    Friends11 = 0;
    Friends12 = 0;
    Friends13 = 0;
    Friends14 = 0;
    Friends15 = 0;
}

// clFriendsCB::~clFriendsCB: nothing of its own to release.
clFriendsCB::~clFriendsCB()
{
}

// clFriendsCB::OnFriends01: slot 1.
void clFriendsCB::OnFriends01( unsigned char Result, int Error, const char* Name )
{
    if ( Friends01 != 0 ) {
        Friends01( Result, Error, Name );
    }
}

// clFriendsCB::OnFriends03: slot 3.
void clFriendsCB::OnFriends03( int Number, const char* Text )
{
    if ( Friends03 != 0 ) {
        Friends03( Number, Text );
    }
}

// clFriendsCB::OnFriends04: slot 4.
void clFriendsCB::OnFriends04( int Number, const char* Text )
{
    if ( Friends04 != 0 ) {
        Friends04( Number, Text );
    }
}

// clFriendsCB::OnFriends05: slot 5.
void clFriendsCB::OnFriends05( int First )
{
    if ( Friends05 != 0 ) {
        Friends05( First );
    }
}

// clFriendsCB::OnFriends06: slot 6.
void clFriendsCB::OnFriends06( const char* Text )
{
    if ( Friends06 != 0 ) {
        Friends06( Text );
    }
}

// clFriendsCB::OnFriends07: slot 7.
void clFriendsCB::OnFriends07( const char* First, const char* Second, const char* Third )
{
    if ( Friends07 != 0 ) {
        Friends07( First, Second, Third );
    }
}

// clFriendsCB::OnFriends08: slot 8.
void clFriendsCB::OnFriends08( unsigned char Result, int Error, const char* Name )
{
    if ( Friends08 != 0 ) {
        Friends08( Result, Error, Name );
    }
}

// clFriendsCB::OnFriends09: slot 9.
void clFriendsCB::OnFriends09( const char* Name, void* Block, unsigned int BlockSize )
{
    if ( Friends09 != 0 ) {
        Friends09( Name, Block, BlockSize );
    }
}

// clFriendsCB::OnFriends10: slot 10.
void clFriendsCB::OnFriends10( unsigned char Result, int Error, const char* Name )
{
    if ( Friends10 != 0 ) {
        Friends10( Result, Error, Name );
    }
}

// clFriendsCB::OnFriends11: slot 11.
void clFriendsCB::OnFriends11( unsigned char Result, int Error )
{
    if ( Friends11 != 0 ) {
        Friends11( Result, Error );
    }
}

// clFriendsCB::OnFriends12: slot 12.
void clFriendsCB::OnFriends12( unsigned char Result, int Error )
{
    if ( Friends12 != 0 ) {
        Friends12( Result, Error );
    }
}

// clFriendsCB::OnFriends13: slot 13.
void clFriendsCB::OnFriends13( const char* FirstText, int First, const char* SecondText, int Second,
    int Third, const char* ThirdText )
{
    if ( Friends13 != 0 ) {
        Friends13( FirstText, First, SecondText, Second, Third, ThirdText );
    }
}

// clFriendsCB::OnFriends14: slot 14.
void clFriendsCB::OnFriends14( unsigned char Result, int Error, const char* FirstText, int Number,
    const char* SecondText )
{
    if ( Friends14 != 0 ) {
        Friends14( Result, Error, FirstText, Number, SecondText );
    }
}

// clFriendsCB::OnFriends15: slot 15.
void clFriendsCB::OnFriends15( unsigned char Result, int Error, const char* First,
    const char* Second, const char* Third )
{
    if ( Friends15 != 0 ) {
        Friends15( Result, Error, First, Second, Third );
    }
}

// clLoginCB::clLoginCB: no function is given yet.
clLoginCB::clLoginCB()
{
    Login00 = 0;
    Login01 = 0;
    Login02 = 0;
    Login03 = 0;
    Login04 = 0;
    Login05 = 0;
    Login06 = 0;
    Login07 = 0;
    Login08 = 0;
}

// clLoginCB::~clLoginCB: nothing of its own to release.
clLoginCB::~clLoginCB()
{
}

// clLoginCB::OnLogin00: slot 0.
void clLoginCB::OnLogin00( unsigned char Result, int Error, int First, int Second, int Third,
    int Fourth, int Fifth, int Sixth, int Seventh )
{
    if ( Login00 != 0 ) {
        Login00( Result, Error, First, Second, Third, Fourth, Fifth, Sixth, Seventh );
    }
}

// clLoginCB::OnLogin01: slot 1.
void clLoginCB::OnLogin01( unsigned char Result, const char* Text, unsigned char Flag, int Error )
{
    if ( Login01 != 0 ) {
        Login01( Result, Text, Flag, Error );
    }
}

// clLoginCB::OnLogin02: slot 2.
void clLoginCB::OnLogin02( unsigned char Result, int Error )
{
    if ( Login02 != 0 ) {
        Login02( Result, Error );
    }
}

// clLoginCB::OnLogin03: slot 3.
void clLoginCB::OnLogin03( unsigned char Result, int Error )
{
    if ( Login03 != 0 ) {
        Login03( Result, Error );
    }
}

// clLoginCB::OnLogin05: slot 5.
void clLoginCB::OnLogin05()
{
    if ( Login05 != 0 ) {
        Login05();
    }
}

// clLoginCB::OnLogin06: slot 6.
void clLoginCB::OnLogin06( unsigned char Result, int Error )
{
    if ( Login06 != 0 ) {
        Login06( Result, Error );
    }
}

// clLoginCB::OnLogin07: slot 7.
void clLoginCB::OnLogin07( unsigned char Result, int Error )
{
    if ( Login07 != 0 ) {
        Login07( Result, Error );
    }
}

// clLoginCB::OnLogin08: slot 8.
void clLoginCB::OnLogin08( unsigned char Result, const char* First, const char* Second, int Error )
{
    if ( Login08 != 0 ) {
        Login08( Result, First, Second, Error );
    }
}
