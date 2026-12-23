// mgm_screen_listener.cpp -- the widget handler that closes the front screen
#include "../magma/handlers.h"

bool CloseMgmScreen();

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

// MgmCloseScreenHandler::MgmCloseScreenHandler
MgmCloseScreenHandler::MgmCloseScreenHandler()
{
}

// MgmCloseScreenHandler::~MgmCloseScreenHandler
MgmCloseScreenHandler::~MgmCloseScreenHandler()
{
}

// MgmCloseScreenHandler::OnEscape
bool MgmCloseScreenHandler::OnEscape(MgmWidget &Widget)
{
    CloseMgmScreen();
    return true;
}
