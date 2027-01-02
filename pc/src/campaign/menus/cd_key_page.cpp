// cd_key_page.cpp -- the page on which the player types the key of the game
#include "cd_key_page.h"
#include "find_widget.h"
#include "session_calls.h"
#include "widget_access.h"
#include "../core/app_text.h"
#include "../core/fstring_inline.h"

// CPreGameMenuSwitches::SetUseSessionSwitches -- whether -HOST and -CONNECT of the command line count. The name is invented.
void CPreGameMenuSwitches::SetUseSessionSwitches(bool bUse)
{
    GUseSessionSwitches = bUse;
}

// CCDKeyPage::CCDKeyPage -- knows no widgets yet. All names of the class are invented.
CCDKeyPage::CCDKeyPage(CMenuManager *InManager)
    : CMenuPage(InManager), CConnectedPage(InManager), Prompt(0), Part1(0), Part2(0), Part3(0), Part4(0), Part5(0),
      Widget1(0), Widget2(0), Widget3(0), Widget4(0), Widget5(0), bAnswered(false)
{
}

// CCDKeyPage::~CCDKeyPage -- closes the page. The name is invented.
CCDKeyPage::~CCDKeyPage()
{
    Close();
}

// CCDKeyPage::Open -- opens the page and lets the keyboard move from part to part. The name is invented.
bool CCDKeyPage::Open(magma::Package *InPackage)
{
    if (bOpened)
        return true;
    Package = Manager->FindPackage("online_PC");
    if (!Package)
        return false;
    if (!CMenuPage::Open(Package))
        return false;
    Part1->endsWhenFull = true;
    Part2->endsWhenFull = true;
    Part3->endsWhenFull = true;
    Part4->endsWhenFull = true;
    Part5->endsWhenFull = true;
    bOpened = true;
    return true;
}

// CCDKeyPage::SetTexts -- the title, two hints and both buttons. The name is invented.
void CCDKeyPage::SetTexts()
{
    SetWidgetText(Page, "L_Title", L"CDKeyMenu", L"Title", L"Localization\\PreGame_PC", true);
    SetWidgetText(Page, "L_Prompt", L"CDKeyMenu", L"Prompt", L"Localization\\PreGame_PC", true);
    SetWidgetText(Page, "L_Instructions", L"CDKeyMenu", L"Instruction", L"Localization\\PreGame_PC", true);
    SetWidgetText(Page, AcceptCDKeyButton, L"CoopCommon", L"AcceptCaption", L"Localization\\PreGame_PC", true);
    SetWidgetText(Page, CancelCDKeyButton, L"CoopCommon", L"CancelCaption", L"Localization\\PreGame_PC", true);
}

// CCDKeyPage::Close -- closes the page. The name is invented.
bool CCDKeyPage::Close()
{
    if (bOpened)
        CMenuPage::Close();
    return true;
}

// CCDKeyPage::OnPageDeactivated -- gives the keys back to the game and its menus. The name is invented.
bool CCDKeyPage::OnPageDeactivated(magma::Page *InPage)
{
    APlayerController *Controller = Manager->GetController();
    Controller->bBlockInput = 0;
    Controller->translateMagmaKeys = 1;
    return false;
}

// CCDKeyPage::OnPageTick -- the page needs the online service like its base class. The name is invented.
bool CCDKeyPage::OnPageTick(magma::Page *InPage, FLOAT Seconds)
{
    return CConnectedPage::OnPageTick(InPage, Seconds);
}

// CCDKeyPage::OnEscape -- leaving the page is an answer, too. The name is invented.
bool CCDKeyPage::OnEscape(magma::Widget &Widget)
{
    bAnswered = true;
    return CConnectedPage::OnEscape(Widget);
}

