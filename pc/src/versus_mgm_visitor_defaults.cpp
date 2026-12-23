// versus_mgm_visitor_defaults.cpp -- how a Magma visitor treats the derived kinds of areas and
// elements, and what the page visitor restores in texts and lists
//
// The slots are the retail ones; they agree with those of MgmFileReader, which are named for
// the class each method reads. The class and method names are invented.

#include "versus_mgm_contents.h"
#include "versus_mgm_page_visitor.h"


// MgmDefaultVisitor::VisitToggleArea
void MgmDefaultVisitor::VisitToggleArea(MgmToggleArea &Area)
{
    VisitStateArea(Area);
}

// MgmDefaultVisitor::VisitPage: retail keeps one copy for this, VisitStateArea and VisitCursor.
void MgmDefaultVisitor::VisitPage(MgmPage &Page)
{
    VisitArea(Page);
}

// MgmDefaultVisitor::VisitWidget
void MgmDefaultVisitor::VisitWidget(MgmWidget &Widget)
{
    VisitChild(Widget);
}

// MgmPageVisitor::VisitText
void MgmPageVisitor::VisitText(MgmText &Text)
{
    Text.ClearText();
}

// MgmPageVisitor::VisitList
void MgmPageVisitor::VisitList(MgmList &List)
{
    List.Clear();
}
