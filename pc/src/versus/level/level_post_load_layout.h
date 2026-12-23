// level_post_load_layout.h -- the members of ULevel that ULevel::PostLoad sets up
#ifndef VERSUS_LEVEL_LEVEL_POST_LOAD_LAYOUT_H
#define VERSUS_LEVEL_LEVEL_POST_LOAD_LAYOUT_H

#include "../math/perlin_noise.h"
#include "../build.h"
#include "../../unreal_types.h"
#include "../core/memory_allocator.h"
#include "../object/object.h"

class UClass;

class FArray {
public:
    INT Num() const { return ArrayNum; }

    void *Data;
    INT   ArrayNum;
    INT   ArrayMax;
};

template <class T> class TArray : public FArray {
public:
    T &operator()(INT Index) { return static_cast<T *>(Data)[Index]; }
};


class UClass : public UObject {
public:
    UClass *SuperField;             // +0x28
};

inline UBOOL UObject::IsA(UClass *Base) const
{
    for (UClass *Test = Class; Test; Test = Test->SuperField)
        if (Test == Base)
            return 1;
    return 0;
}

inline void UObject::PostLoad()
{
    ObjectFlags |= RF_DebugPostLoad;
    if (ObjectFlags & RF_PerObjectLocalized)
        LoadLocalized();
}

template <class T> inline T *Cast(UObject *Source)
{
    return Source && Source->IsA(T::StaticClass()) ? (T *)Source : 0;
}

// Visits every live object.
class FObjectIterator {
public:
    ~FObjectIterator();
    operator UBOOL() { return Index < Objects->Num(); }

protected:
    FObjectIterator(INT InIndex) : Objects(&UObject::GObjObjects), Index(InIndex) {}

    TArray<UObject *> *Objects;
    INT                Index;
};

// Visits every live object of class T.
template <class T> class TObjectIterator : public FObjectIterator {
public:
    TObjectIterator();
    void operator++()
    {
        while (++Index < Objects->Num()
            && (!(*Objects)(Index) || !(*Objects)(Index)->IsA(T::StaticClass())))
            ;
    }
    T *operator->() { return static_cast<T *>((*Objects)(Index)); }
};

class ULevel;

class AActor : public UObject {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    BYTE    unk_28[0x1a4 - 0x28];
    ULevel *XLevel;                 // +0x1a4
};

class AERainVolume : public AActor {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

class UModel : public UObject {
public:
    void BuildRenderData();
};

// The array of rain volumes; its Empty frees the block at once.
class FRainVolumeArray : public FArray {
public:
    AERainVolume *&operator()(INT Index) { return static_cast<AERainVolume **>(Data)[Index]; }
    void Empty()
    {
        ArrayNum = 0;
        if (Data) {
            GMalloc->Free(Data);
            Data = 0;
            ArrayMax = 0;
        }
    }
    INT AddUniqueItem(AERainVolume *const &Item);
};

struct FPlatformInfo {
    BYTE unk_0[0x80];
    INT  unk_80;
};
extern FPlatformInfo *GPlatformInfo;

class ULevel : public UObject {
public:
    virtual void PostLoad();

    BYTE             unk_28[0x2c - 0x28];
    TArray<AActor *> Actors;        // +0x2c
    BYTE             unk_38[0x13c - 0x38];
    UModel          *Model;         // +0x13c
    BYTE             unk_140[0x1ac - 0x140];
    FPerlinNoise     Noise;         // +0x1ac
    void            *unk_39e8;      // points into the level's ALevelInfo, at +0x480
    BYTE             unk_39ec[0x4a68 - 0x39ec];
    FRainVolumeArray RainVolumes;   // +0x4a68
};

#endif
