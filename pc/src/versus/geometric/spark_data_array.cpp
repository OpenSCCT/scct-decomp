// spark_data_array.cpp -- how the spark and beam emitters give up their particles
#include "../build.h"
#include "../object/object_unmerged.h"
#include "../math/core_math.h"

#include "../core/owning_arrays.h"
#include "../core/memory_operators.h"

#include "../particles/particle_data.h"
#include "../object/object_destroy.h"
#include "../core/array_remove.h"

class UParticleEmitter : public UObject {
public:
    virtual ~UParticleEmitter();
    virtual void Destroy();
    virtual void VirtualSlot22();
    virtual void CleanUp();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    BYTE Unknown028[0x3e8 - 0x28];
};
class USparkEmitter : public UParticleEmitter {
public:
    virtual ~USparkEmitter();
    BYTE Unknown3e8[0x18];
    TArray<FParticleSparkData> SparkData;
    BYTE Unknown40c[0x18];
};

void UParticleEmitter::Destroy()
{
    CleanUp();
    UObject::Destroy();
}

USparkEmitter::~USparkEmitter()
{
    ConditionalDestroy();
}

typedef char SparkData_size[sizeof(FParticleSparkData) == 0x20 ? 1 : -1];
typedef char SparkEmitter_size[sizeof(USparkEmitter) == 0x424 ? 1 : -1];

class AActor;

struct FParticleBeamEndPoint {
    FName ActorTag;
    FRangeVector Offset;
    FLOAT Weight;
};

struct FParticleBeamScale {
    FVector FrequencyScale;
    FLOAT RelativeLength;
};

class UBeamEmitter : public UParticleEmitter {
public:
    virtual ~UBeamEmitter();
    virtual void PostEditChange();
    virtual void VirtualSlot22();
    virtual void CleanUp();
    virtual void VirtualSlot25();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    BYTE Unknown3e8[8];
    TArray<FParticleBeamEndPoint> BeamEndPoints;
    BYTE Unknown3fc[0x4c];
    TArray<FParticleBeamScale> LFScaleFactors, HFScaleFactors;
    BYTE Unknown460[0x6c];
    TArray<FParticleBeamData> HFPoints;
    TArray<FVector> LFPoints;
    TArray<AActor *> HitActors;
    BYTE Unknown4f0[4];
};

UBeamEmitter::~UBeamEmitter()
{
    ConditionalDestroy();
}
typedef char BeamEmitter_size[sizeof(UBeamEmitter) == 0x4f4 ? 1 : -1];
