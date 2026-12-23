// particle_emitter_natives.h -- Engine.ParticleEmitter with the members its Trigger
// native reads
#ifndef VERSUS_PARTICLES_PARTICLE_EMITTER_NATIVES_H
#define VERSUS_PARTICLES_PARTICLE_EMITTER_NATIVES_H

#include "../object/object_unmerged.h"
#include "../core/arrays.h"
#include "../math/min_max.h"
#include "../script/script_frame.h"

extern "C" __declspec(dllimport) int __cdecl rand(void);

// A random number from 0 up to, but not including, 1.
inline FLOAT appFrand()
{
    return rand() * (1.0f / 32768.0f);
}

// A random value between Low and High; the name is invented.
inline FLOAT RandBetween(const FLOAT &High, const FLOAT &Low)
{
    FLOAT Alpha = appFrand();
    return (High - Low) * Alpha + Low;
}

// Engine.ParticleEmitter: 0x3e8 bytes, 32 virtual functions. engine/engine_classes.h declares
// the class with its arrays and without these members; a unit includes one of the two headers.
class UParticleEmitter : public UObject {
public:
    virtual ~UParticleEmitter();
    virtual void PostEditChange();
    virtual void VirtualSlot22(INT Count);
    virtual void FreeParticles();
    virtual void ResetEmitter();
    virtual void VirtualSlot25(FLOAT Scale);
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();

    BYTE   unk_28[0x84 - 0x28];
    FLOAT  unk_84;
    FLOAT  unk_88;
    FLOAT  unk_8c;
    BYTE   unk_90[0x150 - 0x90];
    INT    MaxParticles;        // the count virtual slot 22 is called with
    FLOAT  unk_154;
    FLOAT  unk_158;
    BYTE   unk_15c[0x168 - 0x15c];
    FLOAT  unk_168[6];          // virtual slot 25 scales these six together
    BYTE   unk_180[0x19c - 0x180];
    FLOAT  unk_19c;
    FLOAT  unk_1a0;
    BYTE   unk_1a4[0x1e0 - 0x1a4];
    DWORD  unk_1e0_0 : 7;
    DWORD  ResetAfterChange : 1;
    DWORD  unk_1e0_8 : 3;
    DWORD  Disabled : 1;        // Trigger inverts it when TriggerDisabled is set
    DWORD  unk_1e0_12 : 20;
    DWORD  TriggerDisabled : 1;
    DWORD  ResetOnTrigger : 1;  // Trigger calls virtual slot 24 when it is set
    DWORD  Initialized : 1;
    DWORD  Inactive : 1;
    DWORD  AllParticlesDead : 1;
    DWORD  WarmedUp : 1;
    BYTE   unk_1e8[0x294 - 0x1e8];
    FLOAT  unk_294[6];          // virtual slot 25 scales these six together
    BYTE   unk_2ac[0x318 - 0x2ac];
    FLOAT  unk_318;
    FLOAT  unk_31c;
    FLOAT  unk_320;
    FLOAT  unk_324;
    BYTE   unk_328[0x4];
    FLOAT  unk_32c[6];          // virtual slot 25 scales these six together
    BYTE   unk_344[0x39c - 0x344];
    INT    Owner;
    BYTE   unk_3a0[0x4];
    FArray Particles;           // an array of 0xc8-byte elements
    INT    ActiveParticles;
    BYTE   unk_3b4[0x4];
    INT    OtherIndex;
    FLOAT  InitialDelay;        // a random value between unk_31c and unk_318
    FLOAT  TimeTillReset;       // a random value between unk_158 and unk_154
    BYTE   unk_3c4[0x3e0 - 0x3c4];
    INT    DeferredParticles;      // particles SpawnParticle asked for
    INT    CurrentSpawnOnTrigger;  // a count Trigger raises by a random amount in the range above

    DECLARE_NATIVE(execTrigger)
    DECLARE_NATIVE(execSpawnParticle)
};

// Engine.TrailEmitter: 0x424 bytes, 32 virtual functions
class UTrailEmitter : public UParticleEmitter {
public:
    virtual ~UTrailEmitter();
    virtual void PostEditChange();

    INT  unk_3e8;               // kept at 3 or more by virtual slot 16
    BYTE unk_3ec[0x424 - 0x3ec];
};

#endif // VERSUS_PARTICLE_EMITTER_NATIVES_H
