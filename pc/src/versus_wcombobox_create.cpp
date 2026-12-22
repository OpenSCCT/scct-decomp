// versus_wcombobox_create.cpp -- WComboBox::WComboBox
#include "versus_property_items.h"

// WComboBox::WComboBox
WComboBox::WComboBox(WWindow *InOwner, INT InId, WNDPROC InSuperProc)
    : WControl(InOwner, InId, InSuperProc ? InSuperProc : SuperProc)
{
}

// Scaffolding for the link, not part of the unit.
inline void *operator new(unsigned int, void *Mem) { return Mem; }
void Driver_1f1c0(void **Mem, WWindow *Owner, WNDPROC *Procs)
{
    new (Mem[0]) WComboBox(Owner, 1, Procs[0]);
    new (Mem[1]) WComboBox(Owner, 2, Procs[1]);
}
