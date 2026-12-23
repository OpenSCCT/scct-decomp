// versus_cldata_long.cpp -- storing the wire and host forms of a ubi.com integer
#include "versus_ubi_message_data.h"
#include <winsock2.h>

// clDataLong::SetNetworkValue
void clDataLong::SetNetworkValue( unsigned long Value )
{
    HostValue = ntohl( Value );
    NetworkValue = Value;
}
