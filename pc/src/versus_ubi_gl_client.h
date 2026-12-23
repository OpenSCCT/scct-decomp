// versus_ubi_gl_client.h -- clGLClient, the front object of the ubi.com library
//
// clGLClient and the classes of callbacks are named by the type information of the image.
// The names of the members are invented, except those that are placeholders: what a callback is
// told is not established here, so it is named after its slot.

#ifndef VERSUS_UBI_GL_CLIENT_H
#define VERSUS_UBI_GL_CLIENT_H

#include "versus_ubi_clients.h"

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
    bool SendLobbyRequest0c( int RoomId, int ServerId, const char* Name, const char* Password,
        unsigned short Kind, unsigned short First, unsigned short Second, const char* Block,
        int BlockSize, const char* SecondBlock, int SecondBlockSize, const char* Third,
        const char* Fourth, const char* Fifth );
    bool SendLobbyRequest1f( int RoomId, int ServerId, signed char unk_a2, signed char unk_a3,
        signed char unk_a4, int unk_a5, int unk_a6, const char* Text, const void* Block,
        int BlockSize, const void* SecondBlock, int SecondBlockSize );
    bool SendAccountRequest66( const char* Name, const char* Password, const char* Version,
        bool bFlag );
    bool SendLobbyRequest18( int RoomId, int ServerId, const char* Text, bool bFlag,
        const char* Second, int Number );
    bool SendLobbyRequest21( int RoomId, int ServerId, const void* Block, int BlockSize,
        unsigned short Kind, const char* Text );
    bool SetLadderGroup( const char* Name, bool bFlag );
    bool AskPlayers( const char** Names, unsigned Count );
    bool AskPlayersInfo( const char** Names, unsigned Count );

    UbiClients* Clients;
};

// Whether a clGLClient exists.
extern bool bClientExists;

#endif
