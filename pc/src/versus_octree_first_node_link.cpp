// versus_octree_first_node_link.cpp -- the body of FirstNode, linked in as context
#include "versus_level_collision_layout.h"

// 0x1187d0
__declspec(noinline) INT FirstNode(FLOAT tx0, FLOAT ty0, FLOAT tz0, FLOAT txm, FLOAT tym, FLOAT tzm)
{
    INT Answer = 0;
    if (tx0 > ty0)
    {
        if (tx0 > tz0) // plane YZ
        {
            if (tym < tx0)
                Answer |= 2;
            if (tzm < tx0)
                Answer |= 1;
            return Answer;
        }
        // plane XY
        if (txm < tz0)
            Answer |= 4;
        if (tym < tz0)
            Answer |= 2;
        return Answer;
    }
    else
    {
        if (ty0 > tz0) // plane XZ
        {
            if (txm < ty0)
                Answer |= 4;
            if (tzm < ty0)
                Answer |= 1;
            return Answer;
        }
        // plane XY
        if (txm < tz0)
            Answer |= 4;
        if (tym < tz0)
            Answer |= 2;
        return Answer;
    }
}

