// friend_messages_page.cpp -- the page with the private messages of the online friends
#include "friend_messages_page.h"
#include "find_widget.h"
#include "session_calls.h"
#include "widget_access.h"
#include "../core/app_text.h"
#include "../magma/page_stack.h"

// CompareFriends -- the order of two friends by name. The name is invented.
static INT CompareFriends(const void *A, const void *B)
{
    const FFriendData *First = *(const FFriendData **)A;
    const FFriendData *Second = *(const FFriendData **)B;
    return appStricmp(*First->Name, *Second->Name);
}

// CFriendMessages::CFriendMessages -- knows no friend and no message yet. All names of the class are invented.
CFriendMessages::CFriendMessages(CMenuManager *InManager)
    : Manager(InManager), Package(0), Page(0), Entry(0), EntryWidget(0), MessageWidget(0), Return(0), AddFriend(0),
      Ignore(0), Reply(0), Title(0), Kind(KIND_None), Function(0), Context(0), bOpened(false), bWasTyping(false)
{
    Sender = L"";
}

// CFriendMessages::~CFriendMessages -- forgets the friends and the messages. The name is invented.
CFriendMessages::~CFriendMessages()
{
    Close();
}

// CFriendMessages::FindFriend -- the position of the friend with this name, or -1. The name is invented.
INT CFriendMessages::FindFriend(const TCHAR *Name)
{
    INT Count = Friends.Num();
    for (INT i = 0; Count > i; i++)
        if (appStrcmp(*Friends(i)->Name, Name) == 0)
            return i;
    return -1;
}

// CFriendMessages::RemoveFriend -- forgets a friend here and at the service. The name is invented.
bool CFriendMessages::RemoveFriend(const TCHAR *Name)
{
    INT Index = FindFriend(Name);
    if (Index >= 0)
        Friends.Remove(Index);
    return RemoveOnlineFriend(appToAnsi(Name));
}

// CFriendMessages::SetFriendFunction -- tells about every friend, now and after each change. The name is invented.
void CFriendMessages::SetFriendFunction(void *InContext, FriendTextFunction InFunction)
{
    Function = InFunction;
    Context = InContext;
    if (InFunction) {
        ANSICHAR Name[64] = "";
        SortFriends();
        for (INT i = 0; i < Friends.Num(); i++) {
            appStrcpy(Name, appToAnsi(*Friends(i)->Name));
            Function(Context, Name, Friends(i)->Status, appToAnsi(*Friends(i)->Text));
        }
    }
}

// CFriendMessages::SendText -- sends what the player has typed. False means that he typed nothing. The name is invented.
bool CFriendMessages::SendText()
{
    if (Entry->GetText().length() > 0) {
        ANSICHAR Name[64] = "";
        appStrcpy(Name, appToAnsi(*Sender));
        SendOnlineMessage(Name, appToAnsi(Entry->GetText().c_str()));
        return true;
    }
    return false;
}

