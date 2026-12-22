// versus_script_array_owners.h -- script classes of Engine, GUI and SBase that own arrays
//
// Member names, element types and offsets are those of the script packages. Parent classes list the
// size the executable gives them, not their members.
#ifndef VERSUS_SCRIPT_ARRAY_OWNERS_H
#define VERSUS_SCRIPT_ARRAY_OWNERS_H

#include "versus_member_array_types.h"

// The array and string members of a script class. The class object gives them their values, so the
// original constructors leave the members alone. The ones declared here still clear them through
// the parent's constructor, which no unit of this header compiles. The destructor is the parent's.
template<class T> class TArrayNoInit : public TArray<T> {
public:
    TArrayNoInit() {}
};

class FStringNoInit : public FString {
public:
    FStringNoInit() {}
};

class AActor : public UObject {
public:
    virtual ~AActor();
    BYTE unk_28[0x2f8 - 0x28];
};

struct FRange { FLOAT Min, Max; };
struct FRangeVector { FRange X, Y, Z; };

class UMaterial;
class AAntiPortalActor;

// Engine.Emitter
class UParticleEmitter : public UObject {
public:
    virtual ~UParticleEmitter();
    BYTE unk_28[0x3e8 - 0x28];
};

class AEmitter : public AActor {
public:
    virtual ~AEmitter();
    TArrayNoInit<UParticleEmitter *> Emitters;
};

// Engine.SparkEmitter
struct FParticleSparkData {
    FLOAT   TimeBeforeVisible;
    FLOAT   TimeBetweenSegments;
    FVector StartLocation;
    FVector StartVelocity;
};

class USparkEmitter : public UParticleEmitter {
public:
    virtual ~USparkEmitter();
    BYTE unk_3e8[0x400 - 0x3e8];
    TArrayNoInit<FParticleSparkData> SparkData;
};

// Engine.TrailEmitter
struct FParticleTrailData {
    FVector Location;
    DWORD   Color;
    FLOAT   Size;
    INT     DoubleDummy1;
    INT     DoubleDummy2;
};

struct FParticleTrailInfo {
    INT     TrailIndex;
    INT     NumPoints;
    FVector LastLocation;
};

class UTrailEmitter : public UParticleEmitter {
public:
    virtual ~UTrailEmitter();
    BYTE unk_3e8[0x3f8 - 0x3e8];
    TArrayNoInit<FParticleTrailData> TrailData;
    TArrayNoInit<FParticleTrailInfo> TrailInfo;
};

// Engine.BeamEmitter
struct FParticleBeamEndPoint {
    FName        ActorTag;
    FRangeVector Offset;
    FLOAT        Weight;
};

struct FParticleBeamScale {
    FVector FrequencyScale;
    FLOAT   RelativeLength;
};

struct FParticleBeamData {
    FVector Location;
    FLOAT   T;
};

class UBeamEmitter : public UParticleEmitter {
public:
    virtual ~UBeamEmitter();
    BYTE unk_3e8[0x3f0 - 0x3e8];
    TArrayNoInit<FParticleBeamEndPoint> BeamEndPoints;
    BYTE unk_3fc[0x448 - 0x3fc];
    TArrayNoInit<FParticleBeamScale> LFScaleFactors;
    TArrayNoInit<FParticleBeamScale> HFScaleFactors;
    BYTE unk_460[0x4cc - 0x460];
    TArrayNoInit<FParticleBeamData> HFPoints;
    TArrayNoInit<FVector> LFPoints;
    TArrayNoInit<AActor *> HitActors;
};

// Engine.Mover
struct FSpecialBehavior {
    AActor *EventFromActor;
    FName   InitialState;
    FLOAT   DelayTime;
    FLOAT   DelayTimeLastKey;
    FLOAT   MoveTime;
    FLOAT   StayOpenTime;
    BYTE    MoverEncroachType;
};

class AMover : public AActor {
public:
    virtual ~AMover();
    BYTE unk_2f8[0x438 - 0x2f8];
    TArrayNoInit<FSpecialBehavior> SpecialBehaviors;
    BYTE unk_444[0x4a8 - 0x444];
    TArrayNoInit<AAntiPortalActor *> AntiPortals;
};

// Engine.ESoftBodyActor
struct FSBAttachment {
    AActor *AttachedActor;
    INT     Hook;
    INT     TargetX;
    INT     TargetZ;
};

struct FPlane : public FVector {
    FLOAT W;
};

class AESoftBodyActor : public AActor {
public:
    virtual ~AESoftBodyActor();
    BYTE unk_2f8[0x2fc - 0x2f8];
    TArrayNoInit<FSBAttachment> Attach;
    TArrayNoInit<FPlane> collPlanes;
    TArrayNoInit<FRangeVector> collBoxes;
    TArrayNoInit<FPlane> collSpheres;
};

// Engine.MotionTrackingVision
struct FLockedObject {
    AActor *Actor;
    FVector ScreenPosition1;
    FVector ScreenPosition2;
    FLOAT   StartTime;
    FLOAT   EndTime;
    BITFIELD bRemove : 1;
    BITFIELD ItsMyFriend : 1;
};

class AMotionTrackingVision : public AActor {
public:
    virtual ~AMotionTrackingVision();
    TArrayNoInit<FLockedObject> LockedObjects;
    AActor *PlayerOwner;
    FStringNoInit TextHold;
};

// Engine.MaterialSequence and Engine.MaterialSwitch
class UModifier : public UObject {
public:
    virtual ~UModifier();
    BYTE unk_28[0x50 - 0x28];
};

struct FMaterialSequenceItem {
    UMaterial *Material;
    FLOAT      Time;
    BYTE       Action;
};

class UMaterialSequence : public UModifier {
public:
    virtual ~UMaterialSequence();
    TArrayNoInit<FMaterialSequenceItem> SequenceItems;
};

class UMaterialSwitch : public UModifier {
public:
    virtual ~UMaterialSwitch();
    BYTE unk_50[0x54 - 0x50];
    TArrayNoInit<UMaterial *> Materials;
};

// GUI.GUIMultiComponent
class UGUIComponent : public UObject {
public:
    virtual ~UGUIComponent();
    BYTE unk_28[0x190 - 0x28];
};

class UGUIMultiComponent : public UGUIComponent {
public:
    virtual ~UGUIMultiComponent();
    TArrayNoInit<UGUIComponent *> Controls;
};

// SBase.SMapSettings
struct FGameModeInfo {
    INT  TimeLimit;
    INT  ScoreLimit;
    INT  SpiesLives;
    INT  RespawnTime;
    INT  SentriesLives;
    INT  Handicap;
    INT  NumDisksMax;
    BYTE GameModeId;
};

struct FGameModeInfoStrings {
    FStringNoInit ExplicationModeSpy;
    FStringNoInit ExplicationModeSentry;
    FStringNoInit ExpliModeInBriefSpy;
    FStringNoInit LegendModeInBriefSpy;
    FStringNoInit ExpliModeInBriefSentry;
    FStringNoInit LegendModeInBriefSentry;
};

class USMapSettings : public UObject {
public:
    virtual ~USMapSettings();
    FStringNoInit MapName;
    FStringNoInit LegendMap;
    FStringNoInit LegendMapInBrief;
    FStringNoInit ExpliMapInBriefSpy;
    FStringNoInit ExpliMapInBriefSentry;
    BYTE unk_64[0x68 - 0x64];
    TArrayNoInit<FGameModeInfo> Modes;
    TArrayNoInit<FGameModeInfoStrings> ModesStrings;
};

#endif
