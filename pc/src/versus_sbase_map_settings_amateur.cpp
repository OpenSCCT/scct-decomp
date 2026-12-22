// versus_sbase_map_settings_amateur.cpp -- whether a map was made by an amateur
#include "versus_sbase_defense_layout.h"

// The loader a package's objects keep; only the version read here is laid out.
struct FPackageLoader {
    BYTE unk_0[0xa8];
    INT  Version;    // name invented
};

// SBase.SMapSettings; only the members used here are laid out.
class USMapSettings : public UObject {
public:
    DECLARE_NATIVE(execIsAmateurMap)

    BYTE unk_28[0x64 - 0x28];
    INT  IsAmateur;                  // -1 until it is known
};

// USMapSettings::execIsAmateurMap
void USMapSettings::execIsAmateurMap(FFrame &Stack, void *const Result)
{
    P_FINISH;
    if (IsAmateur >= 0) {
        *(UBOOL *)Result = IsAmateur;
        return;
    }
    if ((*(FPackageLoader **)unk_10)->Version == 300)
        IsAmateur = 1;
    else
        IsAmateur = 0;
    *(UBOOL *)Result = IsAmateur;
}

// Scaffolding for the link, not part of the unit.
void RegisterMapSettingsNative(void (USMapSettings::*Native)(FFrame &, void *const));
void Driver_MapSettings()
{
    RegisterMapSettingsNative(&USMapSettings::execIsAmateurMap);
}
