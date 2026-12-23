// versus_control_channel_placement.cpp -- the class callback that makes a UControlChannel in place
//
// Its registration names it as the constructor of the class. The name of the function is
// invented.
#include "versus_net_connection_types.h"

// 0xabda0: PlaceControlChannel
void PlaceControlChannel(void *Storage)
{
    new(Storage) UControlChannel;
}
