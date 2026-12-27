// value_popup.cpp -- the small page on which the player chooses the value of an option or types a
// text
//
// The names are invented. Those of the page and its widgets are the program's.
#define MAGMA_WITH_EXCEPTIONS
#include "../core/app_strings.h"
#include "../core/compiled_out_check.h"
#include "../actor/pawns.h"
#include "menu_manager.h"
#include "value_popup.h"
#include "widget_access.h"
#include "../magma/edit_box.h"
#include "../magma/interface/magma_manager.h"

// CValuePageHandler::OnDeactivate
bool CValuePageHandler::OnDeactivate(magma::Page *Page)
{
    return false;
}

// CValuePopup::CValuePopup
CValuePopup::CValuePopup(CMenuManager *InManager)
    : Page(0), ListChild(0), List(0), Package(0), Manager(InManager), Listener(0), LineCount(0),
        Elapsed(0),
      LineDelay(0.01f), bInitialized(0)
{
}

// CValuePopup::~CValuePopup
CValuePopup::~CValuePopup()
{
}

// CValuePopup::Shutdown
bool CValuePopup::Shutdown()
{
    bInitialized = 0;
    return true;
}

// CValuePopup::GetListPosition
void CValuePopup::GetListPosition(magma::List *InList, magma::Point &Position)
{
    if (bInitialized && List) {
        magma::Region Bounds(0, 0, 0, 0);
        List->GetBounds(Bounds);
        int Width = 640;
        int Height = 480;
        GetMagmaManager()->GetScreenSize(Width, Height);
        Position.y = Height / 2;
        Position.x = Width / 2 - Bounds.GetWidth() / 2;
    }
}

// CValuePageHandler::OnActivate
bool CValuePageHandler::OnActivate(magma::Page *Page)
{
    return true;
}

// CValuePageHandler::OnPagePopped
bool CValuePageHandler::OnPagePopped(magma::Page *Page, magma::Page *Popped)
{
    return true;
}

// CValuePopup::Initialize
bool CValuePopup::Initialize()
{
    if (bInitialized)
        return false;
    Package = Manager->FindPackage("system_PC");
    if (!Package)
        return false;
    Page = static_cast<magma::Page *>(FindArea(Package, "P_OptionPopup"));
    if (!Page)
        return false;
    ListChild = FindChild(Page, "LST_Options");
    if (!ListChild)
        return false;
    List = static_cast<magma::List *>(ListChild->content);
    EditChild = static_cast<magma::Widget *>(FindChild(Page, "L_Option"));
    if (!EditChild)
        return false;
    EditBox = static_cast<magma::EditBox *>(EditChild->content);
    Page->PushWidgetHandler(new CValueWidgetHandler(this));
    Page->PushHandler(new CValuePageHandler(this));
    Manager->AddCursor(Page);
    bInitialized = 1;
    return true;
}

// CValuePopup::Close
void CValuePopup::Close()
{
    if (Manager->IsTopPage("P_OptionPopup"))
        Manager->ShowPage(Page, false, true, 0);
}

// CValuePopup::Cancel
void CValuePopup::Cancel()
{
    Close();
    if (Listener && List->GetLineCount())
        Listener->OnValueCanceled(List->selected, GetLineNumber(List, List->selected),
                                  List->GetLineText(List->selected));
    Listener = 0;
}

// CValuePopup::OnValueSelected
void CValuePopup::OnValueSelected()
{
    if (Listener && List->GetLineCount()) {
        Listener->OnValueSelected(List->selected, GetLineNumber(List, List->selected),
                                  List->GetLineText(List->selected));
        if (Manager->GetAudio())
            Manager->GetAudio()->PlaySound(Manager->GetController()->Pawn,
                                           Manager->GetInteraction()->m_sndScrollPopUp, 3, 0, 0, 0,
                                               0);
    }
}

// CValueWidgetHandler::OnSetFocus
bool CValueWidgetHandler::OnSetFocus(magma::Widget &Widget)
{
    if (Popup)
        Popup->OnValueSelected();
    return true;
}

// CValueWidgetHandler::OnEscape
bool CValueWidgetHandler::OnEscape(magma::Widget &Widget)
{
    if (Popup)
        Popup->Cancel();
    return true;
}

// CValuePopup::Open: offers values. The list grows from the middle of the screen.
void CValuePopup::Open(const TArray<FString> &Values, INT Selected, COptionListener *InListener)
{
    if (bInitialized && List) {
        EditChild->SetVisible(false);
        ListChild->SetVisible(true);
        Listener = InListener;
        List->Clear();
        List->SetLineLimit(List->GetLineCount());
        for (INT i = 0; i < Values.Num(); i++)
            List->AddLine(*Values(i), (magma::Material *)0);
        List->SetLineLimit(List->GetLineCount() <= 7 ? List->GetLineCount() : 7);
        List->Select(Selected, false, true);
        magma::Point Origin(0, 0);
        magma::Keyframe *Frame = List->keyframe;
        if (Frame)
            Frame->SetPosition(Origin);
        magma::Point Position(0, 0);
        GetListPosition(List, Position);
        Frame->SetPosition(Position);
        magma::TimedKey *Key = ListChild->GetCurrentKey();
        if (Key) {
            magma::Keyframe *Value = Key->value;
            if (Value)
                Value->SetPosition(Position);
        }
        LineCount = Values.Num() > 7 ? 7 : Values.Num();
        LineDelay = LineCount > 5 ? 0.01f : 0.04f;
        if (!Manager->IsTopPage("P_OptionPopup")) {
            magma::SelectDefaultWidget(Page);
            Manager->ShowPage(Page, true, false, 0);
        }
    }
}

// CValuePopup::Tick
void CValuePopup::Tick(FLOAT DeltaTime)
{
    if (List) {
        Elapsed += DeltaTime;
        if (Elapsed > LineDelay && List->lineLimit < LineCount) {
            magma::Point Position(0, 0);
            magma::TimedKey *Key = ListChild->GetCurrentKey();
            magma::Keyframe *Frame = List->keyframe;
            magma::Keyframe *ChildFrame = 0;
            if (Key && Key->value) {
                ChildFrame = Key->value;
                ChildFrame->GetPosition(Position);
            }
            magma::AreaLink &Line = List->GetLineLink();
            if (&Line && Line.area) {
                magma::Region Bounds(0, 0, 0, 0);
                Line.area->GetBounds(Bounds);
                Position.y -= Bounds.GetHeight() / 2;
                if (ChildFrame)
                    ChildFrame->SetPosition(Position);
                if (Frame)
                    Frame->SetPosition(Position);
            }
            Elapsed = 0;
        }
    }
}

// CValuePageHandler::OnTick
bool CValuePageHandler::OnTick(magma::Page *Page, int Elapsed)
{
    if (Page->GetId() == magma::HashName("P_OptionPopup"))
        Popup->Tick((DWORD)Elapsed * 0.001f);
    return true;
}

// CValueWidgetHandler::OnActivate
bool CValueWidgetHandler::OnActivate(magma::Widget &Widget)
{
    if (Popup)
        Popup->Accept();
    return true;
}

