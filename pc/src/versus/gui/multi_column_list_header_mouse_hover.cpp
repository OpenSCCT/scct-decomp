// multi_column_list_header_mouse_hover.cpp -- UGUIMultiColumnListHeader::MouseHover

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/unknown.h"
#include "../object/object.h"
#include "../core/containers.h"
#include "gui_controls.h"

struct FGuid;
struct FStateFrame;
class UClass;

// UGUIMultiColumnListHeader::MouseHover (vtable slot 36)
UBOOL UGUIMultiColumnListHeader::MouseHover()
{
    INT SizingCol = -1;
    FLOAT x = ActualLeft();

    for (INT i = 0; i < MyList->ColumnWidths.Num() && SizingCol == -1; i++) {
        x += MyList->ColumnWidths(i);
        if (x >= Controller->MouseX - 2.0f && x <= Controller->MouseX + 2.0f)
            SizingCol = i;
    }

    if (SizingCol != -1)
        MouseCursorIndex = 5;
    else
        MouseCursorIndex = 0;

    return 0;
}
