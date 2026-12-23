// visit_children.cpp -- takes a Magma visitor to the areas of a package and the
// children of an area

#include "heap.h"
#include "files.h"
#include "children.h"

// MgmDefaultVisitor::VisitPackage
void MgmDefaultVisitor::VisitPackage(MgmPackage &Package)
{
    for (MgmAreaVector::iterator It = Package.Areas.begin(); It != Package.Areas.end(); ++It)
        (*It)->Accept(*this);
}

// MgmDefaultVisitor::VisitArea
void MgmDefaultVisitor::VisitArea(MgmArea &Area)
{
    for (INT i = 0; i < Area.NumChildren(); i++)
        Area.GetElement(i)->Accept(*this);
}
