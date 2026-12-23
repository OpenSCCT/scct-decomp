// hud_globals.h -- what the heads-up display keeps between two frames
#ifndef VERSUS_GAME_HUD_HUD_GLOBALS_H
#define VERSUS_GAME_HUD_HUD_GLOBALS_H

#include "../../../unreal_types.h"

struct FColor;

extern UBOOL GHudWasMoving;
extern FLOAT GHudZoom;
extern FLOAT GHudMoveChangeTime;
extern UBOOL GHudMoving;    // read by the malfunction marks as well
extern FColor GMalfunctionColor;
extern FColor GMotionLockColor;
extern FColor GMotionTextColor;
extern FColor GMotionFrameColor;
extern UBOOL unk_10c92328;
extern UBOOL unk_10c923b0;
extern TCHAR SpaceRow[];
extern INT SpaceCount;

#endif
