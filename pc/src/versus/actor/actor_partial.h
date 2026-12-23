// actor_partial.h -- AActor
#ifndef VERSUS_ACTOR_ACTOR_PARTIAL_H
#define VERSUS_ACTOR_ACTOR_PARTIAL_H

#include "../core/containers.h"
#include "../object/object_unmerged.h"

#include "../core/array_no_init.h"
#include "../../unreal_math.h"

struct FPropertyRetirement;
class UPackageMap;
class UActorChannel;

// Engine.Actor: 0x2f8 bytes, 78 virtual functions
class AActor : public UObject {
public:
    virtual ~AActor();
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
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void VirtualSlot73();
    virtual void VirtualSlot74();
    virtual void VirtualSlot75();
    virtual void VirtualSlot76();
    virtual void VirtualSlot77();

    BYTE                  unk_28[0x80 - 0x28];
    FVector               Location;
    BYTE                  unk_8c[0xe4 - 0x8c];
    DWORD                 unk_e4;       // observed 32-bit scalar access; meaning unknown
    BYTE                  unk_e8[0x104 - 0xe8];
    void                 *unk_104;
    BYTE                  unk_108[0x138 - 0x108];
    TArrayNoInit<struct FBatchReference> StaticSectionBatches;
    BYTE                  unk_144[0x1a0 - 0x144];
    class ALevelInfo     *Level;
    class ULevel         *XLevel;
    ULevel *GetLevel() const { return XLevel; }
    BYTE                  unk_1a8[0x1c4 - 0x1a8];
    TArrayNoInit<INT> Leaves;
    BYTE                  unk_1d0[0x4];
    void                 *unk_1d4;      // observed pointer access; pointee unknown
    BYTE                  unk_1d8[0x4];
    TArrayNoInit<class AActor *> Touching;
    TArrayNoInit<INT> OctreeNodes;
    BYTE                  unk_1f4[0x10];
    TArrayNoInit<class AActor *> Attached;
    TArrayNoInit<struct FProjectorRenderInfoPtr> Projectors;
    TArrayNoInit<struct FStaticMeshProjectorRenderInfoPtr> StaticMeshProjectors;
    BYTE                  unk_228[0x18];
    TArrayNoInit<class UMaterial *> Skins;
    BYTE                  unk_24c[0x10];
    TArrayNoInit<class AActor *> IgnoredEchelonLights;
    BYTE                  unk_268[0x76];
    BYTE                  unk_2de;
    BYTE                  unk_2df[0x11];
    DWORD                 unk_2f0_0 : 12;
    DWORD                 bCollideActors : 1;
    DWORD                 unk_2f0_b13 : 1;
    DWORD                 bBlockActors : 1;
    DWORD                 bBlockPlayers : 1;
    DWORD                 unk_2f0_16 : 16;
    BYTE                  unk_2f4[4];

    void SetCollision(UBOOL NewCollideActors, UBOOL NewBlockActors, UBOOL NewBlockPlayers);
    void SetDrawType(INT NewDrawType);
    DECLARE_NATIVE(execCheckSignature)
    void eventBulletWentTru(AActor *Instigator, FVector HitLocation, FVector HitNormal, FVector Momentum);
};

#endif // VERSUS_UNREAL_ACTOR_H
