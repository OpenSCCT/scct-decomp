// versus_terminal_selection.cpp -- the end of a terminal's text
#include "versus_property_items.h"

// A window whose last line takes commands. The names of the members are ours.
class WTerminal : public WWindow {
public:
    void *OutputDeviceTable;
    WEdit Display;
    INT unk_98[4];
    TCHAR Typing[256];

    void SelectTyping();
};

// WTerminal::SelectTyping: selects what has been typed since the last line. The name is ours;
// noinline stands for the callers this link does not have.
__declspec(noinline) void WTerminal::SelectTyping()
{
    INT Length = Display.GetLength();
    Display.SetSelection(Max(Length - appStrlen(Typing), 0), Length);
}

// Scaffolding for the link, not part of the unit.
void Driver_160a0(WTerminal **Windows)
{
    Windows[0]->SelectTyping();
    Windows[1]->SelectTyping();
}
