// account_client.h -- the ubi.com library's client for the user's account
//
// clLoginCB, clExtalloc_Override_Baseclass and CCurMessage are named by the program's type
// information. Every other name is invented. A function named after a number handles or sends the
// message with that number.

#ifndef CAMPAIGN_UBI_ACCOUNT_CLIENT_H
#define CAMPAIGN_UBI_ACCOUNT_CLIENT_H

#include "ubi_callbacks.h"
#include "connection.h"

// AccountClient: logging on, and the player's account.
class AccountClient : public virtual ExtAlloc::OverrideAllocOperators {
public:
    AccountClient()
    {
        Message = 0;
        Connection = 0;
        Messages = 0;
        Callbacks = new clLoginCB;
        bUserCallbacks = false;
    }

    ~AccountClient();
    void SetCallbacks( clLoginCB* InCallbacks );
    bool SetConnection( CConnection* InConnection, CMsgQueue* InMessages );
    bool ClearConnection();
    bool Open( const char* Address, unsigned short Port );
    bool Close();
    bool OnRouterLost();
    bool SendLogin( const char* Name, const char* Password, const char* Version, bool bFourth );
    bool SendLoginWaitModule( const char* Name );
    bool SendJoinWaitModule();
    bool SendSleep();
    bool SendWakeUp();
    bool SendPlayerInfo( const char* Name );
    bool SendModifyUser( const char* Password, const char* First, const char* Second,
        const char* Third, const char* Fourth );
    bool SendNewUserRequest( const char* Version, const char* Name, const char* Password,
        const char* First, const char* Second, const char* Third, const char* Fourth );
    bool SendMessageOfTheDay( const char* Language );

    // ReadReply<number>: reads the reply to a request, ReadMessage<number> a message that comes
    // on its own.
    bool ReadNewUserRequest( unsigned char* Result, int* Error );
    bool ReadPlayerInfo( unsigned char* Result, char* First, char* Second, char* Third,
        char* Fourth, char* Fifth, char* PlayerName, char* Last, int* Error );
    bool ReadLoginWaitModule( unsigned char* Result, int* Error );
    bool ReadJoinWaitModule( unsigned char* Result, char* Address, int* Number, int* Error );
    bool ReadModifyUser( unsigned char* Result, int* Error );
    bool ReadLogin( unsigned char* Result, int* Error );
    bool ReadMessageOfTheDay( unsigned char* Result, char* UbiText, char* GameText, int* Error );
    bool ReadSystemPage( int* Number, char* Text );

    // OnMessage<number>: hands a message of one type to the callbacks.
    bool OnNewUserRequest();
    bool OnPlayerInfo();
    bool OnLoginWaitModule();
    bool OnJoinWaitModule();
    bool OnModifyUser();
    bool OnLogin();
    bool OnSystemPage();
    bool OnMessageOfTheDay();

    // The game's own functions, one by one.
    bool SetPlayerInfoCallback( clLoginCB::PlayerInfoProc Callback );
    bool SetJoinWaitModuleCallback( clLoginCB::JoinWaitModuleProc Callback );
    bool SetLoginCallback( clLoginCB::LoginProc Callback );
    bool SetLoginWaitModuleCallback( clLoginCB::LoginWaitModuleProc Callback );
    bool SetNewUserRequestCallback( clLoginCB::NewUserRequestProc Callback );
    bool SetModifyUserCallback( clLoginCB::ModifyUserProc Callback );
    bool SetMessageOfTheDayCallback( clLoginCB::MessageOfTheDayProc Callback );
    bool SetSystemPageCallback( clLoginCB::SystemPageProc Callback );
    bool SetRouterLostCallback( clLoginCB::RouterLostProc Callback );

private:
    // TakeMessage: replaces the held message by the next one of a type.
    void TakeMessage( int Type );
    void CopyText( char* Target, const char* Source );
    bool ReadResult( unsigned char Type, unsigned char* Result, int* Error );

    CCurMessage* Message;
    CConnection* Connection;
    CMsgQueue* Messages;
    clLoginCB* Callbacks;
    bool bUserCallbacks;
};


#endif
