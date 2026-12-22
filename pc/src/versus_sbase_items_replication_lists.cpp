// versus_sbase_items_replication_lists.cpp -- replication lists of the pawns, objective triggers,
// flags, switches and dummy weapons of SBase
#include "versus_sbase_items_replication.h"

// The property is looked up once for the whole array; each element has an index of its own.
#define DOREP_OBJECT_ARRAY(Class, Field) \
    { \
        static UProperty *Property_##Field = FindObjectFast<UProperty>( \
            Class::StaticClass(), NAME_None, NAME_None, NAME_##Field, 0); \
        for (DWORD Element = 0; Element < sizeof(Field) / sizeof(Field[0]); Element++) \
            if (NEQ((UObject *)Field[Element], (UObject *)((Class *)Recent)->Field[Element], Map, \
                    Channel)) \
                *Ptr++ = Property_##Field->RepIndex + Element; \
    }

// ASWeaponDefenseDummy::GetOptimizedRepList
INT *ASWeaponDefenseDummy::GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                               UPackageMap *Map, UActorChannel *Channel)
{
    Ptr = AActor::GetOptimizedRepList(Recent, Retire, Ptr, Map, Channel);
    if (Role == ROLE_Authority) {
        DOREP(ASWeaponDefenseDummy, MuzzleCount);
    }
    return Ptr;
}

// ASObjectiveTrigger::GetOptimizedRepList
INT *ASObjectiveTrigger::GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                             UPackageMap *Map, UActorChannel *Channel)
{
    Ptr = ASGamePlayObject::GetOptimizedRepList(Recent, Retire, Ptr, Map, Channel);
    if (Role == ROLE_Authority) {
        DOREP(AActor, bEMFIsOn);
        DOREP(AActor, EMFOpacity);
        DOREP(AActor, EMFIntensity);
        DOREP(AActor, HeatIntensity);
        DOREP(ASObjectiveTrigger, bActive);
        DOREP(ASObjectiveTrigger, bLocked);
        if (bActive) {
            DOREP(ASObjectiveTrigger, CaptureTime);
            DOREP(ASObjectiveTrigger, TriggerTime);
            DOREP_OBJECT(ASObjectiveTrigger, Objective);
            DOREP(ASObjectiveTrigger, bTriggering);
        }
    }
    return Ptr;
}

// ASFlag::GetOptimizedRepList
INT *ASFlag::GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                 UPackageMap *Map, UActorChannel *Channel)
{
    Ptr = ASObjectiveTrigger::GetOptimizedRepList(Recent, Retire, Ptr, Map, Channel);
    if (StaticClass()->ClassCastFlags & CLASS_NativeReplication) {
        if (Role == ROLE_Authority) {
            DOREP_OBJECT(AActor, Base);
            DOREP(AActor, bHidden);
            DOREP(ASObjectiveTrigger, bTriggering);
            DOREP(ASFlag, FlagCarrier);
            DOREP(ASFlag, bResetZeroValues);
            if (bNetInitial) {
                DOREP_OBJECT_ARRAY(ASFlag, DropZone);
            }
        }
    }
    return Ptr;
}

// ASFlagDropZone::GetOptimizedRepList: the members of the base classes are not listed.
INT *ASFlagDropZone::GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                         UPackageMap *Map, UActorChannel *Channel)
{
    if (Role == ROLE_Authority) {
        DOREP(ASObjectiveTrigger, bTriggering);
    }
    return Ptr;
}

// ASInterrupteur::GetOptimizedRepList
INT *ASInterrupteur::GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                         UPackageMap *Map, UActorChannel *Channel)
{
    Ptr = ASBasicGamePlayObject::GetOptimizedRepList(Recent, Retire, Ptr, Map, Channel);
    if (Role == ROLE_Authority) {
        DOREP(ASInterrupteur, iReusableTime);
    }
    if (bNetInitial && Role == ROLE_Authority) {
        DOREP(ASInterrupteur, UseRelativeRotation);
        DOREP(ASInterrupteur, UseRelativeLocation);
        DOREP(ASInterrupteur, iHackingTime);
        DOREP(ASInterrupteur, bMaintainsSwitch);
    }
    return Ptr;
}

// ASPawnAttaque::GetOptimizedRepList
INT *ASPawnAttaque::GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                        UPackageMap *Map, UActorChannel *Channel)
{
    if (Role == ROLE_Authority) {
        DOREP(ASPawnAttaque, NbPointsRefillable);
        DOREP(ASPawnAttaque, WeaponDummy);
    }
    return ASBasePawn::GetOptimizedRepList(Recent, Retire, Ptr, Map, Channel);
}
