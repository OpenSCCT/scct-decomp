// connect_list.h -- the connections a server of the ubi.com library holds
//
// The name clConnectList comes from the type information of the image. The names of the members
// are invented.

#ifndef CAMPAIGN_UBI_CONNECT_LIST_H
#define CAMPAIGN_UBI_CONNECT_LIST_H

#include "../lib/stlport/stlport_tree.h"
#include "connect_elem.h"
#include "pointer_map.h"

// clConnectList: accepts connections and keeps them by the number each one has in this program.
class clConnectList : public clPointerMap<int, clConnectElem*> {
public:
    enum OpenMode { NextFreePort = 1, ThisPortOnly = 2 };
    enum { FirstUserPort = 0x401, LastPort = 0xffff };

    clConnectList( int LinkFlags, unsigned InKeepAliveTime, unsigned char InSender,
        unsigned char InReceiver, int InTimeout, int SendBufferSize, int ReceiveBufferSize );
    virtual ~clConnectList();

    int Open( unsigned short Port, int Mode );
    int Accept();
    int Update();
    bool Update( int* Id );
    bool Remove( int Id );
    bool GetAddress( int Id, char* Text );
    clMessage* GetMessage( int* Id, unsigned char* Link );
    bool Send( int Id, unsigned char Type, unsigned char InSender, unsigned char InReceiver,
        const clDataList* Data );
    bool SendSecure( int Id, unsigned char Type, unsigned char InSender,
        unsigned char InReceiver, const clDataList* Data );
    bool Queue( int Id, clMessage* Message );
    bool SendToAll( unsigned char Type, unsigned char InSender, unsigned char InReceiver,
        const clDataList* Data );
    bool QueueForAll( clMessage* Message );
    bool SendToGame( int Id, unsigned char Type, unsigned short Player, unsigned char Priority,
        const unsigned char* Bytes, unsigned Size );
    bool QueueGameMessage( int Id, clGameMessage* Message );
    bool IsDatagramLinkReady( int Id );
    bool IsSecure( int Id );

private:
    int NewLocalId();
    void SendConnectId( int Id, int LocalId );
    void SendConnectEvent( int Id );
    clMessage* TakeServiceMessage( int* Id );
    clMessage* ReceiveDatagram( int* Id );
    clConnectElem* FindByLocalId( int LocalId );

    clTCPServer* Server;
    UbiDatagramSocket* Udp;
    unsigned KeepAliveTime;
    unsigned char Sender;
    unsigned char Receiver;
    int Timeout;
    UbiMessageKeys* Keys;
    ExtAlloc::map<int, int, _STL::less<int> > LocalIds;     // the connection of every datagram number
};

#endif
