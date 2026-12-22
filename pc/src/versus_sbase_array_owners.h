// versus_sbase_array_owners.h -- SBase script classes with the arrays and strings they own
//
// Member names, element types and offsets are those of the script package SBase. Parent classes list
// the size the executable gives them, not their members.
#ifndef VERSUS_SBASE_ARRAY_OWNERS_H
#define VERSUS_SBASE_ARRAY_OWNERS_H

#include "versus_member_array_types.h"

// The array and string members of a script class. The class object gives them their values. The
// compiler writes the destructor.
template<class T> class TArrayNoInit : public TArray<T> {
public:
    TArrayNoInit();
};

class FStringNoInit : public FString {
public:
    FStringNoInit();
};

class AActor : public UObject {
public:
    virtual ~AActor();
    BYTE unk_28[0x2f8 - 0x28];
};

class ALight : public AActor {
public:
    virtual ~ALight();
    BYTE unk_2f8[0x30c - 0x2f8];
};

class AMover : public AActor {
public:
    virtual ~AMover();
    BYTE unk_2f8[0x4e8 - 0x2f8];
};

class APawn : public AActor {
public:
    virtual ~APawn();
    BYTE unk_2f8[0x4b0 - 0x2f8];
};

class ASObjective : public AActor {
public:
    virtual ~ASObjective();
    BYTE unk_2f8[0x35c - 0x2f8];
};

class ASBasicGamePlayObject : public AActor {
public:
    virtual ~ASBasicGamePlayObject();
    BYTE unk_2f8[0x344 - 0x2f8];
};

class AVolume;
class ASLiftDoor;
class ASInterrupteur;
class ASPAWNDEFENSE;

class ASMission : public ASObjective {
public:
    virtual ~ASMission();

    TArrayNoInit<ASObjective *> Objectives;
};

class ASBasePawn : public APawn {
public:
    virtual ~ASBasePawn();

    // The package lists no array at 0x6c4: the destructor gives the element size, not the type.
    BYTE                   unk_4b0[0x6c4 - 0x4b0];
    TArrayNoInit<AActor *> unk_6c4;
};

class ASProjMarqueurSpy : public ASBasicGamePlayObject {
public:
    virtual ~ASProjMarqueurSpy();

    BYTE                          unk_344[0x34c - 0x344];
    TArrayNoInit<ASPAWNDEFENSE *> DetectedActor;
};

class ASTriggerLight : public ALight {
public:
    virtual ~ASTriggerLight();

    TArrayNoInit<AActor *> AssociatedShadowActors;
};

class ASVolumetricSensor : public ASBasicGamePlayObject {
public:
    virtual ~ASVolumetricSensor();

    TArrayNoInit<AVolume *> Volumes;
};

struct FDoorsAndSwitchesForOneKey {
    ~FDoorsAndSwitchesForOneKey();          // RVA 0x1eefb0
    TArray<AMover *>         Doors;
    TArray<ASInterrupteur *> Switches;
};

class ASLift : public AMover {
public:
    virtual ~ASLift();

    TArrayNoInit<ASLiftDoor *>               LiftDoors;
    TArrayNoInit<FDoorsAndSwitchesForOneKey> DoorsAndSwitches;
};

struct FSpawnInfo { BYTE unk_0[0x18]; };
struct FDamagedMesh { BYTE unk_0[0x18]; };

class ASGamePlayObject : public ASBasicGamePlayObject {
public:
    virtual ~ASGamePlayObject();

    BYTE                           unk_344[0x358 - 0x344];
    TArrayNoInit<FSpawnInfo>       SpawnableObjects;
    TArrayNoInit<FDamagedMesh>     DamagedMeshes;
    TArrayNoInit<ASTriggerLight *> ObjectLights;
    BYTE                           unk_37c[0x380 - 0x37c];
    TArrayNoInit<BYTE>             TakeDamageTypes;
    TArrayNoInit<AActor *>         DestroyOnEventFrom;
};

// Core.Object.GsLadderInfo. Its strings are not listed here: the destructor is out of line.
struct FGsLadderInfo {
    ~FGsLadderInfo();
    BYTE unk_0[0x6c];
};

// The script package declares no variables for this class. The element type follows the array
// destructor at RVA 0x19edb0, which the ladder natives share.
class USXBoxLiveRef : public UObject {
public:
    virtual ~USXBoxLiveRef();

    BYTE                        unk_28[0x44 - 0x28];
    FStringNoInit               unk_44;
    FStringNoInit               unk_50;
    TArrayNoInit<FGsLadderInfo> unk_5c;
};

#endif
