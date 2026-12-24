// machinery.h -- AEMachinery
#ifndef CAMPAIGN_GAME_OBJECTS_MACHINERY_H
#define CAMPAIGN_GAME_OBJECTS_MACHINERY_H

#include "weapon.h"

class AActor;
class AEPawn;

// Echelon.EMachinery.sMachineAnimSet: 0x14 bytes
struct FsMachineAnimSet {
    FName animMiddle;
    FName animLeft;
    FName animRight;
    FName animUp;
    FName animDown;
};

// Echelon.EMachinery: 0x56c bytes, 191 virtual functions
class AEMachinery : public AEWeapon {
public:
    FName animEnter;
    FName animExit;
    FsMachineAnimSet WaitSet;
    FsMachineAnimSet FiringSet;

    virtual ~AEMachinery() { ConditionalDestroy(); }

    void GovernMove(AEPawn *pawn, const AActor *target);

    DECLARE_LAZY_CLASS_IN(AEMachinery, L"Echelon")
};

#endif // CAMPAIGN_GAME_OBJECTS_MACHINERY_H
