// versus_ubi_friends_login_callbacks.cpp -- the ubi.com library's friends and login callbacks
//
// clFriendsCB and clLoginCB implement the callback interfaces with one optional function each: a
// slot passes its arguments on when the function was given. The class names and their bases come
// from the type information; every other name is invented, and a function is known by its slot.

void* __stdcall UbiAllocate( unsigned int Size ) throw();
void __stdcall UbiRelease( void* Memory ) throw();

namespace ExtAlloc {
    // OverrideAllocOperators: sends new and delete to the library's allocator.
    class OverrideAllocOperators {
    public:
        static void* __stdcall operator new( unsigned int Size )
        {
            return UbiAllocate( Size );
        }

        static void __stdcall operator delete( void* Memory )
        {
            UbiRelease( Memory );
        }

    protected:
        OverrideAllocOperators()
        {
        }

        ~OverrideAllocOperators()
        {
        }
    };
}

// clExtalloc_Override_Baseclass: gives an object a virtual destructor and the library's allocator.
class clExtalloc_Override_Baseclass : public virtual ExtAlloc::OverrideAllocOperators {
public:
    virtual ~clExtalloc_Override_Baseclass()
    {
    }
};

// clFriendsCallbacks: what the friends service reports.
class clFriendsCallbacks {
public:
    virtual void OnFriends00( unsigned char Result, int Error ) = 0;
    virtual void OnFriends01( unsigned char Result, int Error, const char* Name ) = 0;
    virtual void OnFriends02( const char* Name, int Status, const char* Text, int Value ) = 0;
    virtual void OnFriends03( int First, int Second ) = 0;
    virtual void OnFriends04( int First, int Second ) = 0;
    virtual void OnFriends05( int First ) = 0;
    virtual void OnFriends06( int First ) = 0;
    virtual void OnFriends07( int First, int Second, int Third ) = 0;
    virtual void OnFriends08( unsigned char Result, int Error, const char* Name ) = 0;
    virtual void OnFriends09( int First, int Second, int Third ) = 0;
    virtual void OnFriends10( unsigned char Result, int Error, const char* Name ) = 0;
    virtual void OnFriends11( unsigned char Result, int Error ) = 0;
    virtual void OnFriends12( unsigned char Result, int Error ) = 0;
    virtual void OnFriends13( int First, int Second, int Third, int Fourth, int Fifth,
        int Sixth ) = 0;
    virtual void OnFriends14( unsigned char Result, int Error, const char* First,
        const char* Second, const char* Third ) = 0;
    virtual void OnFriends15( unsigned char Result, int Error, const char* First,
        const char* Second, const char* Third ) = 0;
};

// clFriendsCB: the friends callbacks as functions, each of which may be missing.
class clFriendsCB : public clFriendsCallbacks, public virtual clExtalloc_Override_Baseclass {
public:
    clFriendsCB();
    virtual ~clFriendsCB();

    virtual void OnFriends00( unsigned char Result, int Error );
    virtual void OnFriends01( unsigned char Result, int Error, const char* Name );
    virtual void OnFriends02( const char* Name, int Status, const char* Text, int Value );
    virtual void OnFriends03( int First, int Second );
    virtual void OnFriends04( int First, int Second );
    virtual void OnFriends05( int First );
    virtual void OnFriends06( int First );
    virtual void OnFriends07( int First, int Second, int Third );
    virtual void OnFriends08( unsigned char Result, int Error, const char* Name );
    virtual void OnFriends09( int First, int Second, int Third );
    virtual void OnFriends10( unsigned char Result, int Error, const char* Name );
    virtual void OnFriends11( unsigned char Result, int Error );
    virtual void OnFriends12( unsigned char Result, int Error );
    virtual void OnFriends13( int First, int Second, int Third, int Fourth, int Fifth, int Sixth );
    virtual void OnFriends14( unsigned char Result, int Error, const char* First,
        const char* Second, const char* Third );
    virtual void OnFriends15( unsigned char Result, int Error, const char* First,
        const char* Second, const char* Third );

