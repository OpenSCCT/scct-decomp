// check_box_area.cpp -- an area with a frame for each state of a check box
#include "areas.h"

namespace magma {

// Where the checked states start in a new area.
static const int checkedEnabledFrame = 50;
static const int checkedPressedFrame = 60;
static const int checkedDisabledFrame = 70;
static const int checkedSelectedFrame = 80;
static const int checkedOverFrame = 90;

// CheckBoxArea::CheckBoxArea
CheckBoxArea::CheckBoxArea()
{
    stateFrames.push_back(checkedEnabledFrame);
    stateFrames.push_back(checkedPressedFrame);
    stateFrames.push_back(checkedDisabledFrame);
    stateFrames.push_back(checkedSelectedFrame);
    stateFrames.push_back(checkedOverFrame);
}

// CheckBoxArea::Accept
void CheckBoxArea::Accept(Visitor &visitor)
{
    visitor.VisitCheckBoxArea(*this);
}

// CheckBoxArea::GetType
int CheckBoxArea::GetType() const
{
    return AREA_CheckBox;
}

} // namespace magma
