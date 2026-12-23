// flicfloc_emitter_spawn_particles.cpp -- UFlicFlocEmitter::SpawnParticles, and the destructor of
// an object with two interfaces

#include "../build.h"
#include "../object/object_unmerged.h"
#include "../core/memory_allocator.h"
#include "../object/object_flags.h"
#include "../object/object_destroy.h"
#include "../core/containers.h"
#include "../core/array_free.h"
#include "../core/array_remove.h"

enum { INDEX_NONE = -1 };

template<class T> inline T Max(const T A, const T B) { return (A >= B) ? A : B; }
template<class T> inline T Clamp(const T X, const T Min, const T Max_) { return X < Min ? Min : X < Max_ ? X : Max_; }

extern "C" __declspec(dllimport) double __cdecl floor(double);
inline INT appFloor(FLOAT F) { return (INT)floor(F); }

template<class T> __declspec(noinline) TArray<T>::~TArray()
{
    Remove(0, ArrayNum);
}

// Parent class (retail destructor 0x915ee0, matched or open elsewhere).
class UnnamedClass_915ee0 : public UObject { public: virtual ~UnnamedClass_915ee0(); };

// The two interfaces. Their names are not known.
class UnnamedInterface_1064b0_A { public: virtual void InterfaceSlot0(); };
class UnnamedInterface_1064b0_B { public: virtual void InterfaceSlot0(); };

class UnnamedClass_1064b0
    : public UnnamedClass_915ee0, public UnnamedInterface_1064b0_A, public UnnamedInterface_1064b0_B
{
public:
    virtual ~UnnamedClass_1064b0();
    DWORD Unknown30[10];
    TArray<void *> Pointers; // +0x58
};

UnnamedClass_1064b0::~UnnamedClass_1064b0()
{
    ConditionalDestroy();
}

// UFlicFlocEmitter: only the members SpawnParticles touches.
class UFlicFlocEmitter : public UObject
{
public:
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual FLOAT SpawnParticles(FLOAT OldLeftover, FLOAT Rate, FLOAT DeltaTime);
    virtual void SpawnParticle(INT Index, FLOAT SpawnTime, INT Flags, INT SpawnFlags, DWORD Extra);

    DWORD Unknown28[(0x39c - 0x28) / 4];
    INT Enabled;            // 0x39c
    DWORD Unknown3a0[3];
    INT ParticleIndex;      // 0x3ac
    INT ActiveParticles;    // 0x3b0
    DWORD Unknown3b4[(0x3c8 - 0x3b4) / 4];
    INT MaxActiveParticles; // 0x3c8
    DWORD Unknown3cc[(0x3e4 - 0x3cc) / 4];
    INT ParticlesRemaining; // 0x3e4
    DWORD Unknown3e8[(0x41c - 0x3e8) / 4];
    INT MaxParticles;       // 0x41c
};

extern DWORD GSpawnParticleExtra; // 0x10ccacc0, meaning unknown

FLOAT UFlicFlocEmitter::SpawnParticles(FLOAT OldLeftover, FLOAT Rate, FLOAT DeltaTime)
{
    if (Rate <= 0.f || !Enabled)
        return 0.f;

    FLOAT NewLeftover = OldLeftover + DeltaTime * Rate;
    INT Number = appFloor(NewLeftover);
    NewLeftover -= Number;
    FLOAT Increment = 1.f / Rate;
    FLOAT StartTime = DeltaTime + OldLeftover * Increment - Increment;

    Number = Clamp(Number, 0, MaxActiveParticles);
    if (ParticlesRemaining) {
        Number = Clamp(Number, 0, ParticlesRemaining);
        ParticlesRemaining -= Number;
    }
    for (INT i = 0; i < Number; i++) {
        SpawnParticle(ParticleIndex, StartTime - i * Increment, 4, 0, GSpawnParticleExtra);
        ActiveParticles = Max(ActiveParticles, ParticleIndex + 1);
        ParticleIndex = (ParticleIndex + 1) % MaxParticles;
    }
    return NewLeftover;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_1064b0(UnnamedClass_1064b0 *O) { Escape(&GMalloc); O->UnnamedClass_1064b0::~UnnamedClass_1064b0(); }
