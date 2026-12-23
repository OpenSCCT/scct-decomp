// versus_ubi_lobby_client.h -- the lobby client of the ubi.com library
//
// The class has no type information: its name and the names of its members are invented. A
// request and a reader carry the number of their message type.

#ifndef VERSUS_UBI_LOBBY_CLIENT_H
#define VERSUS_UBI_LOBBY_CLIENT_H

#include "versus_ubi_string.h"

#include "versus_ubi_callbacks.h"
#include "versus_ubi_connection.h"
#include "versus_ubi_lobby_servers.h"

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
    bool ReadJoined( int* Parts, unsigned short* Kind, int* RoomId );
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

    bool SendRequest17( int RoomId, int ServerId, const char* Text, int Number );
    bool SendRequest18( int RoomId, int ServerId, const char* Text, bool bFlag,
        const char* Second, int Number );
    bool SendRequest08( int RoomId, int ServerId );
    bool SendRequest0c( int RoomId, int ServerId, const char* Name, const char* Password,
        unsigned short Kind, unsigned short First, unsigned short Second, const char* Block,
        int BlockSize, const char* SecondBlock, int SecondBlockSize, const char* Third,
        const char* Fourth, const char* Fifth );
    bool SendRequest11( int RoomId, int ServerId, int Number );
    bool SendRequest2d( int RoomId, int ServerId );
    bool SendRequest2c( int RoomId, int ServerId );

    bool CloseConnection();
    bool IsConnected();
    CCurMessage* GetMessage();
    bool OnRouterLost();
    bool OnConnectionLost();
    bool OnMessaged2();
    bool OnMessage03( unsigned char* Result, int* Error );
    bool SendRequest1e( int RoomId, int ServerId, const clDataList* Data );
    bool SendRequest1f( int RoomId, int ServerId, signed char, signed char, signed char, int, int,
        const char*, const void*, int, const void*, int );
    bool SendRequest21( int RoomId, int ServerId, const void* Block, int BlockSize,
        const char* Name, unsigned short Kind );

    bool SendRequest46( int RoomId, int ServerId );
    bool SendRequest0a( int RoomId, int ServerId, const char* First, const char* Second );
    bool SendRequest23( int RoomId, int ServerId );
    bool SendRequest22( int RoomId, int ServerId );
    bool SendRequest0f( int RoomId, int ServerId );
    bool SendRequest09( int RoomId, int ServerId, int Number );
    bool SendRequest24( int RoomId, int ServerId, const char* First, const char* Second );
    bool SendRequest28( int RoomId, int ServerId, const char* Text );
    bool SendRequest2a( const void* Block, int BlockSize );
    bool SendRequest6a( const char* Text );
    bool SendRequest6d( const char* Text );
    // EnterRoom: reads the description of a room and makes its server the room server.
    bool EnterRoom( const clDataList* Data, unsigned short* Kind, char* Name, int* RoomId,
        int* ServerId, int* Field_4, int* Field_5, unsigned short* Field_6, char* Address,
        char* Field_8, char* Field_9, void* Block, int BlockSize, int* Field_b, int* Field_c,
        int* Field_d );
    bool EnterRoom( const clDataList* Data, unsigned short* Kind, char* Name, int* RoomId,
        int* ServerId, int* Field_4, int* Field_5, unsigned short* Field_6, char* Address,
        char* Field_8, char* Field_9, char* Field_10, char* Field_11, void* Block,
        int BlockSize, int* Field_c, int* Field_d, int* Field_e, int* Field_f, char* Field_12,
        char* Field_13, int* Field_b );
    bool ReadAnswer09( unsigned char* Result, int* Number, int* Second );
    bool ReadBinary( int* Number, int* ServerId, char* Buffer, const int* Size, char* Text,
        char* Second, unsigned short* Kind );
    bool SetCallbacks( clLobbyCB* InCallbacks );
    bool CheckIdle();
    bool HandleAnswer12();
    bool HandleDisconnect();
    void SetConnected( bool bInConnected )
    {
        bConnected = bInConnected;
    }
    bool ReadAnswer17( unsigned char* Result, int* Error, char* Text, int* Number, int* ServerId );
    bool ReadAnswer18( unsigned char* Result, int* Error, char* Text, int* Number, int* ServerId );
    bool ReadLeave();
    bool ReadAnswer03( unsigned char* Result, int* Error );
    bool ReadAnswer37( int* LobbyId, int* ServerId );
    bool ReadAnswer0c( unsigned char* Result, int* Error, char* Text, int* Number, int* Second );
    bool ReadAnswer11( unsigned char* Result, int* Error, int* Number, int* ServerId );
    bool ReadAnswer3b( int* Number, int* ServerId, char* Text, char* Second, char* Third );
    bool ReadAnswer1b( unsigned char* Result, int* Error, char* Text, int* Number, int* ServerId );
    bool ReadAnswer0a( unsigned char* Result, int* Error, char* Text, int* Number, int* ServerId );
    bool ReadAnswer3d( int* Number, int* ServerId, char* Text );
    bool ReadAnswer39( int* Number, int* ServerId, int* Second );
    bool ReadAnswer0e( unsigned char* Result, int* Error, int* Number, int* ServerId, int* Second );
    bool ReadAnswer08( unsigned char* Result, int* Error, int* Number, int* ServerId );
    bool ReadAnswer3e( int* Number, int* ServerId, int* Second );
    bool ReadAnswer1f( unsigned char* Result, int* Error, int* Number, int* ServerId );
    bool ReadAnswer1e( unsigned char* Result, int* Error, int* Number );
    bool ReadAnswer20();
    bool ReadAnswer0f( unsigned char* Result, int* Error, int* Number, int* ServerId );
    bool ReadAnswer21( unsigned char* Result, int* Error, int* Number, int* ServerId );
    bool ReadAnswer29( unsigned char* Result, int* Error, int* Number, int* ServerId );
    bool ReadAnswer24( unsigned char* Result, int* Error, int* Number, int* ServerId, char* Text );
    bool ReadAnswer28( unsigned char* Result, int* Error, int* Number, int* ServerId, char* Text );
    bool ReadAnswer3f( int* Number, int* ServerId, char* Text );
    bool ReadAnswer41( int* Number, int* ServerId );
    bool ReadAnswer12( int* ServerId );
    bool ReadAnswer06( int* ServerId );
    bool ReadAnswer2a( unsigned char* Result, int* Error );

    // HasName: whether the names asked for hold a name, or there are none.
    bool HasName( const char* Name );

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
    CLobbySrvConnectionList* Connection;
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
