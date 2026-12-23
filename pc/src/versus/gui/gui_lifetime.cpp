// gui_lifetime.cpp -- destructors of the GUI classes that own arrays
//
// Each destructor runs UObject::ConditionalDestroy before the members and the parent class are
// destroyed. The unwind code reaches the array destructors through link-time conventions.
#include "../classes/gui_array_owners.h"
#include "../core/memory_operators.h"
#include "../object/object_destroy.h"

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
