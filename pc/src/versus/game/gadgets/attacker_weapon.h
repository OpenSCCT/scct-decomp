// attacker_weapon.h -- what the attacker's weapon of SBase asks of the level
#ifndef VERSUS_GAME_GADGETS_ATTACKER_WEAPON_H
#define VERSUS_GAME_GADGETS_ATTACKER_WEAPON_H

// The level's functions were compiled with FName declared a structure.
class FName;

#include "../objects/devices_layout.h"
#include "../../math/core_math.h"

#define ANY_PACKAGE ((UObject *)-1)

// The zero vector, reached through the pointer at 0x10ccacc0. Name invented.

// Compiled out of line in its own unit.
template<> UClass *Cast<UClass>(UObject *Object);

// The class of SBase with this name.
#define FIND_SBASE_CLASS(Name)                                                                   \
    Cast<UClass>(UObject::StaticFindObject(&UClass::PrivateStaticClass, ANY_PACKAGE, NAME_SBase, \
                                           NAME_None, Name, 0))

#endif
