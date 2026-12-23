// placed_objects_layout.h -- small SBase actors that are placed in a map or left
// behind in it, with the replication helpers their lists use
//
// Classes, members and offsets come from the retail script packages.
#ifndef VERSUS_GAME_OBJECTS_PLACED_OBJECTS_LAYOUT_H
#define VERSUS_GAME_OBJECTS_PLACED_OBJECTS_LAYOUT_H

#include "../replication/camera_replication.h"

// Compares two strings; retail keeps it out of line at 0x92ec0.
UBOOL NEQ(FString A, FString B, UPackageMap *Map, UActorChannel *Channel);

// SBase.SFlaque
class ASFlaque : public ASBasicGamePlayObject {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                     UPackageMap *Map, UActorChannel *Channel);

    FLOAT variation;
};

// SBase.SProjoFixe
class ASProjoFixe : public ASOrientableObject {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                     UPackageMap *Map, UActorChannel *Channel);

    FVector            CameraOffset;
    BITFIELD           bInUse : 1;
    class ASProjoLight *SLight;
};

// SBase.SFlashGen
class ASFlashGen : public ALight {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                     UPackageMap *Map, UActorChannel *Channel);
    virtual UBOOL Tick(FLOAT DeltaTime, ELevelTick TickType);

    FLOAT    fTempsMin;
    FLOAT    fTempsMax;
    USound  *SND_Tonnerre;
    INT      eNbEclairs;
    INT      eNbMaxEclairs;
    BITFIELD bFlashClientSVP : 1;
    BITFIELD bEclairsEnCours : 1;
    FLOAT    fTempsMaxiAtteint;
};

// SBase.SGPOControl
class ASGPOControl : public AActor {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                     UPackageMap *Map, UActorChannel *Channel);

    FName   PreviousState;
    FString ZoneDescription;
    FLOAT   CylinderWidth;
    FLOAT   CylinderHeight;
};

// SBase.SBloodSplat; its base Engine.Projector adds members this header does not name.
class ASBloodSplat : public AActor {
public:
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                     UPackageMap *Map, UActorChannel *Channel);
};

// SBase.SVolumetricSensor
class ASVolumetricSensor : public ASBasicGamePlayObject {
public:
    virtual UBOOL Tick(FLOAT DeltaTime, ELevelTick TickType);
    virtual UBOOL IsNetRelevantFor(APlayerController *RealViewer, AActor *Viewer,
                                   const FVector &SrcLocation);
    void eventLightStateChange() { ProcessEvent(FindFunctionChecked(NAME_LightStateChange, 0), 0, 0); }

    TArray<class AVolume *> Volumes;
    INT                     MinDetectedVelocity;
    FLOAT                   DetectionDelay;
    UClass                 *DetectedClass;
    INT                     CurrentIndex;
    AActor                 *DetectedActor;
    UMaterial              *LightRed;
    UMaterial              *LightGreen;
    UMaterial              *LightOff;
    class ASMalfunctionEmitter *MalfunctionEmitter;
    BYTE                    bLightState;
    BYTE                    bLocalLightState;
    BITFIELD                bHighVisibilityRange : 1;
};

#endif // VERSUS_SBASE_PLACED_OBJECTS_LAYOUT_H
