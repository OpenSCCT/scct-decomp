// versus_property_item_order.h -- the property windows with the small overrides of their items
//
// A shorter form of versus_property_items.h, whose declarations and notes on names it follows. It is
// separate because recorded units are bound to that file, and it lacks the functions declared here:
// SortIndex, Collapse, GetStates and GetParentObject of the derived items, FPropertyItem's
// OnItemDoubleClick and the list box callbacks of WProperties. The slots are the ones of the
// retail vtables 0x10bf2298, 0x10bf2440, 0x10bf24e8, 0x10bf2590, 0x10c0e1c0, 0x10c0e2f0, 0x10c0dbf8.
#ifndef VERSUS_PROPERTY_ITEM_ORDER_H
#define VERSUS_PROPERTY_ITEM_ORDER_H

#include "versus_property_core.h"
#include "versus_property_classes.h"
#include "versus_build.h"
#include "unreal_types.h"
#include "versus_windows_gdi_types.h"
#include "versus_window_geometry.h"
#include "versus_window_delegate.h"

typedef unsigned __int64 QWORD;
typedef unsigned int UINT;
typedef long LONG;
typedef struct HWND__ *HWND;
struct tagCOPYDATASTRUCT;
typedef tagCOPYDATASTRUCT COPYDATASTRUCT;

class FArchive;
class FTreeItem;
class FNotifyHook;
class WControl;
class WDragInterceptor;
class WEdit;
class WTrackBar;
class WComboBox;
class WLabel;

#include "versus_window_property_windows.h"

#endif // VERSUS_PROPERTY_ITEM_ORDER_H
