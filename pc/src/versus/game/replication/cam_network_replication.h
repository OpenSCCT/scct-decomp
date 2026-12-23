// cam_network_replication.h -- SStickyCam and SCamNetwork members their replication lists read.
#ifndef VERSUS_GAME_REPLICATION_CAM_NETWORK_REPLICATION_H
#define VERSUS_GAME_REPLICATION_CAM_NETWORK_REPLICATION_H

#include "../../actor/player_replication_info.h"

// SOrientableObject: the function at RVA 0x192de0, which SStickyCam's replication list calls
// directly, passes the registered SOrientableObject class object to its own property lookups.
// Its members are not separated from ASStickyCam's unknown range below, and its own base
// class is not established: AActor stands for it.
class ASOrientableObject : public AActor {
public:
    virtual ~ASOrientableObject();
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                      UPackageMap *Map, UActorChannel *Channel);
};

// SStickyCam (registered class object at retail 0x10c9a7f0). The member name is the hardcoded
// property name GetOptimizedRepList passes to the property lookup; its offset and width are
// the ones it compares. The class size is not established here.
class ASStickyCam : public ASOrientableObject {
public:
    virtual ~ASStickyCam();
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                      UPackageMap *Map, UActorChannel *Channel);
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    BYTE unk_2f8[0x3ac - 0x2f8];
    INT  Smoke_NbDoses;
};

// SCamNetwork (registered class object at retail 0x10c99328). Member names are the hardcoded
// property names GetOptimizedRepList passes to the property lookup; offsets and widths are
// the ones it compares. aUsedByPawn is typed by its plain 32-bit compare; its name suggests
// an actor reference. The class size is not established here.
class ASCamNetwork : public ASStickyCam {
public:
    virtual ~ASCamNetwork();
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                      UPackageMap *Map, UActorChannel *Channel);
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    BYTE unk_3b0[0x3e4 - 0x3b0];
    INT  aUsedByPawn;
    BYTE unk_3e8[0x418 - 0x3e8];
    INT  MuzzleCount;
};

#endif
