// versus_skeletal_pose_types.h -- the skeletal mesh, its instance and the actor that shows it
//
// Layouts shared by the bone, root-motion and collision functions at 0xb4fa0 to 0xba4e0.
// Actor and pawn members carry their script names. Members named unk_<offset> cover ranges
// these functions do not touch. Mesh and instance member names are descriptive.
#ifndef VERSUS_SKELETAL_POSE_TYPES_H
#define VERSUS_SKELETAL_POSE_TYPES_H

#include "versus_build.h"
#include "unreal_object.h"

typedef __int64 SQWORD;

struct FCoords;

struct FVector {
    FLOAT X, Y, Z;

    FVector() {}
    FVector(FLOAT InX, FLOAT InY, FLOAT InZ) : X(InX), Y(InY), Z(InZ) {}
    FVector(const FVector &V) : X(V.X), Y(V.Y), Z(V.Z) {}
    FVector operator-() const { return FVector(-X, -Y, -Z); }
    FVector operator+(const FVector &V) const { return FVector(X + V.X, Y + V.Y, Z + V.Z); }
    FVector operator-(const FVector &V) const { return FVector(X - V.X, Y - V.Y, Z - V.Z); }
    FVector operator*(FLOAT Scale) const { return FVector(X * Scale, Y * Scale, Z * Scale); }
    FVector operator*(const FVector &V) const { return FVector(X * V.X, Y * V.Y, Z * V.Z); }
    FLOAT operator|(const FVector &V) const { return X * V.X + Y * V.Y + Z * V.Z; }
    FVector &operator+=(const FVector &V) { X += V.X; Y += V.Y; Z += V.Z; return *this; }
    FVector &operator-=(const FVector &V) { X -= V.X; Y -= V.Y; Z -= V.Z; return *this; }
    FLOAT SizeSquared() const { return X * X + Y * Y + Z * Z; }
    UBOOL Normalize();                                      // 0x4f7a0
    FVector SafeNormal() const;                             // 0x50d30
    FVector TransformPointBy(const FCoords &Coords) const;  // 0x40b20
    FVector TransformVectorBy(const FCoords &Coords) const;
};

struct FRotator {
    INT Pitch, Yaw, Roll;

    FRotator() {}
    FRotator(INT InPitch, INT InYaw, INT InRoll) : Pitch(InPitch), Yaw(InYaw), Roll(InRoll) {}
};

enum ESheerAxis {
    SHEER_None, SHEER_XY, SHEER_XZ, SHEER_YX, SHEER_YZ, SHEER_ZX, SHEER_ZY
};

struct FScale {
    FVector Scale;
    FLOAT SheerRate;
    BYTE SheerAxis;

    FScale(const FVector &InScale, FLOAT InSheerRate, ESheerAxis InSheerAxis)
        : Scale(InScale), SheerRate(InSheerRate), SheerAxis(InSheerAxis) {}
};

struct FQuat {
    FLOAT X, Y, Z, W;
};

struct FCoords {
    FVector Origin, XAxis, YAxis, ZAxis;

    FCoords() {}
    FCoords(const FVector &InOrigin, const FVector &InX, const FVector &InY, const FVector &InZ)
        : Origin(InOrigin), XAxis(InX), YAxis(InY), ZAxis(InZ) {}
    FCoords(const FQuat &Quat);                             // 0xc31a0
#ifdef VERSUS_COORDS_COPY_LINK
    __declspec(noinline) FCoords(const FCoords &Other)
        : Origin(Other.Origin), XAxis(Other.XAxis), YAxis(Other.YAxis), ZAxis(Other.ZAxis) {}
#else
    FCoords(const FCoords &Other);                          // 0x40890
#endif
    FCoords &operator*=(const FCoords &Coords);             // 0x40ca0
    FCoords &operator*=(const FVector &Point) { Origin -= Point; return *this; }
    FCoords &operator*=(const FRotator &Rot);               // 0x40d90
    FCoords &operator*=(const FScale &Scale);               // 0x86410
    FCoords operator*(const FCoords &Coords) const;         // 0x92d00
    FCoords operator*(const FVector &Point) const;          // 0x862a0
    FCoords operator*(const FRotator &Rot) const;           // 0x40f40
    FCoords operator*(const FScale &Scale) const;           // 0x86360
    FCoords Transpose() const;                              // 0x92c40
    FCoords ApplyPivot(const FCoords &CoordsB) const;       // 0x503c0
    FRotator OrthoRotation() const;                         // 0x50770
};

void ASMTransformPoint(const FCoords &Coords, const FVector &InVector, FVector &OutVector);
void ASMTransformVector(const FCoords &Coords, const FVector &InVector, FVector &OutVector);

