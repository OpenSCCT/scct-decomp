// versus_skeletal_archive_types.h -- the classes whose archives the skeletal package serializes
#ifndef VERSUS_SKELETAL_ARCHIVE_TYPES_H
#define VERSUS_SKELETAL_ARCHIVE_TYPES_H

#include "versus_build.h"
#include "unreal_name.h"
#include "unreal_math.h"
#include "versus_static_mesh_arrays.h"
#include "versus_lazy_archive.h"
#include "versus_mesh_animation_channels.h"

// The object vtable prefix used by this archive includes Serialize at slot 10.
class FUnknown
{
public:
    virtual DWORD __stdcall QueryInterface(const struct FGuid &, void **);
    virtual DWORD __stdcall AddRef();
    virtual DWORD __stdcall Release();
};

class UObject : public FUnknown
{
public:
    virtual ~UObject();
    virtual void ProcessEvent(class UFunction *, void *, void *);
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual void VirtualSlot7();
    virtual void VirtualSlot8();
    virtual void Destroy();
    virtual void Serialize(FArchive &Ar);

    INT Index;
    BYTE unk_08[4];
    class FStateFrame *StateFrame;
    BYTE unk_10[12];
    DWORD ObjectFlags;
    FName Name;
    class UClass *Class;
};

struct FBox
{
    FVector Min, Max;
};

struct FSphere
{
    FVector Center;
    FLOAT Radius;
};

FArchive &operator<<(FArchive &Ar, FBox &Bound);            // 0x860d0
FArchive &operator<<(FArchive &Ar, FSphere &Sphere);        // 0x86060

class UPrimitive : public UObject
{
public:
    virtual void Serialize(FArchive &Ar)
    {
        UObject::Serialize(Ar);
        Ar << BoundingBox << BoundingSphere;
    }
    FBox BoundingBox;
    FSphere BoundingSphere;
};

class UMeshInstance : public UPrimitive {};

#pragma pack(push, 4)
class ULodMeshInstance : public UMeshInstance
{
public:
    BYTE unk_50[0x5c - 0x50];
    unsigned __int64 LastFrame;
    FLOAT LastAnimFrame;
    BYTE unk_68[0x74 - 0x68];
    INT unk_74;
};

struct MeshAnimLinkup;
class USkeletalMeshInstance : public ULodMeshInstance
{
public:
    virtual void Serialize(FArchive &Ar);

    BYTE unk_78[0xa8 - 0x78];
    TArray<MeshAnimLinkup> AnimLinkups;
    TArray<FCoords> CachedCoords;
    FCoords MeshCoords;
    INT unk_f0, unk_f4;
    BYTE unk_f8[8];
    TArray<MeshAnimChannel> Blends;
    TArray<FBoneScaler> Scalers;
    TArray<FBoneControl> BoneAdjustments, BoneDirections;
    BYTE unk_130[8];
    TArray<FQuat> CachedOrientations;
    TArray<FVector> CachedPositions;
    TArray<DWORD> unk_150;
};
#pragma pack(pop)

typedef char UObjectSize[sizeof(UObject) == 0x28 ? 1 : -1];
typedef char UPrimitiveSize[sizeof(UPrimitive) == 0x50 ? 1 : -1];
typedef char UMeshInstanceSize[sizeof(UMeshInstance) == 0x50 ? 1 : -1];
typedef char ULodMeshInstanceSize[sizeof(ULodMeshInstance) == 0x78 ? 1 : -1];
typedef char MeshAnimChannelSize[sizeof(MeshAnimChannel) == 0x90 ? 1 : -1];
typedef char FBoneControlSize[sizeof(FBoneControl) == 0x44 ? 1 : -1];

// The array serializers: 0xc1e60 for MeshAnimChannel, 0xc1f20 for FBoneScaler, 0xc2040 for
// FBoneControl, 0xc2830 for FQuat, 0x86bb0 for FVector, 0xc3280 for DWORD, 0xc14e0 for FCoords.
template <class T> FArchive &operator<<(FArchive &Ar, TArray<T> &Array);

#endif
