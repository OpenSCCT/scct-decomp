// versus_ubi_lobby_client.h -- the first half of the lobby client of the ubi.com library
//
// The class has no type information: its name and the names of its members are invented. A
// request and a reader carry the number of their message type.

#ifndef VERSUS_UBI_LOBBY_CLIENT_H
#define VERSUS_UBI_LOBBY_CLIENT_H

#include "versus_ubi_string.h"

namespace _STL {
    // The vector under clDataBin. Its destructor stays a call in the lobby client: the image
    // has it on its own, at 0x2bff70. With the body in sight the compiler drops exception
    // states around a clDataBin.
    template <>
    class vector<char, ExtAlloc::Allocator<char> >
        : public _Vector_base<char, ExtAlloc::Allocator<char> > {
    public:
        explicit vector( const ExtAlloc::Allocator<char>& Allocator = ExtAlloc::Allocator<char>() )
            : _Vector_base<char, ExtAlloc::Allocator<char> >( Allocator )
        {
        }

        ~vector();

        char* begin()
        {
            return _M_start;
        }

        const char* begin() const
        {
            return _M_start;
        }

        char* end()
        {
            return _M_finish;
        }

        const char* end() const
        {
            return _M_finish;
        }

        size_t size() const
        {
            return end() - begin();
        }

        void insert( char* Position, const char* First, const char* Last );
    };
}

#include "versus_ubi_connection.h"

namespace _STL {
    // Identity: what a set takes its keys with.
    template <class T>
    struct Identity {
        const T& operator()( const T& Value ) const
        {
            return Value;
        }
    };

    template <class K, class Compare, class A>
    class set {
    public:
        typedef Rb_tree<K, K, Identity<K>, Compare, A> Tree_type;

        set()
            : Tree( Compare(), A() )
        {
        }

        void clear()
        {
            Tree.clear();
        }

        Tree_type Tree;
    };
}

namespace ExtAlloc {
    template <class K, class Compare>
    class set : public _STL::set<K, Compare, Allocator<K> >, public virtual OverrideAllocOperators {
    public:
        set()
        {
        }
    };
}

// The connection to a lobby server.
class LobbyConnection : public virtual ExtAlloc::OverrideAllocOperators {
public:
    LobbyConnection( CConnection* InRouter );
    virtual ~LobbyConnection();
    bool Send( int ServerId, int RoomId, int MessageType, int Priority, clDataList Data );
    bool ConfirmServer( int ServerId );

    unsigned char unk_08[0xbc - 8];
    char Name[0x10];
    char Password[0x81];
    char Version[0x81];
    unsigned char unk_1ce[0x1dc - 0x1ce];
};

// clExtalloc_Override_Baseclass: gives an object a virtual destructor and the library's
// allocator.
class clExtalloc_Override_Baseclass : public virtual ExtAlloc::OverrideAllocOperators {
public:
    virtual ~clExtalloc_Override_Baseclass()
    {
    }
};

// clLobbyCallbacks, clLobbyCB: what hears from the lobby, and the library's own version of it.
class clLobbyCallbacks {
public:
    virtual void UnkCallback_00() = 0;
};

class clLobbyCB : public clLobbyCallbacks, public virtual clExtalloc_Override_Baseclass {
public:
    clLobbyCB();
    virtual void UnkCallback_00();

    unsigned char unk_08[0xc0 - 0x10];
};

namespace _STL {
    // The tree of a set of strings. Two of its members differ from the general ones in
    // versus_ubi_stl.h in how many calls they are made of, which the inliner counts: the
    // storage converts its allocator with a cast, and erase_branch destroys a node in place.
    template <>
    class Rb_tree_base<string, ExtAlloc::Allocator<string> > {
    public:
        typedef Rb_tree_node<string> Node;
        typedef ExtAlloc::Allocator<Node> Node_allocator;

        Rb_tree_base( const ExtAlloc::Allocator<string>& InAllocator )
            : Header( (const Node_allocator&)InAllocator, (Node*)0 )
        {
            Header.Data = Header.allocate( 1 );
        }

        ~Rb_tree_base()
        {
            Header.deallocate( Header.Data, 1 );
        }

        alloc_proxy<Node*, Node, Node_allocator> Header;
    };

    typedef Rb_tree<string, string, Identity<string>, less<string>,
        ExtAlloc::Allocator<string> > String_tree;

    template <>
    inline void String_tree::erase_branch( Rb_tree_node<string>* Branch )
    {
        while ( Branch != 0 ) {
            erase_branch( right( Branch ) );

            Rb_tree_node<string>* Next = left( Branch );

            destroy( &Branch->Value );
            Header.deallocate( Branch, 1 );
            Branch = Next;
        }
    }
}

