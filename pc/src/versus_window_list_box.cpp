// versus_window_list_box.cpp -- list box members the linker gave register arguments
//
// Class and method names are ours, taken from the message each method sends.
#include "versus_window_objects.h"

#define LB_SETSEL 0x0185
#define LB_SETCURSEL 0x0186
#define LB_SETCARETINDEX 0x019e
#define LB_ITEMFROMPOINT 0x01a9
#define LB_ERR (-1)
#define MAKELONG(Low, High) ((LONG)(((_WORD)(Low)) | ((DWORD)((_WORD)(High))) << 16))

#define HIWORD(Value) ((_WORD)((DWORD)(Value) >> 16))
#define LOWORD(Value) ((_WORD)(Value))

class WListBox : public WControl {
public:
    void SetCaret(INT Index, UBOOL bScrollIntoView)
    {
        SendMessageX(*this, LB_SETCARETINDEX, Index, bScrollIntoView);
    }
    INT SetCurrent(INT Index, UBOOL bScrollIntoView);
    INT ItemFromPoint(FPoint Point);

    BYTE unk_40[0x88 - 0x40];
    UBOOL bMultiSelect;            // guess: chosen when the box takes several selections
};

// WListBox::SetCurrent: selects one entry and moves the caret to it.
INT WListBox::SetCurrent(INT Index, UBOOL bScrollIntoView)
{
    if (bMultiSelect) {
        SendMessageX(*this, LB_SETSEL, 0, -1);
        INT Result = SendMessageX(*this, LB_SETSEL, 1, Index);
        SetCaret(Index, bScrollIntoView);
        return Result;
    } else {
        INT Result = SendMessageX(*this, LB_SETCURSEL, Index, 0);
        SendMessageX(*this, LB_SETCARETINDEX, Index, bScrollIntoView);
        return Result;
    }
}

// WListBox::ItemFromPoint: the entry under a point, or -1.
INT WListBox::ItemFromPoint(FPoint Point)
{
    LONG Result = SendMessageX(*this, LB_ITEMFROMPOINT, 0, MAKELONG(Point.X, Point.Y));
    return HIWORD(Result) ? LB_ERR : LOWORD(Result);
}

// Scaffolding for the link, not part of the unit.
void Driver_ListBox(WListBox *List, INT *Values)
{
    Values[0] = List->SetCurrent(Values[1], Values[2]);
    Values[3] = List->ItemFromPoint(FPoint(Values[4], Values[5]));
    Values[6] = List->SetCurrent(Values[7], Values[8]);
    Values[9] = List->ItemFromPoint(FPoint(Values[10], Values[11]));
}
