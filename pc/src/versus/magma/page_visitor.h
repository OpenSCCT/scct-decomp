// page_visitor.h -- the visitor that restores what the pages of a menu file show
//
// The names are invented.
#ifndef VERSUS_MAGMA_PAGE_VISITOR_H
#define VERSUS_MAGMA_PAGE_VISITOR_H

#include "visitor.h"

class MgmPageVisitor : public MgmDefaultVisitor {
public:
    virtual void VisitText(MgmText &Text);
    virtual void VisitList(MgmList &List);
    virtual void VisitAreaContent(MgmAreaContent &Content);
};

#endif
