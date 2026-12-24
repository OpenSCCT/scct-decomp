// listeners.h -- how the classes of the menus hear about the events of the Magma library
//
// The library counts the references to its handlers, so a menu class does not derive from them. It derives from
// a listener. The listener owns a small handler that passes every event on. The names are invented.
#ifndef CAMPAIGN_MENUS_LISTENERS_H
#define CAMPAIGN_MENUS_LISTENERS_H

#include "../core/containers.h"
// containers.h has the placement operator new already.
#define __PLACEMENT_NEW_INLINE
#include "../magma/handlers.h"

class CPageListener;
class CWidgetListener;

// Vtables at VA 0x110dfb8c and 0x110dfb84.
class CWidgetForwarder : public magma::WidgetHandler {
public:
    DECLARE_MAGMA_ALLOCATION

    CWidgetForwarder(CWidgetListener *InListener) : Listener(InListener) {}
    virtual bool OnSetFocus(magma::Widget &Widget);
    virtual bool OnKillFocus(magma::Widget &Widget);
    virtual bool OnActivate(magma::Widget &Widget);
    virtual bool OnEscape(magma::Widget &Widget);
    virtual bool OnKeyDown(magma::Widget &Widget, const magma::KeyEvent &Event);
    virtual bool OnKeyUp(magma::Widget &Widget, const magma::KeyEvent &Event);
    virtual bool OnMouseDown(magma::Widget &Widget, const magma::MouseEvent &Event);
    virtual bool OnMouseUp(magma::Widget &Widget, const magma::MouseEvent &Event);
    virtual bool OnMouseDblClick(magma::Widget &Widget, const magma::MouseEvent &Event);
    virtual bool OnMouseMove(magma::Widget &Widget, const magma::MouseEvent &Event);
    virtual bool OnMouseEnter(magma::Widget &Widget);
    virtual bool OnMouseLeave(magma::Widget &Widget);

    CWidgetListener *Listener;
};

// Vtable at VA 0x110dfbe4.
class CWidgetListener {
public:
    CWidgetListener() : Handler(new CWidgetForwarder(this)) {}
    virtual ~CWidgetListener() {}
    virtual bool OnSetFocus(magma::Widget &Widget) { return false; }
    virtual bool OnKillFocus(magma::Widget &Widget) { return false; }
    virtual bool OnActivate(magma::Widget &Widget) { return false; }
    virtual bool OnEscape(magma::Widget &Widget) { return false; }
    virtual bool OnKeyDown(magma::Widget &Widget, const magma::KeyEvent &Event) { return false; }
    virtual bool OnKeyUp(magma::Widget &Widget, const magma::KeyEvent &Event) { return false; }
    virtual bool OnMouseDown(magma::Widget &Widget, const magma::MouseEvent &Event) { return false; }
    virtual bool OnMouseUp(magma::Widget &Widget, const magma::MouseEvent &Event) { return false; }
    virtual bool OnMouseDblClick(magma::Widget &Widget, const magma::MouseEvent &Event) { return false; }
    virtual bool OnMouseMove(magma::Widget &Widget, const magma::MouseEvent &Event) { return false; }
    virtual bool OnMouseEnter(magma::Widget &Widget) { return false; }
    virtual bool OnMouseLeave(magma::Widget &Widget) { return false; }

    magma::WidgetHandlerReference Handler;
};

// Vtable at VA 0x110dfb6c.
class CPageForwarder : public magma::PageHandler {
public:
    DECLARE_MAGMA_ALLOCATION

    CPageForwarder(CPageListener *InListener) : Listener(InListener) {}
    virtual bool OnActivate(magma::Page *Page);
    virtual bool OnDeactivate(magma::Page *Page);
    virtual bool OnPagePushed(magma::Page *Page, magma::Page *Pushed);
    virtual bool OnPagePopped(magma::Page *Page, magma::Page *Popped);
    virtual bool OnTick(magma::Page *Page, int Elapsed);

    CPageListener *Listener;
};

// Vtable at VA 0x110dfc18.
class CPageListener {
public:
    CPageListener() : Handler(new CPageForwarder(this)) {}
    virtual ~CPageListener() {}
    virtual bool OnPageActivated(magma::Page *Page) { return false; }
    virtual bool OnPageDeactivated(magma::Page *Page) { return false; }
    virtual bool OnPagePushed(magma::Page *Page, magma::Page *Pushed) { return false; }
    virtual bool OnPagePopped(magma::Page *Page, magma::Page *Popped) { return false; }
    virtual bool OnPageTick(magma::Page *Page, FLOAT Seconds) { return false; }

    magma::PageHandlerReference Handler;
};

// Hears about a page and its widgets. Vtables at VA 0x110dfc48 and 0x110dfc30.
class CMenuListener : public CWidgetListener, public CPageListener {
public:
    virtual ~CMenuListener() {}
};

#endif // CAMPAIGN_MENUS_LISTENERS_H
