// versus_sbase_attacker_weapon.h -- what the attacker's weapon of SBase asks of the level
#ifndef VERSUS_SBASE_ATTACKER_WEAPON_H
#define VERSUS_SBASE_ATTACKER_WEAPON_H

// The level's functions were compiled with FName declared a structure.
struct FName;

#include "versus_sbase_devices_layout.h"

#define ANY_PACKAGE ((UObject *)-1)

// The zero vector, reached through the pointer at 0x10ccacc0. Name invented.
extern const FVector *GMathZero;

// Compiled out of line in its own unit.
template<> UClass *Cast<UClass>(UObject *Object);

// The class of SBase with this name.
#define FIND_SBASE_CLASS(Name)                                                                   \
    Cast<UClass>(UObject::StaticFindObject(&UClass::PrivateStaticClass, ANY_PACKAGE, NAME_SBase, \
                                           NAME_None, Name, 0))

#endif