inline FVector FVector::TransformVectorBy(const FCoords &Coords) const
{
    FVector Temp;
    ASMTransformVector(Coords, *this, Temp);
    return Temp;
}

struct FGlobalMath {
    FCoords UnitCoords;
    void SinCos(INT Angle, FLOAT *OutSin, FLOAT *OutCos);
};
extern FGlobalMath GMath;
extern const FVector &GMath_Zero;
extern const FVector &GMath_UnitX;

template <class T> inline T Min(const T A, const T B) { return A <= B ? A : B; }
template <class T> inline T Max(const T A, const T B) { return A >= B ? A : B; }

class FMalloc {
public:
    virtual void *Malloc(DWORD Count, const TCHAR *Tag);
    virtual void *Realloc(void *Original, DWORD Count, const TCHAR *Tag);
    virtual void Free(void *Original);
};
extern FMalloc *GMalloc;

class FArray {
public:
    void *Data;
    INT ArrayNum;
    INT ArrayMax;

    FArray() : Data(0), ArrayNum(0), ArrayMax(0) {}
    ~FArray()
    {
        if (Data) {
            GMalloc->Free(Data);
            Data = 0;
        }
        ArrayNum = ArrayMax = 0;
    }
    INT Add(INT Count, INT ElementSize);                    // 0x44e0
    void Empty(INT ElementSize, INT Slack);                 // 0x4550
    void Remove(INT Index, INT Count, INT ElementSize);     // 0x119c0
    // The slack-free form frees the block itself.
    void Empty()
    {
        ArrayNum = 0;
        if (Data) {
            GMalloc->Free(Data);
            Data = 0;
            ArrayMax = 0;
        }
    }
};

template <class T> class TArray : public FArray {
public:
    ~TArray() { Remove(0, ArrayNum); }
    T &operator()(INT i) { return ((T *)Data)[i]; }
    const T &operator()(INT i) const { return ((const T *)Data)[i]; }
    INT Num() const { return ArrayNum; }
    INT Add(INT Count = 1) { return FArray::Add(Count, sizeof(T)); }
    void Empty() { FArray::Empty(); }
    void Empty(INT Slack) { FArray::Empty(sizeof(T), Slack); }
    void Remove(INT Index, INT Count = 1)
    {
        for (INT i = Index; i < Index + Count; i++)
            (&(*this)(i))->~T();
        FArray::Remove(Index, Count, sizeof(T));
    }
};

template <class T> inline void *operator new(unsigned int, TArray<T> &Array)
{
    INT Index = Array.FArray::Add(1, sizeof(T));
    return &Array(Index);
}

class UClass : public UObject {
public:
    UClass *SuperField;
};

inline UBOOL UObject::IsA(UClass *SomeBase) const
{
    for (UClass *TempClass = Class; TempClass; TempClass = TempClass->SuperField)
        if (TempClass == SomeBase)
            return 1;
    return SomeBase == 0;
}

struct FBox { FVector Min, Max; };
struct FCheckResult;
class AActor;
class UMeshInstance;
class UMeshAnimation;
class FLevelSceneNode;
class USkeletalMeshInstance;

struct FReferenceBonePose {
    FQuat Orientation;
    FVector Position;
    FLOAT Length, XSize, YSize, ZSize;
};

// One bone of the reference skeleton: 0x40 bytes.
struct FMeshBone {
    FName Name;
    DWORD Flags;
    FReferenceBonePose BonePos;
    INT ParentIndex, NumChildren, Depth;
};

struct FNamedBone {
    FName Name;
    DWORD Flags;
    INT ParentIndex;
};

class UPrimitive : public UObject {
public:
    virtual void VirtualSlot22();
    virtual UBOOL LineCheck(FCheckResult &Result, AActor *Owner, const FVector &End,
                            const FVector &Start, const FVector &Extent, DWORD ExtraNodeFlags,
                            DWORD TraceFlags);              // 0x10f320
    virtual void SetActor(AActor *Owner);
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();

    BYTE unk_28[0x50 - 0x28];
};

class UMesh : public UPrimitive {
public:
    virtual void VirtualSlot30();
    UMeshInstance *MeshGetInstance(const AActor *Owner);    // 0xdf4e0
    UMeshInstance *DefaultInstance;
};

class ULodMesh : public UMesh {
public:
    INT InternalVersion;
    BYTE unk_58[0x74 - 0x58];
    FVector Scale;
    FVector Origin;
    FRotator RotOrigin;
    BYTE unk_98[0xf4 - 0x98];
};

class FStaticLODModel;

class USkeletalMesh : public ULodMesh {
public:
    static UClass PrivateStaticClass;
    virtual UBOOL LineCheck(FCheckResult &Result, AActor *Owner, const FVector &End,
                            const FVector &Start, const FVector &Extent, DWORD ExtraNodeFlags,
                            DWORD TraceFlags);              // 0xb5050

