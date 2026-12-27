// training_page.h -- the page that lists the videos of the training
//
// The names are invented.
#ifndef CAMPAIGN_MENUS_TRAINING_PAGE_H
#define CAMPAIGN_MENUS_TRAINING_PAGE_H

#include "training_video_page.h"

// The names of the page and its widgets, as numbers.
extern const magma::Id TrainingPage;        // P_TrainingVideoMain
extern const magma::Id VideoList;           // Lst_Video

#pragma pack(push, 4)

// P_TrainingVideoMain. Vtables at VA 0x110e3948, 0x110e3930 and 0x110e3924.
class CTrainingPage : public CMenuPage {
public:
    CTrainingPage(CMenuManager *InManager);
    virtual ~CTrainingPage();
    virtual bool OnActivate(magma::Widget &Widget);
    virtual bool Open(magma::Package *InPackage);
    virtual bool Close();
    virtual bool FindWidgets();
    virtual void SetTexts();
    // Goes on with the next video.
    virtual void OnVideoEnded(INT Option);

private:
    bool ListVideos();

    CTrainingVideoPage *Player;
    magma::List *Videos;
    INT Current;
    TArray<FString> MovieNames;
    TMovieListener<CTrainingPage> Listener;
};

#pragma pack(pop)

#endif // CAMPAIGN_MENUS_TRAINING_PAGE_H
