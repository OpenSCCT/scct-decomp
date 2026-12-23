// visitor.cpp -- takes each object of a Magma menu file to its method of a visitor
#include "heap.h"
#include "files.h"
#include "contents.h"
#include "link_visitor.h"
#include "children.h"
#include "page_visitor.h"

// MgmMaterial::Accept
void MgmMaterial::Accept(MgmVisitor &Visitor)
{
    Visitor.VisitMaterial(*this);
}

// MgmFont::Accept
void MgmFont::Accept(MgmVisitor &Visitor)
{
    Visitor.VisitFont(*this);
}

// MgmImage::Accept
void MgmImage::Accept(MgmVisitor &Visitor)
{
    Visitor.VisitImage(*this);
}

// MgmImageKeyframe::Accept
void MgmImageKeyframe::Accept(MgmVisitor &Visitor)
{
    Visitor.VisitImageKeyframe(*this);
}

// MgmArea::Accept
void MgmArea::Accept(MgmVisitor &Visitor)
{
    Visitor.VisitArea(*this);
}

// MgmPackage::Accept
void MgmPackage::Accept(MgmVisitor &Visitor)
{
    Visitor.VisitPackage(*this);
}

// IsWidget
bool IsWidget(const MgmChild *Child)
{
    switch (Child->Content->GetType()) {
    case MGMCONTENT_Area:
    case MGMCONTENT_Image:
    case MGMCONTENT_Text:
    case MGMCONTENT_Placeholder:
        return false;
    case MGMCONTENT_Button:
    case MGMCONTENT_CheckBox:
    case MGMCONTENT_RadioButton:
    case MGMCONTENT_EditBox:
    case MGMCONTENT_List:
    case MGMCONTENT_Slider:
        return true;
    default:
        return false;
    }
}

// IsRadioButton
bool IsRadioButton(const MgmChild *Child)
{
    switch (Child->Content->GetType()) {
    case MGMCONTENT_Area:
    case MGMCONTENT_Button:
    case MGMCONTENT_CheckBox:
    case MGMCONTENT_Image:
    case MGMCONTENT_Text:
    case MGMCONTENT_EditBox:
    case MGMCONTENT_List:
    case MGMCONTENT_Placeholder:
    case MGMCONTENT_Slider:
        return false;
    case MGMCONTENT_RadioButton:
        return true;
    default:
        return false;
    }
}

// HasRectKeyframe
bool HasRectKeyframe(INT Type)
{
    switch (Type) {
    case MGMCONTENT_Area:
    case MGMCONTENT_Button:
    case MGMCONTENT_CheckBox:
    case MGMCONTENT_RadioButton:
    case MGMCONTENT_EditBox:
    case MGMCONTENT_List:
    case MGMCONTENT_Slider:
        return false;
    case MGMCONTENT_Image:
    case MGMCONTENT_Text:
    case MGMCONTENT_Placeholder:
        return true;
    default:
        return false;
    }
}

// MgmPage::Accept
void MgmPage::Accept(MgmVisitor &Visitor)
{
    Visitor.VisitPage(*this);
}

// MgmWidget::Accept
void MgmWidget::Accept(MgmVisitor &Visitor)
{
    Visitor.VisitWidget(*this);
}

// MgmDefaultVisitor::VisitToggleArea
void MgmDefaultVisitor::VisitToggleArea(MgmToggleArea &Area)
{
    VisitStateArea(Area);
}

// MgmDefaultVisitor::VisitPage, VisitStateArea and VisitCursor: one function.
void MgmDefaultVisitor::VisitPage(MgmPage &Page)
{
    VisitArea(Page);
}

// Class and member names are invented.

// MgmDefaultVisitor::VisitChild
void MgmDefaultVisitor::VisitChild(MgmChild &Child)
{
    Child.Content->Accept(*this);
}

// MgmDefaultVisitor::VisitWidget
void MgmDefaultVisitor::VisitWidget(MgmWidget &Widget)
{
    VisitChild(Widget);
}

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

// MgmList::Accept
void MgmList::Accept(MgmVisitor &Visitor)
{
    Visitor.VisitList(*this);
}

