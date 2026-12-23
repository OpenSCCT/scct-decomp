// sound_destroy.cpp -- USound::Destroy, compiled without optimisation
//
// A sound lists other sounds it plays. When it goes away, those that no other listed sound names
// are taken out of a global list. The member and helper names are invented unless noted.
#include "sound_destroy.h"

#pragma optimize("", off)

// USound::Destroy
void USound::Destroy()
{
    if (GAudio)
        GAudio->UnregisterSound(this);

    for (INT i = 0; i < SubSounds.Num(); i++) {
        UBOOL bReferenced = 0;
        for (TObjectIterator<USound> It; It; ++It) {
            if ((It->Flags & 0x100) || (It->Flags & 0x80) || (It->Flags & 0x800)) {
                for (INT j = 0; j < It->SubSounds.Num(); j++) {
                    if (ElementOf(It->SubSounds, j) == ElementOf(SubSounds, i) && *It != this) {
                        bReferenced = 1;
                        break;
                    }
                }
            }
            if (bReferenced)
                break;
        }
        if (!bReferenced)
            RemoveListedSound(ElementOf(SubSounds, i));
    }
    EmptySounds(SubSounds);
    EmptyWeights(SubSoundWeights, 0);
    UObject::Destroy();
}

// Scaffolding for the link, not part of the unit.
void Driver_SoundDestroy(USound *Sound)
{
    Sound->USound::Destroy();
}
