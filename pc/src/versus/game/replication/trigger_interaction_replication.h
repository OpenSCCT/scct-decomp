// trigger_interaction_replication.h -- STriggerInteraction members its replication list reads.
#ifndef VERSUS_GAME_REPLICATION_TRIGGER_INTERACTION_REPLICATION_H
#define VERSUS_GAME_REPLICATION_TRIGGER_INTERACTION_REPLICATION_H

#include "interact_object_replication.h"

// STriggerInteraction (registered class object at retail 0x10c98950). Its replication list
// calls ASInteractObject's directly, so that class is written as the base. Member names are
// the hardcoded property names GetOptimizedRepList passes to the property lookup; offsets and
// widths are the ones it compares, and the script type of OwnerInterrupteur is not checked.
// The class size is not established here.
class ASTriggerInteraction : public ASInteractObject {
public:
    virtual ~ASTriggerInteraction();
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                      UPackageMap *Map, UActorChannel *Channel);
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    BYTE     unk_364[4];
    BITFIELD unk_368_b0 : 1, bHackable : 1, bMaintain : 1;
    UObject  *OwnerInterrupteur;
    INT      MinTriggerTime;
};

#endif
