// versus_import_winsock.cpp -- calls into WS2_32.dll that go through the linker's jumps
// Driver_ functions are scaffolding for the link, not part of a unit: the unit is the jump that the
// linker adds because a function is declared without __declspec(dllimport).
// WS2_32.dll exports these functions by ordinal; the names are those of the public Winsock interface.

typedef unsigned int SOCKET;
struct sockaddr;
struct hostent;
struct fd_set;
struct timeval;
struct WSADATA;

extern "C" {
int __stdcall WSAStartup( unsigned short Version, WSADATA *Data );
int __stdcall WSACleanup();
SOCKET __stdcall socket( int Family, int Type, int Protocol );
int __stdcall closesocket( SOCKET Socket );
int __stdcall shutdown( SOCKET Socket, int How );
int __stdcall bind( SOCKET Socket, const sockaddr *Address, int Length );
int __stdcall listen( SOCKET Socket, int Backlog );
SOCKET __stdcall accept( SOCKET Socket, sockaddr *Address, int *Length );
int __stdcall sendto( SOCKET Socket, const char *Data, int Size, int Flags, const sockaddr *To, int Length );
int __stdcall recvfrom( SOCKET Socket, char *Data, int Size, int Flags, sockaddr *From, int *Length );
int __stdcall select( int Count, fd_set *Read, fd_set *Write, fd_set *Except, const timeval *Timeout );
int __stdcall __WSAFDIsSet( SOCKET Socket, fd_set *Set );
int __stdcall ioctlsocket( SOCKET Socket, long Command, unsigned long *Argument );
int __stdcall getsockopt( SOCKET Socket, int Level, int Name, char *Value, int *Length );
int __stdcall setsockopt( SOCKET Socket, int Level, int Name, const char *Value, int Length );
int __stdcall getsockname( SOCKET Socket, sockaddr *Address, int *Length );
int __stdcall gethostname( char *Name, int Length );
hostent * __stdcall gethostbyname( const char *Name );
unsigned long __stdcall inet_addr( const char *Text );
unsigned long __stdcall ntohl( unsigned long Value );
unsigned short __stdcall ntohs( unsigned short Value );
unsigned short __stdcall htons( unsigned short Value );
}

// Driver_Names: scaffolding for the link.
unsigned long Driver_Names( char *Name, WSADATA *Data )
{
    WSAStartup( 2, Data );
    gethostname( Name, 1 );
    if ( gethostbyname( Name ) == 0 ) {
        WSACleanup();
    }
    return ntohl( inet_addr( Name ) ) + ntohs( 1 ) + htons( 2 );
}

// Driver_Sockets: scaffolding for the link.
SOCKET Driver_Sockets( sockaddr *Address, int *Length, fd_set *Set, char *Data, unsigned long *Argument )
{
    SOCKET Socket = socket( 1, 2, 3 );

    ioctlsocket( Socket, 1, Argument );
    getsockopt( Socket, 1, 2, Data, Length );
    setsockopt( Socket, 1, 2, Data, 4 );
    bind( Socket, Address, 1 );
    getsockname( Socket, Address, Length );
    listen( Socket, 1 );
    select( 1, Set, 0, 0, 0 );
    if ( __WSAFDIsSet( Socket, Set ) ) {
        recvfrom( Socket, Data, 1, 0, Address, Length );
        sendto( Socket, Data, 1, 0, Address, 1 );
    }
    shutdown( Socket, 1 );
    closesocket( Socket );
    return accept( Socket, Address, Length );
}
