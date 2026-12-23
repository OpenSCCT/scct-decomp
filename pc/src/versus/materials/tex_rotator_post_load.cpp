// tex_rotator_post_load.cpp -- UTexRotator::PostLoad
#include "../build.h"
#include "../../unreal_types.h"

void LoadLocalized(); // FUN_10916f70, takes no arguments

class UTexRotator
{
public:
    virtual void Slot8();
    BYTE unk_4[0x1c - 4];
    DWORD ObjectFlags;          // 0x1c
    BYTE unk_20[0x98 - 0x20];
    BYTE Dirty;                 // 0x98
    BYTE unk_99[0xa8 - 0x99];
    DWORD Flags_a8;             // 0xa8
};

void UTexRotator::Slot8()
{
    ObjectFlags |= 0x20000000;
    if (ObjectFlags & 0x100)
        LoadLocalized();
    if (Flags_a8 & 1) {
        Flags_a8 &= ~1;
        Dirty = 1;
    }
}
