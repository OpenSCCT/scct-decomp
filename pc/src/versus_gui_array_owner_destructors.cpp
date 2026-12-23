// versus_gui_array_owner_destructors.cpp -- destructors of the GUI classes that own arrays
//
// Each destructor runs UObject::ConditionalDestroy before the members and the parent class are
// destroyed. The unwind code reaches the array destructors through link-time conventions.
#include "versus_gui_array_owners.h"
#include "versus_memory_operators.h"

// UGUITabControl::~UGUITabControl
UGUITabControl::~UGUITabControl()
{
    ConditionalDestroy();
}

// UGUIPage::~UGUIPage
UGUIPage::~UGUIPage()
{
    ConditionalDestroy();
}

// UGUIController::~UGUIController
UGUIController::~UGUIController()
{
    ConditionalDestroy();
}

// Scaffolding for the link, not part of the units.
void Driver_GuiArrayOwners(UGUITabControl *Tabs, UGUIPage *Page, UGUIController *Controller)
{
    Tabs->UGUITabControl::~UGUITabControl();
    Page->UGUIPage::~UGUIPage();
    Controller->UGUIController::~UGUIController();
}
