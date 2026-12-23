// szone_tips.h -- SZoneTips as the Versus executable builds it
#ifndef VERSUS_GAME_OBJECTS_SZONE_TIPS_H
#define VERSUS_GAME_OBJECTS_SZONE_TIPS_H

#include "../../build.h"
#include "../../actor/actor_partial.h"
#include "../../core/containers.h"
#include "../../core/string_no_init.h"

// guess: the string type of a script-declared member. Its destructor (RVA 0x179000) only runs
// the FString destructor; the name is the one unit versus-vd-1ebc0 uses for the same function.

// SZoneTips: 0x330 bytes. Its destructor destroys two pairs of strings; what they hold is not
// recovered.
class ASZoneTips : public AActor {
public:
    virtual ~ASZoneTips();

    BYTE          unk_2f8[0x4];
    FStringNoInit unk_2fc[2];
    FStringNoInit unk_314[2];
    BYTE          unk_32c[0x4];
};

#endif
