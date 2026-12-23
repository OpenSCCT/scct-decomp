// rect_content.cpp -- constructors of a Magma content and of an action

#include "heap.h"
#include "contents.h"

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
