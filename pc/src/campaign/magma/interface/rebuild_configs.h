// rebuild_configs.h -- the settings for building a level that the editor keeps in UnrealEd.ini
//
// The names are invented.
#ifndef CAMPAIGN_MAGMA_INTERFACE_REBUILD_CONFIGS_H
#define CAMPAIGN_MAGMA_INTERFACE_REBUILD_CONFIGS_H

#include "../../core/containers.h"

// One line "Name,14,c,10,18,1c" of the section. The numbers have no names in the program.
struct FRebuildConfig {
    FRebuildConfig()
    {
        SetDefaults();
        Name = L"Default";
    }

    void SetDefaults()                              // 0x210230
    {
        unk_c = 2;
        unk_10 = 0x4f;
        unk_14 = 15;
        unk_18 = 70;
        unk_1c = 1;
    }
    FString GetName() { return Name; }
    FRebuildConfig operator=(FRebuildConfig Other);

    FString Name;
    INT unk_c;
    INT unk_10;
    INT unk_14;
    INT unk_18;
    INT unk_1c;
};

class FRebuildConfigs {
public:
    FRebuildConfigs() {}
    ~FRebuildConfigs() { Configs.Empty(); }

    void Load();                                    // 0x210fc0
    void Save();                                    // 0x210ae0
    FRebuildConfig *Find(FString Name);             // 0x210570
    INT FindIndex(FString Name);                    // 0x210730
    void Select(FString Name);                      // 0x210ce0
    // Keeps the current settings under a new name. A known name stays as it is.
    FRebuildConfig *Add(FString Name);              // 0x210dd0
    void Remove(FString Name);                      // 0x210ee0

    FRebuildConfig *Current;
    TArray<FRebuildConfig> Configs;
};

#endif // CAMPAIGN_MAGMA_INTERFACE_REBUILD_CONFIGS_H
