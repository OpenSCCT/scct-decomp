// versus_level_post_load.cpp -- ULevel::PostLoad
#include "versus_level_post_load_layout.h"

// ULevel::PostLoad
void ULevel::PostLoad()
{
    UObject::PostLoad();
    for (TObjectIterator<AActor> It; It; ++It)
        if (It->GetOuter() == GetOuter())
            It->XLevel = this;

    if (GPlatformInfo->unk_80 != 1 && GPlatformInfo->unk_80 != 2 && GPlatformInfo->unk_80 != 3)
        Model->BuildRenderData();
    Noise.Init();

    RainVolumes.Empty();
    for (INT i = 0; i < Actors.Num(); i++)
        if (Actors(i) && Actors(i)->IsA(AERainVolume::StaticClass()))
            RainVolumes.AddUniqueItem(Cast<AERainVolume>(Actors(i)));
    unk_39e8 = (BYTE *)Actors(0) + 0x480;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_f56d0(ULevel *Level)
{
    Escape(&GPlatformInfo);
    Level->ULevel::PostLoad();
}
