// sbase_pawn_mesh_channels.h -- the mesh instance of an SBasePawn and its animation channels
#ifndef VERSUS_GAME_PAWN_SBASE_PAWN_MESH_CHANNELS_H
#define VERSUS_GAME_PAWN_SBASE_PAWN_MESH_CHANNELS_H

#include "sbase_pawn_moves.h"

// One animation channel: 0x90 bytes. Only the members used here are named.
struct MeshAnimChannel {
    BYTE unk_00[0x38];
    UBOOL bBlending;            // +0x38, name invented
    BYTE unk_3c[0x5c - 0x3c];
    FLOAT BlendSeconds;         // +0x5c, name invented
    FLOAT BlendTarget;          // +0x60, name invented
    BYTE unk_64[0x90 - 0x64];
};

class UMesh : public UObject {
public:
    UMeshInstance *MeshGetInstance(const AActor *Owner);
};

class UMeshInstance : public UObject {
public:
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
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
    virtual FName GetActiveAnimSequence(INT Channel);
    virtual FLOAT GetActiveAnimRate(INT Channel);
};

class USkeletalMeshInstance : public UMeshInstance {
public:
    // USkeletalMeshInstance::BlendToAlpha: lets the weight of a channel move to TargetAlpha.
    void BlendToAlpha(INT Channel, FLOAT TargetAlpha, FLOAT Seconds)
    {
        if (Channel >= 0 && Channel < Channels.Num()) {
            MeshAnimChannel &C = Channels(Channel);
            C.BlendTarget = TargetAlpha;
            C.BlendSeconds = Seconds;
            C.bBlending = 1;
        }
    }

    BYTE unk_28[0x100 - 0x28];
    TArray<MeshAnimChannel> Channels;
};

#endif // VERSUS_SBASE_PAWN_MESH_CHANNELS_H
