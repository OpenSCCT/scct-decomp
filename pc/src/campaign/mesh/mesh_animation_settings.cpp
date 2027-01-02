// mesh_animation_settings.cpp -- the numbers of a set of animations
#include "skeletal_views.h"

// UMeshAnimation::MakeSettings: slot 25. The name is invented.
void UMeshAnimation::MakeSettings()
{
    if (!Settings) {
        Settings = new(L"new") FAnimSettings;
        appMemzero(Settings, sizeof(FAnimSettings));
        Settings->unk_28 = 1.f;
    }
}
