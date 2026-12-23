// versus_multi_member_destructors.cpp -- Versus class destructors that destroy several members
//
// Each destructor runs UObject::ConditionalDestroy before the members and the parent class
// are destroyed.
#include "versus_build.h"
#include "versus_unreal_actor.h"
#include "versus_unreal_class.h"
#include "versus_unreal_pawn.h"
#include "versus_engine_classes.h"
#include "versus_gui_classes.h"
#include "versus_sbase_classes.h"
#include "versus_memory_operators.h"

// UClass::~UClass
UClass::~UClass()
{
    ConditionalDestroy();
}

// UPersistentData::~UPersistentData
UPersistentData::~UPersistentData()
{
    ConditionalDestroy();
}

// AInventory::~AInventory
AInventory::~AInventory()
{
    ConditionalDestroy();
}

// UMatchInfo::~UMatchInfo
UMatchInfo::~UMatchInfo()
{
    ConditionalDestroy();
}

// APawn::~APawn
APawn::~APawn()
{
    ConditionalDestroy();
}

// ULevelSummary::~ULevelSummary
ULevelSummary::~ULevelSummary()
{
    ConditionalDestroy();
}

// APlayerReplicationInfo::~APlayerReplicationInfo
APlayerReplicationInfo::~APlayerReplicationInfo()
{
    ConditionalDestroy();
}

// UGUIComponent::~UGUIComponent
UGUIComponent::~UGUIComponent()
{
    ConditionalDestroy();
}

// UGUIMenuOption::~UGUIMenuOption
UGUIMenuOption::~UGUIMenuOption()
{
    ConditionalDestroy();
}

// UGUIChatBox::~UGUIChatBox
UGUIChatBox::~UGUIChatBox()
{
    ConditionalDestroy();
}

// UGUIMultiPageLabel::~UGUIMultiPageLabel
UGUIMultiPageLabel::~UGUIMultiPageLabel()
{
    ConditionalDestroy();
}

// UGUIProgressBar::~UGUIProgressBar
UGUIProgressBar::~UGUIProgressBar()
{
    ConditionalDestroy();
}

// UGUIScrollText::~UGUIScrollText
UGUIScrollText::~UGUIScrollText()
{
    ConditionalDestroy();
}

// UGUIEditBox::~UGUIEditBox
UGUIEditBox::~UGUIEditBox()
{
    ConditionalDestroy();
}

// UGUILabel::~UGUILabel
UGUILabel::~UGUILabel()
{
    ConditionalDestroy();
}

// USPlayerProfile::~USPlayerProfile
USPlayerProfile::~USPlayerProfile()
{
    ConditionalDestroy();
}

// ASWeaponDefense::~ASWeaponDefense
ASWeaponDefense::~ASWeaponDefense()
{
    ConditionalDestroy();
}

// ASGadTorcheLaser::~ASGadTorcheLaser
ASGadTorcheLaser::~ASGadTorcheLaser()
{
    ConditionalDestroy();
}

// ASGadTorche::~ASGadTorche
ASGadTorche::~ASGadTorche()
{
    ConditionalDestroy();
}

// ASGoggle::~ASGoggle
ASGoggle::~ASGoggle()
{
    ConditionalDestroy();
}

// ASShareObjectInteraction::~ASShareObjectInteraction
ASShareObjectInteraction::~ASShareObjectInteraction()
{
    ConditionalDestroy();
}

// ASCamNetwork::~ASCamNetwork
ASCamNetwork::~ASCamNetwork()
{
    ConditionalDestroy();
}
