// versus_window_destructors.cpp -- the destructors of the windows that have nothing of their own to release
//
// Each closes its window once and leaves the rest to WWindow. The classes are named by their
// GetWindowClassName functions, slot 6 of each vtable.
#include "versus_window_objects.h"
#include "versus_window_terminals.h"
#include "versus_window_dialogs.h"
#include "versus_windows_viewport_window.h"
#include "versus_memory_operators.h"

// WTerminalBase::~WTerminalBase
WTerminalBase::~WTerminalBase()
{
    MaybeDestroy();
}

// WWizardPage::~WWizardPage
WWizardPage::~WWizardPage()
{
    MaybeDestroy();
}

// WDragInterceptor::~WDragInterceptor
WDragInterceptor::~WDragInterceptor()
{
    MaybeDestroy();
}

// WWindowsViewportWindow::~WWindowsViewportWindow
WWindowsViewportWindow::~WWindowsViewportWindow()
{
    MaybeDestroy();
}

// Scaffolding for the link, not part of the units.
void Driver_WindowDestroy(WTerminalBase *Terminal, WWizardPage *Page, WDragInterceptor *Drag,
    WWindowsViewportWindow *Viewport)
{
    Terminal->WTerminalBase::~WTerminalBase();
    Page->WWizardPage::~WWizardPage();
    Drag->WDragInterceptor::~WDragInterceptor();
    Viewport->WWindowsViewportWindow::~WWindowsViewportWindow();
}
