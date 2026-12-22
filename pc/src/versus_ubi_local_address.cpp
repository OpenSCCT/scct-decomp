// versus_ubi_local_address.cpp -- finds the address of one of this host's network interfaces
//
// The names of the functions and of the table are invented; those of Windows sockets are public.

#include <stdio.h>

#include "versus_ubi_host_address.h"

// The ranges no host on the public network has; versus_ubi_host_address.cpp fills them in.
extern AddressRange ReservedRanges[29];

enum { LoopbackAddress = 0x100007f };           // 127.0.0.1 in network order

// GetLocalAddress: writes the address and the mask of one of this host's interfaces.
// Kind picks interfaces with a reserved or a public address; Index counts the matching ones.
// guess: the source stepped the counter by hand on both ways round the loop.
bool __stdcall GetLocalAddress( char* Address, char* Netmask, int Kind, int Index )
{
    bool bFound = true;
    INTERFACE_INFO Interfaces[32];
    in_addr Local;
    in_addr Mask;
    SOCKET Socket = socket( AF_INET, SOCK_DGRAM, 0 );

    if ( Socket == INVALID_SOCKET ) {
        return false;
    }

    unsigned long Bytes = 0;

    if ( WSAIoctl( Socket, SIO_GET_INTERFACE_LIST, 0, 0, Interfaces, sizeof( Interfaces ), &Bytes,
             0, 0 )
        == 0 ) {
        int Count = Bytes / sizeof( INTERFACE_INFO );
        int i = 0;

        while ( i < Count ) {
            Local = Interfaces[i].iiAddress.AddressIn.sin_addr;
            Mask = Interfaces[i].iiNetmask.AddressIn.sin_addr;
            if ( Local.s_addr != LoopbackAddress && Local.s_addr != 0 ) {
                bool bReserved = false;

                for ( int j = 0; j < sizeof( ReservedRanges ) / sizeof( ReservedRanges[0] ); j++ ) {
                    if ( IsInRange( Local, ReservedRanges[j] ) ) {
                        bReserved = true;
                        break;
                    }
                }
                switch ( Kind ) {
                case ReservedAddress:
                    if ( bReserved != true ) {
                        goto Next;
                    }
                    break;
                case PublicAddress:
                    if ( bReserved != false ) {
                        goto Next;
                    }
                    break;
                }
                if ( Index == 0 ) {
                    break;
                }
                Index--;
                i++;
                continue;
            }
        Next:
            i++;
        }
        if ( i >= Count ) {
            bFound = false;
        }
    } else {
        bFound = false;
    }
    closesocket( Socket );
    if ( bFound ) {
        const unsigned char* Part = (const unsigned char*)&Local;
        const unsigned char* MaskPart = (const unsigned char*)&Mask;

        sprintf( Address, "%d.%d.%d.%d", Part[0], Part[1], Part[2], Part[3] );
        sprintf( Netmask, "%d.%d.%d.%d", MaskPart[0], MaskPart[1], MaskPart[2], MaskPart[3] );
        return true;
    }
    return false;
}
