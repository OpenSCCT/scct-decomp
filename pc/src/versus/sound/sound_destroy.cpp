// sound_destroy.cpp -- USound::Destroy and the iterator over all sounds
//
// Compiled without optimisation. A sound lists other sounds it plays. When it goes away, those that
// no other listed sound names are taken out of a global list. The member and helper names are
// invented unless noted.
#include "sound_destroy.h"

#pragma optimize("", off)

// USound::Destroy
void USound::Destroy()
{
    if (GAudio)
        GAudio->UnregisterSound(this);

    for (INT i = 0; i < Sounds.Num(); i++) {
        UBOOL bReferenced = 0;
        for (TObjectIterator<USound> It; It; ++It) {
            if ((It->Flags & 0x100) || (It->Flags & 0x80) || (It->Flags & 0x800)) {
                for (INT j = 0; j < It->Sounds.Num(); j++) {
                    if (ElementOf(It->Sounds, j) == ElementOf(Sounds, i) && *It != this) {
                        bReferenced = 1;
                        break;
                    }
                }
            }
            if (bReferenced)
                break;
        }
        if (!bReferenced)
            RemoveListedSound(ElementOf(Sounds, i));
    }
    EmptySounds(Sounds);
    EmptyWeights(Choices, 0);
    UObject::Destroy();
}

// TObjectIterator<USound>. Its destructor hands the class name, the number of objects and the last
// index to a log call that is empty in this build.
template class TObjectIterator<USound>;

// Cast<USound>. Its frame holds a slot that nothing uses.
template <class T> T *Cast(UObject *Object)
{
    INT Unused;
    return Object && Object->IsA(T::StaticClass()) ? (T *)Object : 0;
}

// Scaffolding for the link, not part of the unit.
void Driver_SoundDestroy(USound *Sound)
{
    Sound->USound::Destroy();
}

USound *Driver_CastToSound(UObject *Object)
{
    return Cast<USound>(Object);
}
