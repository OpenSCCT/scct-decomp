// versus_property_window_splitter.cpp -- dragging the line between the names and the values
#include "versus_property_items.h"
#include "versus_window_cursor.inl"

extern const TCHAR NewTag[];         // L"new", the tag of every allocation here

inline void *operator new(unsigned int Size, const TCHAR *Tag)
{
    return GMalloc->Malloc(Size, Tag);
}

// WProperties::BeginSplitterDrag: opens a window that follows the mouse.
void WProperties::BeginSplitterDrag()
{
    SetItemFocus(0);
    DragInterceptor = new(NewTag) WDragInterceptor(this, FPoint(0, -1), GetClientRect(),
        FPoint(3, 3));
    DragInterceptor->DragPos = FPoint(GetDividerWidth(), GetCursorPos().Y);
    DragInterceptor->DragClamp = GetClientRect().Inner(FPoint(64, 0));
    DragInterceptor->VirtualSlot58();
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_PropertySplitter(WProperties *Window)
{
    Escape(&GMalloc);
    Window->WProperties::BeginSplitterDrag();
}
