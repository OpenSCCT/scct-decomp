// link_visitor.cpp -- finds what the objects of a package refer to
#include "link_visitor.h"
#include "actions.h"
#include "edit_box.h"
#include "instances.h"
#include "list_content.h"
#include "package.h"
#include "slider_content.h"

namespace magma {

// LinkVisitor::VisitImage
void LinkVisitor::VisitImage(Image &image)
{
    if (image.material && !FindMaterialPackage(packages, package, image.material)) {
        image.material = 0;
        ++errorCount;
    }
}

// LinkVisitor::VisitText
void LinkVisitor::VisitText(Text &text)
{
    if (text.font && !FindFontPackage(packages, package, text.font)) {
        text.font = 0;
        ++errorCount;
    }
}

// LinkVisitor::VisitAutonomousAreaInst
void LinkVisitor::VisitAutonomousAreaInst(AutonomousAreaInst &instance)
{
    VisitAreaInst(instance);
}

// LinkVisitor::VisitButtonInst
void LinkVisitor::VisitButtonInst(ButtonInst &instance)
{
    VisitAutonomousAreaInst(instance);
}

// LinkVisitor::VisitCheckBoxInst
void LinkVisitor::VisitCheckBoxInst(CheckBoxInst &instance)
{
    VisitButtonInst(instance);
}

// LinkVisitor::VisitRadioButtonInst
void LinkVisitor::VisitRadioButtonInst(RadioButtonInst &instance)
{
    VisitButtonInst(instance);
}

// LinkVisitor::VisitActionEventHandler
void LinkVisitor::VisitActionEventHandler(ActionEventHandler &handler)
{
    for (int event = 0; event < EVENT_Count; ++event) {
        for (int i = 0; i < handler.GetActionCount(event); ++i)
            handler.GetAction(i, event)->Accept(*this);
    }
}

// LinkVisitor::ResolveLink
void LinkVisitor::ResolveLink(AreaLink &link)
{
    Package *foundPackage;
    Area *foundArea;
    if (!link.GetNames()->Resolve(&foundPackage, &foundArea, package, packages))
        ++errorCount;
    link.SetArea(foundPackage, foundArea);
}

// LinkVisitor::LinkVisitor
LinkVisitor::LinkVisitor(Package *inPackage, const PackageList &inPackages)
    : errorCount(0), package(inPackage), packages(inPackages)
{
}

// LinkVisitor::VisitWidget
void LinkVisitor::VisitWidget(Widget &widget)
{
    for (int i = 0; i < widget.GetHandlerCount(); ++i)
        widget.GetHandler(i)->Accept(*this);
    VisitChild(widget);
}

// LinkVisitor::VisitChild
void LinkVisitor::VisitChild(Child &child)
{
    child.content->Accept(*this);
    for (int i = 0; i < child.GetKeyCount(); ++i)
        child.GetKey(i)->Accept(*this);
}

// LinkVisitor::VisitTimedKey
void LinkVisitor::VisitTimedKey(TimedKey &key)
{
    for (int i = 0; i < key.GetActionCount(); ++i)
        key.GetAction(i)->Accept(*this);
}

// LinkVisitor::VisitAreaInst
void LinkVisitor::VisitAreaInst(AreaInst &instance)
{
    ResolveLink(instance.GetLink());
    instance.GetLink().DeleteNames();
    if (instance.defaultMaterial
        && !FindMaterialPackage(packages, package, instance.defaultMaterial)) {
        instance.defaultMaterial = 0;
        ++errorCount;
    }
}

// LinkVisitor::VisitList
void LinkVisitor::VisitList(List &list)
{
    ResolveLink(list.GetLineLink());
    ResolveLink(list.GetUpLink());
    ResolveLink(list.GetDownLink());
    list.GetLineLink().DeleteNames();
    list.GetUpLink().DeleteNames();
    list.GetDownLink().DeleteNames();
}

// LinkVisitor::VisitEditBox
void LinkVisitor::VisitEditBox(EditBox &editBox)
{
    ResolveLink(editBox.GetBackground());
    ResolveLink(editBox.GetCaret());
    editBox.GetBackground().DeleteNames();
    editBox.GetCaret().DeleteNames();
    if (editBox.GetCaret().GetArea())
        editBox.GetCaret().GetArea()->SetVisible(false, false);
}

// LinkVisitor::VisitSlider
void LinkVisitor::VisitSlider(Slider &slider)
{
    ResolveLink(slider.GetHeader());
    ResolveLink(slider.GetFooter());
    ResolveLink(slider.GetKnob());
    ResolveLink(slider.GetHandle());
    slider.GetHeader().DeleteNames();
    slider.GetFooter().DeleteNames();
    slider.GetKnob().DeleteNames();
    slider.GetHandle().DeleteNames();
}

// LinkVisitor::VisitGotoFrameAction
void LinkVisitor::VisitGotoFrameAction(GotoFrameAction &action)
{
    ResolveLink(action.GetLink());
    action.GetLink().DeleteNames();
}

// LinkVisitor::VisitContinueAction
void LinkVisitor::VisitContinueAction(ContinueAction &action)
{
    ResolveLink(action.GetLink());
    action.GetLink().DeleteNames();
}

// LinkVisitor::VisitStopAction
void LinkVisitor::VisitStopAction(StopAction &action)
{
    ResolveLink(action.GetLink());
    action.GetLink().DeleteNames();
}

// LinkVisitor::VisitPushPageAction
void LinkVisitor::VisitPushPageAction(PushPageAction &action)
{
    ResolveLink(action.GetLink());
    action.GetLink().DeleteNames();
}

// TreeVisitor::VisitPage
void TreeVisitor::VisitPage(Page &page)
{
    VisitArea(page);
}

// TreeVisitor::VisitButtonArea
void TreeVisitor::VisitButtonArea(ButtonArea &area)
{
    VisitArea(area);
}

// TreeVisitor::VisitCheckBoxArea
void TreeVisitor::VisitCheckBoxArea(CheckBoxArea &area)
{
    VisitButtonArea(area);
}

// TreeVisitor::VisitCursor
void TreeVisitor::VisitCursor(Cursor &cursor)
{
    VisitArea(cursor);
}

// TreeVisitor::VisitChild
void TreeVisitor::VisitChild(Child &child)
{
    child.content->Accept(*this);
}

// TreeVisitor::VisitWidget
void TreeVisitor::VisitWidget(Widget &widget)
{
    VisitChild(widget);
}

// TreeVisitor::VisitCheckButton
void TreeVisitor::VisitCheckButton(CheckButton &button)
{
    VisitWidget(button);
}

// TreeVisitor::VisitRadioButton
void TreeVisitor::VisitRadioButton(RadioButton &button)
{
    VisitCheckButton(button);
}

// TreeVisitor::VisitPackage
void TreeVisitor::VisitPackage(Package &package)
{
    for (AreaVector::iterator it = package.areas.begin(); it != package.areas.end(); ++it)
        (*it)->Accept(*this);
}

// TreeVisitor::VisitArea
void TreeVisitor::VisitArea(Area &area)
{
    for (int i = 0; i < area.GetChildCount(); ++i)
        area.GetChild(i)->Accept(*this);
}

} // namespace magma
