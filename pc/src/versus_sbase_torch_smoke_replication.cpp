// versus_sbase_torch_smoke_replication.cpp -- replication lists of the laser torch and of the
// smoke cloud
#include "versus_sbase_launchers_layout.h"

// Core.PackageMap; only the slot the comparisons use is named.
class UPackageMap : public UObject {
public:
    virtual ~UPackageMap();
    virtual UBOOL CanSerializeObject(UObject *Object);
};

// Engine.ActorChannel; only the byte the comparisons write is named.
class UActorChannel : public UObject {
public:
    BYTE unk_28[0x7e - 0x28];
    BYTE bActorMustStayDirty;
};

template<class T> inline T *FindObjectFast(UObject *Outer, FName Package, FName Group, FName Name,
                                           UBOOL ExactClass)
{
    return (T *)UObject::StaticFindObject(T::StaticClass(), Outer, Package, Group, Name,
                                          ExactClass);
}

inline UBOOL NEQ(DWORD A, DWORD B, UPackageMap *, UActorChannel *)
{
    return A != B;
}

// An object the other side cannot receive counts as changed while it is set.
inline UBOOL NEQ(UObject *A, UObject *B, UPackageMap *Map, UActorChannel *Channel)
{
    if (Map->CanSerializeObject(A))
        return A != B;
    Channel->bActorMustStayDirty = 1;
    return B != 0;
}

#define DOREP_ITEM(Class, Field, Changed) \
    if (Changed) { \
        static UProperty *Property_##Field = FindObjectFast<UProperty>( \
            Class::StaticClass(), NAME_None, NAME_None, NAME_##Field, 0); \
        *Ptr++ = Property_##Field->RepIndex; \
    }
#define DOREP(Class, Field) \
    DOREP_ITEM(Class, Field, NEQ(Field, ((Class *)Recent)->Field, Map, Channel))
#define DOREP_OBJECT(Class, Field) \
    DOREP_ITEM(Class, Field, \
               NEQ((UObject *)Field, (UObject *)((Class *)Recent)->Field, Map, Channel))

class ASLaserBeam;
class ASCoronaLight;

// SBase.SGadTorcheLaser: 0x3a0 bytes
class ASGadTorcheLaser : public ASGadget {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                     UPackageMap *Map, UActorChannel *Channel);

    USound *SndUse;
    ASLaserBeam *LaserBeam;
    ASBasePawn *TargetPawn;
    ASCoronaLight *CoronaLight;
    FString TextLaserOn;
    FString TextLaserOff;
    FVector vOffsetCasque;
    FVector HitLocation;
    FLOAT TimeToMark;
    FLOAT TimeToName;
    INT TimeTarget;
    BITFIELD bInUse : 1;
    BITFIELD bClientOwner : 1;
};
typedef char SizeOfASGadTorcheLaser[sizeof(ASGadTorcheLaser) == 0x3a0 ? 1 : -1];

// SBase.SSmokeEmitter: 0x380 bytes
class ASSmokeEmitter : public AEmitter {
public:
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                     UPackageMap *Map, UActorChannel *Channel);

    USound *SoundEffect;
    BITFIELD SoundOn : 1;
    FLOAT TimeBaseToCought;
    FLOAT TimeBaseToFaint;
    FLOAT TimeBaseToJamming;
    FLOAT ForceBaseToJamming;
    FLOAT RadiusEffect;
};
typedef char SizeOfASSmokeEmitter[sizeof(ASSmokeEmitter) == 0x380 ? 1 : -1];

// ASGadTorcheLaser::GetOptimizedRepList
INT *ASGadTorcheLaser::GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                           UPackageMap *Map, UActorChannel *Channel)
{
    Ptr = ASGadget::GetOptimizedRepList(Recent, Retire, Ptr, Map, Channel);
    if (Role == ROLE_Authority) {
        DOREP(ASGadTorcheLaser, bInUse);
        if (bNetInitial) {
            DOREP_OBJECT(AActor, Owner);
        }
    }
    return Ptr;
}

// ASSmokeEmitter::GetOptimizedRepList: the sound of the cloud is all it sends.
INT *ASSmokeEmitter::GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                         UPackageMap *Map, UActorChannel *Channel)
{
    if (Role == ROLE_Authority) {
        DOREP_OBJECT(AActor, AmbientSound);
    }
    return Ptr;
}
