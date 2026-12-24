// computer_access_component.h -- UComputerAccessComponent
#ifndef CAMPAIGN_GAME_OBJECTS_COMPUTER_ACCESS_COMPONENT_H
#define CAMPAIGN_GAME_OBJECTS_COMPUTER_ACCESS_COMPONENT_H

#include "../../object/object.h"
#include "../../actor/actor.h"

class AActor;
class AEPlayerController;

enum eCMPOBJObjective {
    eCMPOBJ_None,
    eCMPOBJ_PrimaryObj,
    eCMPOBJ_OtherObj,
};

// EchelonIngredient.ComputerAccessComponent: 0x64 bytes, 28 virtual functions
class UComputerAccessComponent : public UObject {
public:
    FstPatternEvent PatternEvent;
    FStringNoInit AccessName;
    BYTE eObjective;  // eCMPOBJObjective
    DWORD bObjective : 1;
    FStringNoInit CompType;
    AActor *Owner;
    DWORD m_bAccessed : 1;

    virtual ~UComputerAccessComponent() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual void PostLoad();

    // New virtual functions, with their slots.
    virtual void SetLocalization();  // 24
    virtual UBOOL Access(AEPlayerController *epc);  // 25
    virtual UBOOL Exit(AEPlayerController *epc);  // 26
    virtual void CheckForErrors(AActor *owner, INT i);  // 27

    DECLARE_LAZY_CLASS_IN(UComputerAccessComponent, L"EchelonIngredient")
};

#endif // CAMPAIGN_GAME_OBJECTS_COMPUTER_ACCESS_COMPONENT_H
