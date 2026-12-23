// spy_bullet_launch.h -- the launcher of the spy bullets
//
// Member names, types and offsets are those the retail script packages record for the class.
#ifndef VERSUS_GAME_GADGETS_SPY_BULLET_LAUNCH_H
#define VERSUS_GAME_GADGETS_SPY_BULLET_LAUNCH_H

#include "sticky_cam_launch.h"

// SBase.SSpyBulletLauncher: 0x368 bytes
class ASSpyBulletLauncher : public ASGadget {
public:
    USound *FireSound;
    USound *HitPawnSound;
    USound *HitWallSound;
    BYTE    unk_35c[0x368 - 0x35c];     // MessageOnWall, a string

    void execUseSpyBullet(FFrame &Stack, RESULT_DECL);
    void eventThrowBullet(FVector GrOrigin, FVector GrRotation);
};

typedef char SizeOfASSpyBulletLauncher[sizeof(ASSpyBulletLauncher) == 0x368 ? 1 : -1];

#endif // VERSUS_SPY_BULLET_LAUNCH_H
