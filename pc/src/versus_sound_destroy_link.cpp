// versus_sound_destroy_link.cpp -- callees of USound::Destroy, as link context
//
// The link derives the registers a function takes its arguments in from its body.
#include "versus_sound_destroy.h"

// The object table, 0x4ba0
__declspec(noinline) FObjectArray *GetObjectArray()
{
    return &GObjObjects;
}

// FObjectArray::operator(), 0xac2d0
__declspec(noinline) UObject *&FObjectArray::operator()(INT i)
{
    return ((UObject **)Data)[i];
}

// The iterator's plain constructor, 0xc700
__declspec(noinline) void FObjectIteratorBase::Init(FObjectArray *InObjects, INT InIndex)
{
    Objects = InObjects;
    Index = InIndex;
}

// FObjectIteratorBase::operator UBOOL, 0xc710
__declspec(noinline) FObjectIteratorBase::operator UBOOL()
{
    return Index < Objects->Num();
}

// The global list of sounds other sounds play, and its RemoveItem, 0x10bd60
class FListedSounds : public FArray {
public:
    INT RemoveItem(USound *const &Item);
    void Remove(INT Index, INT Count, INT ElementSize);
};
extern FListedSounds GListedSounds;

__declspec(noinline) INT FListedSounds::RemoveItem(USound *const &Item)
{
    INT OriginalNum = ArrayNum;
    for (INT Index = 0; Index < ArrayNum; Index++)
        if (((USound **)Data)[Index] == Item)
            Remove(Index--, 1, sizeof(USound *));
    return OriginalNum - ArrayNum;
}

// Takes a sound out of the list, 0x1d1c0
__declspec(noinline) void RemoveListedSound(USound *Sound)
{
    USound *Local = Sound;
    GListedSounds.RemoveItem(Local);
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);

void Driver_SoundDestroyCallees(USound *Sound, USound *Other, FObjectIteratorBase *Place)
{
    RemoveListedSound(Sound);
    RemoveListedSound(Other);
    Sound->SubSoundWeights.Empty();
    Other->SubSoundWeights.Empty(3);
    FObjectArray *Objects = GetObjectArray();
    FObjectIteratorBase It;
    It.Init(Objects, 0);
    Escape(&It);
    if (It)
        Escape(0);
    It.Init(&Other->SubSounds, 5);
    Escape(&It);
    Escape((*Objects)(It.Index));
    Escape(Other->SubSounds.FObjectArray::operator()(It.Index + 1));
    if (*Place)
        Escape(GetObjectArray());
}
