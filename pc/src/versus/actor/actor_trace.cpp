// Work item 0332: Versus RVA 0x91be0-0x91e8e.
#include "../build.h"
#include "../../unreal_types.h"
#include "volume.h"


// 0x91be0: a 56-byte plain struct assigned by value (14 dwords).
// Neutral name: no evidence for the real type.
struct UnnamedStruct_91be0
{
    DWORD A, B, C, D, E, F, G, H, I, J, K, L, M, N;
    UnnamedStruct_91be0(const UnnamedStruct_91be0 &O);
};

class UClass;

// The single argument passed to FUN_10992b40 (0x10cc1568); an object whose
// address is pushed, likely a class/name descriptor. Neutral name.
extern char Unnamed_10cc1568;

struct UnnamedArray
{
    AActor **Data;
};

struct ULevel_partial
{
    char unk_0[0x2c];
    AActor **Actors;    // Actors(0) is the level info
};

// Source actor class used only for the vtable call at +0x68.
class ATraceSource : public AActor
{
};

struct UnnamedVTableCaller
{
    virtual void S0(); virtual void S1(); virtual void S2(); virtual void S3();
    virtual void S4(); virtual void S5(); virtual void S6(); virtual void S7();
    virtual void S8(); virtual void S9(); virtual void S10(); virtual void S11();
    virtual void S12(); virtual void S13(); virtual void S14(); virtual void S15();
    virtual void S16(); virtual void S17(); virtual void S18(); virtual void S19();
    virtual void S20(); virtual void S21(); virtual void S22(); virtual void S23();
    virtual void S24(); virtual void S25();
    virtual UBOOL Slot26(AActor *Other);   // vtable +0x68
};

// FAKEMATCH: the original names the flags one by one; this reads their word as a whole.
UBOOL AActor::ShouldTrace(AActor *SourceActor, DWORD TraceFlags)
{
    if (XLevel && this != ((ULevel_partial *)XLevel)->Actors[0] && !bBlockInGameLights && (TraceFlags & 0x100))
        return 0;
    if (SourceActor && SourceActor->bOnlyAffectPawns)
        return 0;
    DWORD Flags = ((DWORD *)this)[0x2e8 / 4];
    if ((Flags & 0x8000000) && SourceActor && !SourceActor->IsA((UClass *)&Unnamed_10cc1568))
        return 0;
    if ((TraceFlags & 0x10000) && !bBlockCamera)
        return 0;
    if (TraceFlags & 0x8000)
        return (Flags >> 25) & 1;
    if (TraceFlags & 0x2000)
    {
        if ((StaticMesh && DrawType == 8) || (Mesh && DrawType == 2))
            return 1;
    }
    if (TraceFlags & 0x100)
        return bBlockInGameLights;
    if (Flags & 0x1000000)
    {
        if (StaticMesh && DrawType == 8 && SourceActor && SourceActor->IsA((UClass *)&Unnamed_10cc1568) && (TraceFlags & 0x80))
            return bBlockPlayers;
        return TraceFlags & 0x80;
    }
    if (TraceFlags & 0x10)
    {
        if (TraceFlags & 0x20)
        {
            if (bProjTarget || (bBlockActors && bBlockPlayers))
                return 1;
        }
        else if (TraceFlags & 0x40)
        {
            if (SourceActor && ((UnnamedVTableCaller *)SourceActor)->Slot26(this))
                return 1;
        }
        else
            return 1;
    }
    return 0;
}

// FAKEMATCH: the original names the flags one by one; this reads their word as a whole.
UBOOL AVolume::ShouldTrace(AActor *SourceActor, DWORD TraceFlags)
{
    if (!bBlockInGameLights && (TraceFlags & 0x100))
        return 0;
    if (SourceActor && SourceActor->bOnlyAffectPawns)
        return 0;
    DWORD Flags = ((DWORD *)this)[0x2e8 / 4];
    if ((Flags & 0x8000000) && SourceActor && !SourceActor->IsA((UClass *)&Unnamed_10cc1568))
        return 0;
    if ((Flags & 0x1000000) && (TraceFlags & 0x80))
        return 1;
    if (TraceFlags & 0x8)
    {
        if (TraceFlags & 0x20)
        {
            if (bProjTarget || (bBlockActors && bBlockPlayers))
                return 1;
        }
        else if (TraceFlags & 0x40)
        {
            if (SourceActor && ((UnnamedVTableCaller *)SourceActor)->Slot26(this))
                return 1;
        }
        else
            return 1;
    }
    return 0;
}

// 0x91be0: copy constructor, compiled with LTCG (this in EAX, source in
// ECX). Retail callers construct into storage from an array allocator
// (placement new of a 0x38-byte element).
UnnamedStruct_91be0::UnnamedStruct_91be0(const UnnamedStruct_91be0 &O)
    : A(O.A), B(O.B), C(O.C), D(O.D), E(O.E), F(O.F), G(O.G), H(O.H),
      I(O.I), J(O.J), K(O.K), L(O.L), M(O.M), N(O.N)
{
}

// Scaffolding for the link, not part of the unit.
inline void *operator new(unsigned int, void *Mem) { return Mem; }
void *ArrayAlloc(void *Array, INT Size, INT Count);
void Escape(void *);
void Driver_91be0(void *Array, UnnamedStruct_91be0 *Item)
{
    void *Mem = ArrayAlloc(Array, 0x38, 1);
    Escape(Mem ? new(Mem) UnnamedStruct_91be0(*Item) : 0);
}
