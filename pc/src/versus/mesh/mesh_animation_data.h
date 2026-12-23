// mesh_animation_data.h -- the sequences, notifications and bone tracks of an animation
// No text of the game, its scripts or its editor has these names, and a unit that uses one has to
// record it as invented:
// Unpack, FindKey, SampleTrack, SampleRootTrack, IsReady, GetOrientationKey, GetPositionKey,
// EmptyAll, GetAnimSeq, GetMovement, MergeBones.
#ifndef VERSUS_MESH_MESH_ANIMATION_DATA_H
#define VERSUS_MESH_MESH_ANIMATION_DATA_H

#include "../core/containers.h"
#include "../math/core_math.h"
#include "animation_keys.h"
#include "skeletal_mesh_records.h"
#include "../object/object.h"

class UAnimNotify;
class UMesh;
class USkeletalMeshInstance;

// 0xc bytes
struct FMeshAnimNotify {
    FLOAT        Time;                      // +0x00
    FName        Function;                  // +0x04
    UAnimNotify *NotifyObject;              // +0x08

    FMeshAnimNotify() : Time(0.f), Function(NAME_None), NotifyObject(0) {}
    ~FMeshAnimNotify() {}
    friend FArchive &operator<<(FArchive &Ar, FMeshAnimNotify &Notify);
};

// 0x2c bytes
struct FMeshAnimSeq {
    FName                   Name;           // +0x00
    TArray<FName>           Groups;         // +0x04
    INT                     StartFrame;     // +0x10
    INT                     NumFrames;      // +0x14
    FLOAT                   Rate;           // +0x18, frames per second
    TArray<FMeshAnimNotify> Notifys;        // +0x1c
    INT                     Bookmark;       // +0x28, saved since archive version 0x73

    FMeshAnimSeq();                         // 0x86170
    ~FMeshAnimSeq();                        // 0x86010
    void UpdateOldNotifies(UObject *Outer); // 0xdf5e0
    friend FArchive &operator<<(FArchive &Ar, FMeshAnimSeq &Sequence);  // 0xdf670
};

// The keys of one bone: 0x28 bytes
struct AnalogTrack {
    DWORD                        Flags;     // +0x00
    TArray<FCompressedQuatKey>   KeyQuat;   // +0x04
    TArray<FCompressedVectorKey> KeyPos;    // +0x10
    TArray<short>                KeyTime;   // +0x1c

    AnalogTrack();
    AnalogTrack(const AnalogTrack &Other);  // 0xc3c90
    ~AnalogTrack();                         // 0xc39d0
    AnalogTrack &operator=(const AnalogTrack &Other);   // 0xc3b80
    INT FindKey(FLOAT Time, INT Last);
    friend FArchive &operator<<(FArchive &Ar, AnalogTrack &Track);
};

// The interface of a movement; its virtual table at 0x3049cc has only pure slots after the
// destructor. The name is invented.
class FMotionInterface {
public:
    virtual ~FMotionInterface() {}
    virtual void SampleTrack(INT TrackIndex, FLOAT Time, FQuat &Orientation, FVector &Position,
        USkeletalMeshInstance *Instance, INT SampleFlags, UBOOL bBackwards, UBOOL bLoop) = 0;
    virtual void SampleRootTrack(FLOAT Time, FQuat &Orientation, FVector &Position,
        USkeletalMeshInstance *Instance, INT SampleFlags, UBOOL bBackwards, UBOOL bLoop) = 0;
    virtual UBOOL IsReady() = 0;
    virtual void GetOrientationKey(INT TrackIndex, INT Key, FQuat &Orientation) = 0;
    virtual void GetPositionKey(INT TrackIndex, INT Key, FVector &Position) = 0;
};

// The movement of one sequence: 0x68 bytes
struct MotionChunk : public FMotionInterface {
    FVector             RootSpeed3D;        // +0x04
    FLOAT               TrackTime;          // +0x10
    INT                 StartBone;          // +0x14
    DWORD               Flags;              // +0x18
    TArray<INT>         BoneIndices;        // +0x1c
    TArray<AnalogTrack> AnimTracks;         // +0x28
    AnalogTrack         RootTrack;          // +0x34
    TArray<AnalogTrack> ExtraTracks;        // +0x5c, name invented

    // The destructor at 0xb47c0 is the compiler's own.
    virtual void SampleTrack(INT TrackIndex, FLOAT Time, FQuat &Orientation, FVector &Position,
        USkeletalMeshInstance *Instance, INT SampleFlags, UBOOL bBackwards, UBOOL bLoop);
    virtual void SampleRootTrack(FLOAT Time, FQuat &Orientation, FVector &Position,
        USkeletalMeshInstance *Instance, INT SampleFlags, UBOOL bBackwards, UBOOL bLoop);
    virtual UBOOL IsReady();
    virtual void GetOrientationKey(INT TrackIndex, INT Key, FQuat &Orientation);
    virtual void GetPositionKey(INT TrackIndex, INT Key, FVector &Position);

    MotionChunk &operator=(const MotionChunk &Other);   // 0xc3b00
    void EmptyAll();                        // 0xc3e70
    friend FArchive &operator<<(FArchive &Ar, MotionChunk &Move);
};

// Made on first use by slot 23, with a rate of one. The name is invented.
struct FAnimationRecord;

// Engine.MeshAnimation: 0x54 bytes, virtual table 0x304960
class UMeshAnimation : public UObject {
public:
    INT                  InternalVersion;   // +0x28
    TArray<FNamedBone>   RefBones;          // +0x2c
    TArray<MotionChunk>  Moves;             // +0x38
    TArray<FMeshAnimSeq> AnimSeqs;          // +0x44
    FAnimationRecord    *unk_50;

    virtual ~UMeshAnimation();
    virtual void PostLoad();
    virtual void Serialize(FArchive &Ar);
    virtual FMeshAnimSeq *GetAnimSeq(FName Sequence);                       // slot 22
    virtual void CreateRecord();            // makes unk_50; the name is invented
    virtual MotionChunk *GetMovement(FName Sequence);
    virtual INT VirtualSlot25(INT, INT, INT, INT, INT, INT, INT, INT, INT, INT, INT, INT, INT);
    virtual void MergeBones(UMeshAnimation *Other, UMesh *Mesh);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
    static void InternalConstructor(void *Mem);
};

#endif // VERSUS_MESH_MESH_ANIMATION_DATA_H
