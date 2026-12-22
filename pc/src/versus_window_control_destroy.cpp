// versus_window_control_destroy.cpp -- the destructor every control shares
#include "versus_window_objects.h"

// WControl::~WControl: the owner forgets its control.
WControl::~WControl()
{
    if (OwnerWindow)
        OwnerWindow->Controls.RemoveItem(this);
}

// Scaffolding for the link, not part of the unit.
class WDriverLabel : public WControl {
public:
    ~WDriverLabel();
};
WDriverLabel::~WDriverLabel()
{
    MaybeDestroy();
}
void Driver_ControlDestroy(WDriverLabel *A, WDriverLabel *B, WControl *C)
{
    A->WDriverLabel::~WDriverLabel();
    B->WDriverLabel::~WDriverLabel();
    C->WControl::~WControl();
}
