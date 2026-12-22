// versus_geometric_axis_profile_ends.cpp -- how a split profile behaves near the ends of the axis
//
// A profile lists the places along one axis at which the number of elements changes. Names are
// invented.
#include "versus_geometric_build_node.h"

// FAxisProfile::ThinsAtMin
// Whether the count drops again within the margin of the low end.
UBOOL FAxisProfile::ThinsAtMin()
{
    UBOOL bThins = 0;
    UBOOL bRisen = 0;
    INT MostCount = 0;
    for (TArrayIterator<FSplitPoint *> It(Points); It; ++It) {
        if ((*It)->Position > (&Node->Min.X)[Axis] + Node->Builder->Margin)
            break;
        if (bRisen && (*It)->Count < MostCount) {
            bThins = 1;
            break;
        }
        if ((*It)->Count > MostCount) {
            bRisen = 1;
            MostCount = (*It)->Count;
        }
    }
    return bThins;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *Address);

void Driver_AxisProfileEnds(FAxisProfile *Profiles)
{
    if (Profiles[0].ThinsAtMin() && Profiles[1].ThinsAtMin())
        Escape(&Profiles[0]);
}
