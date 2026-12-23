// gui_package_classes.cpp -- the GUI package constructs its UClass objects
#include "../object/registered_classes.h"

DECLARE_BASE_CLASS(UInteractions, UObject);
DECLARE_BASE_CLASS(UInteraction, UInteractions);
DECLARE_BASE_CLASS(UBaseGUIController, UInteraction);

DECLARE_REGISTERED_CLASS(UGUIController, UBaseGUIController);
DECLARE_REGISTERED_CLASS(UGUI, UObject);
DECLARE_REGISTERED_CLASS(UGUIComponent, UGUI);
DECLARE_REGISTERED_CLASS(UGUIImage, UGUIComponent);
DECLARE_REGISTERED_CLASS(UGUIMultiComponent, UGUIComponent);
DECLARE_REGISTERED_CLASS(UGUIPage, UGUIMultiComponent);
DECLARE_REGISTERED_CLASS(UGUIFont, UGUI);
DECLARE_REGISTERED_CLASS(UGUILabel, UGUIComponent);
DECLARE_REGISTERED_CLASS(UGUILabelPad, UGUILabel);
DECLARE_REGISTERED_CLASS(UGUIButton, UGUIComponent);
DECLARE_REGISTERED_CLASS(UGUIGFXButton, UGUIButton);
DECLARE_REGISTERED_CLASS(UGUISpinnerButton, UGUIGFXButton);
DECLARE_REGISTERED_CLASS(UGUICheckBoxButton, UGUIGFXButton);
DECLARE_REGISTERED_CLASS(UGUICheckBox, UGUIComponent);
DECLARE_REGISTERED_CLASS(UGUIEditBox, UGUIButton);
DECLARE_REGISTERED_CLASS(UGUINumericEdit, UGUIMultiComponent);
DECLARE_REGISTERED_CLASS(UGUIScrollBarBase, UGUIMultiComponent);
DECLARE_REGISTERED_CLASS(UGUIVertScrollZone, UGUIComponent);
DECLARE_REGISTERED_CLASS(UGUIVertScrollButton, UGUIGFXButton);
DECLARE_REGISTERED_CLASS(UGUIVertGripButton, UGUIGFXButton);
DECLARE_REGISTERED_CLASS(UGUIVertScrollBar, UGUIScrollBarBase);
DECLARE_REGISTERED_CLASS(UGUIHorzScrollZone, UGUIComponent);
DECLARE_REGISTERED_CLASS(UGUIHorzScrollButton, UGUIGFXButton);
DECLARE_REGISTERED_CLASS(UGUIHorzGripButton, UGUIGFXButton);
DECLARE_REGISTERED_CLASS(UGUIHorzScrollBar, UGUIScrollBarBase);
DECLARE_REGISTERED_CLASS(UGUIListBoxBase, UGUIMultiComponent);
DECLARE_REGISTERED_CLASS(UGUIListBox, UGUIListBoxBase);
DECLARE_REGISTERED_CLASS(UGUIMultiColumnListBox, UGUIListBoxBase);
DECLARE_REGISTERED_CLASS(UGUIPanel, UGUIMultiComponent);
DECLARE_REGISTERED_CLASS(UGUIListBase, UGUIComponent);
DECLARE_REGISTERED_CLASS(UGUIVertList, UGUIListBase);
DECLARE_REGISTERED_CLASS(UGUIList, UGUIVertList);
DECLARE_REGISTERED_CLASS(UGUIListFriends, UGUIList);
DECLARE_REGISTERED_CLASS(UGUIMultiColumnList, UGUIVertList);
DECLARE_REGISTERED_CLASS(UGUIMultiColumnListHeader, UGUIComponent);
DECLARE_REGISTERED_CLASS(UGUIStyles, UGUI);
DECLARE_REGISTERED_CLASS(UGUITabControl, UGUIMultiComponent);
DECLARE_REGISTERED_CLASS(UGUITabButton, UGUIButton);
DECLARE_REGISTERED_CLASS(UGUITabPanel, UGUIPanel);
DECLARE_REGISTERED_CLASS(UGUIComboBox, UGUIMultiComponent);
DECLARE_REGISTERED_CLASS(UGUIMenuOption, UGUIMultiComponent);
DECLARE_REGISTERED_CLASS(UGUITitleBar, UGUIComponent);
DECLARE_REGISTERED_CLASS(UGUISplitter, UGUIPanel);
DECLARE_REGISTERED_CLASS(UGUISlider, UGUIComponent);
DECLARE_REGISTERED_CLASS(UGUIHorzList, UGUIListBase);
DECLARE_REGISTERED_CLASS(UGUICircularList, UGUIListBase);
DECLARE_REGISTERED_CLASS(UGUIScrollText, UGUIList);
DECLARE_REGISTERED_CLASS(UGUIScrollTextBox, UGUIListBoxBase);
DECLARE_REGISTERED_CLASS(UGUIProgressBar, UGUIComponent);
DECLARE_REGISTERED_CLASS(UmoImageListMap, UGUIMenuOption);
DECLARE_REGISTERED_CLASS(UGUICadre, UGUIComponent);
DECLARE_REGISTERED_CLASS(UGUISearchFilterBox, UGUIMultiComponent);
DECLARE_REGISTERED_CLASS(UGUISessionInfoBox, UGUIMultiComponent);
DECLARE_REGISTERED_CLASS(UGUIMOTDInfoBox, UGUIMultiComponent);
DECLARE_REGISTERED_CLASS(UGUIMultiPageLabelBox, UGUIMultiComponent);
DECLARE_REGISTERED_CLASS(UGUIVertScrollBarLabel, UGUIScrollBarBase);
DECLARE_REGISTERED_CLASS(UGUIMultiPageLabel, UGUIComponent);
DECLARE_REGISTERED_CLASS(UGUIChatBox, UGUIMultiComponent);
DECLARE_REGISTERED_CLASS(UBrowser_Keys, UGUIMultiColumnList);
DECLARE_REGISTERED_CLASS(UGUIPageWaitLaunch, UGUIPage);
DECLARE_REGISTERED_CLASS(UStrategicMap, UGUIPageWaitLaunch);
DECLARE_REGISTERED_CLASS(UmoEditBox, UGUIMenuOption);
DECLARE_REGISTERED_CLASS(UmoListEditBox, UmoEditBox);
DECLARE_REGISTERED_CLASS(UmoListEditBox_GameMode, UmoListEditBox);

