// versus_carried_object_rep_list.cpp -- GetOptimizedRepList of carried objects and rotating movers
#include "versus_replication_helpers.h"

inline UBOOL NEQ(BITFIELD A, BITFIELD B, UPackageMap *, UActorChannel *)
{
    return A != B;
}

// Engine.CarriedObject: 0x30c bytes
class ACarriedObject : public AActor {
public:
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                     UPackageMap *Map, UActorChannel *Channel);
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    BITFIELD bHome : 1;
    BITFIELD bHeld : 1;
    class APlayerReplicationInfo *HolderPRI;
    class APawn *Holder;
    class APlayerStart *LastAnchor;
    FLOAT LastValidAnchorTime;
};

// Engine.MoverRotating: 0x500 bytes
class AMoverRotating : public AMover {
public:
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                     UPackageMap *Map, UActorChannel *Channel);
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    INT SimOldRotPitch;
    INT SimOldRotYaw;
    INT SimOldRotRoll;
    FRotator RealRotation;
};

// ACarriedObject::GetOptimizedRepList
INT *ACarriedObject::GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                         UPackageMap *Map, UActorChannel *Channel)
{
    Ptr = AActor::GetOptimizedRepList(Recent, Retire, Ptr, Map, Channel);
    if (Role == ROLE_Authority) {
        DOREP(ACarriedObject, bHome);
        DOREP(ACarriedObject, bHeld);
        DOREP_OBJECT(ACarriedObject, HolderPRI);
    }
    return Ptr;
}

// AMoverRotating::GetOptimizedRepList
INT *AMoverRotating::GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                         UPackageMap *Map, UActorChannel *Channel)
{
    Ptr = AMover::GetOptimizedRepList(Recent, Retire, Ptr, Map, Channel);
    if (Role == ROLE_Authority) {
        DOREP(AMoverRotating, SimOldRotPitch);
        DOREP(AMoverRotating, SimOldRotYaw);
        DOREP(AMoverRotating, SimOldRotRoll);
        DOREP(AMoverRotating, RealRotation);
    }
    return Ptr;
}
