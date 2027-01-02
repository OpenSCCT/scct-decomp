// special_tick_view.h -- the virtual function 75 of AActor with the parameter that its overrides take
#ifndef CAMPAIGN_GAME_PAWN_SPECIAL_TICK_VIEW_H
#define CAMPAIGN_GAME_PAWN_SPECIAL_TICK_VIEW_H

// VIEW: part of AActor, to be joined with actor/actor.h. The function does nothing. The name is invented.
class AActorSpecialTick {
public:
    void SpecialTick(FLOAT DeltaTime);                                          // 75: 0x178430
};

#endif // CAMPAIGN_GAME_PAWN_SPECIAL_TICK_VIEW_H
