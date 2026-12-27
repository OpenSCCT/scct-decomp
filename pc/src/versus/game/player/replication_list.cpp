// replication_list.cpp -- the replication list of ASPlayerController
#include "../../net/replication_helpers.h"
#include "splayer_controller.h"

// The flag of a class whose C++ code builds its replication list.
enum { CLASS_NativeReplication = 0x800 };

inline UBOOL NEQ(BITFIELD A, BITFIELD B, UPackageMap *, UActorChannel *)
{
    return A != B;
}

class ASBasePawn;
class ASInteractionManager;

// ASPlayerController::GetOptimizedRepList
INT *ASPlayerController::GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                             UPackageMap *Map, UActorChannel *Channel)
{
    Ptr = APlayerController::GetOptimizedRepList(Recent, Retire, Ptr, Map, Channel);
    if ((StaticClass()->ClassFlags & CLASS_NativeReplication) && Role == ROLE_Authority) {
        DOREP(ASPlayerController, NbBasicMineInMapIOwn);
        DOREP(ASPlayerController, NbTrapMineInMapIOwn);
        DOREP(ASPlayerController, bQuickTurn);
        DOREP(ASPlayerController, SBPawn);
        DOREP(ASPlayerController, SPawnType);
        if (bForceReplicationForSpecTarget) {
            static UProperty *Property_SpecTarget = FindObjectFast<UProperty>(
                ASPlayerController::StaticClass(), NAME_None, NAME_None, NAME_SpecTarget, 0);
            *Ptr++ = Property_SpecTarget->RepIndex;
            bForceReplicationForSpecTarget = 0;
        } else {
            DOREP(ASPlayerController, SpecTarget);
        }
        DOREP(ASPlayerController, bNewProfile);
        DOREP(ASPlayerController, bCanTalkToGuy);
        DOREP(ASPlayerController, bCanListenSpyBulletedGuy);
        if (bNetInitial) {
            DOREP(ASPlayerController, MyDesiredRotation);
        }
        DOREP(ASPlayerController, IManager);
        DOREP(ASPlayerController, bShootedPawn);
    }
    return Ptr;
}
