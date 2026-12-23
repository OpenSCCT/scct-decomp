// property_window_on_finish_splitter_drag.cpp -- the window that shows a set of properties
#include "property_items.h"

// WProperties::OnFinishSplitterDrag: keeps the divider where it was dropped.
void WProperties::OnFinishSplitterDrag(WDragInterceptor *Drag, UBOOL bSuccess)
{
    if (bSuccess) {
        DividerWidth += Drag->DragPos.X - Drag->DragStart.X;
        if (PersistentName != NAME_None)
            GConfig->SetInt(L"WindowPositions", 0, *(FString(*PersistentName) + L".Split"),
                DividerWidth, 0);
        InvalidateRect(*this, 0, 1);
        InvalidateRect(List, 0, 1);
        UpdateWindow(*this);
    }
    DragInterceptor = 0;
}
