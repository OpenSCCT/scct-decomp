// terms_page.cpp -- the page with the terms of use of the online service
#include "terms_page.h"
#include "menu_manager.h"
#include "widget_access.h"
#include "../core/app_text.h"
#include "../core/fstring_inline.h"

// CTermsPage::CTermsPage -- nothing is accepted yet. All names of the class are invented.
CTermsPage::CTermsPage(CMenuManager *InManager)
    : CMenuPage(InManager), Terms(0), TermsWidget(0), AcceptButton(0), CancelButton(0), bAccepted(false)
{
}

// CTermsPage::Open -- opens the page once. The name is invented.
bool CTermsPage::Open(magma::Package *InPackage)
{
    if (bOpened)
        return true;
    if (!CMenuPage::Open(InPackage))
        return false;
    bOpened = true;
    return true;
}

// CTermsPage::Close -- closes the page. The name is invented.
bool CTermsPage::Close()
{
    if (bOpened)
        CMenuPage::Close();
    return true;
}

// CTermsPage::OnPageActivated -- the player has to accept each time. The name is invented.
bool CTermsPage::OnPageActivated(magma::Page *InPage)
{
    bAccepted = false;
    return false;
}

// CTermsPage::OnPageTick -- nothing happens with the time. The name is invented.
bool CTermsPage::OnPageTick(magma::Page *InPage, FLOAT Seconds)
{
    return false;
}

// CTermsPage::~CTermsPage -- closes the page. The name is invented.
CTermsPage::~CTermsPage()
{
    CTermsPage::Close();
}

// CTermsPage::OnActivate -- both buttons leave the page. The name is invented.
bool CTermsPage::OnActivate(magma::Widget &Widget)
{
    if (CMenuPage::OnActivate(Widget))
        return true;
    bool bHandled = false;
    magma::Id Id = Widget.id;
    if (Id == AcceptTermsButton) {
        bAccepted = true;
        Show(false);
        bHandled = true;
    } else if (Id == CancelTermsButton) {
        bAccepted = false;
        Show(false);
        bHandled = true;
    }
    Manager->bKeyHandled = bHandled;
    return bHandled;
}

// CTermsPage::FindWidgets -- the page, its text and both buttons. The name is invented.
bool CTermsPage::FindWidgets()
{
    Page = (magma::Page *)Package->FindArea(OnlineTermsOfUse);
    if (!Page)
        return false;
    TermsWidget = Page->FindChild(TermsText);
    if (!TermsWidget)
        return false;
    Terms = (magma::Text *)TermsWidget->content;
    if (!Terms)
        return false;
    AcceptButton = Page->FindChild(AcceptTermsButton);
    if (!AcceptButton)
        return false;
    CancelButton = Page->FindChild(CancelTermsButton);
    if (!CancelButton)
        return false;
    return true;
}

// CTermsPage::SetTexts -- joins the paragraphs and the headers between them to one text. The name is invented.
void CTermsPage::SetTexts()
{
    SetWidgetText(Page, "L_Title", L"OnlineTermsOfUse", L"Title", L"Localization\\PreGame_PC", true);
    SetWidgetText(Page, AcceptTermsButton, L"CoopCommon", L"AcceptCaption", L"Localization\\PreGame_PC", true);
    SetWidgetText(Page, CancelTermsButton, L"CoopCommon", L"CancelCaption", L"Localization\\PreGame_PC", true);
    FString Text;
    FString Line;
    INT Paragraph = 1;
    INT Header = 1;
    FString Key;
    while (Paragraph < 74) {
        if ((Paragraph == 1 && Header < 3) || (Paragraph == 10 && Header < 4) || (Paragraph == 11 && Header < 5) ||
            (Paragraph == 21 && Header < 6) || (Paragraph == 42 && Header < 7) || (Paragraph == 43 && Header < 8) ||
            (Paragraph == 44 && Header < 9) || (Paragraph == 46 && Header < 10) || (Paragraph == 50 && Header < 11) ||
            (Paragraph == 53 && Header < 12) || (Paragraph == 56 && Header < 13) || (Paragraph == 57 && Header < 14) ||
            (Paragraph == 68 && Header < 15) || (Paragraph == 69 && Header < 16) || (Paragraph == 70 && Header < 17))
            Key = FString::Printf(L"OTU_HEADER%d", Header++);
        else
            Key = FString::Printf(L"OTU%d", Paragraph++);
        Localize(L"OnlineTermsOfUse", *Key, Line, L"Localization\\PreGame_PC", 0, 0, 1);
        Text += *Line;
        Text += L"\n\n";
    }
    Terms->SetText(*Text);
}
