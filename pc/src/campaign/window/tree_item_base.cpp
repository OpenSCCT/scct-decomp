// tree_item_base.cpp -- FTreeItemBase: the constructor that nothing calls
#include "window.h"

// VIEW: FTreeItemBase as its table 0x11139980 shows it, to be joined with tree_item.h: the snoop is a base of this
// class and not of FTreeItem
class FTreeItemBase : public FCommandTarget, public FControlSnoop {
public:
    FTreeItemBase();
    virtual void Draw(HDC DC) = 0;
    virtual INT GetHeight() = 0;
    virtual void SetSelected(UBOOL bSelected) = 0;
};

// FTreeItemBase::FTreeItemBase
FTreeItemBase::FTreeItemBase()
{
}
