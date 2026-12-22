// versus_ubi_gl_client.h -- clGLClient, the front object of the ubi.com library
//
// clGLClient and the classes of callbacks are named by the type information of the image.
// The names of the members are invented, except those that are placeholders: what a callback is
// told is not established here, so it is named after its slot.

#ifndef VERSUS_UBI_GL_CLIENT_H
#define VERSUS_UBI_GL_CLIENT_H

#include "versus_ubi_clients.h"

// clLoginCallbacks: hears of the log-on.
class clLoginCallbacks {
public:
    virtual void UnkFunc_slot0() = 0;
    virtual void UnkFunc_slot1() = 0;
    virtual void UnkFunc_slot2() = 0;
    virtual void UnkFunc_slot3() = 0;
    virtual void UnkFunc_slot4() = 0;
    virtual void UnkFunc_slot5() = 0;
    virtual void UnkFunc_slot6() = 0;
    virtual void UnkFunc_slot7() = 0;
    virtual void UnkFunc_slot8() = 0;
};

// clFriendsCallbacks: hears of the friends.
class clFriendsCallbacks {
public:
    virtual void UnkFunc_slot0() = 0;
    virtual void UnkFunc_slot1() = 0;
    virtual void UnkFunc_slot2() = 0;
    virtual void UnkFunc_slot3() = 0;
    virtual void UnkFunc_slot4() = 0;
    virtual void UnkFunc_slot5() = 0;
    virtual void UnkFunc_slot6() = 0;
    virtual void UnkFunc_slot7() = 0;
    virtual void UnkFunc_slot8() = 0;
    virtual void UnkFunc_slot9() = 0;
    virtual void UnkFunc_slot10() = 0;
    virtual void UnkFunc_slot11() = 0;
};

// clPersistentCallbacks: hears of the persistent data.
class clPersistentCallbacks {
public:
    virtual void UnkFunc_slot0() = 0;
    virtual void UnkFunc_slot1() = 0;
    virtual void UnkFunc_slot2() = 0;
    virtual void UnkFunc_slot3() = 0;
};

// clLadderQueryCallbacks: hears of the ladders.
class clLadderQueryCallbacks {
public:
    virtual void UnkFunc_slot0() = 0;
};

// FAKEMATCH: the original is five members of UbiClients itself, which versus_ubi_clients.h does
// not declare yet.
class UbiClientsWithSetters : public UbiClients {
public:
    bool SetLoginCallbacks( clLoginCallbacks* Callbacks );
    bool SetFriendsCallbacks( clFriendsCallbacks* Callbacks );
    bool SetLobbyCallbacks( clLobbyCallbacks* Callbacks );
    bool SetPersistentCallbacks( clPersistentCallbacks* Callbacks );
    bool SetLadderCallbacks( clLadderQueryCallbacks* Callbacks );
    bool OpenRouter( const char* Address, int Port );
    int SendQueryRequest4f( const char* Name );
    int SendQueryRequest50( const char* Name );
    bool AskPlayers( const char** Names, unsigned Count, bool bInfo );
};

// clGLClient: the front object. Everything it is asked goes to the clients behind it.
class clGLClient : public clLoginCallbacks,
                   public clFriendsCallbacks,
                   public clLobbyCallbacks,
                   public clPersistentCallbacks,
                   public clLadderQueryCallbacks {
public:
    enum { ErrorNotOpen = 0x82255001 };

    clGLClient();
    virtual ~clGLClient();

    bool OpenRouter( const char* Address, unsigned short Port );
    int SendQueryRequest4f( const char* Name );
    int SendQueryRequest50( const char* Name );
    int SendQueryRequest54();
    bool OpenLobby( const char* Name, signed char Flag, unsigned short LocalPort );
    bool SendLobbyRequest0c( int ServerId, int RoomId, const char* Name, const char* Password,
        unsigned short Kind, unsigned short First, unsigned short Second, const char* Block,
        int BlockSize, const char* SecondBlock, int SecondBlockSize, const char* Third,
        const char* Fourth, const char* Fifth );
    bool SendLobbyRequest1f( int ServerId, int RoomId, signed char unk_a2, signed char unk_a3,
        signed char unk_a4, int unk_a5, int unk_a6, const char* Text, const void* Block,
        int BlockSize, const void* SecondBlock, int SecondBlockSize );
    bool AskPlayers( const char** Names, unsigned Count );
    bool AskPlayersInfo( const char** Names, unsigned Count );

    UbiClientsWithSetters* Clients;
};

// Whether a clGLClient exists.
extern bool bClientExists;

#endif
