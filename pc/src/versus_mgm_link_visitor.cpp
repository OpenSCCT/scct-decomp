// versus_mgm_link_visitor.cpp -- resolves the references inside a Magma package after loading

#include "versus_mgm_heap.h"
#include "versus_mgm_contents.h"
#include "versus_mgm_link_visitor.h"

// MgmLinkVisitor::VisitImage
void MgmLinkVisitor::VisitImage(MgmImage &Image)
{
    if (Image.Material && !FindPackageOfMaterial(Packages, Package, Image.Material)) {
        Image.Material = 0;
        ++NumErrors;
    }
}

// MgmLinkVisitor::VisitArea
void MgmLinkVisitor::VisitArea(MgmArea &InArea)
{
    Area = &InArea;
    MgmDefaultVisitor::VisitArea(InArea);
}

// MgmLinkVisitor::VisitText
void MgmLinkVisitor::VisitText(MgmText &Text)
{
    if (Text.Font && !FindPackageOfFont(Packages, Package, Text.Font)) {
        Text.Font = 0;
        ++NumErrors;
    }
}

// MgmLinkVisitor::VisitActionHandler
void MgmLinkVisitor::VisitActionHandler(MgmActionHandler &Handler)
{
    for (INT Event = 0; Event < MGMEVENT_Count; ++Event) {
        for (INT i = 0; i < Handler.GetNumActions(Event); ++i)
            Handler.GetAction(i, Event)->Accept(*this);
    }
}

// MgmLinkVisitor::ResolveLink: turns the names of a link into a package and an area.
void MgmLinkVisitor::ResolveLink(MgmAreaLink &Link)
{
    MgmPackage *LinkPackage;
    MgmArea *LinkArea;
    MgmResourceName *Names = Link.Names;
    if (!Names->Resolve(&LinkPackage, &LinkArea, Package, Packages))
        ++NumErrors;
    Link.SetArea(LinkPackage, LinkArea);
}

// MgmLinkVisitor::MgmLinkVisitor
MgmLinkVisitor::MgmLinkVisitor(MgmPackage *InPackage, MgmPackageList &InPackages)
    : NumErrors(0), Package(InPackage), Packages(InPackages)
{
}

// MgmWidget::GetHandler
MgmWidgetHandlerReference MgmWidget::GetHandler(INT Index) const
{
    return Handlers[Index];
}

// MgmLinkVisitor::VisitChild
void MgmLinkVisitor::VisitChild(MgmChild &InChild)
{
    Child = &InChild;
    InChild.Content->Accept(*this);
    for (INT i = 0; i < InChild.GetNumKeys(); ++i)
        InChild.Keys[i]->Accept(*this);
}

// MgmLinkVisitor::VisitWidget
void MgmLinkVisitor::VisitWidget(MgmWidget &Widget)
{
    for (INT i = 0; i < Widget.GetNumHandlers(); ++i)
        Widget.GetHandler(i)->Accept(*this);
    VisitChild(Widget);
}

// MgmLinkVisitor::VisitTimedKey
void MgmLinkVisitor::VisitTimedKey(MgmTimedKey &Key)
{
    for (DWORD i = 0; i < Key.Actions.size(); ++i)
        Key.Actions[i]->Accept(*this);
}

// MgmLinkVisitor::VisitAreaContent
void MgmLinkVisitor::VisitAreaContent(MgmAreaContent &Content)
{
    ResolveLink(Content.Link);
    Content.Link.DeleteNames();
    if (Content.DefaultMaterial && !FindPackageOfMaterial(Packages, Package, Content.DefaultMaterial)) {
        Content.DefaultMaterial = 0;
        ++NumErrors;
    }
}

// MgmLinkVisitor::VisitList
void MgmLinkVisitor::VisitList(MgmList &List)
{
    ResolveLink(List.Item);
    ResolveLink(List.Up);
    ResolveLink(List.Down);
    List.Item.DeleteNames();
    List.Up.DeleteNames();
    List.Down.DeleteNames();
}

// MgmLinkVisitor::VisitTextEntry: the cursor's area starts hidden.
void MgmLinkVisitor::VisitTextEntry(MgmTextEntry &Entry)
{
    ResolveLink(Entry.Background);
    ResolveLink(Entry.Caret);
    Entry.Background.DeleteNames();
    Entry.Caret.DeleteNames();
    if (Entry.Caret.Area)
        Entry.Caret.Area->SetVisible(false, false);
}

// MgmLinkVisitor::VisitSlider
void MgmLinkVisitor::VisitSlider(MgmSlider &Slider)
{
    ResolveLink(Slider.Header);
    ResolveLink(Slider.Footer);
    ResolveLink(Slider.Knob);
    ResolveLink(Slider.Handle);
    Slider.Header.DeleteNames();
    Slider.Footer.DeleteNames();
    Slider.Knob.DeleteNames();
    Slider.Handle.DeleteNames();
}

// MgmLinkVisitor::VisitFrameAction: the other three link actions share this code.
void MgmLinkVisitor::VisitFrameAction(MgmFrameAction &Action)
{
    ResolveLink(Action.Link);
    Action.Link.DeleteNames();
}
