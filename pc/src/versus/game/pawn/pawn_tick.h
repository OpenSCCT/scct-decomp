// pawn_tick.h -- the rain primitive that a pawn's tick asks
#ifndef VERSUS_GAME_PAWN_PAWN_TICK_H
#define VERSUS_GAME_PAWN_PAWN_TICK_H

#include "pawn_modes_layout.h"

// The volume that rain falls in, as a primitive.
class UERainPrimitive : public UObject {
public:
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual struct FBox *GetRainBounds(const AActor *Owner);
    bool PointInside(const FVector &Point);

    BYTE   unk_28[0x50 - 0x28];
    AActor *Volume;
};

#endif // VERSUS_PAWN_TICK_H