    BYTE unk_f4[0x19c - 0xf4];
    TArray<FMeshBone> RefSkeleton;
    INT unk_1a8;
    TArray<BYTE> LODModels;
    BYTE unk_1b8[0x1dc - 0x1b8];
    UMeshAnimation *DefaultAnim;
    UMesh *DefaultRefMesh;
    void UpdateCollisionPoints(USkeletalMesh *Mesh, USkeletalMeshInstance *Instance); // 0xb54f0

    BYTE unk_1e4[0x294 - 0x1e4];
    TArray<struct FCollisionPoint> CollisionPoints;         // +0x294
    TArray<struct FCollisionCapsule> CollisionCapsules;     // +0x2a0
    TArray<struct FCollisionSphere> CollisionSpheres;       // +0x2ac
};

struct MotionChunk {
    virtual ~MotionChunk();
    virtual void SampleTrack(INT TrackIndex, FLOAT Time, FQuat &Orientation, FVector &Position,
                             USkeletalMeshInstance *Instance, INT SampleFlags,
                             UBOOL bBackwards, UBOOL bLoop);
};
struct FBoneMap { BYTE unk_00[0xc]; INT *Map; INT Num; };

class UMeshAnimation : public UObject {
public:
    INT InternalVersion;
    TArray<FNamedBone> RefBones;
};

struct MeshAnimLinkup {
    UMeshAnimation *Anim;
    USkeletalMesh *RefMesh;
    BYTE unk_08[4];
    TArray<INT> BoneLinks;
};

struct MeshAnimChannel {
    FName unk_00;
    INT MeshAnimIndex;
    FName AnimSequence;
    FLOAT AnimRate, AnimFrame, LastFrame, TweenRate;
    INT unk_1c;
    FLOAT OrigRate;
    INT unk_24[2];
    UBOOL bAnimFinished, bAnimLoop, bNotifies;
    UBOOL bBlending;
    INT unk_3c, unk_40;
    UBOOL bAnimBackwards;
    UBOOL bNotifyDisabled;
    UBOOL bGlobalPoseCurrent;
    FLOAT CurrentAlpha, CurrentInTime, CurrentOutTime;
    FLOAT BlendTimeLeft, BlendTarget;
    FLOAT TweenProgress;
    INT StartBoneIndex;
    FLOAT CachedAnimFrame;
    FName CachedSequence;
    BYTE bMirror;
    BYTE unk_75[3];
    FName QueuedSequence;
    FLOAT QueuedRate, QueuedTween;
    UBOOL bQueuedLoop, bQueuedNotify, bQueued;
};

struct FBoneScaler {
    INT Bone;
    FName BoneName;
    FLOAT ScaleUniform;
    FCoords Coords;
};

struct FBoneControl {
    INT BoneIndex;
    FName BoneName;
    BYTE unk_08[0x44 - 0x08];
};

// The task slot 66 performs, in its last argument.
enum EGetFrameTask {
    GetFrame_Render, GetFrame_Positions, GetFrame_Bones, GetFrame_RootMotion
};

class UMeshInstance : public UPrimitive {
public:
    virtual AActor *GetActor();                             // slot 30
    virtual void VirtualSlot31();
    virtual UMesh *GetMesh();                               // slot 32
    virtual void VirtualSlot33();
    virtual void SetStatus(INT Status);                     // slot 34
    virtual INT GetStatus();                                // slot 35
    virtual void VirtualSlot36();
    virtual UBOOL PlayAnim(INT Channel, FName Sequence, FLOAT Rate, FLOAT TweenTime,
                           UBOOL bLoop, UBOOL bNotify, INT Option7, INT Option8); // slot 37
    virtual void VirtualSlot38();
    virtual INT GetAnimCount();
    virtual void *GetAnimIndexed(INT Index);
    virtual void *GetAnimNamed(FName Name);                 // slot 41
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual FLOAT AnimGetFrameCount(void *Anim);
    virtual FLOAT AnimGetRate(void *Anim);
    virtual INT AnimGetNotifyCount(void *Anim);             // slot 47
    virtual FLOAT AnimGetNotifyTime(void *Anim, INT Index); // slot 48
    virtual const TCHAR *AnimGetNotifyText(void *Anim, INT Index);
    virtual class UAnimNotify *AnimGetNotifyObject(void *Anim, INT Index); // slot 50
    virtual UBOOL IsAnimating(INT Channel);                 // slot 51
    virtual UBOOL StopAnimating();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual FName GetActiveAnimSequence(INT Channel);
    virtual FLOAT GetActiveAnimRate(INT Channel);
    virtual FLOAT GetActiveAnimFrame(INT Channel);
    virtual void SetAnimFrame(INT Channel, FLOAT Frame, INT UnitFlag);
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void GetFrame(AActor *Owner, FLevelSceneNode *SceneNode, void *Vertices, INT Stride,
                          INT &VertexCount, EGetFrameTask Task); // slot 66
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
};

