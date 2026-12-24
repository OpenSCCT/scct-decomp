// level_post_load.cpp -- ULevel::PostLoad

#include "level_post_load_layout.h"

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

// Scaffolding for the link, not part of the units.
void Escape(void *);
void Driver_f56d0(ULevel *Level)
{
    Escape(&GPlatformInfo);
    Level->ULevel::PostLoad();
}

// Never a unit. noinline stands for the callers this link does not have.

// The link reads the functions below as context. Other sources record them.

// FArray::Add, inlined into its callers.
inline INT AddOne(FArray *Array, INT ElementSize)
{
    INT Index = Array->ArrayNum;
    if ((Array->ArrayNum += 1) > Array->ArrayMax) {
        Array->ArrayMax = Array->ArrayNum + 3 * Array->ArrayNum / 8 + 32;
        if (Array->Data)
            Array->Data = GMalloc->Realloc(Array->Data, Array->ArrayMax * ElementSize, L"FArray");
        else
            Array->Data = GMalloc->Malloc(Array->ArrayMax * ElementSize, L"FArray::Add");
    }
    return Index;
}

// FRainVolumeArray::AddUniqueItem
__declspec(noinline) INT FRainVolumeArray::AddUniqueItem(AERainVolume *const &Item)
{
    for (INT Index = 0; Index < ArrayNum; Index++)
        if ((*this)(Index) == Item)
            return Index;
    INT Index = AddOne(this, sizeof(AERainVolume *));
    (*this)(Index) = Item;
    return Index;
}

// FAKEMATCH: the original is UModel::BuildRenderData (0x1090c0, 1385 bytes); this only keeps
// the call and `this` in a register.
void RebuildModel(UModel *Model);
__declspec(noinline) void UModel::BuildRenderData()
{
    RebuildModel(this);
}

// FAKEMATCH: the original is UObject::LoadLocalized (0x16f70).
void LocalizeObject(UObject *Object);
__declspec(noinline) void UObject::LoadLocalized()
{
    if (ObjectFlags & 0x20) {
        LocalizeObject(Outer);
        LocalizeObject(this);
    }
}

// TObjectIterator::TObjectIterator
__declspec(noinline) TObjectIterator<AActor>::TObjectIterator()
    : FObjectIterator(-1)
{
    ++*this;
}

// FAKEMATCH: the original destructor is empty (0x4a550). This stand-in keeps the call, `this` on
// the stack, and the caller's store of Index.
void IteratorDestroyed(INT);
__declspec(noinline) __stdcall FObjectIterator::~FObjectIterator()
{
    IteratorDestroyed(0);
    IteratorDestroyed(Index);
}
