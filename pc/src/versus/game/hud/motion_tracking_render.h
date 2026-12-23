// motion_tracking_render.h -- the classes UCanvas::RenderMotionTracking reads
//
// Member names and offsets are those of the script packages: Engine.Canvas, Engine.Actor,
// Engine.LevelInfo, Engine.Controller, Engine.HUD and Engine.MotionTrackingVision.
#ifndef VERSUS_GAME_HUD_MOTION_TRACKING_RENDER_H
#define VERSUS_GAME_HUD_MOTION_TRACKING_RENDER_H

#include "../../build.h"
#include "../../object/object_unmerged.h"
#include "../../engine/stats_arrays.h"
#include "../../math/core_math.h"

extern "C" double __cdecl sqrt(double Value);
#pragma intrinsic(sqrt)

inline DOUBLE appSqrt(DOUBLE Value)
{
    return sqrt(Value);
}

class UFont;
class UMaterial;
class AHUD;
class ALevelInfo;
class AMotionTrackingVision;

#include "../../canvas/canvas.h"

class AActor : public UObject {
public:
    BYTE unk_28[0x80 - 0x28];
    FVector Location;
    FVector Velocity;
    BYTE unk_98[0x1a0 - 0x98];
    ALevelInfo *Level;
    BYTE unk_1a4[0x2f8 - 0x1a4];
};

class ALevelInfo : public AActor {
public:
    BYTE unk_2f8[0x3b0 - 0x2f8];
    FLOAT TimeSeconds;
};

class APawn;

class APlayerController : public AActor {
public:
    BYTE unk_2f8[4];
    APawn *Pawn;
    BYTE unk_300[0x52c - 0x300];
    AHUD *myHUD;
    BYTE unk_530[0x5d0 - 0x530];
    FLOAT unk_5d0;
};

class APawn : public AActor {
};

class AHUD : public AActor {
public:
    BYTE unk_2f8[0x3e0 - 0x2f8];
    APlayerController *PlayerOwner;
    BYTE unk_3e4[0x40c - 0x3e4];
    FString StrDistanceUnit;
    BYTE unk_418[0x468 - 0x418];
    FLOAT fDistanceUnit;
    BYTE unk_46c[0x488 - 0x46c];
    INT iColorFriend_R;
    INT iColorFriend_G;
    INT iColorFriend_B;
};

// Engine.MotionTrackingVision.LockedObject
struct FLockedObject {
    AActor *Actor;
    FVector ScreenPosition1;
    FVector ScreenPosition2;
    FLOAT StartTime;
    FLOAT EndTime;
    BITFIELD bRemove : 1;
    BITFIELD ItsMyFriend : 1;
};

class AMotionTrackingVision : public AActor {
public:
    TArray<FLockedObject> LockedObjects;
    APlayerController *PlayerOwner;
    FString TextHold;
    UMaterial *TexLaserSentry;
    UMaterial *cadre;
    UMaterial *balayage;
    FLOAT FocusTime;
    FLOAT OutTime;
};

#endif
