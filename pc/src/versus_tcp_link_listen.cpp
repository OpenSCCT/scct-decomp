// versus_tcp_link_listen.cpp -- ATcpLink::execListen
#include "versus_tcp_link.h"

// ATcpLink::execListen
void ATcpLink::execListen(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;

    if (!GInitialized || Socket == INVALID_SOCKET) {
        *(UBOOL *)Result = 1;
        return;
    }
    if (LinkState != STATE_ListenClosing) {
        if (LinkState != STATE_Ready) {
            *(UBOOL *)Result = 0;
            return;
        }
        if (listen(Socket, AcceptClass ? 10 : 1) == SOCKET_ERROR) {
            Stack.Logf(L"Listen: listen failed");
            *(UBOOL *)Result = 0;
            return;
        }
    }
    LinkState = STATE_Listening;
    SendFIFO.Empty();
    *(UBOOL *)Result = 1;
}

// Scaffolding for the link, not part of the unit.
void Driver_tcp_link(Native *Out)
{
    Escape(GNatives);
    *Out++ = (Native)&ATcpLink::execListen;
}
