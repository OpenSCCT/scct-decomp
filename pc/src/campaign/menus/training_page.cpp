// training_page.cpp -- the page that lists the videos of the training
#include "training_page.h"
#include "widget_access.h"
#include "../actor/pawns.h"

// CTrainingPage::SetTexts
void CTrainingPage::SetTexts()
{
    SetWidgetText(Page, "L_Title", L"TRAINING", L"TrainingVideos", L"Localization\\PreGameMenus", true);
    SetWidgetText(Page, "L_Infos", L"MenuTraining", L"TrainingKeyboardWarning", L"Localization\\PreGame_PC", true);
}

// CTrainingPage::FindWidgets
bool CTrainingPage::FindWidgets()
{
    Page = (magma::Page *)Package->FindArea(::TrainingPage);
    if (!Page)
        return false;
    Videos = (magma::List *)FindContent(Page, VideoList);
    return Videos ? true : false;
}

// CTrainingPage::OnVideoEnded
void CTrainingPage::OnVideoEnded(INT Option)
{
    if (Player->IsShown()) {
        Current++;
        if (Current >= 0 && Current < MovieNames.Num()) {
            Videos->Select((_WORD)Current, false, false);
            FString Title(Videos->GetLineText((short)Current));
            Player->ChangeVideo(Title, MovieNames(Current));
        } else {
            Player->Show(false);
        }
    }
}

// CTrainingPage::OnActivate
bool CTrainingPage::OnActivate(magma::Widget &Widget)
{
    if (CMenuPage::OnActivate(Widget))
        return true;
    bool bHandled = false;
    magma::Id Id = Widget.id;
    if (Id == VideoList) {
        if (Videos->selected >= 0) {
            Current = Videos->selected;
            if (Current >= 0 && Current < MovieNames.Num()) {
                if (Manager->GetAudio())
                    Manager->GetAudio()->PlaySound(Manager->GetController()->Pawn,
                                                   Manager->GetInteraction()->m_sndOpenMenu, 3, 0, 0, 0, 0);
                FString Title(Videos->GetLineText((_WORD)Current));
                Player->SetVideo(Title, MovieNames(Current), &Listener);
                Player->Show(true);
            }
        }
        bHandled = true;
    }
    Manager->bKeyHandled = bHandled;
    return bHandled;
}

// CTrainingPage::Close
bool CTrainingPage::Close()
{
    if (bOpened) {
        CMenuPage::Close();
        Current = 0;
        Player->Close();
        MovieNames.Empty();
        Videos->Clear();
        bOpened = false;
    }
    return true;
}

// CTrainingPage::CTrainingPage
CTrainingPage::CTrainingPage(CMenuManager *InManager)
    : CMenuPage(InManager), Player(new(L"Menus") CTrainingVideoPage(InManager)), Videos(0), Current(0),
      Listener(this, &CTrainingPage::OnVideoEnded)
{
}

// CTrainingPage::~CTrainingPage
CTrainingPage::~CTrainingPage()
{
    Close();
    delete Player;
    Player = 0;
}

// CTrainingPage::Open
bool CTrainingPage::Open(magma::Package *InPackage)
{
    if (bOpened)
        return true;
    bool bResult = false;
    if (CMenuPage::Open(InPackage)) {
        Page->PushHandler(Manager->Movies);
        bResult = true;
        bResult &= Player->Open(InPackage);
        bResult &= ListVideos();
        Videos->selectsHovered = true;
    }
    bOpened = bResult;
    return bResult;
}
