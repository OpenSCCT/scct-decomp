// versus_cam_network_fire_users.cpp -- an ordinary caller of FCoords::operator/, linked in as context
//
// Compiled without /GL. Retail has such callers too: one holds the function to the ordinary member
// convention when everything else is generated at link time.
#include "versus_sbase_items_layout.h"

void UseCoords(FCoords &Out, const FCoords &In, const FRotator &Turn)
{
    Out = In / Turn;
}
