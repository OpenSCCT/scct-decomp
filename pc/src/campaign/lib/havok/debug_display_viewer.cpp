// debug_display_viewer.cpp -- shows what the program draws through the debug display
//
// The names of the functions are invented.
#include "debug_display.h"
#include "viewer_factory.h"

// Constructor.
hkDebugDisplayViewer::hkDebugDisplayViewer()
{
    if (!s_id) {
        registerViewer();
    }
    hkDebugDisplay::getInstance()->addViewer(this);
}

// Destructor.
hkDebugDisplayViewer::~hkDebugDisplayViewer()
{
    hkDebugDisplay::getInstance()->removeViewer(this);
    if (m_world) {
        setWorld(0);
    }
}

// Makes the viewer for the visual debugger.
hkWorldViewer* hkDebugDisplayViewer::create()
{
    return new hkDebugDisplayViewer;
}

// Makes the viewer known to the visual debugger.
void hkDebugDisplayViewer::registerViewer()
{
    s_id = hkViewerFactory::getInstance()->registerViewer("DebugDisplay", create);
}