// MgmPositionKeyframe::Accept
void MgmPositionKeyframe::Accept(MgmVisitor &Visitor)
{
    Visitor.VisitPositionKeyframe(*this);
}

// MgmRectKeyframe::Accept
void MgmRectKeyframe::Accept(MgmVisitor &Visitor)
{
    Visitor.VisitRectKeyframe(*this);
}

// MgmTextKeyframe::Accept
void MgmTextKeyframe::Accept(MgmVisitor &Visitor)
{
    Visitor.VisitTextKeyframe(*this);
}

// MgmCursor::Accept
void MgmCursor::Accept(MgmVisitor &Visitor)
{
    Visitor.VisitCursor(*this);
}

// MgmTimedKey::Accept
void MgmTimedKey::Accept(MgmVisitor &Visitor)
{
    Visitor.VisitTimedKey(*this);
}

// MgmToggleArea::Accept
void MgmToggleArea::Accept(MgmVisitor &Visitor)
{
    Visitor.VisitToggleArea(*this);
}

// MgmStateArea::Accept
void MgmStateArea::Accept(MgmVisitor &Visitor)
{
    Visitor.VisitStateArea(*this);
}

// MgmAreaLink::Accept
void MgmAreaLink::Accept(MgmVisitor &Visitor)
{
    Visitor.VisitAreaLink(*this);
}

// MgmButtonContent::Accept
void MgmButtonContent::Accept(MgmVisitor &Visitor)
{
    Visitor.VisitButtonContent(*this);
}

// MgmCheckBoxContent::Accept
void MgmCheckBoxContent::Accept(MgmVisitor &Visitor)
{
    Visitor.VisitCheckBoxContent(*this);
}

// MgmRadioButtonContent::Accept
void MgmRadioButtonContent::Accept(MgmVisitor &Visitor)
{
    Visitor.VisitRadioButtonContent(*this);
}

// MgmSlider::Accept
void MgmSlider::Accept(MgmVisitor &Visitor)
{
    Visitor.VisitSlider(*this);
}

// MgmTextEntry::Accept
void MgmTextEntry::Accept(MgmVisitor &Visitor)
{
    Visitor.VisitTextEntry(*this);
}

// MgmAreaContent::Accept
void MgmAreaContent::Accept(MgmVisitor &Visitor)
{
    Visitor.VisitAreaContent(*this);
}

// MgmRadioButton::Accept
void MgmRadioButton::Accept(MgmVisitor &Visitor)
{
    Visitor.VisitRadioButton(*this);
}

// MgmCheckButton::Accept
void MgmCheckButton::Accept(MgmVisitor &Visitor)
{
    Visitor.VisitCheckButton(*this);
}

// MgmChild::Accept
void MgmChild::Accept(MgmVisitor &Visitor)
{
    Visitor.VisitChild(*this);
}

// MgmText::Accept
void MgmText::Accept(MgmVisitor &Visitor)
{
    Visitor.VisitText(*this);
}

// MgmRectContent::Accept
void MgmRectContent::Accept(MgmVisitor &Visitor)
{
    Visitor.VisitRectContent(*this);
}

// MgmFrameAction::Accept
void MgmFrameAction::Accept(MgmVisitor &Visitor)
{
    Visitor.VisitFrameAction(*this);
}

// MgmStopAction::Accept
void MgmStopAction::Accept(MgmVisitor &Visitor)
{
    Visitor.VisitStopAction(*this);
}

// MgmContinueAction::Accept
void MgmContinueAction::Accept(MgmVisitor &Visitor)
{
    Visitor.VisitContinueAction(*this);
}

// MgmPushPageAction::Accept
void MgmPushPageAction::Accept(MgmVisitor &Visitor)
{
    Visitor.VisitPushPageAction(*this);
}

// MgmPopPageAction::Accept
void MgmPopPageAction::Accept(MgmVisitor &Visitor)
{
    Visitor.VisitPopPageAction(*this);
}

// MgmSoundAction::Accept
void MgmSoundAction::Accept(MgmVisitor &Visitor)
{
    Visitor.VisitSoundAction(*this);
}

// MgmFontBase::Accept
void MgmFontBase::Accept(MgmVisitor &Visitor)
{
    Visitor.VisitFontBase(*this);
}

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
