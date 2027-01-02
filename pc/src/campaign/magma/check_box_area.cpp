// check_box_area.cpp -- the area that has a frame for each state of a check box
#include "areas.h"

// FAKEMATCH: the program calls this inline member of the vector. Only a part of its callers hold it
// inline, and the body is left out here to keep the call.
template<>
void std::vector<int, magma::Allocator<int> >::push_back(const int &value);

namespace magma {

// The frame that each checked state starts with. The names are invented.
extern const int checkedEnabledFrame; // 50
extern const int checkedPressedFrame; // 60
extern const int checkedDisabledFrame; // 70
extern const int checkedSelectedFrame; // 80
extern const int checkedOverFrame; // 90

// CheckBoxArea::CheckBoxArea
CheckBoxArea::CheckBoxArea()
{
    stateFrames.push_back(checkedEnabledFrame);
    stateFrames.push_back(checkedPressedFrame);
    stateFrames.push_back(checkedDisabledFrame);
    stateFrames.push_back(checkedSelectedFrame);
    stateFrames.push_back(checkedOverFrame);
}

} // namespace magma
