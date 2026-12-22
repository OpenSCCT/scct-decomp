// versus_mgm_visit_contents.cpp -- visitors that walk from Magma elements to what they show

#include "versus_mgm_heap.h"
#include "versus_mgm_elements.h"

// Class and member names are invented.

// Visits the objects of a menu file by kind. Its slots are numbered where no recovered code
// shows their use.
class MgmVisitor {
public:
    virtual ~MgmVisitor();
    virtual void VisitorSlot1();
    virtual void VisitorSlot2();
    virtual void VisitorSlot3();
    virtual void VisitorSlot4();
    virtual void VisitorSlot5();
    virtual void VisitorSlot6();
    virtual void VisitorSlot7();
    virtual void VisitAreaContent(MgmAreaContent *Content);
    virtual void VisitorSlot9();
    virtual void VisitorSlot10();
    virtual void VisitorSlot11();
    virtual void VisitorSlot12();
    virtual void VisitorSlot13();
    virtual void VisitorSlot14();
    virtual void VisitorSlot15();
    virtual void VisitorSlot16();
    virtual void VisitChild(MgmChild *Child);
};

// MgmVisitor::VisitChild
void MgmVisitor::VisitChild(MgmChild *Child)
{
    Child->Content->Accept(*this);
}

// Restores what the pages of a file show.
class MgmPageVisitor : public MgmVisitor {
public:
    virtual void VisitAreaContent(MgmAreaContent *Content);
};

// MgmPageVisitor::VisitAreaContent
void MgmPageVisitor::VisitAreaContent(MgmAreaContent *Content)
{
    Content->ClearOverrides();
    MgmArea *Area = Content->Link.Area;
    if (Area) {
        for (INT i = 0; i < (INT)Area->Children.size(); i++)
            VisitChild(Area->Children[i]);
    }
}
