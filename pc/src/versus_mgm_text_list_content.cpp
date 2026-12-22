// versus_mgm_text_list_content.cpp -- destructor of the Magma content that keeps numbered texts

#include "versus_magma_library.h"
#include "versus_mgm_area_link.h"
#include "versus_mgm_content_maps.h"

// The base of every content: its destructor is at 0x2a4220.
class MgmContentBase_2a4220 {
public:
    virtual ~MgmContentBase_2a4220();

private:
    void *Keyframe;
};

// The content at 0x2ac8b0: an area link, texts by number and an index map.
class MgmTextListContent : public MgmContentBase_2a4220 {
public:
    MgmTextListContent();

private:
    MgmAreaLink Link;
    MgmTextMap Texts;
    MgmIndexMap Indices;
};

// MgmTextListContent::MgmTextListContent
// guess: the retail constructor is at 0x2ac8b0 and does more. This definition makes the compiler
// emit the vtable of the class and, with it, the implicit destructor.
MgmTextListContent::MgmTextListContent()
{
}
