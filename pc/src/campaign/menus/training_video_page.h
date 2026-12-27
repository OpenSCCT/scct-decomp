// training_video_page.h -- the page that shows a video of the training
//
// The names are invented.
#ifndef CAMPAIGN_MENUS_TRAINING_VIDEO_PAGE_H
#define CAMPAIGN_MENUS_TRAINING_VIDEO_PAGE_H

#include "page.h"

// The names of the page and its widgets, as numbers.
extern const magma::Id TrainingVideoPage;   // P_TrainingVideo
extern const magma::Id TrainingVideoTitle;  // L_Title

#pragma pack(push, 4)

// P_TrainingVideo. Vtables at VA 0x110e3820, 0x110e3808 and 0x110e37fc.
class CTrainingVideoPage : public CMenuPage {
public:
    CTrainingVideoPage(CMenuManager *InManager);
    virtual ~CTrainingVideoPage();
    virtual bool OnActivate(magma::Widget &Widget);
    virtual bool OnPageActivated(magma::Page *InPage);
    virtual bool OnPageDeactivated(magma::Page *InPage);
    virtual bool Open(magma::Package *InPackage);
    virtual bool Close();
    virtual bool FindWidgets();
    virtual void SetTexts();

    // Chooses the video that the page shows as soon as it opens.
    void SetVideo(const FString &InTitle, const FString &InMovieName, CMovieListener *InListener);
    // Shows another video on the open page.
    void ChangeVideo(const FString &InTitle, const FString &InMovieName);

private:
    magma::Text *Title;
    CMovieListener *Listener;
    FString TitleText;
    FString MovieName;
};

#pragma pack(pop)

#endif // CAMPAIGN_MENUS_TRAINING_VIDEO_PAGE_H
