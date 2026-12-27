// Work item 0321: Versus RVA 0x8e8e0-0x8ee47.
// Replication helpers of UE2 actors: GetOptimizedRepList overrides (the DOREP
// pattern, whose function-local static property pointer is what gives these
// functions their exception frame), a clamp of two floats on ALight, and
// AActor::ReplicateAnim.

#include "../../build.h"
#include "../../../unreal_types.h"
#include "../../core/name.h"
#include "../../object/object.h"
#include "../../actor/actor_types.h"
#include "../../actor/light.h"
#include "../../actor/projectors.h"
#include "../../actor/placed_actors.h"
#include "../../actor/info.h"
#include "../../net/channels.h"
#include "../../object/property_base.h"

template<class T> inline T Clamp(const T X, const T Min, const T Max)
{
    return X < Min ? Min : X < Max ? X : Max;
}

// Name index as FindPropertyChecked (0x17720) takes it.

class UClass;
struct FPropertyRetirement;

class UPackageMap : public UObject
{
public:
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3();
    virtual void Slot4(); virtual void Slot5(); virtual void Slot6(); virtual void Slot7();
    virtual void Slot8(); virtual void Slot9(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13(); virtual void Slot14(); virtual void Slot15();
    virtual void Slot16(); virtual void Slot17(); virtual void Slot18(); virtual void Slot19();
    virtual void Slot20(); virtual void Slot21();
    virtual UBOOL CanSerializeObject(UObject *Obj);
};

// 0x10917720: finds a property by name in an outer class, failing if missing.
UProperty *FindPropertyChecked(UClass *Class, UClass *Outer, FName A, FName B, FName Name, INT Flags);
extern UClass UProperty_PrivateStaticClass;   // 0x10cc8610
extern UClass Class_10cc52a8;                 // outer of property 0x7f6 (neutral name)
extern UClass AZoneInfo_PrivateStaticClass;   // 0x10cc5938
extern UClass Class_10cc76c0;                 // outer of property 0xdf0 (neutral name)

// 0x10992280: FindPropertyChecked for UProperty, kept out of line in retail.
__declspec(noinline) UProperty *FindRepProperty(UClass *Outer, FName A, FName B, FName Name, INT Flags)
{
    return FindPropertyChecked(&UProperty_PrivateStaticClass, Outer, A, B, Name, Flags);
}

inline UBOOL NEQ(UObject *A, UObject *B, UPackageMap *Map, UActorChannel *Channel)
{
    if (Map->CanSerializeObject(A))
        return A != B;
    Channel->bActorMustStayDirty = 1;
    return B != 0;
}

// RVA 0x8e8e0. Class not identified (neutral name). LTCG object.
class UnnamedActor_8e8e0 : public AActor
{
public:
    DWORD bRepCondition : 1;                  // 0x2f4 bit 0
    BYTE  unk_2f8[0x330 - 0x2f8];
    INT   RepValue;                           // 0x330, property 0xdf0

    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr, UPackageMap *Map, UActorChannel *Channel);
};

INT *UnnamedActor_8e8e0::GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr, UPackageMap *Map, UActorChannel *Channel)
{
    Ptr = AActor::GetOptimizedRepList(Recent, Retire, Ptr, Map, Channel);
    if (bRepCondition && bNetDirty && Role == 4)
    {
        if (RepValue != ((UnnamedActor_8e8e0 *)Recent)->RepValue)
        {
            static UProperty *spRepValue = FindRepProperty(&Class_10cc76c0, NAME_None, NAME_None, NAME_Charge, 0);
            *Ptr++ = spRepValue->RepIndex;
        }
    }
    return Ptr;
}

// RVA 0x8e9c0: ALight vtable slot 77. Clamps two values into [Min, Max].

void ALight::ClampToRange(FLOAT &A, FLOAT &B)
{
    A = Clamp(A, MinCoronaSize, MaxCoronaSize);
    B = Clamp(B, MinCoronaSize, MaxCoronaSize);
}

// RVA 0x8ea50.