// CCDKeyPage::FindWidgets -- the page, its hint and the five parts of the key. The name is invented.
bool CCDKeyPage::FindWidgets()
{
    Page = FindPage(Package, CDKeyEntryPage);
    if (!Page)
        return false;
    Prompt = FindWidget(Page, CDKeyPrompt)->content;
    if (!Prompt)
        return false;
    Widget1 = FindWidget(Page, CDKeyPart1);
    if (!Widget1)
        return false;
    Part1 = (CKeyPartBox *)Widget1->content;
    Widget2 = FindWidget(Page, CDKeyPart2);
    if (!Widget2)
        return false;
    Part2 = (CKeyPartBox *)Widget2->content;
    Widget3 = FindWidget(Page, CDKeyPart3);
    if (!Widget3)
        return false;
    Part3 = (CKeyPartBox *)Widget3->content;
    Widget4 = FindWidget(Page, CDKeyPart4);
    if (!Widget4)
        return false;
    Part4 = (CKeyPartBox *)Widget4->content;
    Widget5 = FindWidget(Page, CDKeyPart5);
    if (!Widget5)
        return false;
    Part5 = (CKeyPartBox *)Widget5->content;
    Part1->filter = IsCDKeyKey;
    Part2->filter = IsCDKeyKey;
    Part3->filter = IsCDKeyKey;
    Part4->filter = IsCDKeyKey;
    Part5->filter = IsCDKeyKey;
    Part1->uppercase = true;
    Part2->uppercase = true;
    Part3->uppercase = true;
    Part4->uppercase = true;
    Part5->uppercase = true;
    return true;
}

// CCDKeyPage::OnKeyChecked -- hears what the service thinks of the key. The name is invented.
void CCDKeyPage::OnKeyChecked(void *Target, INT Status)
{
    switch (Status) {
    case CDKEY_Invalid: {
        CCDKeyPage *Page = (CCDKeyPage *)Target;
        ((CMenuManagerProgress *)Page->Manager)->ShowProgress(false, 0, 0);
        ((CMenuManagerProgress *)Page->Manager)
            ->ShowNotice(MESSAGE_CDKey, Localize(L"CoopCommon", L"MainTitleOnline", L"Localization\\PreGame_PC", 0, 0, 1),
                         Localize(L"CDKEY", L"InvalidCDKey", L"Localization\\PreGame_PC", 0, 0, 1), 2, 0);
        Page->bAnswered = true;
        ClearOnlineError();
        break;
    }
    case CDKEY_InUse: {
        CCDKeyPage *Page = (CCDKeyPage *)Target;
        ((CMenuManagerProgress *)Page->Manager)->ShowProgress(false, 0, 0);
        ((CMenuManagerProgress *)Page->Manager)
            ->ShowNotice(MESSAGE_CDKey, Localize(L"CoopCommon", L"MainTitleOnline", L"Localization\\PreGame_PC", 0, 0, 1),
                         Localize(L"CDKEY", L"CDKeyAlreayOnline", L"Localization\\PreGame_PC", 0, 0, 1), 2, 0);
        Page->bAnswered = true;
        ClearOnlineError();
        break;
    }
    case CDKEY_ServerError: {
        CCDKeyPage *Page = (CCDKeyPage *)Target;
        ((CMenuManagerProgress *)Page->Manager)->ShowProgress(false, 0, 0);
        ((CMenuManagerProgress *)Page->Manager)
            ->ShowNotice(MESSAGE_CDKey, Localize(L"CoopCommon", L"MainTitleOnline", L"Localization\\PreGame_PC", 0, 0, 1),
                         Localize(L"CDKEY", L"CDkeyServerError", L"Localization\\PreGame_PC", 0, 0, 1), 2, 0);
        Page->bAnswered = true;
        ClearOnlineError();
        break;
    }
    case CDKEY_ServerTimeout: {
        CCDKeyPage *Page = (CCDKeyPage *)Target;
        ((CMenuManagerProgress *)Page->Manager)->ShowProgress(false, 0, 0);
        ((CMenuManagerProgress *)Page->Manager)
            ->ShowNotice(MESSAGE_CDKey, Localize(L"CoopCommon", L"MainTitleOnline", L"Localization\\PreGame_PC", 0, 0, 1),
                         Localize(L"CDKEY", L"CDkeyServerTimeout", L"Localization\\PreGame_PC", 0, 0, 1), 2, 0);
        Page->bAnswered = true;
        ClearOnlineError();
        break;
    }
    case CDKEY_Accepted: {
        CCDKeyPage *Page = (CCDKeyPage *)Target;
        ((CMenuManagerProgress *)Page->Manager)->ShowProgress(false, 0, 0);
        Page->Show(false);
        break;
    }
    case CDKEY_Retrying: {
        CCDKeyPage *Page = (CCDKeyPage *)Target;
        ((CMenuManagerProgress *)Page->Manager)
            ->ShowProgress(true, Localize(L"CDKEY", L"RetryingCDKeyVerification", L"Localization\\PreGame_PC", 0, 0, 1), 0);
        break;
    }
    }
}