// The lobby client: one connection to the lobby server a game is played through.
class LobbyClient : public virtual ExtAlloc::OverrideAllocOperators {
public:
    LobbyClient();
    ~LobbyClient();
    void WaitFor( int MessageType );
    bool CheckReply( unsigned short MessageType, unsigned char* Result, int* Error );
    bool ReadJoined( int* ServerId, unsigned short* Kind, int* LobbyId );
    unsigned short ReadLeft();
    int GetBlockSize( const clDataList* Data );
    bool ReadBlockSize( int* Size );
    bool ReadRoom( const clDataList* Data, unsigned short* Kind, char* Name, int* RoomId,
        int* ServerId, int* Field_4, int* Field_5, unsigned short* Field_6, char* Address,
        char* Field_8, char* Field_9, char* Field_10, char* Field_11, void* Block,
        int BlockSize, int* Field_c, int* Field_d, int* Field_e, int* Field_f, char* Field_12,
        char* Field_13, int* Field_b );
    bool ReadRoom( const clDataList* Data, unsigned short* Kind, char* Name, int* RoomId,
        int* ServerId, int* Field_4, int* Field_5, unsigned short* Field_6, char* Address,
        char* Field_8, char* Field_9, void* Block, int BlockSize, int* Field_b, int* Field_c,
        int* Field_d );
    bool OpenConnection( CConnection* InRouter, CMsgQueue* InMessages,
        const char* Name, const char* Password, const char* Version );
    bool ReadConfirmation();
    bool SendLogon( const char* Name, signed char InFlag, unsigned short InLocalPort );
    bool ConfirmServer( int ServerId );
    void ForgetName( const char* Name );

    bool SendRequest17( int ServerId, int RoomId, const char* Text, int Number );
    bool SendRequest18( int ServerId, int RoomId, const char* Text, bool bFlag,
        const char* Second, int Number );
    bool SendRequest08( int ServerId, int RoomId );
    bool SendRequest0c( int ServerId, int RoomId, const char* Name, const char* Password,
        unsigned short Kind, unsigned short First, unsigned short Second, const char* Block,
        int BlockSize, const char* SecondBlock, int SecondBlockSize, const char* Third,
        const char* Fourth, const char* Fifth );
    bool SendRequest11( int ServerId, int RoomId, int Number );
    bool SendRequest2d( int ServerId, int RoomId );
    bool SendRequest2c( int ServerId, int RoomId );

    bool CloseConnection();
    bool IsConnected();
    CCurMessage* GetMessage();
    bool OnRouterLost();
    bool OnConnectionLost();
    bool OnMessaged2();
    bool OnMessage03( unsigned char* Result, int* Error );
    bool SendRequest1e( int ServerId, int RoomId, const clDataList* Data );
    bool SendRequest1f( int ServerId, int RoomId, signed char, signed char, signed char, int, int,
        const char*, const void*, int, const void*, int );
    bool SendRequest21( int ServerId, int RoomId, const void* Block, int BlockSize,
        const char* Name, unsigned short Kind );

    // OnMessage<number>: hands a message of one type to the callbacks.
    bool OnMessage06();
    bool OnMessage08();
    bool OnMessage09();
    bool OnMessage0a();
    bool OnMessage0c();
    bool OnMessage0e();
    bool OnMessage0f();
    bool OnMessage11();
    bool OnMessage12();
    bool OnMessage15();
    bool OnMessage17();
    bool OnMessage18();
    bool OnMessage1b();
    bool OnMessage1e();
    bool OnMessage1f();
    bool OnMessage20();
    bool OnMessage21();
    bool OnMessage24();
    bool OnMessage28();
    bool OnMessage29();
    bool OnMessage2a();
    bool OnMessage2b();
    bool OnMessage2d();
    bool OnMessage2e();
    bool OnMessage32();
    bool OnMessage33();
    bool OnMessage35();
    bool OnMessage36();
    bool OnMessage37();
    bool OnMessage38();
    bool OnMessage39();
    bool OnMessage3b();
    bool OnMessage3d();
    bool OnMessage3e();
    bool OnMessage3f();
    bool OnMessage40();
    bool OnMessage41();
    bool OnMessage42();
    bool OnMessage45();
    bool OnMessage47();
    bool OnMessage6a();
    bool OnMessage97();

    unsigned char unk_04[4];
    CCurMessage* Message;
    CConnection* Router;
    LobbyConnection* Connection;
    clLobbyCB* Callbacks;
    bool bUserCallbacks;
    bool bConnected;
    signed char Flag;
    unsigned char unk_1b;
    unsigned short LocalPort;
    unsigned char unk_1e[2];
    CMsgQueue* Messages;
    ExtAlloc::set<_STL::string, _STL::less<_STL::string> > Names;
};

#endif
