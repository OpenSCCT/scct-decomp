// versus_tcpip_connection_link.cpp -- the constructor of UTcpipConnection, linked in as context
//
// The body of the unit versus-tcpip-connection-constructor. This copy's scaffolding does not take
// the address of the transient package, which the travel launcher keeps in a register. Never a unit
// of its own.
#include "versus_tcpip_connection.h"

extern "C" __declspec(dllimport) TCHAR *__cdecl wcschr(const TCHAR *Text, TCHAR Find);

inline INT Num(const FString &Text) { return Text.ArrayNum; }

// FAKEMATCH: FString::operator*, which in the original reads the count through Num(). The one in
// versus_core_natives.h reads the member and compiles differently here.
inline const TCHAR *TextOf(const FString &Text)
{
    return Num(Text) ? (const TCHAR *)Text.Data : L"";
}

// UTcpipConnection::UTcpipConnection: a host given as four numbers is used as it is, any other
// name is looked up.
UTcpipConnection::UTcpipConnection(SOCKET InSocket, UNetDriver *InDriver, sockaddr_in InRemoteAddr,
    EConnectionState InState, UBOOL InOpenedLocally, const FURL &InURL)
    : UNetConnection(InDriver, InURL), RemoteAddr(InRemoteAddr), Socket(InSocket),
      OpenedLocally(InOpenedLocally)
{
    State = InState;
    MaxPacket = 0x2000;
    PacketOverhead = 0x20;
    OpenTime = appSeconds();
    InitOut();

    if (InOpenedLocally) {
        const TCHAR *Text = TextOf(InURL.Host);
        INT i;
        for (i = 0; i < 4; i++) {
            if (!Text || *Text < '0' || *Text > '9')
                break;
            Text = wcschr(Text, '.');
            if (Text)
                Text++;
        }
        if (i == 4 && !Text)
            RemoteAddr.sin_addr.S_un.S_addr = inet_addr(appToAnsi(*InURL.Host));
        else
            ResolveInfo = new FResolveInfo(*InURL.Host);
    }
}

// Scaffolding for the link, not part of the unit.
void Escape(void *Address);
extern UObject *GObjTransientPkg;

void Driver_TcpipConnection(UNetDriver *NetDriver, SOCKET *Sockets, sockaddr_in *Addrs, FURL *URLs)
{
    Escape(new (GObjTransientPkg) UTcpipConnection(Sockets[0], NetDriver, Addrs[0], USOCK_Pending,
        1, URLs[0]));
    Escape(new (GObjTransientPkg) UTcpipConnection(Sockets[1], NetDriver, Addrs[1], USOCK_Open,
        0, URLs[1]));
    Escape(&GMalloc);
}
