// area_constructors.cpp -- the areas that have a frame for each state of a button
#include "areas.h"

namespace magma {

// The frame that each state starts with. The names are invented.
extern const int enabledFrame = 0;
extern const int pressedFrame; // 10
extern const int disabledFrame; // 20
extern const int selectedFrame; // 30
extern const int overFrame; // 40

// ButtonArea::ButtonArea
// FAKEMATCH: five plain push_back calls. The program holds only the first one inline, and the two
// pragmas keep the others as calls.
ButtonArea::ButtonArea()
{
    stateFrames.push_back(enabledFrame);
#pragma inline_depth(0)
    stateFrames.push_back(pressedFrame);
    stateFrames.push_back(disabledFrame);
    stateFrames.push_back(selectedFrame);
    stateFrames.push_back(overFrame);
#pragma inline_depth()
}

} // namespace magma
