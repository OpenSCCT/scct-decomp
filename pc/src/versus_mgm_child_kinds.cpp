// versus_mgm_child_kinds.cpp -- which children of a Magma area take input or are drawn as they
// are

#include "versus_mgm_heap.h"
#include "versus_mgm_contents.h"

// IsWidget
bool IsWidget(const MgmChild *Child)
{
    switch (Child->Content->GetType()) {
    case MGMCONTENT_Area:
    case MGMCONTENT_Image:
    case MGMCONTENT_Text:
    case MGMCONTENT_Placeholder:
        return false;
    case MGMCONTENT_Button:
    case MGMCONTENT_CheckBox:
    case MGMCONTENT_RadioButton:
    case MGMCONTENT_EditBox:
    case MGMCONTENT_List:
    case MGMCONTENT_Slider:
        return true;
    default:
        return false;
    }
}

// IsRadioButton
bool IsRadioButton(const MgmChild *Child)
{
    switch (Child->Content->GetType()) {
    case MGMCONTENT_Area:
    case MGMCONTENT_Button:
    case MGMCONTENT_CheckBox:
    case MGMCONTENT_Image:
    case MGMCONTENT_Text:
    case MGMCONTENT_EditBox:
    case MGMCONTENT_List:
    case MGMCONTENT_Placeholder:
    case MGMCONTENT_Slider:
        return false;
    case MGMCONTENT_RadioButton:
        return true;
    default:
        return false;
    }
}

// HasRectKeyframe
bool HasRectKeyframe(INT Type)
{
    switch (Type) {
    case MGMCONTENT_Area:
    case MGMCONTENT_Button:
    case MGMCONTENT_CheckBox:
    case MGMCONTENT_RadioButton:
    case MGMCONTENT_EditBox:
    case MGMCONTENT_List:
    case MGMCONTENT_Slider:
        return false;
    case MGMCONTENT_Image:
    case MGMCONTENT_Text:
    case MGMCONTENT_Placeholder:
        return true;
    default:
        return false;
    }
}
