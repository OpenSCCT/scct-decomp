// versus_impact_replication.h -- Engine.Actor with bHidden named, for the impact replication lists.
#ifndef VERSUS_IMPACT_REPLICATION_H
#define VERSUS_IMPACT_REPLICATION_H

#include "versus_build.h"
#include "unreal_types.h"
#include "unreal_math.h"
#include "unreal_containers.h"

// The declarations down to UClass repeat versus_pawn_action_events.h, which this header cannot
// include: its AActor leaves bit 12 of the flags at +0x2e8 unnamed. Engine.Actor.bHidden is that
// bit: both replication lists test it and then look the property up by NAME_bHidden.
#ifndef VERSUS_NAME_H
enum EName {
#define REGISTER_NAME(symbol, index, flags, text) NAME_##symbol = index,
#include "versus_hardcoded_names.inl"
#undef REGISTER_NAME
};

class FName {
public:
    INT Index;
    FName() {}
    INT GetIndex() const { return Index; }
    UBOOL operator==(const FName &Other) const { return Index == Other.Index; }
    FName(EName Name) : Index(Name) {}
};

#endif

class UFunction;
class AActor;
class AController;
struct FGuid;

class __declspec(novtable) FOutputDevice {
public:
    virtual void Serialize(const TCHAR *Text, EName Event) = 0;
};
struct FFrame : public FOutputDevice {
    class UStruct *Node;
    class UObject *Object;
    BYTE *Code;
    BYTE *Locals;

    void Step(UObject *Context, void *const Result);
};

class FUnknown {
public:
    virtual DWORD __stdcall QueryInterface(const FGuid &RefIID, void **InterfacePtr);
    virtual DWORD __stdcall AddRef();
    virtual DWORD __stdcall Release();
};

class UObject : public FUnknown {
public:
    void execTurnAroundAxis(FFrame &Stack, void *const Result);
    virtual ~UObject();
    virtual void ProcessEvent(UFunction *Function, void *Parms, void *Result);
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual void VirtualSlot7();
    virtual void VirtualSlot8();
    virtual void VirtualSlot9();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();

    static UObject *StaticAllocateObject(class UClass *ObjectClass, UObject *Outer, FName Name,
        DWORD Flags, UObject *Template, FOutputDevice *Error, UObject *Ptr, UObject *SubobjectRoot);
    static UObject *StaticFindObject(class UClass *ObjectClass, UObject *InOuter, FName Package,
                                     FName Group, FName ObjectName, UBOOL ExactClass);
    FName GetFName() const { return Name; }
    const TCHAR *GetName() const;
    UBOOL IsA(class UClass *SomeBase) const;
    UBOOL IsInState(FName StateName) const;
    UObject *FindInStateOrClass(FName InName, INT Global);
    UFunction *FindFunctionChecked(FName InName, INT Global);
    INT Index;
    BYTE unk_8[4];
    struct FStateFrame *StateFrame;
    BYTE unk_10[8];
    UObject *Outer;
    DWORD ObjectFlags;
    FName Name;
    class UClass *Class;
};

struct FPropertyRetirement;
class UPackageMap;
class UActorChannel;
class UProperty;