    void ( __stdcall* Friends00 )( unsigned char, int );
    void ( __stdcall* Friends01 )( unsigned char, int, const char* );
    void ( __stdcall* Friends02 )( const char*, int, const char*, int );
    void ( __stdcall* Friends03 )( int, int );
    void ( __stdcall* Friends04 )( int, int );
    void ( __stdcall* Friends05 )( int );
    void ( __stdcall* Friends06 )( int );
    void ( __stdcall* Friends07 )( int, int, int );
    void ( __stdcall* Friends08 )( unsigned char, int, const char* );
    void ( __stdcall* Friends09 )( int, int, int );
    void ( __stdcall* Friends10 )( unsigned char, int, const char* );
    void ( __stdcall* Friends11 )( unsigned char, int );
    void ( __stdcall* Friends12 )( unsigned char, int );
    void ( __stdcall* Friends13 )( int, int, int, int, int, int );
    void ( __stdcall* Friends14 )( unsigned char, int, const char*, const char*, const char* );
    void ( __stdcall* Friends15 )( unsigned char, int, const char*, const char*, const char* );
};

// clLoginCallbacks: what the login service reports.
class clLoginCallbacks {
public:
    virtual void OnLogin00( unsigned char Result, int Error, int First, int Second, int Third,
        int Fourth, int Fifth, int Sixth, int Seventh ) = 0;
    virtual void OnLogin01( unsigned char Result, int Error, unsigned char Flag, int Value ) = 0;
    virtual void OnLogin02( unsigned char Result, int Error ) = 0;
    virtual void OnLogin03( unsigned char Result, int Error ) = 0;
    virtual void OnLogin04( int First, int Second ) = 0;
    virtual void OnLogin05() = 0;
    virtual void OnLogin06( unsigned char Result, int Error ) = 0;
    virtual void OnLogin07( unsigned char Result, int Error ) = 0;
    virtual void OnLogin08( unsigned char Result, int Error, int First, int Second ) = 0;
};

// clLoginCB: the login callbacks as functions, each of which may be missing.
class clLoginCB : public clLoginCallbacks, public virtual clExtalloc_Override_Baseclass {
public:
    clLoginCB();
    virtual ~clLoginCB();

    virtual void OnLogin00( unsigned char Result, int Error, int First, int Second, int Third,
        int Fourth, int Fifth, int Sixth, int Seventh );
    virtual void OnLogin01( unsigned char Result, int Error, unsigned char Flag, int Value );
    virtual void OnLogin02( unsigned char Result, int Error );
    virtual void OnLogin03( unsigned char Result, int Error );
    virtual void OnLogin04( int First, int Second );
    virtual void OnLogin05();
    virtual void OnLogin06( unsigned char Result, int Error );
    virtual void OnLogin07( unsigned char Result, int Error );
    virtual void OnLogin08( unsigned char Result, int Error, int First, int Second );

    void ( __stdcall* Login00 )( unsigned char, int, int, int, int, int, int, int, int );
    void ( __stdcall* Login01 )( unsigned char, int, unsigned char, int );
    void ( __stdcall* Login02 )( unsigned char, int );
    void ( __stdcall* Login03 )( unsigned char, int );
    void ( __stdcall* Login04 )( int, int );
    void ( __stdcall* Login05 )();
    void ( __stdcall* Login06 )( unsigned char, int );
    void ( __stdcall* Login07 )( unsigned char, int );
    void ( __stdcall* Login08 )( unsigned char, int, int, int );
};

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

// clFriendsCB::OnFriends08: slot 8.
void clFriendsCB::OnFriends08( unsigned char Result, int Error, const char* Name )
{
    if ( Friends08 != 0 ) {
        Friends08( Result, Error, Name );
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

// clFriendsCB::OnFriends14: slot 14.
void clFriendsCB::OnFriends14( unsigned char Result, int Error, const char* First,
    const char* Second, const char* Third )
{
    if ( Friends14 != 0 ) {
        Friends14( Result, Error, First, Second, Third );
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
void clLoginCB::OnLogin01( unsigned char Result, int Error, unsigned char Flag, int Value )
{
    if ( Login01 != 0 ) {
        Login01( Result, Error, Flag, Value );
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
void clLoginCB::OnLogin08( unsigned char Result, int Error, int First, int Second )
{
    if ( Login08 != 0 ) {
        Login08( Result, Error, First, Second );
    }
}
