// versus_damage_volume.h -- a volume that hurts whoever touches it
//
// Members come from the retail script classes.
#pragma once
#include "versus_core_natives.h"

DOUBLE __cdecl appSeconds();

enum { NAME_PawnTakeDamage = 964, NAME_TakeDamage = 2531 };
enum { NAME_bIsDamageVolumeSensitive = 1136897 };
enum { ROLE_Authority = 4 };

// Every class has a prime, and a product of its own prime with those of its super classes.
class UPrimeClass : public UClass {
public:
    BYTE  unk_b8[0x54];
    DWORD Prime;                    // +0x10c
    DWORD PrimeProduct;             // +0x110
};

class APawn;

// FAKEMATCH: FVector::operator-, which retail calls at one site and expands at the next.
class FVectorCalled : public FVector {
public:
    FVector operator-(const FVector &V) const;
};

class AActor : public UObject {
public:
    BYTE             unk_28[0x58];
    FVector          Location;      // +0x80
    BYTE             unk_8c[0x150];
    TArray<AActor *> Touching;      // +0x1dc
    BYTE             unk_1e8[0xf6];
    BYTE             Role;          // +0x2de
    BYTE             unk_2df[0x19];

    virtual void VirtualSlot22();

    UBOOL IsA(const UClass *SomeBase) const
    {
        if (!SomeBase || Class == SomeBase)
            return 1;
        return ((UPrimeClass *)Class)->PrimeProduct % ((UPrimeClass *)SomeBase)->Prime == 0;
    }
    // FAKEMATCH: IsA again, for the site where retail calls it; the link expands the other one.
    UBOOL IsACalled(const UClass *SomeBase) const;
    UFunction *FindFunctionChecked(FName InName, UBOOL bGlobal);
    void eventTakeDamage(INT Damage, APawn *EventInstigator, FVector HitLocation,
                         FVector Momentum, BYTE DamageType, INT PillTag);
};

class AController : public AActor {
public:
    UBOOL eventbIsDamageVolumeSensitive();
    void eventPawnTakeDamage(INT Damage, APawn *EventInstigator, FVector HitLocation,
                             FVector Momentum, BYTE DamageType, INT PillTag, INT unk_1);
};

class APawn : public AActor {
public:
    BYTE         unk_2f8[0x94];
    AController *Controller;        // +0x38c

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

// SBase.SDamageVolume
class ASDamageVolume : public AActor {
public:
    BYTE    unk_2f8[0x78];
    FLOAT   LastDamageTime;         // +0x370
    FLOAT   Period;
    INT     HitPoints;
    BYTE    DamageType;             // +0x37c
    UClass *DamagedClass;           // +0x380
    AActor *LastTouched;
    DWORD   bActive : 1;            // +0x388
    DWORD   bToggle : 1;

    UBOOL Tick(FLOAT DeltaTime, INT TickType);
};