class AActor : public UObject {
public:
    virtual void VirtualSlot22();
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                      UPackageMap *Map, UActorChannel *Channel);
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void setPhysics(BYTE NewPhysics, AActor *NewFloor, const FVector &FloorNormal);
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void PlayAnim(INT Channel, FName Sequence, FLOAT Rate = 1.f, FLOAT TweenTime = .1f,
                          UBOOL bLoop = 0, UBOOL bBackwards = 0, UBOOL bContinueAtFrame = 0,
                          INT Extra = 0);
    virtual void VirtualSlot74();
    virtual void VirtualSlot75();
    virtual void VirtualSlot76();
    virtual void VirtualSlot77();

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    BYTE unk_28[0x80 - 0x28];
    FVector Location;
    FVector Velocity;
    BYTE unk_98[0xbc - 0x98];
    FVector PrePivot;
    BYTE unk_c8[0xe0 - 0xc8];
    FRotator Rotation;
    BYTE unk_ec[0xf8 - 0xec];
    FLOAT LightBrightness;
    BYTE unk_fc[4];
    class UStaticMesh *StaticMesh;
    AActor *Owner;
    AActor *Base;
    BYTE unk_10c[0x12c - 0x10c];
    struct FDynamicActor *ActorRenderData;
    class FDynamicLight *LightRenderData;
    BYTE unk_134[0x1a0 - 0x134];
    class ALevelInfo *Level;
    class ULevel *XLevel;
    BYTE unk_1a8[0x1bc - 0x1a8];
    class UMesh *Mesh;
    BYTE unk_1c0[0x1d4 - 0x1c0];
    class UMeshInstance *MeshInstance;
    BYTE unk_1d8[0x210 - 0x1d8];
    TArray<class FProjectorRenderInfo *> Projectors;
    TArray<struct FStaticProjectorInfo *> StaticProjectors;
    BYTE unk_228[0x268 - 0x228];
    FLOAT CollisionRadius;
    FLOAT CollisionHeight;
    BYTE unk_270[0x2d1 - 0x270];
    BYTE LightType;
    BYTE LightEffect;
    BYTE unk_2d3[0x2d8 - 0x2d3];
    BYTE Physics;
    BYTE DrawType;
    BYTE unk_2da[3];
    BYTE RemoteRole;
    BYTE Role;
    BYTE unk_2df[0x2e8 - 0x2df];
    BITFIELD unk_2e8_b0 : 11;
    BITFIELD bStatic : 1;
    BITFIELD bHidden : 1;
    BITFIELD unk_2e8_b13 : 2;
    BITFIELD bDeleteMe : 1;
    BITFIELD bTicked : 1;
    BITFIELD bDynamicLight : 1;
    BITFIELD unk_2e8_b18 : 6;
    BITFIELD bWorldGeometry : 1;
    BITFIELD unk_2e8_b25 : 7;
    BITFIELD unk_2ec_b0 : 6;
    BITFIELD bSkipActorPropertyReplication : 1;
    BITFIELD unk_2ec_b7 : 10;
    BITFIELD UsesLightBeam : 1;
    BITFIELD unk_2ec_b18 : 10;
    BITFIELD bUseLightingFromBase : 1;
    BITFIELD bIgnoreEchelonLighting : 1;
    BITFIELD bIgnoreDynamicEchelonLighting : 1;
    BITFIELD unk_2ec_b31 : 1;
    BITFIELD unk_2f0_0 : 13;
    BITFIELD bCollideWorld : 1;
    BITFIELD unk_2f0_14 : 17;
    BITFIELD bNetInitial : 1;
    BYTE unk_2f4[4];

    void SetCollision(UBOOL CollideActors, UBOOL BlockActors, UBOOL BlockPlayers);
    class ULevel *GetLevel() const { return XLevel; }
    FDynamicLight *GetLightRenderData();
    AActor *GetLightingActor();
    void SetCollisionSize(FLOAT NewRadius, FLOAT NewHeight);
    void FadeChannels(INT Start, INT End, FLOAT Amount);
};

struct FFieldHashEntry {
    UObject *Field;
    INT Next;
};

struct FFieldHash {
    INT HashCount;
    FFieldHashEntry *Entries;
};

class UField : public UObject {
public:
    virtual ~UField();
    virtual void AddCppProperty(UProperty *Property);
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual INT GetPropertiesSize();

    UField *SuperField;
    UField *Next;
};

class UStruct : public UField {
public:
    BYTE unk_30[0x68 - 0x30];
};

class UState : public UStruct {
public:
    BYTE unk_68[0x80 - 0x68];
    UState *GetSuperState() const { return (UState *)SuperField; }
    FFieldHash FieldHash;
};

class UClass : public UState {
public:
    DWORD ClassCastFlags;
    BYTE unk_8c[0xac - 0x8c];
    TArray<BYTE> Defaults;
    BYTE unk_b8[0x104 - 0xb8];
    void (*ClassConstructor)(void *);
    BYTE unk_108[0x114 - 0x108];
};

#include "versus_property.h"

// Engine.SImpactEffectBase: 0x304 bytes, 78 virtual functions
class ASImpactEffectBase : public AActor {
public:
    virtual ~ASImpactEffectBase();
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                      UPackageMap *Map, UActorChannel *Channel);

    BYTE unk_2f8[0xc];
};

// Engine.Projector: 0x47c bytes, 83 virtual functions
class AProjector : public AActor {
public:
    virtual ~AProjector();
    virtual void VirtualSlot78();
    virtual void VirtualSlot79();
    virtual void VirtualSlot80();
    virtual void VirtualSlot81();
    virtual void VirtualSlot82();

    BYTE unk_2f8[0x184];
};

// Engine.SBulletImpact: 0x480 bytes, 83 virtual functions
class ASBulletImpact : public AProjector {
public:
    virtual ~ASBulletImpact();
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                      UPackageMap *Map, UActorChannel *Channel);

    BYTE unk_47c[0x4];
};

enum ENetRole {
    ROLE_None, ROLE_DumbProxy, ROLE_SimulatedProxy, ROLE_AutonomousProxy, ROLE_Authority
};

template<class T> inline T *FindObjectFast(UObject *Outer, FName Package, FName Group, FName Name,
                                           UBOOL ExactClass)
{
    return (T *)UObject::StaticFindObject(T::StaticClass(), Outer, Package, Group, Name,
                                          ExactClass);
}

template<class T> inline UBOOL NEQ(T A, T B, UPackageMap *, UActorChannel *)
{
    return A != B;
}

#define DOREP(Class, Field) \
    if (NEQ(Field, ((Class *)Recent)->Field, Map, Channel)) { \
        static UProperty *Property_##Field = FindObjectFast<UProperty>( \
            Class::StaticClass(), NAME_None, NAME_None, NAME_##Field, 0); \
        *Ptr++ = Property_##Field->RepIndex; \
    }

#endif
