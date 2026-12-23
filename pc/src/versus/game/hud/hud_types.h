#ifndef VERSUS_GAME_HUD_HUD_TYPES_H
#define VERSUS_GAME_HUD_HUD_TYPES_H

// The Engine.HUD registration records a 0x49c-byte actor.
class AHUD : public AActor {
public:
    void eventPostRender(class UCanvas *Canvas);
    BYTE Unknown2f8[0x3e0 - 0x2f8];
    APlayerController *PlayerOwner;
    BYTE Unknown3e4[0x418 - 0x3e4];
    FLOAT TimetobeginPerturb;
    BYTE Unknown41c[0x42c - 0x41c];
    FLOAT LeftArrowTime, RightArrowTime, TopArrowTime, BottomArrowTime;
    FLOAT ForwardArrowTime, BackwardArrowTime;
    BYTE Unknown444[0x498 - 0x444];
    BITFIELD bPerturbation : 1;
    BITFIELD Unknown498_1 : 5;
    BITFIELD bHideHUD : 1;
    BITFIELD bShutDown : 1;
};

#endif
