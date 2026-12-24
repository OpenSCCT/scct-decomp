// action_component.h -- UActionComponent
#ifndef CAMPAIGN_GAME_OBJECTS_ACTION_COMPONENT_H
#define CAMPAIGN_GAME_OBJECTS_ACTION_COMPONENT_H

#include "../../object/object.h"

class UClass;
// Echelon.ActionComponent: 0x60 bytes, 24 virtual functions
class UActionComponent : public UObject {
public:
    FName Anim;
    FVector OffsetLoc;
    FVector Rot;
    FVector ShootLoc;
    INT NbTriggerLeft;
    DWORD Locked : 1;
    DWORD mirror : 1;
    UClass *ExtendedActionPatternClass;  // class<Echelon.EPattern>
    DWORD bUseInvert : 1;

    virtual ~UActionComponent() { ConditionalDestroy(); }

    DECLARE_LAZY_CLASS_IN(UActionComponent, L"Echelon")
};

#endif // CAMPAIGN_GAME_OBJECTS_ACTION_COMPONENT_H
