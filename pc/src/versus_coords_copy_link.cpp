// versus_coords_copy_link.cpp -- the out-of-line FCoords copy (0x40890), linked in as context
//
// Never a unit of its own. Its callers depend on knowing what it reads and writes.
#define VERSUS_COORDS_COPY_LINK
#include "versus_skeletal_pose_types.h"

FCoords CopyCoords(const FCoords &Coords)
{
    return Coords;
}
