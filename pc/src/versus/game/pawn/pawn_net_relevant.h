// pawn_net_relevant.h -- the parts of the actor classes APawn::IsNetRelevantFor reads
//
// Member names, types and offsets are those the retail script packages record for each class. The
// vector operations are declared only: retail calls their out-of-line copies here. The header
// stands alone.
#ifndef VERSUS_GAME_PAWN_PAWN_NET_RELEVANT_H
#define VERSUS_GAME_PAWN_PAWN_NET_RELEVANT_H

#include "../../build.h"
#include "../../../unreal_types.h"
#include "../../math/core_math.h"
#include "../../object/object.h"
#include "../../level/primitive.h"
#include "../../actor/info.h"
#include "../../actor/pawn.h"
#include "../../actor/controller.h"

class USound;

class UModel : public UPrimitive {
public:
    BYTE FastLineCheck(const FVector &End, const FVector &Start);
};

class ULevel : public UObject {
public:
    BYTE    unk_28[0x13c - 0x28];
    UModel *Model;
};

// The class sizes the packages record.

#endif
