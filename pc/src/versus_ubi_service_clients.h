// versus_ubi_service_clients.h -- two ubi.com clients that send requests and read the replies
//
// Neither class has type information: the class, member and function names are invented.

#ifndef VERSUS_UBI_SERVICE_CLIENTS_H
#define VERSUS_UBI_SERVICE_CLIENTS_H

#include "versus_ubi_connection.h"

// UbiQueryClient: the requests 0x4f, 0x50 and 0x54 and the replies to them.
class UbiQueryClient {
public:
    bool ReadReply98( unsigned char* Result, int* Error, char* First, char* Second, char* Third );
    int SendRequest4f( const char* Text );
    int SendRequest50( const char* Text );
    int SendRequest54();
    bool ReadReply4f( int* Status, char* Text );
    bool ReadReply50( int* Status, char* Text );
    bool ReadReply54( int* Status );
    bool ReadReply55( char* Text );

private:
    void TakeMessage( unsigned char Type );
    bool ReadResult( unsigned char Type, unsigned char* Result, int* Error );

    int unk_00;
    CCurMessage* Message;
    CConnection* Connection;
    CMsgQueue* Messages;
};

// UbiAccountClient: logging on, creating and changing an account, and the replies.
class UbiAccountClient {
public:
    bool Open( const char* Address, unsigned short Port );
    bool SendRequest66( const char* First, const char* Second, const char* Third, bool bFourth );
    bool SendRequest4d( const char* Text );
    bool SendRequest5d();
    bool SendRequest13( const char* Text );
    bool SendRequest62( const char* First, const char* Second, const char* Third,
        const char* Fourth, const char* Fifth );
    bool SendRequest01( const char* First, const char* Second, const char* Third,
        const char* Fourth, const char* Fifth, const char* Sixth, const char* Seventh );
    bool SendRequestde( const char* Text );
    bool ReadReply13( unsigned char* Result, char* First, char* Second, char* Third, char* Fourth,
        char* Fifth, char* Name, char* Last, int* Error );
    bool ReadReply5d( unsigned char* Result, char* Text, int* Number, int* Error );
    bool ReadMessageb5( int* Number, char* Text );
    bool ReadReplyde( unsigned char* Result, char* First, char* Second, int* Error );

private:
    void TakeMessage( unsigned short Type );
    void CopyText( char* Target, const char* Source );
    bool ReadResult( unsigned char Type, unsigned char* Result, int* Error );

    int unk_00;
    CCurMessage* Message;
    CConnection* Connection;
    CMsgQueue* Messages;
};

#endif
