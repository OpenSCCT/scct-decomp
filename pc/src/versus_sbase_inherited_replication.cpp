// versus_sbase_inherited_replication.cpp -- replication lists that add nothing to the parent's
//
// The classes are named by the vtables that hold the functions. Each lists only the function here.

#include "versus_build.h"
#include "unreal_types.h"

struct FPropertyRetirement;
class UPackageMap;
class UActorChannel;

class AActor {
public:
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                     UPackageMap *Map, UActorChannel *Channel);
};

// SBase.SGadget
class ASGadget : public AActor {
public:
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                     UPackageMap *Map, UActorChannel *Channel);
};

// SBase.SGadMultiMinesLauncher
class ASGadMultiMinesLauncher : public ASGadget {
public:
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                     UPackageMap *Map, UActorChannel *Channel);
};

// SBase.SStickyCamEmitter
class ASStickyCamEmitter : public AActor {
public:
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                     UPackageMap *Map, UActorChannel *Channel);
};

// 0x1a2bb0: ASGadMultiMinesLauncher::GetOptimizedRepList: those of every gadget.
INT *ASGadMultiMinesLauncher::GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire,
                                                  INT *Ptr, UPackageMap *Map,
                                                  UActorChannel *Channel)
{
    return ASGadget::GetOptimizedRepList(Recent, Retire, Ptr, Map, Channel);
}

// 0x1a3120: ASStickyCamEmitter::GetOptimizedRepList: nothing is sent.
INT *ASStickyCamEmitter::GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                             UPackageMap *Map, UActorChannel *Channel)
{
    return Ptr;
}
