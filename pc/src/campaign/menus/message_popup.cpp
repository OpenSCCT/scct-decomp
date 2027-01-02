// message_popup.cpp -- the message box of the menus and the messages that wait for it
//
// The names are invented. Those of the page and its widgets are the program's.
#define MAGMA_WITH_EXCEPTIONS
#include "../core/app_strings.h"
#include "../core/app_text.h"
#include "../core/compiled_out_check.h"
#include "../core/target_platform.h"
#include "menu_manager.h"
#include "message_popup.h"
#include "page.h"
#include "widget_access.h"
#include "../magma/interface/magma_manager.h"

// CMessageWidgetHandler::OnMouseEnter: the mouse chooses a button
bool CMessageWidgetHandler::OnMouseEnter(magma::Widget &Widget)
{
    Popup->GetPage()->SetFocused(&Widget);
    return true;
}

// CMessagePageHandler::OnActivate
bool CMessagePageHandler::OnActivate(magma::Page *Page)
{
    return false;
}

// CMessagePageHandler::OnPagePopped
bool CMessagePageHandler::OnPagePopped(magma::Page *Page, magma::Page *Popped)
{
    return false;
}

// CMessagePageHandler::OnDeactivate
bool CMessagePageHandler::OnDeactivate(magma::Page *Page)
{
    return false;
}

// CMessageDrawHandler::OnDraw
bool CMessageDrawHandler::OnDraw(magma::Child *Child)
{
    return false;
}

// CMessageDrawHandler::VirtualSlot2
bool CMessageDrawHandler::VirtualSlot2(magma::Child *Child)
{
    return false;
}

// CMessagePageHandler::OnTick
bool CMessagePageHandler::OnTick(magma::Page *Page, int Elapsed)
{
    return false;
}

// CMessagePopup::Initialize
bool CMessagePopup::Initialize(CMenuManager *InManager)
{
    if (bInitialized)
        return false;
    Manager = InManager;
    Package = Manager->FindPackage("system_PC");
    if (!Package)
        return false;
    Page = static_cast<magma::Page *>(FindArea(Package, "P_MsgBox"));
    if (!Page)
        return false;
    Accept = static_cast<magma::Widget *>(FindChild(Page, "B_OK"));
    if (!Accept)
        return false;
    AcceptAlone = static_cast<magma::Widget *>(FindChild(Page, "B_OKALONE"));
    if (!AcceptAlone)
        return false;
    Cancel = static_cast<magma::Widget *>(FindChild(Page, "B_CANCEL"));
    if (!Cancel)
        return false;
    magma::Child *Child = FindChild(Page, "L_Title");
    if (!Child)
        return false;
    Title = static_cast<magma::Text *>(Child->content);
    Child = FindChild(Page, "L_MSG");
    if (!Child)
        return false;
    Text = static_cast<magma::Text *>(Child->content);
    Box = FindChild(Page, "A_MsgBox");
    if (GTargetPlatform == TP_Windows) {
        magma::Area *Cursor = FindArea(Manager->FindPackage("system_PC"), "A_Cursor");
        if (Cursor)
            Page->PushCursor(static_cast<magma::Cursor *>(Cursor), true);
    }
    Page->PushWidgetHandler(new CMessageWidgetHandler(this));
    Page->PushHandler(new CMessagePageHandler(this));
    Page->PushDrawHandler(new CMessageDrawHandler(this));
    bInitialized = true;
    return true;
}

// CMessagePopup::HasMessage
bool CMessagePopup::HasMessage(INT Message)
{
    bool bFound = false;
    for (INT i = 0; i < Messages.Num() && !bFound; i++)
        if (Messages(i)->Message == Message)
            bFound = true;
    return bFound;
}

// CMessagePopup::GetShownMessage
INT CMessagePopup::GetShownMessage()
{
    if (bShown && Messages.Num()) {
        CMenuMessage *Message = Messages.Last();
        if (Message)
            return Message->Message;
    }
    return -1;
}

// CMessagePopup::OnKey
void CMessagePopup::OnKey(bool bDown, const magma::KeyEvent &Event)
{
    if (Messages.Num()) {
        CMenuMessage *Message = Messages.Last();
        if (Message->bTakesKeys && Message->Listener)
            Message->Listener->OnMessageKey(Message->Message, Event, bDown);
    }
}