// CFriendMessages::Open -- finds the page and its widgets. The name is invented.
bool CFriendMessages::Open()
{
    if (bOpened)
        return false;
    Package = Manager->FindPackage("online_PC");
    if (!Package)
        return false;
    Page = FindPage(Package, PrivateMessagePage);
    if (!Page)
        return false;
    magma::Package *System = Manager->FindPackage("system_PC");
    if (!System)
        return false;
    magma::Area *Cursor = FindArea(System, "A_Cursor");
    if (Cursor)
        Page->PushCursor((magma::Cursor *)Cursor, true);
    EntryWidget = (magma::Widget *)FindWidget(Page, MessageEntryBox);
    if (!EntryWidget)
        return false;
    Entry = (CEditText *)EntryWidget->content;
    if (!Entry)
        return false;
    Entry->SetText(L"");
    EntryWidget->SetVisible(false);
    MessageWidget = (magma::Widget *)FindWidget(Page, MessageTextLabel);
    if (!MessageWidget)
        return false;
    Message = (magma::Text *)MessageWidget->content;
    if (!Message)
        return false;
    Message->SetText(L"");
    MessageWidget->SetVisible(false);
    Return = (magma::Widget *)FindWidget(Page, ReturnButton);
    if (!Return)
        return false;
    AddFriend = (magma::Widget *)FindWidget(Page, AddFriendButton);
    if (!AddFriend)
        return false;
    Ignore = (magma::Widget *)FindWidget(Page, IgnoreButton);
    if (!Ignore)
        return false;
    Reply = (magma::Widget *)FindWidget(Page, ReplyButton);
    if (!Reply)
        return false;
    Return->SetVisible(false);
    AddFriend->SetVisible(false);
    Ignore->SetVisible(false);
    Reply->SetVisible(false);
    Title = (magma::Text *)FindWidget(Page, MessageTitle)->content;
    if (!Title)
        return false;
    Page->PushWidgetHandler(CWidgetListener::Handler);
    Page->PushHandler(CPageListener::Handler);
    Page->PushWidgetHandler(((CMenuManagerSounds *)Manager)->GetSoundHandler());
    SetWidgetText(Page, ReplyButton, L"FriendsMessage", L"ReplyCaption", L"Localization\\PreGame_PC", true);
    SetWidgetText(Page, ReturnButton, L"FriendsMessage", L"ReturnCaption", L"Localization\\PreGame_PC", true);
    SetWidgetText(Page, IgnoreButton, L"FriendsMessage", L"IgnoreCaption", L"Localization\\PreGame_PC", true);
    SetWidgetText(Page, AddFriendButton, L"FriendsMessage", L"AddToFriendCaption", L"Localization\\PreGame_PC", true);
    bOpened = true;
    return true;
}

// CFriendMessages::Update -- shows the widgets that go with the kind of the message. The name is invented.
void CFriendMessages::Update()
{
    bool bFriend = FindFriend(*Sender) >= 0;
    Title->SetText(*Sender);
    switch (Kind) {
    case KIND_Received:
        AddFriend->SetVisible(true);
        Reply->SetVisible(true);
        Return->SetVisible(true);
        Ignore->SetVisible(true);
        AddFriend->SetEnabled(!bFriend);
        Reply->SetEnabled(bFriend);
        MessageWidget->SetVisible(true);
        EntryWidget->SetVisible(false);
        SetWidgetText(Page, ReplyButton, L"FriendsMessage", L"ReplyCaption", L"Localization\\PreGame_PC", true);
        break;
    case KIND_Reply:
        Return->SetVisible(true);
        AddFriend->SetVisible(false);
        Ignore->SetVisible(false);
        Reply->SetVisible(true);
        MessageWidget->SetVisible(false);
        EntryWidget->SetVisible(true);
        Manager->SetTyping(true);
        SetWidgetText(Page, ReplyButton, L"FriendsMessage", L"SendCaption", L"Localization\\PreGame_PC", true);
        break;
    case KIND_Write:
        Return->SetVisible(true);
        AddFriend->SetVisible(false);
        Ignore->SetVisible(false);
        Reply->SetVisible(true);
        MessageWidget->SetVisible(false);
        EntryWidget->SetVisible(true);
        Manager->SetTyping(true);
        SetWidgetText(Page, ReplyButton, L"FriendsMessage", L"SendCaption", L"Localization\\PreGame_PC", true);
        break;
    case KIND_AddedFriend:
        Return->SetVisible(true);
        AddFriend->SetVisible(true);
        Ignore->SetVisible(true);
        Reply->SetVisible(false);
        AddFriend->SetEnabled(!bFriend);
        MessageWidget->SetVisible(true);
        EntryWidget->SetVisible(false);
        break;
    case KIND_Ignored:
        Return->SetVisible(true);
        AddFriend->SetVisible(true);
        Ignore->SetVisible(true);
        Reply->SetVisible(false);
        AddFriend->SetEnabled(false);
        MessageWidget->SetVisible(true);
        EntryWidget->SetVisible(false);
        break;
    case KIND_NoLongerIgnored:
        Return->SetVisible(true);
        AddFriend->SetVisible(true);
        Ignore->SetVisible(true);
        Reply->SetVisible(false);
        AddFriend->SetEnabled(!bFriend);
        MessageWidget->SetVisible(true);
        EntryWidget->SetVisible(false);
        break;
    }
}

