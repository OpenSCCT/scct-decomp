// versus_wizard_dialog.h -- the wizard dialog and its pages, with their virtual functions
//
// The slots and offsets are the ones the retail code of the two classes uses. The function names
// are ours, taken from what the wizard does with each.
#ifndef VERSUS_WIZARD_DIALOG_H
#define VERSUS_WIZARD_DIALOG_H

#include "versus_property_items.h"
#include "versus_window_dialogs.h"

#define WM_SETICON 0x0080
#define ICON_BIG 1
#define IDICON_WIZARD ((const TCHAR *)128)

__declspec(dllimport) void *__stdcall LoadIconX(void *Instance, const TCHAR *Name);

#endif // VERSUS_WIZARD_DIALOG_H
