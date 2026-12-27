// link_visitor.h -- finds what the objects of a package refer to
//
// The names are invented.
#ifndef CAMPAIGN_MAGMA_LINK_VISITOR_H
#define CAMPAIGN_MAGMA_LINK_VISITOR_H

#include "areas.h"
#include "visitor.h"

namespace magma {

// Goes down from an object to the ones it holds. Vtable at VA 0x1113b9b0.
class TreeVisitor : public Visitor {
public:
    virtual void VisitPackage(Package &package);
    virtual void VisitArea(Area &area);
    virtual void VisitPage(Page &page);
    virtual void VisitButtonArea(ButtonArea &area);
    virtual void VisitCheckBoxArea(CheckBoxArea &area);
    virtual void VisitCursor(Cursor &cursor);
    virtual void VisitChild(Child &child);
    virtual void VisitWidget(Widget &widget);
    virtual void VisitCheckButton(CheckButton &button);
    virtual void VisitRadioButton(RadioButton &button);
};

// Resolves the links of a package and drops their names. Vtable at VA 0x1113ba58.
class LinkVisitor : public TreeVisitor {
public:
    LinkVisitor(Package *inPackage, const PackageList &inPackages);
    virtual void VisitText(Text &text);
    virtual void VisitImage(Image &image);
    virtual void VisitList(List &list);
    virtual void VisitEditBox(EditBox &editBox);
    virtual void VisitSlider(Slider &slider);
    virtual void VisitAreaInst(AreaInst &instance);
    virtual void VisitAutonomousAreaInst(AutonomousAreaInst &instance);
    virtual void VisitButtonInst(ButtonInst &instance);
    virtual void VisitCheckBoxInst(CheckBoxInst &instance);
    virtual void VisitRadioButtonInst(RadioButtonInst &instance);
    virtual void VisitChild(Child &child);
    virtual void VisitTimedKey(TimedKey &key);
    virtual void VisitWidget(Widget &widget);
    virtual void VisitGotoFrameAction(GotoFrameAction &action);
    virtual void VisitContinueAction(ContinueAction &action);
    virtual void VisitStopAction(StopAction &action);
    virtual void VisitPushPageAction(PushPageAction &action);
    virtual void VisitActionEventHandler(ActionEventHandler &handler);

    // Counts an error when the area is missing.
    void ResolveLink(AreaLink &link);

    int GetErrorCount() const { return errorCount; }

    int errorCount;
    Package *package;
    const PackageList &packages;
};

} // namespace magma

#endif // CAMPAIGN_MAGMA_LINK_VISITOR_H