// RegisterGUIClasses
void RegisterGUIClasses()
{
    REGISTER_CLASS(UGUIController, 0xe9c, 0x4, UBaseGUIController, UObject,
                   NAME_GUIController, NAME_GUI);
    REGISTER_CLASS(UGUI, 0x2c, 0x0, UObject, UObject, NAME_GUI, NAME_GUI);
    REGISTER_CLASS(UGUIComponent, 0x190, 0x0, UGUI, UObject, NAME_GUIComponent, NAME_GUI);
    REGISTER_CLASS(UGUIImage, 0x1ac, 0x0, UGUIComponent, UObject, NAME_GUIImage, NAME_GUI);
    REGISTER_CLASS(UGUIPage, 0x2e0, 0x0, UGUIMultiComponent, UObject, NAME_GUIPage, NAME_GUI);
    REGISTER_CLASS(UGUIFont, 0x58, 0x0, UGUI, UObject, NAME_GUIFont, NAME_GUI);
    REGISTER_CLASS(UGUILabel, 0x1c4, 0x0, UGUIComponent, UObject, NAME_GUILabel, NAME_GUI);
    REGISTER_CLASS(UGUILabelPad, 0x1c8, 0x0, UGUILabel, UObject, NAME_GUILabelPad, NAME_GUI);
    REGISTER_CLASS(UGUIButton, 0x1b0, 0x0, UGUIComponent, UObject, NAME_GUIButton, NAME_GUI);
    REGISTER_CLASS(UGUIGFXButton, 0x1cc, 0x0, UGUIButton, UObject, NAME_GUIGFXButton, NAME_GUI);
    REGISTER_CLASS(UGUISpinnerButton, 0x1d0, 0x0, UGUIGFXButton, UObject,
                   NAME_GUISpinnerButton, NAME_GUI);
    REGISTER_CLASS(UGUICheckBoxButton, 0x1cc, 0x0, UGUIGFXButton, UObject,
                   NAME_GUICheckBoxButton, NAME_GUI);
    REGISTER_CLASS(UGUICheckBox, 0x1b4, 0x0, UGUIComponent, UObject, NAME_GUICheckBox, NAME_GUI);
    REGISTER_CLASS(UGUIEditBox, 0x208, 0x0, UGUIButton, UObject, NAME_GUIEditBox, NAME_GUI);
    REGISTER_CLASS(UGUINumericEdit, 0x1c4, 0x0, UGUIMultiComponent, UObject,
                   NAME_GUINumericEdit, NAME_GUI);
    REGISTER_CLASS(UGUIMultiComponent, 0x1a0, 0x0, UGUIComponent, UObject,
                   NAME_GUIMultiComponent, NAME_GUI);
    REGISTER_CLASS(UGUIScrollBarBase, 0x1a4, 0x0, UGUIMultiComponent, UObject,
                   NAME_GUIScrollBarBase, NAME_GUI);
    REGISTER_CLASS(UGUIVertScrollZone, 0x198, 0x0, UGUIComponent, UObject,
                   NAME_GUIVertScrollZone, NAME_GUI);
    REGISTER_CLASS(UGUIVertScrollButton, 0x1d0, 0x0, UGUIGFXButton, UObject,
                   NAME_GUIVertScrollButton, NAME_GUI);
    REGISTER_CLASS(UGUIVertGripButton, 0x1cc, 0x0, UGUIGFXButton, UObject,
                   NAME_GUIVertGripButton, NAME_GUI);
    REGISTER_CLASS(UGUIVertScrollBar, 0x1b0, 0x0, UGUIScrollBarBase, UObject,
                   NAME_GUIVertScrollBar, NAME_GUI);
    REGISTER_CLASS(UGUIHorzScrollZone, 0x198, 0x0, UGUIComponent, UObject,
                   NAME_GUIHorzScrollZone, NAME_GUI);
    REGISTER_CLASS(UGUIHorzScrollButton, 0x1d0, 0x0, UGUIGFXButton, UObject,
                   NAME_GUIHorzScrollButton, NAME_GUI);
    REGISTER_CLASS(UGUIHorzGripButton, 0x1cc, 0x0, UGUIGFXButton, UObject,
                   NAME_GUIHorzGripButton, NAME_GUI);
    REGISTER_CLASS(UGUIHorzScrollBar, 0x1ac, 0x0, UGUIScrollBarBase, UObject,
                   NAME_GUIHorzScrollBar, NAME_GUI);
    REGISTER_CLASS(UGUIListBoxBase, 0x1a8, 0x0, UGUIMultiComponent, UObject,
                   NAME_GUIListBoxBase, NAME_GUI);
    REGISTER_CLASS(UGUIListBox, 0x1ac, 0x0, UGUIListBoxBase, UObject, NAME_GUIListBox, NAME_GUI);
    REGISTER_CLASS(UGUIMultiColumnListBox, 0x1b0, 0x0, UGUIListBoxBase, UObject,
                   NAME_GUIMultiColumnListBox, NAME_GUI);
    REGISTER_CLASS(UGUIPanel, 0x1a8, 0x0, UGUIMultiComponent, UObject, NAME_GUIPanel, NAME_GUI);
    REGISTER_CLASS(UGUIListBase, 0x1d0, 0x0, UGUIComponent, UObject, NAME_GUIListBase, NAME_GUI);
    REGISTER_CLASS(UGUIList, 0x1ec, 0x0, UGUIVertList, UObject, NAME_GUIList, NAME_GUI);
    REGISTER_CLASS(UGUIListFriends, 0x1f8, 0x0, UGUIList, UObject, NAME_GUIListFriends, NAME_GUI);
    REGISTER_CLASS(UGUIMultiColumnList, 0x27c, 0x0, UGUIVertList, UObject,
                   NAME_GUIMultiColumnList, NAME_GUI);
    REGISTER_CLASS(UGUIMultiColumnListHeader, 0x19c, 0x0, UGUIComponent, UObject,
                   NAME_GUIMultiColumnListHeader, NAME_GUI);
    REGISTER_CLASS(UGUIStyles, 0xf8, 0x0, UGUI, UObject, NAME_GUIStyles, NAME_GUI);
    REGISTER_CLASS(UGUITabControl, 0x1d0, 0x0, UGUIMultiComponent, UObject,
                   NAME_GUITabControl, NAME_GUI);
    REGISTER_CLASS(UGUITabButton, 0x1b8, 0x0, UGUIButton, UObject, NAME_GUITabButton, NAME_GUI);
    REGISTER_CLASS(UGUITabPanel, 0x1b0, 0x0, UGUIPanel, UObject, NAME_GUITabPanel, NAME_GUI);
    REGISTER_CLASS(UGUIComboBox, 0x1c8, 0x0, UGUIMultiComponent, UObject,
                   NAME_GUIComboBox, NAME_GUI);
    REGISTER_CLASS(UGUIMenuOption, 0x1e4, 0x0, UGUIMultiComponent, UObject,
                   NAME_GUIMenuOption, NAME_GUI);
    REGISTER_CLASS(UGUITitleBar, 0x1a8, 0x0, UGUIComponent, UObject, NAME_GUITitleBar, NAME_GUI);
    REGISTER_CLASS(UGUISplitter, 0x1b8, 0x0, UGUIPanel, UObject, NAME_GUISplitter, NAME_GUI);
    REGISTER_CLASS(UGUISlider, 0x1b8, 0x0, UGUIComponent, UObject, NAME_GUISlider, NAME_GUI);
    REGISTER_CLASS(UGUIVertList, 0x1d0, 0x0, UGUIListBase, UObject, NAME_GUIVertList, NAME_GUI);
    REGISTER_CLASS(UGUIHorzList, 0x1d0, 0x0, UGUIListBase, UObject, NAME_GUIHorzList, NAME_GUI);
    REGISTER_CLASS(UGUICircularList, 0x1d8, 0x0, UGUIListBase, UObject,
                   NAME_GUICircularList, NAME_GUI);
    REGISTER_CLASS(UGUIScrollText, 0x244, 0x0, UGUIList, UObject, NAME_GUIScrollText, NAME_GUI);
    REGISTER_CLASS(UGUIScrollTextBox, 0x1c4, 0x0, UGUIListBoxBase, UObject,
                   NAME_GUIScrollTextBox, NAME_GUI);
    REGISTER_CLASS(UGUIProgressBar, 0x1e4, 0x0, UGUIComponent, UObject,
                   NAME_GUIProgressBar, NAME_GUI);
    REGISTER_CLASS(UmoImageListMap, 0x1f0, 0x0, UGUIMenuOption, UObject,
                   NAME_moImageListMap, NAME_GUI);
    REGISTER_CLASS(UGUICadre, 0x190, 0x0, UGUIComponent, UObject, NAME_GUICadre, NAME_GUI);
    REGISTER_CLASS(UGUISearchFilterBox, 0x1a0, 0x0, UGUIMultiComponent, UObject,
                   NAME_GUISearchFilterBox, NAME_GUI);
    REGISTER_CLASS(UGUISessionInfoBox, 0x1a0, 0x0, UGUIMultiComponent, UObject,
                   NAME_GUISessionInfoBox, NAME_GUI);
    REGISTER_CLASS(UGUIMOTDInfoBox, 0x1a0, 0x0, UGUIMultiComponent, UObject,
                   NAME_GUIMOTDInfoBox, NAME_GUI);
    REGISTER_CLASS(UGUIMultiPageLabelBox, 0x1ac, 0x0, UGUIMultiComponent, UObject,
                   NAME_GUIMultiPageLabelBox, NAME_GUI);
    REGISTER_CLASS(UGUIVertScrollBarLabel, 0x1b4, 0x0, UGUIScrollBarBase, UObject,
                   NAME_GUIVertScrollBarLabel, NAME_GUI);
    REGISTER_CLASS(UGUIMultiPageLabel, 0x1cc, 0x0, UGUIComponent, UObject,
                   NAME_GUIMultiPageLabel, NAME_GUI);
    REGISTER_CLASS(UGUIChatBox, 0x1f0, 0x0, UGUIMultiComponent, UObject, NAME_GUIChatBox, NAME_GUI);
    REGISTER_CLASS(UBrowser_Keys, 0x1178, 0x0, UGUIMultiColumnList, UObject,
                   NAME_Browser_Keys, NAME_GUI);
    REGISTER_CLASS(UGUIPageWaitLaunch, 0x2f0, 0x0, UGUIPage, UObject,
                   NAME_GUIPageWaitLaunch, NAME_GUI);
    REGISTER_CLASS(UStrategicMap, 0x31c, 0x0, UGUIPageWaitLaunch, UObject,
                   NAME_StrategicMap, NAME_GUI);
    REGISTER_CLASS(UmoEditBox, 0x1ec, 0x0, UGUIMenuOption, UObject, NAME_moEditBox, NAME_GUI);
    REGISTER_CLASS(UmoListEditBox, 0x200, 0x0, UmoEditBox, UObject, NAME_moListEditBox, NAME_GUI);
    REGISTER_CLASS(UmoListEditBox_GameMode, 0x200, 0x0, UmoListEditBox, UObject,
                   NAME_moListEditBox_GameMode, NAME_GUI);
}
