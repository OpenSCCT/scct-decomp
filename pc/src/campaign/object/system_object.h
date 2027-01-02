// system_object.h -- USystem, the folders and the cache settings that the ini file names
//
// USystem registers its settings under their own names; the names of the other two folders are invented.
#ifndef CAMPAIGN_OBJECT_SYSTEM_OBJECT_H
#define CAMPAIGN_OBJECT_SYSTEM_OBJECT_H

#include "subsystem.h"

// Core.System
class USystem : public USubsystem {
public:
    INT unk_2c;
    INT PurgeCacheDays;             // 0x30
    FStringNoInit SavePath;         // 0x34, a folder in the folder of each profile
    FStringNoInit CachePath;        // 0x40
    FStringNoInit CacheExt;         // 0x4c
    FStringNoInit ProfilePath;      // 0x58
    FStringNoInit unk_64;
    TArrayNoInit<FString> Paths;    // 0x70
    TArrayNoInit<FName> Suppress;   // 0x7c
};

extern USystem *GSys;               // 0x11230570, name invented

#endif // CAMPAIGN_OBJECT_SYSTEM_OBJECT_H