// CFriendMessages::OnFriendChanged -- a friend came or his state changed. The name is invented.
void CFriendMessages::OnFriendChanged(CFriendMessages *Page, const ANSICHAR *Name, INT Status, const ANSICHAR *Text)
{
    INT Index = Page->FindFriend(appFromAnsi(Name));
    FFriendData *Friend;
    if (Index == -1) {
        Friend = new(L"Menu FriendData") FFriendData;
        Page->Friends(Page->Friends.AddZeroed()) = Friend;
    } else {
        Friend = Page->Friends(Index);
    }
    Friend->Name = appFromAnsi(Name);
    Friend->Status = Status;
    Friend->Text = appFromAnsi(Text);
    if (Page->Function)
        Page->Function(Page->Context, Name, Status, Text);
    if (Page->Manager->IsTopPage(Page->Page) && Page->Sender == Friend->Name)
        Page->Update();
}

// CFriendMessages::Show -- shows the next message, or closes the page behind the last one. The name is invented.
void CFriendMessages::Show(bool bShow)
{
    if (!Page)
        return;
    if (bShow) {
        if (!Manager->IsTopPage(Page) && (Messages.Num() > 0 || Kind == KIND_Write)) {
            bWasTyping = ((CMenuManagerTyping *)Manager)->IsTyping();
            Manager->ShowPage(Page, true, false, 0);
            if (Messages.Num() > 0) {
                FMessageEntry *Next = Messages(0);
                Sender = Next->Name;
                Kind = Next->Kind;
                Message->SetText(*Next->Text);
                Update();
                magma::SelectDefaultWidget(Page);
                Messages.Remove(0);
                delete Next;
            }
        }
    } else if (Manager->IsTopPage(Page)) {
        if (IsOnlineServiceActive() && Messages.Num() > 0) {
            FMessageEntry *Next = Messages(0);
            Sender = Next->Name;
            Kind = Next->Kind;
            Message->SetText(*Next->Text);
            Update();
            magma::SelectDefaultWidget(Page);
            Messages.Remove(0);
            delete Next;
        } else {
            while (Messages.Num() != 0) {
                delete Messages(0);
                Messages.Remove(0);
            }
            Manager->SetTyping(bWasTyping);
            Manager->ShowPage(Page, false, true, 0);
        }
    }
}

// CFriendMessages::OnFriendAdded -- the service has taken a new friend. The name is invented.
void CFriendMessages::OnFriendAdded(CFriendMessages *Page, const ANSICHAR *Name)
{
    FMessageEntry *Entry = new(L"Menu MessageEntry") FMessageEntry;
    Page->Messages(Page->Messages.AddZeroed()) = Entry;
    Entry->Name = appFromAnsi(Name);
    Entry->Kind = KIND_AddedFriend;
    Entry->Text = FString::Printf(
        Localize(L"FriendsManagement", L"AddedToFriend", L"Localization\\PreGame_PC", 0, 0, 1), *Entry->Name);
    Page->Show(true);
}

// CFriendMessages::OnPlayerIgnored -- the service keeps a player away from now on. The name is invented.
void CFriendMessages::OnPlayerIgnored(CFriendMessages *Page, const ANSICHAR *Name)
{
    FMessageEntry *Entry = new(L"Menu MessageEntry") FMessageEntry;
    Page->Messages(Page->Messages.AddZeroed()) = Entry;
    Entry->Name = appFromAnsi(Name);
    Entry->Kind = KIND_Ignored;
    Entry->Text = FString::Printf(
        Localize(L"FriendsManagement", L"AddedToIgnore", L"Localization\\PreGame_PC", 0, 0, 1), *Entry->Name);
    Page->Show(true);
}

