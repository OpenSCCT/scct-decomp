// volume.h -- the actors that own a brush, and the rain volume
// Member names, types and offsets are those of the script packages. So are the class sizes.
// No text of the game, its scripts or its editor has these names, and a unit that uses one has to
// record it as invented:
// ToLocal, ToWorld, CreateRain.
#ifndef VERSUS_ACTOR_VOLUME_H
#define VERSUS_ACTOR_VOLUME_H

#include "actor.h"
#include "../core/string_no_init.h"

class UERainPrimitive;

class ADecorationList;

// Engine.Brush, 0x354 bytes
class ABrush : public AActor {
public:
    virtual ~ABrush();
    virtual void PostLoad();
    virtual void PostEditChange();
    virtual FCoords ToLocal() const;
    virtual FCoords ToWorld() const;
    virtual UPrimitive *GetPrimitive();

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    FVector PostPivot;
    FScale MainScale;
    FScale PostScale;
    FScale TempScale;
    FColor BrushColor;
    INT PolyFlags;
    UObject *UnusedLightMesh;
    BYTE CsgOper;
    BITFIELD bColored : 1;
};

// Engine.Volume, 0x370 bytes
class AVolume : public ABrush {
public:
    virtual ~AVolume();
    virtual UBOOL ShouldTrace(AActor *SourceActor, DWORD TraceFlags);
    virtual void SetVolumes();
    virtual void PostBeginPlay();

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    UBOOL Encompasses(FVector Point);

    // Functions that scripts call.
    void execEncompasses(FFrame &Stack, void *const Result);

    AActor *AssociatedActor;
    INT LocationPriority;
    FStringNoInit LocationName;
    ADecorationList *DecoList;
    FName AssociatedActorTag;
};

// Engine.BlockingVolume, 0x370 bytes
class ABlockingVolume : public AVolume {
public:
    virtual ~ABlockingVolume();

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

// Engine.ERainVolume.RainWeatherProp
struct FRainWeatherProp {
    FLOAT m_RainThickness;
    UMaterial *m_RainMaterial;
    FLOAT m_RainMatScale;
};

// Engine.ERainVolume, 0x340 bytes
class AERainVolume : public AActor {
public:
    AERainVolume();
    static void InternalConstructor(void *Mem);
    virtual ~AERainVolume();
    virtual void PostLoad();
    virtual void Serialize(FArchive &Ar);
    virtual void PostEditChange();
    virtual UBOOL Tick(FLOAT DeltaTime, ELevelTick TickType);
    virtual UPrimitive *GetPrimitive();

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    void RebuildRainVolume();
    void CreateRain();

    FVector m_RainSize;
    FLOAT m_RainFalloff;
    FLOAT m_RainFadeScale;
    FLOAT m_DistanceToCamera;
    FLOAT m_maxDistFromCamera;
    FRainWeatherProp m_weatherProperties;
    BITFIELD m_clampOutsidePlanes : 1;
    BITFIELD m_dbgDrawRainX : 1;
    BITFIELD m_dbgDrawRainY : 1;
    BITFIELD m_dbgDisplayPlanes : 1;
    UERainPrimitive *m_pPrimitive;
    FBox m_RainVolume;
};

#endif
