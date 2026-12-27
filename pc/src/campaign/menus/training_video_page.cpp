// training_video_page.cpp -- the page that shows a video of the training
#include "training_video_page.h"
#include "widget_access.h"

// CTrainingVideoPage::Open
bool CTrainingVideoPage::Open(magma::Package *InPackage)
{
    if (bOpened)
        return true;
    bool bResult = false;
    if (CMenuPage::Open(InPackage)) {
        bResult = true;
        Listener = 0;
    }
    bOpened = bResult;
    return bResult;
}

// CTrainingVideoPage::SetTexts
void CTrainingVideoPage::SetTexts()
{
}

// CTrainingVideoPage::Close
bool CTrainingVideoPage::Close()
{
    if (bOpened) {
        CMenuPage::Close();
        Title = 0;
        Listener = 0;
        bOpened = false;
    }
    return true;
}

// CTrainingVideoPage::OnActivate
bool CTrainingVideoPage::OnActivate(magma::Widget &Widget)
{
    if (CMenuPage::OnActivate(Widget))
        return true;
    Manager->bKeyHandled = false;
    return false;
}

// CTrainingVideoPage::FindWidgets
bool CTrainingVideoPage::FindWidgets()
{
    Page = (magma::Page *)Package->FindArea(::TrainingVideoPage);
    if (!Page)
        return false;
    Title = (magma::Text *)FindContent(Page, TrainingVideoTitle);
    return Title ? true : false;
}

// CTrainingVideoPage::OnPageActivated
bool CTrainingVideoPage::OnPageActivated(magma::Page *InPage)
{
    if (InPage->id == Page->GetId()) {
        if (Manager->GetAudio()) {
            if (Manager->GetEngine()->VirtualSlot54())
                Manager->GetAudio()->VirtualSlot56();
            else
                Manager->GetAudio()->VirtualSlot61();
        }
        {
            FString Name(*MovieName);
            Manager->Movies->Play(Name, false, false, false, false);
        }
        Manager->Movies->SetListener(Listener);
        Manager->Movies->SetPage(Page);
        return true;
    }
    return false;
}

// CTrainingVideoPage::CTrainingVideoPage
CTrainingVideoPage::CTrainingVideoPage(CMenuManager *InManager)
    : CMenuPage(InManager), Title(0), Listener(0)
{
}

// CTrainingVideoPage::~CTrainingVideoPage
CTrainingVideoPage::~CTrainingVideoPage()
{
    Close();
}

// CTrainingVideoPage::OnPageDeactivated: the video of the menus goes on
bool CTrainingVideoPage::OnPageDeactivated(magma::Page *InPage)
{
    if (InPage->id == Page->GetId()) {
        if (Manager->GetAudio()) {
            if (Manager->GetEngine()->VirtualSlot54())
                Manager->GetAudio()->VirtualSlot58();
            else
                Manager->GetAudio()->VirtualSlot62();
        }
        Listener = 0;
        Manager->Movies->SetListener(0);
        CMenuManager *Menus = Manager;
        FString Name(L"back_menu_PC.bik");
        Menus->Movies->Play(Name, false, true, true, false);
        return true;
    }
    return false;
}

// CTrainingVideoPage::SetVideo
void CTrainingVideoPage::SetVideo(const FString &InTitle, const FString &InMovieName, CMovieListener *InListener)
{
    TitleText = InTitle;
    MovieName = InMovieName;
    Listener = InListener;
    Title->SetText(*TitleText);
}

// CTrainingVideoPage::ChangeVideo
void CTrainingVideoPage::ChangeVideo(const FString &InTitle, const FString &InMovieName)
{
    TitleText = InTitle;
    MovieName = InMovieName;
    Title->SetText(*TitleText);
    if (IsShown()) {
        {
            FString Name(*MovieName);
            Manager->Movies->Play(Name, false, false, false, false);
        }
        Manager->Movies->SetPage(Page);
    }
}