// CFriendMessages::OnPlayerAccepted -- the service no longer keeps a player away. The name is invented.
void CFriendMessages::OnPlayerAccepted(CFriendMessages *Page, const ANSICHAR *Name)
{
    FMessageEntry *Entry = new(L"Menu MessageEntry") FMessageEntry;
    Page->Messages(Page->Messages.AddZeroed()) = Entry;
    Entry->Name = appFromAnsi(Name);
    Entry->Kind = KIND_NoLongerIgnored;
    Entry->Text = FString::Printf(
        Localize(L"FriendsManagement", L"RemovedFromIgnore", L"Localization\\PreGame_PC", 0, 0, 1), *Entry->Name);
    Page->Show(true);
}

// CFriendMessages::WriteTo -- lets the player type a message. The name is invented.
void CFriendMessages::WriteTo(const TCHAR *Name)
{
    Kind = KIND_Write;
    Sender = Name;
    Update();
    Entry->SetText(L"");
    Show(true);
    ((CFocusPage *)Page)->SetFocused(EntryWidget);
}

// CFriendMessages::OnPageActivated -- leaves the page without the online service. The name is invented.
bool CFriendMessages::OnPageActivated(magma::Page *InPage)
{
    if (!IsOnlineServiceActive()) {
        Show(false);
        return true;
    }
    return false;
}

// CFriendMessages::OnPageTick -- leaves the page when the online service is lost. The name is invented.
bool CFriendMessages::OnPageTick(magma::Page *InPage, FLOAT Seconds)
{
    if (!IsOnlineServiceActive()) {
        Show(false);
        return true;
    }
    return false;
}

// CFriendMessages::OnMessageReceived -- a player has written. The name is invented.
void CFriendMessages::OnMessageReceived(CFriendMessages *Page, const ANSICHAR *Name, const ANSICHAR *Text)
{
    FMessageEntry *Entry = new(L"Menu MessageEntry") FMessageEntry;
    Page->Messages(Page->Messages.AddZeroed()) = Entry;
    Entry->Text = appFromAnsi(Text);
    Entry->Name = appFromAnsi(Name);
    Entry->Kind = KIND_Received;
    Page->Show(true);
}

// CFriendMessages::OnActivate -- the four buttons and the line that the player types. The name is invented.
bool CFriendMessages::OnActivate(magma::Widget &Widget)
{
    bool bHandled = false;
    magma::Id Id = Widget.GetId();
    if (ReturnButton == Id) {
        Show(false);
        bHandled = true;
    } else if (AddFriendButton == Id) {
        ::AddFriend(appToAnsi(*Sender));
        if (Kind == KIND_AddedFriend)
            Show(false);
        bHandled = true;
    } else if (IgnoreButton == Id) {
        if (FindFriend(*Sender) >= 0)
            RemoveFriend(*Sender);
        ::IgnorePlayer(appToAnsi(*Sender));
        Show(false);
        bHandled = true;
    } else if (ReplyButton == Id) {
        bHandled = true;
        switch (Kind) {
        case KIND_Received:
            Entry->SetText(L"");
            Kind = KIND_Reply;
            Update();
            ((CFocusPage *)Page)->SetFocused(EntryWidget);
            break;
        case KIND_Reply:
        case KIND_Write:
            if (SendText())
                Show(false);
            break;
        }
    } else if (MessageEntryBox == Id) {
        if (SendText())
            Show(false);
    }
    Manager->bKeyHandled = bHandled;
    return bHandled;
}

// CFriendMessages::OnEscape -- leaves the key to the page below. The name is invented.
bool CFriendMessages::OnEscape(magma::Widget &Widget)
{
    return false;
}
