// button_area.cpp -- an area with a frame for each state of a button
#include "areas.h"

namespace magma {

// Where the states start in a new area.
static const int enabledFrame = 0;
static const int pressedFrame = 10;
static const int disabledFrame = 20;
static const int selectedFrame = 30;
static const int overFrame = 40;

// ButtonArea::SetState
void ButtonArea::SetState(int state, bool update, bool play)
{
    int milliseconds = GetStateTime(state);
    if (milliseconds != time && play)
        SetPlaying(true);
    SetTime(milliseconds, update);
}

// ButtonArea::ButtonArea
ButtonArea::ButtonArea()
{
    stateFrames.push_back(enabledFrame);
    stateFrames.push_back(pressedFrame);
    stateFrames.push_back(disabledFrame);
    stateFrames.push_back(selectedFrame);
    stateFrames.push_back(overFrame);
}

// ButtonArea::Accept
void ButtonArea::Accept(Visitor &visitor)
{
    visitor.VisitButtonArea(*this);
}

// ButtonArea::GetType
int ButtonArea::GetType() const
{
    return AREA_Button;
}

} // namespace magma
