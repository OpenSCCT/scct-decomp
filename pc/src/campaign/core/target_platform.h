// target_platform.h -- the platform whose data the program reads or builds
//
// The names are invented.
#ifndef CAMPAIGN_CORE_TARGET_PLATFORM_H
#define CAMPAIGN_CORE_TARGET_PLATFORM_H

enum ETargetPlatform {
    TP_Xbox = 1,
    TP_PlayStation2 = 2,
    TP_GameCube = 3,
    TP_Windows = 4
};

extern ETargetPlatform GTargetPlatform;         // 0x111c8b64

#endif // CAMPAIGN_CORE_TARGET_PLATFORM_H
