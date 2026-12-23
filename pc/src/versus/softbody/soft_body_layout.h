// soft_body_layout.h -- UESoftBody: the particles of a soft body and what moves them
//
// Members copied from the actor carry the names of ESoftBodyActor's script members. The others
// are named after what the code does with them. Virtual functions without a recovered name are
// numbered.
#ifndef VERSUS_SOFTBODY_SOFT_BODY_LAYOUT_H
#define VERSUS_SOFTBODY_SOFT_BODY_LAYOUT_H

#include "../math/engine_math.h"
#include "../actor/actor_members.h"

struct FESBParticle {             // 0x48 bytes
    DWORD bFixed : 1;             // +0x00
    FVector Location;             // +0x04
    FVector OldLocation;          // +0x10
    FVector Acceleration;         // +0x1c
    FVector WindForce;            // +0x28
    FVector Force;                // +0x34
    FLOAT U;                      // +0x40
    FLOAT V;                      // +0x44
};


template<class T> class TSoftBodyArray {
public:
    T &operator()(INT Index) { return Data[Index]; }
    INT Num() const { return ArrayNum; }

    T *Data;
    INT ArrayNum;
    INT ArrayMax;
};

class UESoftBody : public UObject {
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
    virtual void UpdateWind();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void SatisfyConstraints();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void AddInertia();

    BYTE unk_28[0x54 - 0x28];
    AActor *Owner;                             // +0x54
    BYTE unk_58[0x70 - 0x58];
    TSoftBodyArray<FESBParticle> Particles;    // +0x70
    BYTE unk_7c[0xb8 - 0x7c];
    FVector Gravity;                           // +0xb8
    FVector WindMin;                           // +0xc4
    FVector WindMax;                           // +0xd0
    FLOAT WindUScale;                          // +0xdc
    FLOAT WindVScale;                          // +0xe0
    FLOAT WindUPan;                            // +0xe4
    FLOAT WindVPan;                            // +0xe8
    BYTE unk_ec[0x114 - 0xec];
    FLOAT WindPhaseU;                          // +0x114
    FLOAT WindPhaseV;                          // +0x118
    BYTE unk_11c[0x12c - 0x11c];
    FLOAT DeltaTime;                           // +0x12c
    BYTE unk_130[0x13c - 0x130];
    FVector OldOwnerLocation;                  // +0x13c
    FRotator OldOwnerRotation;                 // +0x148
};

#endif
