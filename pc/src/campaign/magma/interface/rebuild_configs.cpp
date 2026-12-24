// rebuild_configs.cpp -- the settings for building a level that the editor keeps in UnrealEd.ini
//
// The names are invented.
#include "rebuild_configs.h"
#include "../../core/compiled_out_check.h"
#include "../../core/config_cache.h"

// FRebuildConfig::operator=
FRebuildConfig FRebuildConfig::operator=(FRebuildConfig Other)
{
    Name = Other.Name;
    unk_c = Other.unk_c;
    unk_10 = Other.unk_10;
    unk_14 = Other.unk_14;
    unk_18 = Other.unk_18;
    unk_1c = Other.unk_1c;
    return *this;
}

// FRebuildConfigs::Find
FRebuildConfig *FRebuildConfigs::Find(FString Name)
{
    for (INT i = 0; i < Configs.Num(); i++)
        if (Configs(i).GetName() == Name)
            return &Configs(i);
    return 0;
}

// FRebuildConfigs::FindIndex: -1 for a name that is not there
INT FRebuildConfigs::FindIndex(FString Name)
{
    for (INT i = 0; i < Configs.Num(); i++)
        if (Configs(i).GetName() == Name)
            return i;
    return -1;
}

// FRebuildConfigs::Save
void FRebuildConfigs::Save()
{
    GConfig->EmptySection(L"Rebuild Configs", L"UnrealEd.ini");
    GConfig->SetInt(L"Rebuild Configs", L"NumItems", Configs.Num(), L"UnrealEd.ini");
    for (INT i = 0; i < Configs.Num(); i++) {
        FString Key = FString::Printf(L"Config%d", i);
        FString Value = FString::Printf(L"%s,%d,%d,%d,%d,%d", *Configs(i).Name, Configs(i).unk_14, Configs(i).unk_c,
                                        Configs(i).unk_10, Configs(i).unk_18, Configs(i).unk_1c);
        GConfig->SetString(L"Rebuild Configs", *Key, *Value, L"UnrealEd.ini");
    }
    delete Current;
}

// FRebuildConfigs::Select
void FRebuildConfigs::Select(FString Name)
{
    *Current = *Find(Name);
}

// FRebuildConfigs::Add
FRebuildConfig *FRebuildConfigs::Add(FString Name)
{
    FRebuildConfig *Config = Find(Name);
    if (Config)
        return Config;
    new(Configs) FRebuildConfig;
    Config = &Configs(Configs.Num() - 1);
    *Config = *Current;
    Config->Name = Name;
    return Config;
}

// FRebuildConfigs::Remove
void FRebuildConfigs::Remove(FString Name)
{
    check(Configs.Num() > 0);
    INT Index = FindIndex(Name);
    if (Index != -1)
        Configs.Remove(Index);
}
