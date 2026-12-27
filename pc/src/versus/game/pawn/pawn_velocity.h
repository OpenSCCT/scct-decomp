// pawn_velocity.h -- pawn members of the velocity step and its script event (Versus)
#ifndef VERSUS_GAME_PAWN_PAWN_VELOCITY_H
#define VERSUS_GAME_PAWN_PAWN_VELOCITY_H

#include "../../build.h"
#include "../../../unreal_types.h"
#include "../../core/name.h"
#include "../../object/object.h"
#include "../../math/core_math.h"
#include "../../core/qword.h"
#include "../../actor/pawn.h"
#include "../../script/frame.h"

extern "C" double __cdecl sqrt(double);
#pragma intrinsic(sqrt)

#pragma pack(push, 4)

// UObject::IsProbing
inline UBOOL UObject::IsProbing(FName ProbeName) const
{
    return ProbeName.Index < NAME_ProbeFirst || ProbeName.Index >= NAME_ProbeEnd || !StateFrame
        || (StateFrame->ProbeMask & ((QWORD)1 << (ProbeName.Index - NAME_ProbeFirst)));
}
#pragma pack(pop)

class UFunction;

#endif
