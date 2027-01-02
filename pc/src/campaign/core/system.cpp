// system.cpp -- USystem, the folders and the cache settings: how the object comes and goes
#include "system_views.h"

// USystem::StaticConstructor (0x3d10e0): declares the settings that are read from the configuration files
void USystem::StaticConstructor()
{
    new(GetClass(), L"PurgeCacheDays", RF_Public)
        UIntProperty(CPP_PROPERTY(PurgeCacheDays), L"Options", CPF_Config);
    new(GetClass(), L"SavePath", RF_Public)
        UStrSettingProperty(CPP_PROPERTY(SavePath), L"Options", CPF_Config);
    new(GetClass(), L"CachePath", RF_Public)
        UStrSettingProperty(CPP_PROPERTY(CachePath), L"Options", CPF_Config);
    new(GetClass(), L"CacheExt", RF_Public)
        UStrSettingProperty(CPP_PROPERTY(CacheExt), L"Options", CPF_Config);

    UArraySettingProperty *List = new(GetClass(), L"Paths", RF_Public)
        UArraySettingProperty(CPP_PROPERTY(Paths), L"Options", CPF_Config);
    List->Inner = new(List, L"StrProperty0", RF_Public) UStrSettingProperty;

    UArraySettingProperty *Names = new(GetClass(), L"Suppress", RF_Public)
        UArraySettingProperty(CPP_PROPERTY(Suppress), L"Options", CPF_Config);
    Names->Inner = new(Names, L"NameProperty0", RF_Public) UNameSettingProperty;
}

// USystem::InternalConstructor (0x3d3750): constructs the object over a copy of its defaults. The class registration
// passes its address.
void ConstructSystem(void *Place)
{
    new(Place) USystem;
}
