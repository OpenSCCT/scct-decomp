// versus_mgm_object_constructors.cpp -- constructors of a Magma content and of an action

#include "versus_mgm_heap.h"
#include "versus_mgm_elements.h"

// Class names are invented.

// The state of an element that has a size.
class MgmRectKeyframe : public MgmKeyframe {
public:
    MgmRectKeyframe() : Region(0, 20, 20, 0) {}

    MgmImageRegion Region;
};

// A content whose keyframe is a rectangle. Its type is 9.
class MgmRectContent : public MgmContent {
public:
    MgmRectContent();
    virtual void Accept(MgmVisitor &Visitor);
};

// Opens the page a link names.
class MgmPushPageAction : public MgmInterface {
public:
    MgmPushPageAction();
    virtual void Accept(MgmVisitor &Visitor);

    MgmAreaLink Link;
    bool TopLevel;
    signed char Priority;
};

// MgmRectContent::MgmRectContent
MgmRectContent::MgmRectContent()
{
    Keyframe = new MgmRectKeyframe;
}

// MgmPushPageAction::MgmPushPageAction
MgmPushPageAction::MgmPushPageAction() : TopLevel(false), Priority(0)
{
}
