// member_destructors.cpp -- Versus class destructors that destroy one member
//
// Each destructor runs UObject::ConditionalDestroy before the members and the parent class
// are destroyed.
#include "../build.h"
#include "../actor/pawn_partial.h"
#include "../engine/engine_classes.h"
#include "../gui/gui_classes.h"
#include "../game/sbase_classes.h"
#include "../core/memory_operators.h"
#include "../object/object_destroy.h"

// ATeamInfo::~ATeamInfo
ATeamInfo::~ATeamInfo()
{
    ConditionalDestroy();
}

// AVolume::~AVolume
AVolume::~AVolume()
{
    ConditionalDestroy();
}

// AController::~AController
AController::~AController()
{
    ConditionalDestroy();
}

// ATrigger::~ATrigger
ATrigger::~ATrigger()
{
    ConditionalDestroy();
}

// ANote::~ANote
ANote::~ANote()
{
    ConditionalDestroy();
}

// AFileLog::~AFileLog
AFileLog::~AFileLog()
{
    ConditionalDestroy();
}

// UPalette::~UPalette
UPalette::~UPalette()
{
    ConditionalDestroy();
}

// UGUIPageWaitLaunch::~UGUIPageWaitLaunch
UGUIPageWaitLaunch::~UGUIPageWaitLaunch()
{
    ConditionalDestroy();
}

// UGUISlider::~UGUISlider
UGUISlider::~UGUISlider()
{
    ConditionalDestroy();
}

// UGUITitleBar::~UGUITitleBar
UGUITitleBar::~UGUITitleBar()
{
    ConditionalDestroy();
}

// UGUIComboBox::~UGUIComboBox
UGUIComboBox::~UGUIComboBox()
{
    ConditionalDestroy();
}

// UGUIButton::~UGUIButton
UGUIButton::~UGUIButton()
{
    ConditionalDestroy();
}

// UGUINumericEdit::~UGUINumericEdit
UGUINumericEdit::~UGUINumericEdit()
{
    ConditionalDestroy();
}

// UGUICheckBox::~UGUICheckBox
UGUICheckBox::~UGUICheckBox()
{
    ConditionalDestroy();
}

// ASInteractObject::~ASInteractObject
ASInteractObject::~ASInteractObject()
{
    ConditionalDestroy();
}

// ASBasicGamePlayObject::~ASBasicGamePlayObject
ASBasicGamePlayObject::~ASBasicGamePlayObject()
{
    ConditionalDestroy();
}

// ASObjectiveTrigger::~ASObjectiveTrigger
ASObjectiveTrigger::~ASObjectiveTrigger()
{
    ConditionalDestroy();
}

// ASBombTargetInteraction::~ASBombTargetInteraction
ASBombTargetInteraction::~ASBombTargetInteraction()
{
    ConditionalDestroy();
}

// ASSpyBulletLauncher::~ASSpyBulletLauncher
ASSpyBulletLauncher::~ASSpyBulletLauncher()
{
    ConditionalDestroy();
}

// ASInterrupteur::~ASInterrupteur
ASInterrupteur::~ASInterrupteur()
{
    ConditionalDestroy();
}

// ASGPOControl::~ASGPOControl
ASGPOControl::~ASGPOControl()
{
    ConditionalDestroy();
}

// ASComputerInteraction::~ASComputerInteraction
ASComputerInteraction::~ASComputerInteraction()
{
    ConditionalDestroy();
}

// ASGadGasMask::~ASGadGasMask
ASGadGasMask::~ASGadGasMask()
{
    ConditionalDestroy();
}

// ASGadBackPack::~ASGadBackPack
ASGadBackPack::~ASGadBackPack()
{
    ConditionalDestroy();
}
