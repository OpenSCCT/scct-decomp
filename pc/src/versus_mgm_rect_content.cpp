// versus_mgm_rect_content.cpp -- constructors of a Magma content and of an action

#include "versus_mgm_heap.h"
#include "versus_mgm_contents.h"

// Class names are invented.

// MgmRectContent::MgmRectContent
MgmRectContent::MgmRectContent()
{
    Keyframe = new MgmRectKeyframe;
}

// MgmPushPageAction::MgmPushPageAction
MgmPushPageAction::MgmPushPageAction() : bTopLevel(false), Priority(0)
{
}
