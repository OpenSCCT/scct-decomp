// script_object_types.h -- names, objects, fields and classes, as the actor headers need them
#ifndef VERSUS_OBJECT_SCRIPT_OBJECT_TYPES_H
#define VERSUS_OBJECT_SCRIPT_OBJECT_TYPES_H

#include "../build.h"
#include "../../unreal_types.h"
#include "../../unreal_math.h"
#include "../../unreal_containers.h"
#include "../core/unknown.h"
#include "../core/name.h"
#include "field.h"

struct FBox {
    FVector Min;
    FVector Max;
};

struct FMatrix {
    FMatrix operator*(const FMatrix &Other) const;

    FLOAT M[4][4];
};

struct FPointRegion {
    class AZoneInfo *Zone;
    INT iLeaf;
    INT ZoneNumber;
};

class FArchive;
class FOutputDevice;
class UClass;
class UFunction;
class UProperty;
class UPackageMap;
class UActorChannel;
struct FFrame;
struct FGuid;
struct FPropertyRetirement;

#pragma pack(push, 4)
struct FStateFrame {
    BYTE unk_0[0x1c];
    unsigned __int64 ProbeMask;
};

// UObject::IsProbing
inline UBOOL UObject::IsProbing(FName ProbeName) const
{
    return ProbeName.GetIndex() < 300 || ProbeName.GetIndex() >= 364 || !StateFrame
        || (StateFrame->ProbeMask
            & ((unsigned __int64)1 << (ProbeName.GetIndex() - 300)));
}
#pragma pack(pop)

// Core.Class: 0x114 bytes
class UClass : public UField {
public:
    BYTE unk_30[0xac - 0x30];
    TArray<BYTE> Defaults;
    BYTE unk_b8[0x104 - 0xb8];
    void (*ClassConstructor)(void *Memory);     // +0x104
    BYTE unk_108[0x114 - 0x108];
};

#include "property_core.h"

#endif
