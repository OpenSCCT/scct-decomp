// damage_volume.cpp -- a volume that hurts whoever touches it, once each period
#include "damage_volume.h"

// UObject::IsA
inline UBOOL UObject::IsA(UClass *SomeBase) const
{
    if (!SomeBase || Class == SomeBase)
        return 1;
    return Class->PrimeProduct % SomeBase->Prime == 0;
}

// ASDamageVolume::Tick
UBOOL ASDamageVolume::Tick(FLOAT DeltaTime, ELevelTick TickType)
{
    INT i = 0;
    if (Role == ROLE_Authority && bActive && appSeconds() - LastDamageTime > Period) {
        if (LastDamageTime != 0.0f)
            LastTouched = 0;
        LastDamageTime = appSeconds();
        for (; i < Touching.Num(); i++) {
            AActor *Victim = Touching(i);
            if (Victim && Victim->IsA(DamagedClass)) {
                if (Victim->IsA(APawn::StaticClass())) {
                    AController *Controller = ((APawn *)Victim)->Controller;
                    if (Controller && Controller->eventbIsDamageVolumeSensitive())
                        ((APawn *)Victim)->Controller->eventPawnTakeDamage(
                            HitPoints, 0, Victim->Location,
                            Victim->Location - Location,
                            DamageType, 0, 0);
                } else {
                    Victim->eventTakeDamage(HitPoints, 0, Victim->Location,
                                            Victim->Location - Location, DamageType, 0);
                }
            }
        }
    }
    return 1;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
#pragma inline_depth(0)
void Keep_Tick(ASDamageVolume *Object, FLOAT DeltaTime, ELevelTick TickType)
{
    Object->ASDamageVolume::Tick(DeltaTime, TickType);
}
#pragma inline_depth()

void Driver_damage_volume()
{
    Escape((void *)&Keep_Tick);
    static UBOOL (ASDamageVolume::*Method)(FLOAT, ELevelTick) = &ASDamageVolume::Tick;
    Escape(&Method);
}
