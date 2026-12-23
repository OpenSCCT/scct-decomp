// versus_mgm_visit_contents.cpp -- visitors that walk from Magma elements to what they show

#include "versus_mgm_heap.h"
#include "versus_mgm_contents.h"
#include "versus_mgm_page_visitor.h"

// Class and member names are invented.

// MgmDefaultVisitor::VisitChild
void MgmDefaultVisitor::VisitChild(MgmChild &Child)
{
    Child.Content->Accept(*this);
}

// MgmPageVisitor::VisitAreaContent
void MgmPageVisitor::VisitAreaContent(MgmAreaContent &Content)
{
    Content.ClearDefaultText();
    MgmArea *Area = Content.Link.Area;
    if (Area) {
        for (INT i = 0; i < (INT)Area->Children.size(); i++)
            VisitChild(*Area->Children[i]);
    }
}