// CMessageWidgetHandler::OnKeyDown
bool CMessageWidgetHandler::OnKeyDown(magma::Widget &Widget, const magma::KeyEvent &Event)
{
    Popup->OnKey(true, Event);
    Popup->GetManager()->bKeyHandled = true;
    return true;
}

// CMessageWidgetHandler::OnKeyUp
bool CMessageWidgetHandler::OnKeyUp(magma::Widget &Widget, const magma::KeyEvent &Event)
{
    Popup->OnKey(false, Event);
    Popup->GetManager()->bKeyHandled = true;
    return true;
}

// CMenuMessage::CMenuMessage
CMenuMessage::CMenuMessage(INT InMessage, const FString &InTitle, const FString &InText,
                           INT InButtons, INT InPriority,
                           CMessageListener *InListener, const FString &InAcceptText,
                               const FString &InCancelText,
                           bool bInTakesKeys, bool bInTopLevel, bool bInHidesScreen)
    : Message(InMessage), Title(InTitle), Text(InText), Buttons(InButtons), Priority(InPriority),
      Listener(InListener), AcceptText(InAcceptText), CancelText(InCancelText),
          bTakesKeys(bInTakesKeys),
      bTopLevel(bInTopLevel), bHidesScreen(bInHidesScreen)
{
}

// CMessagePopup::CMessagePopup
CMessagePopup::CMessagePopup()
    : Page(0), Package(0), Manager(0), Accept(0), Title(0), Text(0), bInitialized(false),
        bShown(false)
{
    Box = 0;
}

// CMessagePopup::Show
void CMessagePopup::Show(CMenuMessage *Message)
{
    if (Page) {
        magma::SelectDefaultWidget(Page);
        Fill(Message);
        bShown = true;
        Manager->ShowPage(Page, true, Message->bTopLevel ? true : false, 1);
    }
}

// CMessagePopup::Remove
void CMessagePopup::Remove(INT Message)
{
    bool bFound = false;
    for (INT i = 0; i < Messages.Num() && !bFound; i++) {
        CMenuMessage *Found = Messages(i);
        if (Found->Message == Message) {
            if (Messages.Last() == Found) {
                CloseShown();
            } else {
                delete Found;
                Messages.Remove(i);
            }
            bFound = true;
        }
    }
}

// CMessagePopup::SetText: gives a message another text, on the screen as well
void CMessagePopup::SetText(INT Message, const FString &InText)
{
    bool bFound = false;
    for (INT i = 0; i < Messages.Num(); i++) {
        if (bFound)
            break;
        if (Messages(i)->Message == Message) {
            FString &NewText = Messages(i)->Text;
            check(Messages(i));
            NewText = InText;
            if (GetShownMessage() == Message && Text) {
                FString Shown(NewText);
                Shown = Shown.Replace(L"\\n", L"\n");
                Shown = Shown.Replace(L"\\N", L"\n");
                Text->SetText(*Shown);
            }
            bFound = true;
        }
    }
}

// CMessagePopup::~CMessagePopup
CMessagePopup::~CMessagePopup()
{
    Shutdown();
}

// CMessagePopup::AcceptMessage
void CMessagePopup::AcceptMessage()
{
    if (Messages.Num()) {
        CMenuMessage *Message = Messages.Last();
        if (!(Message->Buttons & MB_None) && !Message->bTakesKeys) {
            Manager->ShowPage(Page, false, Message->bTopLevel ? true : false, 1);
            Messages.Pop();
            if (Message->Listener)
                Message->Listener->OnMessageAccepted(Message->Message);
            bShown = false;
            delete Message;
            if (Messages.Num()) {
                Message = Messages.Last();
                if (Manager->IsTopPage("P_MsgBox"))
                    Manager->ShowPage(Page, false, Message->bTopLevel ? true : false, 1);
                Show(Message);
            }
        }
    }
}

// CMessageWidgetHandler::OnActivate
bool CMessageWidgetHandler::OnActivate(magma::Widget &Widget)
{
    if (Widget.GetId() == magma::HashName("B_OK") || Widget.GetId() == magma::HashName("B_OKALONE"))
        Popup->AcceptMessage();
    else if (Widget.GetId() == magma::HashName("B_CANCEL"))
        Popup->CancelMessage();
    Popup->GetManager()->bKeyHandled = true;
    return false;
}

// CMessageWidgetHandler::OnEscape
bool CMessageWidgetHandler::OnEscape(magma::Widget &Widget)
{
    Popup->CancelMessage();
    Popup->GetManager()->bKeyHandled = true;
    return true;
}