INT *ASBulletImpact::GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr, UPackageMap *Map, UActorChannel *Channel)
{
    Ptr = AActor::GetOptimizedRepList(Recent, Retire, Ptr, Map, Channel);
    if (Role == 4)
    {
        if (bHidden != ((AActor *)Recent)->bHidden)
        {
            static UProperty *spReplicatedFlag = FindPropertyChecked(&UProperty_PrivateStaticClass, &Class_10cc52a8, FName(NAME_None), FName(NAME_None), FName(NAME_bHidden), 0);
            *Ptr++ = spReplicatedFlag->RepIndex;
        }
    }
    return Ptr;
}

// RVA 0x8eb10.

INT *ASImpactEffectBase::GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr, UPackageMap *Map, UActorChannel *Channel)
{
    Ptr = AActor::GetOptimizedRepList(Recent, Retire, Ptr, Map, Channel);
    if (Role == 4)
    {
        if (bHidden != ((AActor *)Recent)->bHidden)
        {
            static UProperty *spReplicatedFlag = FindPropertyChecked(&UProperty_PrivateStaticClass, &Class_10cc52a8, FName(NAME_None), FName(NAME_None), FName(NAME_bHidden), 0);
            *Ptr++ = spReplicatedFlag->RepIndex;
        }
    }
    return Ptr;
}

// RVA 0x8ebd0.

INT *AZoneInfo::GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr, UPackageMap *Map, UActorChannel *Channel)
{
    Ptr = AActor::GetOptimizedRepList(Recent, Retire, Ptr, Map, Channel);
    if (bNetDirty && Role == 4)
    {
        if (NEQ((UObject *)SkyZone, (UObject *)((AZoneInfo *)Recent)->SkyZone, Map, Channel))
        {
            static UProperty *spZoneObject = FindPropertyChecked(&UProperty_PrivateStaticClass, &AZoneInfo_PrivateStaticClass, FName(NAME_None), FName(NAME_None), FName(NAME_SkyZone), 0);
            *Ptr++ = spZoneObject->RepIndex;
        }
    }
    return Ptr;
}

// RVA 0x8ecc0 (LTCG: this in ESI, Channel in EAX, bLooping in EBX).
void AActor::ReplicateAnim(INT Channel, FName SequenceName, FLOAT Rate, FLOAT Frame, FLOAT TweenRate, FLOAT Last, UBOOL bLooping)
{
    if (bReplicateAnimations && Channel == 0)
    {
        FLOAT NewRate = (Last == 0.f) ? 124.f : (Clamp(Rate, -4.f, 4.f) + 4.f) * 31.f;
        if (SimAnim.AnimSequence != SequenceName || (FLOAT)SimAnim.AnimRate != NewRate || SimAnim.AnimLoop != bLooping)
            bNetDirty = 1;
        SimAnim.AnimSequence = SequenceName;
        SimAnim.AnimLoop    = (SimAnim.AnimLoop & ~1) | bLooping;
        SimAnim.AnimRate     = (BYTE)NewRate;
        SimAnim.AnimFrame    = (BYTE)((Clamp(Frame, -1.f, 1.f) + 1.f) * 127.f);
        SimAnim.TweenRate    = (BYTE)(Clamp(TweenRate, 0.f, 63.f) * 4.f);
    }
}

// ---------------------------------------------------------------------------
// Scaffolding for the LTCG links, not part of the unit.
inline void *operator new(unsigned int, void *Mem) { return Mem; }

INT *Driver_8e8e0(AActor *A, BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr, UPackageMap *Map, UActorChannel *Channel)
{
    new(A) UnnamedActor_8e8e0;
    return A->GetOptimizedRepList(Recent, Retire, Ptr, Map, Channel);
}

// Mirrors the retail caller at 0x10982170 (an animation channel object).
struct FAnimChannelCaller
{
    BYTE    unk_0[0x54];
    AActor *Actor;
    BYTE    unk_58[0xb0 - 0x58];
    FName   Sequence;
    FLOAT   Rate;
    FLOAT   Frame;
    FLOAT   Last;
    FLOAT   Tween;
    BYTE    unk_c4[0xd8 - 0xc4];
    UBOOL   bLoop;
};

void Driver_8ecc0(FAnimChannelCaller *C)
{
    C->Actor->ReplicateAnim(0, C->Sequence, C->Rate, C->Frame, C->Tween, C->Last, C->bLoop);
}
