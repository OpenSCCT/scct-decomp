// mgm_screen_listener.cpp -- the widget handler that closes the front screen
#include "mgm_close_screen_handler.h"

bool CloseMgmScreen();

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

// The one handler of this kind (0x10c74e2c). Its name is invented.
MgmCloseScreenHandler GCloseScreenHandler;
