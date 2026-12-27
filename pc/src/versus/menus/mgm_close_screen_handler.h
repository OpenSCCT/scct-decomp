// mgm_close_screen_handler.h -- the widget handler that closes the front screen
#ifndef VERSUS_MENUS_MGM_CLOSE_SCREEN_HANDLER_H
#define VERSUS_MENUS_MGM_CLOSE_SCREEN_HANDLER_H

#include "../magma/handlers.h"

// A handler that no list may free: it holds a reference to itself. Retail counts that reference
// before it installs the vtable of the class below, which a base class does. Its name is invented.
class MgmStaticHandler : public MgmWidgetHandler {
public:
    MgmStaticHandler() { AddReference(); }
};

// Closes the front screen when its widget hears the escape key. The name is invented.
class MgmCloseScreenHandler : public MgmStaticHandler {
public:
    MgmCloseScreenHandler();
    virtual ~MgmCloseScreenHandler();
    virtual bool OnEscape(MgmWidget &Widget);
};

#endif
