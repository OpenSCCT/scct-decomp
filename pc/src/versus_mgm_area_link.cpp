// versus_mgm_area_link.cpp -- a content's named reference to an area of a layout file

#include "versus_magma_library.h"
#include "versus_mgm_contents.h"

// MgmAreaLink::MgmAreaLink
MgmAreaLink::MgmAreaLink()
    : Area(0), Package(0), Names(new MgmResourceName)
{
    SetTiming(0);
}

// MgmAreaLink::~MgmAreaLink
MgmAreaLink::~MgmAreaLink()
{
    DeleteNames();
}

// MgmResourceName::SetName
void MgmResourceName::SetName(const char *InName)
{
    PackageName = InName;
    SetId(MgmNameId(InName));
}

// MagmaString::assign(const char *)
template MagmaString &MagmaString::assign(const char *);

// MgmFrameAction::MgmFrameAction
MgmFrameAction::MgmFrameAction()
    : Frame(0)
{
}
