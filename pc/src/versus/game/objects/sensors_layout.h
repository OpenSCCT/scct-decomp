// sensors_layout.h -- alarm, sound trigger, ammunition and motion sensor classes
//
// Member names, types and offsets are those the retail script packages record for each class;
// class sizes are checked at the end.
#ifndef VERSUS_GAME_OBJECTS_SENSORS_LAYOUT_H
#define VERSUS_GAME_OBJECTS_SENSORS_LAYOUT_H

#include "../replication/items_replication.h"

class ASMalfunctionEmitter;
class AMover;
class AVolume;

struct FMoverLockInfo {
    AMover *MoverToLock;
    BYTE    ActionBeforeLock;
};

// SBase.SAlarm: 0x360 bytes
class ASAlarm : public AActor {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    virtual UBOOL Tick(FLOAT DeltaTime, ELevelTick TickType);
    void eventAlarmStateChange();

    TArray<FName>                Events;
    TArray<ASObjectiveTrigger *> ObjectiveTriggersToLock;
    TArray<FMoverLockInfo>       MoversToLock;
    FString                      AlarmName;
    FString                      AlarmDescription;
    FString                      AlarmDescriptionSpy;
    ASBasicGamePlayObject       *TriggerActor;
    INT                          StartTime;
    INT                          lastCurrentTime;
    FLOAT                        lastAlphaTime;
    INT                          Duration;
    INT                          i;
    BYTE                         MessagePriority;
    BITFIELD                     bAlarmOn : 1;
    BITFIELD                     bLocalAlarmOn : 1;
};

// Engine.Triggers: 0x2f8 bytes
class ATriggers : public AActor {
public:
};

// SBase.SAmbientSoundTrigger: 0x300 bytes
class ASAmbientSoundTrigger : public ATriggers {
public:
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                     UPackageMap *Map, UActorChannel *Channel);

    USound  *SavedAmbientSound;
    BITFIELD bInitialyOn : 1;
    BITFIELD bToggle : 1;
};

// SBase.SAmmoStock: 0x344 bytes
class ASAmmoStock : public ASBasicGamePlayObject {
public:
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                     UPackageMap *Map, UActorChannel *Channel);
};

// SBase.SVolumetricSensor: 0x37c bytes
class ASVolumetricSensor : public ASBasicGamePlayObject {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                     UPackageMap *Map, UActorChannel *Channel);

    TArray<AVolume *>     Volumes;
    INT                   MinDetectedVelocity;
    FLOAT                 DetectionDelay;
    UClass               *DetectedClass;
    INT                   CurrentIndex;
    AActor               *DetectedActor;
    UMaterial            *LightRed;
    UMaterial            *LightGreen;
    UMaterial            *LightOff;
    ASMalfunctionEmitter *MalfunctionEmitter;
    BYTE                  bLightState;
    BYTE                  bLocalLightState;
    BITFIELD              bHighVisibilityRange : 1;
};

// The class sizes the packages record.
typedef char SizeOfASAlarm[sizeof(ASAlarm) == 0x360 ? 1 : -1];
typedef char SizeOfASAmbientSoundTrigger[sizeof(ASAmbientSoundTrigger) == 0x300 ? 1 : -1];
typedef char SizeOfASAmmoStock[sizeof(ASAmmoStock) == 0x344 ? 1 : -1];
typedef char SizeOfASVolumetricSensor[sizeof(ASVolumetricSensor) == 0x37c ? 1 : -1];

#endif // VERSUS_SBASE_SENSORS_LAYOUT_H
