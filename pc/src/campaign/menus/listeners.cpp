// listeners.cpp -- the handlers that pass the events of the Magma library to the menus
#include "listeners.h"

// CPageForwarder::OnActivate
bool CPageForwarder::OnActivate(magma::Page *Page)
{
    if (Listener)
        return Listener->OnPageActivated(Page);
    return false;
}

// CPageForwarder::OnDeactivate
bool CPageForwarder::OnDeactivate(magma::Page *Page)
{
    if (Listener)
        return Listener->OnPageDeactivated(Page);
    return false;
}

// CPageForwarder::OnPagePushed
bool CPageForwarder::OnPagePushed(magma::Page *Page, magma::Page *Pushed)
{
    if (Listener)
        return Listener->OnPagePushed(Page, Pushed);
    return false;
}

// CPageForwarder::OnPagePopped
bool CPageForwarder::OnPagePopped(magma::Page *Page, magma::Page *Popped)
{
    if (Listener)
        return Listener->OnPagePopped(Page, Popped);
    return false;
}

// CPageForwarder::OnTick
bool CPageForwarder::OnTick(magma::Page *Page, int Elapsed)
{
    if (Listener)
        return Listener->OnPageTick(Page, (DWORD)Elapsed * 0.001f);
    return false;
}

// CWidgetForwarder::OnSetFocus
bool CWidgetForwarder::OnSetFocus(magma::Widget &Widget)
{
    if (Listener)
        return Listener->OnSetFocus(Widget);
    return false;
}

// CWidgetForwarder::OnKillFocus
bool CWidgetForwarder::OnKillFocus(magma::Widget &Widget)
{
    if (Listener)
        return Listener->OnKillFocus(Widget);
    return false;
}

// CWidgetForwarder::OnActivate
bool CWidgetForwarder::OnActivate(magma::Widget &Widget)
{
    if (Listener)
        return Listener->OnActivate(Widget);
    return false;
}

// CWidgetForwarder::OnEscape
bool CWidgetForwarder::OnEscape(magma::Widget &Widget)
{
    if (Listener)
        return Listener->OnEscape(Widget);
    return false;
}

// CWidgetForwarder::OnKeyDown
bool CWidgetForwarder::OnKeyDown(magma::Widget &Widget, const magma::KeyEvent &Event)
{
    if (Listener)
        return Listener->OnKeyDown(Widget, Event);
    return false;
}

// CWidgetForwarder::OnKeyUp
bool CWidgetForwarder::OnKeyUp(magma::Widget &Widget, const magma::KeyEvent &Event)
{
    if (Listener)
        return Listener->OnKeyUp(Widget, Event);
    return false;
}

// CWidgetForwarder::OnMouseDown
bool CWidgetForwarder::OnMouseDown(magma::Widget &Widget, const magma::MouseEvent &Event)
{
    if (Listener)
        return Listener->OnMouseDown(Widget, Event);
    return false;
}

// CWidgetForwarder::OnMouseUp
bool CWidgetForwarder::OnMouseUp(magma::Widget &Widget, const magma::MouseEvent &Event)
{
    if (Listener)
        return Listener->OnMouseUp(Widget, Event);
    return false;
}

// CWidgetForwarder::OnMouseDblClick
bool CWidgetForwarder::OnMouseDblClick(magma::Widget &Widget, const magma::MouseEvent &Event)
{
    if (Listener)
        return Listener->OnMouseDblClick(Widget, Event);
    return false;
}

// CWidgetForwarder::OnMouseMove
bool CWidgetForwarder::OnMouseMove(magma::Widget &Widget, const magma::MouseEvent &Event)
{
    if (Listener)
        return Listener->OnMouseMove(Widget, Event);
    return false;
}

// CWidgetForwarder::OnMouseEnter
bool CWidgetForwarder::OnMouseEnter(magma::Widget &Widget)
{
    if (Listener)
        return Listener->OnMouseEnter(Widget);
    return false;
}

// CWidgetForwarder::OnMouseLeave
bool CWidgetForwarder::OnMouseLeave(magma::Widget &Widget)
{
    if (Listener)
        return Listener->OnMouseLeave(Widget);
    return false;
}
