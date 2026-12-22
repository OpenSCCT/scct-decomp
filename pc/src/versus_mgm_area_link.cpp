// versus_mgm_area_link.cpp -- a content's named reference to an area of a layout file

#include "versus_magma_library.h"
#include "versus_mgm_area_link.h"

// MgmAreaLink::MgmAreaLink
MgmAreaLink::MgmAreaLink()
    : Area(0), File(0), Name(new MgmResourceName)
{
    SetTiming(0);
}

// MgmAreaLink::~MgmAreaLink
MgmAreaLink::~MgmAreaLink()
{
    delete Name;
    Name = 0;
}

// MgmResourceName::SetName
void MgmResourceName::SetName(const ANSICHAR *InName)
{
    Name = InName;
    SetId(MgmNameId(InName));
}

// MagmaString::assign(const char *)
template MagmaString &MagmaString::assign(const char *);

// The content at 0x2a2870: an area link and one more member. Not identified further.
class MgmContent_2a2870 : public MgmLinkBase {
public:
    MgmContent_2a2870();
    virtual ~MgmContent_2a2870();

private:
    MgmAreaLink Link;
    DWORD unk_18;
};

// MgmContent_2a2870::MgmContent_2a2870
MgmContent_2a2870::MgmContent_2a2870()
    : unk_18(0)
{
}
