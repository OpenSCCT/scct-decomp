// versus_mgm_link_visitor.h -- the visitor that resolves the references inside a Magma package
//
// The names are invented.
#ifndef VERSUS_MGM_LINK_VISITOR_H
#define VERSUS_MGM_LINK_VISITOR_H

#include "versus_mgm_files.h"

// Resolves the references between the objects of a package and counts those it cannot resolve.
class MgmLinkVisitor : public MgmDefaultVisitor {
public:
    MgmLinkVisitor(MgmPackage *InPackage, MgmPackageList &InPackages);
    virtual void VisitText(MgmText &Text);
    virtual void VisitImage(MgmImage &Image);
    virtual void VisitList(MgmList &List);
    virtual void VisitTextEntry(MgmTextEntry &Entry);
    virtual void VisitSlider(MgmSlider &Slider);
    virtual void VisitAreaContent(MgmAreaContent &Content);
    virtual void VisitArea(MgmArea &InArea);
    virtual void VisitChild(MgmChild &InChild);
    virtual void VisitTimedKey(MgmTimedKey &Key);
    virtual void VisitWidget(MgmWidget &Widget);
    virtual void VisitFrameAction(MgmFrameAction &Action);
    virtual void VisitContinueAction(MgmContinueAction &Action);
    virtual void VisitStopAction(MgmStopAction &Action);
    virtual void VisitPushPageAction(MgmPushPageAction &Action);
    virtual void VisitActionHandler(MgmActionHandler &Handler);

    void ResolveLink(MgmAreaLink &Link);

    INT NumErrors;
    MgmPackage *Package;
    MgmPackageList &Packages;
    MgmChild *Child;
    MgmArea *Area;
};

#endif
