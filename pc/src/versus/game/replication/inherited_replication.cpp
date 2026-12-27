// inherited_replication.cpp -- replication lists that add nothing to the parent's
//
// The classes are named by the vtables that hold the functions. Each lists only the function here.

#include "../../build.h"
#include "../../../unreal_types.h"
#include "../gadgets/gadgets.h"
#include "../objects/emitters.h"

struct FPropertyRetirement;
class UPackageMap;
class UActorChannel;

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