// CCDKeyPage::OnActivate -- sends a complete key to the service, or leaves the page. The name is invented.
bool CCDKeyPage::OnActivate(magma::Widget &Widget)
{
    if (CMenuPage::OnActivate(Widget))
        return true;
    bool bHandled = false;
    magma::Id Id = Widget.id;
    if (Id == AcceptCDKeyButton) {
        if (Part1->GetLimit() == Part1->GetText().size() && Part2->GetLimit() == Part2->GetText().size() &&
            Part3->GetLimit() == Part3->GetText().size() && Part4->GetLimit() == Part4->GetText().size() &&
            Part5->GetLimit() == Part5->GetText().size()) {
            FString Key(Part1->GetText().c_str());
            Key += L"-";
            Key += Part2->GetText().c_str();
            Key += L"-";
            Key += Part3->GetText().c_str();
            Key += L"-";
            Key += Part4->GetText().c_str();
            Key += L"-";
            Key += Part5->GetText().c_str();
            SetCDKey(*Key);
            SetCDKeyListener(this, OnKeyChecked);
            CheckCDKey();
            ((CMenuManagerProgress *)Manager)
                ->ShowProgress(true, Localize(L"CDKEY", L"VerifyingCDKey", L"Localization\\PreGame_PC", 0, 0, 1), 0);
        } else {
            ((CMenuManagerProgress *)Manager)
                ->ShowNotice(MESSAGE_CDKey,
                             Localize(L"CoopCommon", L"MainTitleOnline", L"Localization\\PreGame_PC", 0, 0, 1),
                             Localize(L"CDKEY", L"IncompleteCDKey", L"Localization\\PreGame_PC", 0, 0, 1), 2, 0);
        }
        bHandled = true;
    } else if (CancelCDKeyButton == Id) {
        bAnswered = true;
        Show(false);
        bHandled = true;
    }
    Manager->bKeyHandled = bHandled;
    return bHandled;
}

// CCDKeyPage::OnPageActivated -- shows the key that is known already, part by part. The name is invented.
bool CCDKeyPage::OnPageActivated(magma::Page *InPage)
{
    if (CConnectedPage::OnPageActivated(InPage))
        return true;
    APlayerController *Controller = Manager->GetController();
    Controller->bBlockInput = 1;
    Controller->translateMagmaKeys = 0;
    INT Length = Part1->GetLimit() + Part2->GetLimit() + Part3->GetLimit() + Part4->GetLimit() + Part5->GetLimit();
    const TCHAR *Key = GetCDKey();
    if (Key && Length == appStrlen(Key)) {
        TCHAR *Text = (TCHAR *)GMalloc->Malloc(Length * sizeof(TCHAR), L"Menus");
        appStrncpy(Text, Key, Part1->GetLimit());
        INT Start = Part1->GetLimit();
        Part1->SetText(Text);
        appStrncat(Text, Key + Start, Part2->GetLimit());
        Start += Part2->GetLimit();
        Part2->SetText(Text);
        appStrncat(Text, Key + Start, Part3->GetLimit());
        Start += Part3->GetLimit();
        Part3->SetText(Text);
        appStrncat(Text, Key + Start, Part4->GetLimit());
        Start += Part4->GetLimit();
        Part4->SetText(Text);
        appStrncat(Text, Key + Start, Part5->GetLimit());
        Part5->SetText(Text);
    }
    if (IsSessionRequested()) {
        GUseSessionSwitches = false;
        ForgetSession();
    }
    return false;
}