#pragma pack(push, 4)
class ULodMeshInstance : public UMeshInstance {
public:
    virtual void GetMeshVerts(AActor *Owner, FVector *Out, INT Stride, INT &Count);

    AActor *Owner;                      // +0x50
    BYTE unk_54[0x5c - 0x54];
    SQWORD LastFrame;                   // +0x5c
    BYTE unk_64[0x74 - 0x64];
    INT unk_74;
};

class USkeletalMeshInstance : public ULodMeshInstance {
public:
    virtual void VirtualSlot63();
    virtual void SetActor(AActor *Owner);
    virtual void LinkupsChanged();      // slot 72
    virtual void VirtualSlot73();
    virtual void ForceBoneRefresh();
    virtual UMeshAnimation *CurrentSkelAnim(INT Channel);

    BYTE unk_78[0xa8 - 0x78];
    TArray<MeshAnimLinkup> AnimLinkups; // +0xa8
    TArray<FCoords> CachedCoords;       // +0xb4
    FCoords MeshCoords;                 // +0xc0
    BYTE unk_f0[0x100 - 0xf0];
    TArray<MeshAnimChannel> Channels;   // +0x100
    TArray<FBoneScaler> Scalers;        // +0x10c
    TArray<FBoneControl> BoneAdjustments; // +0x118
    TArray<FBoneControl> BoneDirections;  // +0x124
    BYTE unk_130[4];
    INT NotifyChannel;                  // +0x134
    TArray<FQuat> CachedOrientations;   // +0x138
    TArray<FVector> CachedPositions;    // +0x144
    TArray<FName> unk_150;              // +0x150
    BYTE unk_15c[0x170 - 0x15c];
    INT unk_170;
    BYTE unk_174[4];
    TArray<FCoords> SpaceBases;         // +0x178
    UBOOL bLockRoot;                    // +0x184
    FVector RootLocation;               // +0x188
    FRotator RootRotation;              // +0x194
    FVector OldRootLocation;            // +0x1a0
    FRotator OldRootRotation;           // +0x1ac
    FCoords MeshToWorld;                // +0x1b8
    INT bRootDirty;                     // +0x1e8
    INT unk_1ec;
    FCoords unk_1f0, unk_220, unk_250, unk_280;
    BYTE unk_2b0[0x358 - 0x2b0];
    SQWORD CollisionFrame;              // +0x358
    TArray<FVector> CollisionPoints;    // +0x360

    UBOOL ValidateAnimChannel(INT Channel);                 // 0xb5910
    FCoords GetBoneCoords(DWORD BoneIndex, UBOOL bForce);   // 0xb7b50
    UBOOL EnableChannelNotify(INT Channel, UBOOL bEnable);  // 0xb8500
    UBOOL __stdcall LockRootMotion(UBOOL bLock);            // 0xb82b0
    INT GetBoneLines(AActor *Owner, INT Unused, TArray<FVector> &Out); // 0xb8100
};
#pragma pack(pop)

typedef char FMeshBone_size[sizeof(FMeshBone) == 0x40 ? 1 : -1];
typedef char MeshAnimChannel_size[sizeof(MeshAnimChannel) == 0x90 ? 1 : -1];
typedef char ULodMesh_size[sizeof(ULodMesh) == 0xf4 ? 1 : -1];
typedef char USkeletalMesh_size[sizeof(USkeletalMesh) == 0x2b8 ? 1 : -1];
typedef char USkeletalMeshInstance_size[sizeof(USkeletalMeshInstance) == 0x36c ? 1 : -1];

// The frame counter that dates cached bones and collision points.
extern SQWORD GFrameCounter;

class AActor : public UObject {
public:
    BYTE unk_28[0x80 - 0x28];
    FVector Location;                   // +0x80
    FVector Velocity;                   // +0x8c
    BYTE unk_98[0xb0 - 0x98];
    FVector DrawScale3D;                // +0xb0
    FVector PrePivot;                   // +0xbc
    BYTE unk_c8[0xe0 - 0xc8];
    FRotator Rotation;                  // +0xe0
    BYTE unk_ec[0x23c - 0xec];
    FLOAT DrawScale;                    // +0x23c
    BYTE unk_240[0x2f8 - 0x240];
};

class APawn : public AActor {
public:
    static UClass PrivateStaticClass;

    BYTE unk_2f8[0x37c - 0x2f8];
    FVector vLocationBeforeRM;          // +0x37c
    INT rRotBeforeRM;                   // +0x388
};

#endif
