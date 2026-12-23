// mesh_animation_default.cpp -- a mesh animation's record made on first use
#include "../build.h"
#include "../../unreal_types.h"
#include "../core/app_memzero.h"
#include "../core/memory_allocator.h"

#define TEXT(Text) L##Text

inline void *operator new(unsigned int Size, const TCHAR *Tag) { return GMalloc->Malloc(Size, Tag); }

struct FScriptArray {
    FScriptArray() : Data(0), ArrayNum(0), ArrayMax(0) {}

    void *Data;
    INT ArrayNum;
    INT ArrayMax;
};

struct FAnimationRecord {
    FScriptArray unk_0;
    INT unk_c;
    FScriptArray unk_10;
    FScriptArray unk_1c;
    FLOAT unk_28;
};

class UMeshAnimation {
public:
    void VirtualSlot23();

    BYTE unk_0[0x50];
    FAnimationRecord *unk_50;
};

// UMeshAnimation, virtual slot 23: makes the record at +0x50 with a rate of one.
void UMeshAnimation::VirtualSlot23()
{
    if (!unk_50) {
        unk_50 = new(TEXT("new")) FAnimationRecord;
        appMemzero(unk_50, sizeof(*unk_50));
        unk_50->unk_28 = 1.f;
    }
}

// Scaffolding for the link, not part of the unit.
void (UMeshAnimation::*GDriverSlot23)() = &UMeshAnimation::VirtualSlot23;
