// disk.h -- ASDisk, a disk a mission hides among its triggers
#ifndef VERSUS_GAME_OBJECTS_DISK_H
#define VERSUS_GAME_OBJECTS_DISK_H

#include "../replication/items_replication.h"

// SBase.SDisk: 0x408 bytes
class ASDisk : public ASObjectiveTrigger {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                     UPackageMap *Map, UActorChannel *Channel);
    virtual UBOOL Tick(FLOAT DeltaTime, ELevelTick TickType);
    virtual UBOOL IsNetRelevantFor(APlayerController *RealViewer, AActor *Viewer,
                                   const FVector &SrcLocation);
    virtual void Desactivate();

    INT ResetTime;
    BYTE Group;
    FVector InitialLocation;
    FRotator InitialRotation;
};

#endif // VERSUS_SBASE_DISK_H
