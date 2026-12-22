// versus_window_item_box_destroy.cpp -- the destructors of the list box and of its item box
//
// Each closes its window. The part that every control shares goes last.
#include "versus_window_objects.h"

class WListBox : public WControl {
public:
    ~WListBox();

    // six delegates and one flag
    BYTE unk_40[0x8c - 0x40];
};

// A list of tree items.
class WItemBox : public WListBox {
public:
    ~WItemBox();
};

// WListBox::~WListBox
WListBox::~WListBox()
{
    MaybeDestroy();
}

// WItemBox::~WItemBox
WItemBox::~WItemBox()
{
    MaybeDestroy();
}

// Scaffolding for the link, not part of the units.
void Driver_ListBoxDestroy(WListBox *List, WItemBox *Items)
{
    List->WListBox::~WListBox();
    List[1].WListBox::~WListBox();
    Items->WItemBox::~WItemBox();
    Items[1].WItemBox::~WItemBox();
}
