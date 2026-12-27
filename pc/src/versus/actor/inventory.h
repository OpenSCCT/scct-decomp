// inventory.h -- AInventory, an item that a pawn carries
// Member names, types and offsets are those of the script packages. So are the class sizes.
#ifndef VERSUS_ACTOR_INVENTORY_H
#define VERSUS_ACTOR_INVENTORY_H

#include "actor.h"
#include "../core/string_no_init.h"

// Engine.Inventory, 0x338 bytes
class AInventory : public AActor {
public:
    virtual ~AInventory();
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
        UPackageMap *Map, UActorChannel *Channel);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    FStringNoInit ItemName;
    FStringNoInit ItemLongName;
    FStringNoInit MagmaIconName;
    FStringNoInit ItemDescription;
    INT IconU;
    INT IconV;
    INT Charge;
    BITFIELD CanQuickLaunch : 1;
};

#endif
