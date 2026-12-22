// versus_damage_volume.cpp -- a volume that hurts whoever touches it, once each period
#include "versus_damage_volume.h"

// ASDamageVolume::Tick
UBOOL ASDamageVolume::Tick(FLOAT DeltaTime, INT TickType)
{
    INT i = 0;
    if (Role == ROLE_Authority && bActive && appSeconds() - LastDamageTime > Period) {
        if (LastDamageTime != 0.0f)
            LastTouched = 0;
        LastDamageTime = appSeconds();
        for (; i < Touching.Num(); i++) {
            AActor *Victim = Touching(i);
            if (Victim && Victim->IsA(DamagedClass)) {
                if (Victim->IsACalled(APawn::StaticClass())) {
                    AController *Controller = ((APawn *)Victim)->Controller;
                    if (Controller && Controller->eventbIsDamageVolumeSensitive())
                        ((APawn *)Victim)->Controller->eventPawnTakeDamage(
                            HitPoints, 0, Victim->Location,
                            *(FVectorCalled *)&Victim->Location - Location,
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
void Driver_damage_volume()
{
    static UBOOL (ASDamageVolume::*Method)(FLOAT, INT) = &ASDamageVolume::Tick;
    Escape(&Method);
}
