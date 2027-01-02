// computer_system_start.cpp -- AEComputerSystem: how a computer and what it offers begin and end
#include "../../actor/level_infos.h"
#include "../mission/mission_manager.h"
#include "computer_access_component.h"
#include "gameplay_object_display.h"
#include "computer_system.h"

// AEComputerSystem::PreBeginPlay: overrides the virtual function in slot 80. Takes over its parts, hands itself to
// what it offers and registers that with the level.
void AEComputerSystem::PreBeginPlay()
{
    AEGameplayObject::PreBeginPlay();
    if (Mouse)
        Mouse->SetOwner(this);
    if (Monitor)
        Monitor->SetOwner(this);
    if (bIsLaptop && keyboard == this)
        keyboard = 0;
    if (keyboard)
        keyboard->SetOwner(this);
    for (INT i = 0; i < NormalAccess.Num(); i++) {
        if (NormalAccess(i)) {
            NormalAccess(i)->Owner = this;
            NormalAccess(i)->SetLocalization();
            Level->AIObj.AddItem(NormalAccess(i));
        }
    }
    for (INT j = 0; j < SecureAccess.Num(); j++) {
        if (SecureAccess(j)) {
            SecureAccess(j)->Owner = this;
            SecureAccess(j)->SetLocalization();
            Level->AIObj.AddItem(SecureAccess(j));
        }
    }
    if (SecureAccess.Num() == 0)
        eHackingLevel = 0;
}

// AEComputerSystem::PostScriptDestroyed: overrides the virtual function in slot 61. Lets go of what it offers.
void AEComputerSystem::PostScriptDestroyed()
{
    AEGameplayObject::PostScriptDestroyed();
    for (INT i = 0; i < NormalAccess.Num(); i++) {
        if (NormalAccess(i))
            NormalAccess(i)->Owner = 0;
    }
    NormalAccess.Empty();
    for (INT j = 0; j < SecureAccess.Num(); j++) {
        if (SecureAccess(j))
            SecureAccess(j)->Owner = 0;
    }
    SecureAccess.Empty();
}
