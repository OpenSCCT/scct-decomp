// versus_ubi_account_client.h -- the ubi.com library's client for the user's account
//
// clLoginCB, clExtalloc_Override_Baseclass and CCurMessage are named by the program's type
// information. Every other name is invented. A function named after a number handles or sends the
// message with that number.

#ifndef VERSUS_UBI_ACCOUNT_CLIENT_H
#define VERSUS_UBI_ACCOUNT_CLIENT_H

#include "versus_ubi_callbacks.h"
#include "versus_ubi_connection.h"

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
    bool SetConnection( CConnection* InConnection, CMsgQueue* InMessages );
    bool ClearConnection();
    bool Open( const char* Address, unsigned short Port );
    bool OnRouterLost();
    bool SendRequest66( const char* First, const char* Second, const char* Third, bool bFourth );
    bool SendRequest4d( const char* Text );
    bool SendRequest5d();
    bool SendRequest13( const char* Text );
    bool SendRequest62( const char* First, const char* Second, const char* Third,
        const char* Fourth, const char* Fifth );
    bool SendRequest01( const char* First, const char* Second, const char* Third,
        const char* Fourth, const char* Fifth, const char* Sixth, const char* Seventh );
    bool SendRequestde( const char* Text );

    // ReadReply<number>: reads the reply to a request, ReadMessage<number> a message that comes
    // on its own.
    bool ReadReply01( unsigned char* Result, int* Error );
    bool ReadReply13( unsigned char* Result, char* First, char* Second, char* Third, char* Fourth,
        char* Fifth, char* Name, char* Last, int* Error );
    bool ReadReply4d( unsigned char* Result, int* Error );
    bool ReadReply5d( unsigned char* Result, char* Text, int* Number, int* Error );
    bool ReadReply62( unsigned char* Result, int* Error );
    bool ReadReply66( unsigned char* Result, int* Error );
    bool ReadReplyde( unsigned char* Result, char* First, char* Second, int* Error );
    bool ReadMessageb5( int* Number, char* Text );

    // OnMessage<number>: hands a message of one type to the callbacks.
    bool OnMessage01();
    bool OnMessage13();
    bool OnMessage4d();
    bool OnMessage5d();
    bool OnMessage62();
    bool OnMessage66();
    bool OnMessageb5();
    bool OnMessagede();

private:
    // TakeMessage: replaces the held message by the next one of a type.
    void TakeMessage( unsigned short Type );
    void CopyText( char* Target, const char* Source );
    bool ReadResult( unsigned char Type, unsigned char* Result, int* Error );

    CCurMessage* Message;
    CConnection* Connection;
    CMsgQueue* Messages;
    clLoginCB* Callbacks;
    bool bUserCallbacks;
};


#endif
