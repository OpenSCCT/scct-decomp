// versus_sbase_presence_tick.h -- the classes the ticks of the presence detector, the mine laser and
// the grenade flash use beside those of versus_sbase_defense_layout.h
#ifndef VERSUS_SBASE_PRESENCE_TICK_H
#define VERSUS_SBASE_PRESENCE_TICK_H

#include "versus_sbase_defense_layout.h"

// SBase.SGameInfo; only the event the detector sends is declared.
class ASGameInfo : public AActor {
public:
    void eventBroadcastTeamLocalizedMessage(BYTE Team, UClass *MessageClass, INT Switch,
                                            APlayerReplicationInfo *RelatedPRI_1,
                                            APlayerReplicationInfo *RelatedPRI_2,
                                            UObject *OptionalObject);
};

// SBase.SGameMessages; only its class object is declared.
class ASGameMessages : public AActor {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

// SBase.SLaserBeam_MineLaser: 0x308 bytes
class ASLaserBeam_MineLaser : public ASLaserBeam {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                     UPackageMap *Map, UActorChannel *Channel);
    virtual UBOOL Tick(FLOAT DeltaTime, ELevelTick TickType);

    UObject *LaserScaler;
    FLOAT fTailleFaisceau;
    FLOAT fTailleFaisceauPrev;
};

// SBase.SFlashLight_FragGrenade: 0x314 bytes
class ASFlashLight_FragGrenade : public AActor {
public:
    virtual UBOOL Tick(FLOAT DeltaTime, ELevelTick TickType);

    BYTE unk_2f8[0x30c - 0x2f8];    // Engine.Light and SBase.SFlashLight
    FLOAT fDateDepart;
    FLOAT fTempsDisparition;
};

#endif // VERSUS_SBASE_PRESENCE_TICK_H
