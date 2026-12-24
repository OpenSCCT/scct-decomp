// network_order.h -- the Windows sockets functions that turn numbers into network byte order and back

#ifndef CAMPAIGN_UBI_NETWORK_ORDER_H
#define CAMPAIGN_UBI_NETWORK_ORDER_H

extern "C" {
__declspec(dllimport) unsigned long __stdcall htonl( unsigned long Value );
__declspec(dllimport) unsigned long __stdcall ntohl( unsigned long Value );
__declspec(dllimport) unsigned short __stdcall htons( unsigned short Value );
__declspec(dllimport) unsigned short __stdcall ntohs( unsigned short Value );
}

#endif
