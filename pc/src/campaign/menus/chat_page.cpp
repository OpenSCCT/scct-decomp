// chat_page.cpp -- what the pages with a chat have in common
#include "chat_page.h"
#include "session_calls.h"
#include "widget_access.h"
#include "../core/app_strings.h"
#include "../core/app_text.h"

extern "C" char *__cdecl strncat(char *Dest, const char *Source, unsigned int Count);

// The names of the widgets, as numbers.
extern const magma::Id ChatInputBox;                // L_Chat
extern const magma::Id ChatSendButton;              // B_Send
extern const magma::Id ChatTextBox;                 // L_ChatBox
extern const magma::Id ChatTextSlider;              // Slider_chat

// Starts and ends the name in front of a message.
enum { CHAR_NameMark = 2 };

// CChatPage::CChatPage: the class and its name are invented
CChatPage::CChatPage(CMenuManager *InManager)
    : CMenuPage(InManager), ChatInput(0), ChatText(0), SendButton(0), HoldTime(0), bUsesAccountName(false)
{
}

// CChatPage::~CChatPage: the class and its name are invented
CChatPage::~CChatPage()
{
    Close();
}

// CChatPage::Open: the name is invented
bool CChatPage::Open(magma::Package *InPackage)
{
    return CMenuPage::Open(InPackage);
}

// CChatPage::Close: forgets the widgets, the name is invented
bool CChatPage::Close()
{
    if (!bOpened)
        return true;
    ChatInput = 0;
    ChatText = 0;
    SendButton = 0;
    return CMenuPage::Close();
}

// CChatPage::HoldChat: the name is invented
void CChatPage::HoldChat()
{
    HoldTime = 3;
}

// CChatPage::ReleaseChat: the name is invented
void CChatPage::ReleaseChat()
{
    HoldTime = 0;
}

// CChatPage::OnActivate: sends what was typed, the name is invented
bool CChatPage::OnActivate(magma::Widget &Widget)
{
    bool bHandled = false;
    if (CMenuPage::OnActivate(Widget))
        return true;
    if (Widget.GetId() == ChatSendButton || Widget.GetId() == ChatInputBox) {
        SendText();
        bHandled = true;
    }
    Manager->bKeyHandled = bHandled;
    return bHandled;
}

// CChatPage::OnSetFocus: the text box takes all keys, the name is invented
bool CChatPage::OnSetFocus(magma::Widget &Widget)
{
    if (Widget.GetId() == ChatInputBox) {
        ((AEPlayerController *)Manager->GetController())->translateMagmaKeys = 0;
        return true;
    }
    return false;
}

// CChatPage::OnKillFocus: gives the keys back, the name is invented
bool CChatPage::OnKillFocus(magma::Widget &Widget)
{
    if (Widget.GetId() == ChatInputBox) {
        ((AEPlayerController *)Manager->GetController())->translateMagmaKeys = 1;
        return true;
    }
    return false;
}

// CChatPage::OnPageActivated: scrolls to the last message, the name is invented
bool CChatPage::OnPageActivated(magma::Page *InPage)
{
    if (Page->GetId() == InPage->GetId()) {
        if (Page->focused && Page->focused->GetId() == ChatInputBox)
            ((AEPlayerController *)Manager->GetController())->translateMagmaKeys = 0;
        ChatText->hasLinks = true;
        ChatText->SetObserver(&NameStyle);
        ChatSlider->SetWholeValue(ChatSlider->rangeMax);
    }
    return false;
}

// CChatPage::OnPageDeactivated: gives the keys back, the name is invented
bool CChatPage::OnPageDeactivated(magma::Page *InPage)
{
    if (InPage->GetId() == Page->GetId())
        ((AEPlayerController *)Manager->GetController())->translateMagmaKeys = 1;
    return false;
}

// CChatPage::FindWidgets: the names of the widgets are the program's, that of the method is invented
bool CChatPage::FindWidgets()
{
    ChatInput = (CEditText *)FindContent(Page, ChatInputBox);
    if (!ChatInput)
        return false;
    ChatText = (magma::Text *)FindContent(Page, ChatTextBox);
    if (!ChatText)
        return false;
    SendButton = FindContent(Page, ChatSendButton);
    if (!SendButton)
        return false;
    ChatText->SetText(L"");
    ChatSlider = (magma::Slider *)FindContent(Page, ChatTextSlider);
    if (!ChatSlider)
        return false;
    return true;
}

// CChatPage::ClearText: the name is invented
void CChatPage::ClearText()
{
    ChatText->SetText(L"");
    ChatInput->SetText(L"");
}

// CChatPage::AddText: adds a message below the others, the name is invented
void CChatPage::AddText(const FString &Message)
{
    magma::WideString Text = ChatText->text.c_str();
    Text += *Message;
    ChatText->SetText(Text.c_str());
}

// CChatPage::OnPageTick: shows the messages that came in, the name is invented
bool CChatPage::OnPageTick(magma::Page *InPage, FLOAT Seconds)
{
    bool bRemote = Manager->GetController()->bRemote;
    if (!bRemote) {
        if (HoldTime > 0) {
            HoldTime -= Seconds;
            return false;
        }
        FString Message(L"");
        while (HasChatMessage()) {
            ReceiveChatMessage(Message);
            AddText(Message);
        }
    }
    return true;
}

// CChatPage::SendText: sends what was typed behind the name of the player, the name is invented
void CChatPage::SendText()
{
    bool bEmpty = ChatInput->GetText().empty();
    if (!bEmpty && IsShown() && !(HoldTime > 0)) {
        ANSICHAR Line[36];
        appMemzero(Line, sizeof(Line));
        Line[0] = CHAR_NameMark;
        FString Name;
        if (bUsesAccountName && IsOnlineServiceActive()) {
            TCHAR AccountName[19] = L"";
            appStrncpy(AccountName, GetAccountName(), 18);
            Name = AccountName;
        } else {
            Name = GetPlayerController()->playerInfo->PlayerName;
        }
        strncat(Line + 1, appToAnsi(*Name), 32);
        strncat(Line + 1, ":", 1);
        INT Length = appStrlen(*Name);
        if (Length > 32)
            Length = 32;
        Line[Length + 2] = CHAR_NameMark;
        FString Message(L"");
        Message += appFromAnsi(Line);
        Message += ChatInput->GetText().c_str();
        Message += L"\n";
        AddText(Message);
        SendChatMessage(Message);
        ChatInput->SetText(L"");
    }
}
