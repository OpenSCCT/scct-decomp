// movie_page.cpp -- the page that shows the credits or the teaser
#include "movie_page.h"
#include "widget_access.h"
#include "../core/app_text.h"

// CMoviesPage::SetMovie
void CMoviesPage::SetMovie(INT InMovie)
{
    Movie = InMovie;
}

// CMoviesPage::Open
bool CMoviesPage::Open(magma::Package *InPackage)
{
    if (bOpened)
        return true;
    bool bResult = false;
    if (CMenuPage::Open(InPackage))
        bResult = true;
    bOpened = bResult;
    return bResult;
}

// CMoviesPage::SetTexts
void CMoviesPage::SetTexts()
{
}

// CMoviesPage::Close
bool CMoviesPage::Close()
{
    if (bOpened) {
        CMenuPage::Close();
        Title = 0;
        Back = 0;
        Exit = 0;
        bOpened = false;
    }
    return true;
}

// CMoviesPage::OnMovieEnded
void CMoviesPage::OnMovieEnded(INT Option)
{
    if (IsShown())
        Show(false);
}

// CMoviesPage::Show
void CMoviesPage::Show(bool bShow)
{
    if (bShow || bShown) {
        bShown = true;
        CMenuPage::Show(bShow);
    }
}

// CMoviesPage::OnActivate
bool CMoviesPage::OnActivate(magma::Widget &Widget)
{
    if (bShown) {
        if (CMenuPage::OnActivate(Widget))
            return true;
        Manager->bKeyHandled = false;
    }
    return false;
}

// CMoviesPage::OnEscape
bool CMoviesPage::OnEscape(magma::Widget &)
{
    bool bHandled = false;
    if (bShown && IsShown()) {
        Show(false);
        bHandled = true;
    }
    Manager->bKeyHandled = bHandled;
    return bHandled;
}

// CMoviesPage::OnKeyDown: the space bar and the enter key end the video
bool CMoviesPage::OnKeyDown(magma::Widget &, const magma::KeyEvent &Event)
{
    bool bHandled = false;
    if (bShown && IsShown()) {
        if (Event.key == ' ' || Event.key == magma::KEY_Enter)
            Show(false);
        bHandled = true;
    }
    Manager->bKeyHandled = bHandled;
    return bHandled;
}

// CMoviesPage::~CMoviesPage
CMoviesPage::~CMoviesPage()
{
    Close();
}

// CMoviesPage::CMoviesPage
CMoviesPage::CMoviesPage(CMenuManager *InManager)
    : CMenuPage(InManager), Listener(this, &CMoviesPage::OnMovieEnded), Title(0), Back(0), Exit(0), Movie(0),
      bShown(false)
{
}

// CMoviesPage::FindWidgets
bool CMoviesPage::FindWidgets()
{
    Page = (magma::Page *)Package->FindArea(::MoviesPage);
    if (!Page)
        return false;
    Title = (magma::Text *)FindContent(Page, "L_Title");
    if (!Title)
        return false;
    Back = (magma::Widget *)FindChild(Page, "B_Back");
    if (!Back)
        return false;
    Exit = (magma::Widget *)FindChild(Page, "B_Exit");
    if (!Exit)
        return false;
    return true;
}

// CMoviesPage::OnPageDeactivated: the video of the menus goes on
bool CMoviesPage::OnPageDeactivated(magma::Page *InPage)
{
    if (InPage->id == Page->GetId() && bShown) {
        if (Manager->GetAudio())
            Manager->GetAudio()->VirtualSlot58();
        Manager->Movies->SetListener(0);
        CMenuManager *Menus = Manager;
        {
            FString Name(L"back_menu_PC.bik");
            Menus->Movies->Play(Name, false, true, true, false);
        }
        bShown = false;
        return true;
    }
    return false;
}

// CMoviesPage::OnPageActivated
bool CMoviesPage::OnPageActivated(magma::Page *InPage)
{
    if (InPage->id == Page->GetId() && bShown) {
        if (Manager->GetAudio())
            Manager->GetAudio()->VirtualSlot56();
        if (Movie == Credits) {
            Title->SetText(Localize(L"COMMON", L"Credits", L"Localization\\PreGameMenus", 0, 0, 1));
            {
                FString Name(*GCreditsMovie);
                Manager->Movies->Play(Name, false, false, false, false);
            }
            Back->SetEnabled(true);
            Back->SetVisible(true);
            Exit->SetEnabled(true);
            Exit->SetVisible(true);
            if (!Page->HasCursor())
                Manager->AddCursor(Page);
        } else {
            Title->SetText(L"");
            FString Teaser = FString::Printf(L"Movie_teaser_PC_%s.bik", UObject::GetLanguage());
            {
                FString Name(*Teaser);
                Manager->Movies->Play(Name, false, false, false, false);
            }
            Back->SetEnabled(false);
            Back->SetVisible(false);
            Exit->SetEnabled(false);
            Exit->SetVisible(false);
            Page->PopCursor();
        }
        Manager->Movies->SetListener(&Listener);
        Manager->Movies->SetPage(Page);
        return true;
    }
    return false;
}
