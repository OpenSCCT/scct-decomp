// display_options_page.h -- the page with the settings of the display
//
// The names are invented, except those of the page and its widgets, which the program looks up by their text.
#ifndef CAMPAIGN_MENUS_DISPLAY_OPTIONS_PAGE_H
#define CAMPAIGN_MENUS_DISPLAY_OPTIONS_PAGE_H

#include "settings_base_page.h"
#include "../magma/slider_content.h"

// A size of the screen and how often each second the card can show it.
struct FDisplaySize {
    INT Width;
    INT Height;
    TArray<INT> Rates;
};

// P_DisplaySettings: 0x80 bytes. Vtables at VA 0x110e5328, 0x110e5310 and 0x110e5304.
class CDisplaySettingsPage : public CSettingsPage {
public:
    CDisplaySettingsPage(CMenuManager *InManager);      // 0x25f570
    virtual ~CDisplaySettingsPage();
    virtual bool OnActivate(magma::Widget &Widget);
    virtual bool Open(magma::Package *InPackage);       // 0x25f840
    virtual bool Close();
    virtual bool FindWidgets();
    virtual void SetTexts();                            // 0x25e1c0
    virtual void Save();
    virtual void Refresh();
    virtual void ShowDefaults();

private:
    INT FindCurrentSize();
    void AddSizes(const TArray<FString> &Names);
    bool ListSizes();
    void ShowBrightness(INT Value);                     // 0x25f8a0
    void ShowContrast(INT Value);                       // 0x25f970
    void ChooseSize(INT Index);

    INT Width;                                          // 0x44
    INT Height;                                         // 0x48
    magma::Slider *BrightnessSlider;                    // 0x4c
    magma::Slider *ContrastSlider;                      // 0x50
    magma::Text *BrightnessValue;                       // 0x54
    magma::Text *ContrastValue;                         // 0x58
    magma::Widget *SizeListWidget;                      // 0x5c
    magma::List *SizeList;                              // 0x60
    magma::Widget *SizeButton;                          // 0x64
    magma::AreaInst *SizeButtonFace;                    // 0x68
    magma::Widget *CatchAllButton;                      // 0x6c, closes the list
    magma::Widget *SizeSlider;                          // 0x70
    TArray<FDisplaySize> Sizes;                         // 0x74
};

#endif // CAMPAIGN_MENUS_DISPLAY_OPTIONS_PAGE_H
