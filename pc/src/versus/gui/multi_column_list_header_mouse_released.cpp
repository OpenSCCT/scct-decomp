// multi_column_list_header_mouse_released.cpp -- UGUIMultiColumnListHeader::MouseReleased

#include "../build.h"
#include "../core/containers.h"
#include "../core/unknown.h"
#include "../object/object.h"
#include "gui_controls.h"

struct FGuid;
struct FStateFrame;

// UGUIMultiColumnListHeader::MouseReleased
UBOOL UGUIMultiColumnListHeader::MouseReleased()
{
    UGUIComponent::MouseReleased();
    ClickingCol = -1;
    SizingCol = -1;
    return 1;
}
