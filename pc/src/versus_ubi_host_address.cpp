// versus_ubi_host_address.cpp -- addresses of hosts, and of this one, in the ubi.com library

#include <stdio.h>

#include "versus_ubi_host_address.h"

// The ranges no host on the public network has.
static AddressRange ReservedRanges[] = {
    AddressRange( "0.0.0.0", 7 ),
    AddressRange( "2.0.0.0", 8 ),
    AddressRange( "5.0.0.0", 8 ),
    AddressRange( "10.0.0.0", 8 ),
    AddressRange( "23.0.0.0", 8 ),
    AddressRange( "27.0.0.0", 8 ),
    AddressRange( "31.0.0.0", 8 ),
    AddressRange( "69.0.0.0", 8 ),
    AddressRange( "70.0.0.0", 7 ),
    AddressRange( "72.0.0.0", 5 ),
    AddressRange( "82.0.0.0", 7 ),
    AddressRange( "84.0.0.0", 6 ),
    AddressRange( "88.0.0.0", 5 ),
    AddressRange( "96.0.0.0", 3 ),
    AddressRange( "127.0.0.0", 8 ),
    AddressRange( "128.0.0.0", 16 ),
    AddressRange( "128.66.0.0", 16 ),
    AddressRange( "169.254.0.0", 16 ),
    AddressRange( "172.16.0.0", 12 ),
    AddressRange( "191.255.0.0", 16 ),
    AddressRange( "192.0.0.0", 19 ),
    AddressRange( "192.0.48.0", 20 ),
    AddressRange( "192.0.64.0", 18 ),
    AddressRange( "192.0.128.0", 17 ),
    AddressRange( "192.168.0.0", 16 ),
    AddressRange( "197.0.0.0", 8 ),
    AddressRange( "201.0.0.0", 8 ),
    AddressRange( "204.152.64.0", 23 ),
    AddressRange( "224.0.0.0", 3 )
};

// IsInRange: whether an address starts with the same bits as another.
bool __stdcall IsInRange( in_addr Address, AddressRange Range )
{
    unsigned long Mask = 0;

    for ( int i = Range.Bits; i > 0; i-- ) {
        Mask |= 1 << ( 32 - i );
    }
    Mask = htonl( Mask );
    return ( Range.Address & Mask ) == ( Address.s_addr & Mask ) ? true : false;
}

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
