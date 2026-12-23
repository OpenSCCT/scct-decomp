// versus_skeletal_frame_types.h -- what posing a skeletal mesh touches
//
// The layouts agree with versus_skeletal_pose_types.h and add the members GetFrame uses.
// Actor and pawn members carry their script names. Members named unk_<offset> cover ranges
// these functions do not touch. Mesh and instance member names are descriptive.
#ifndef VERSUS_SKELETAL_FRAME_TYPES_H
#define VERSUS_SKELETAL_FRAME_TYPES_H

#include "versus_build.h"
#include "unreal_object.h"

typedef __int64 SQWORD;

extern "C" double __cdecl sqrt(double);
#pragma intrinsic(sqrt)

inline FLOAT appSqrt(FLOAT Value) { return (FLOAT)sqrt(Value); }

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
    FVector operator^(const FVector &V) const
    {
        FVector Out(Y * V.Z - Z * V.Y, Z * V.X - X * V.Z, X * V.Y - Y * V.X);
        return Out;
    }
    FVector operator*(const FVector &V) const { return FVector(X * V.X, Y * V.Y, Z * V.Z); }
    FLOAT operator|(const FVector &V) const { return X * V.X + Y * V.Y + Z * V.Z; }
    FVector &operator+=(const FVector &V) { X += V.X; Y += V.Y; Z += V.Z; return *this; }
    FVector &operator*=(FLOAT Scale) { X *= Scale; Y *= Scale; Z *= Scale; return *this; }
    FVector &operator-=(const FVector &V) { X -= V.X; Y -= V.Y; Z -= V.Z; return *this; }
    FLOAT SizeSquared() const { return X * X + Y * Y + Z * Z; }
    FLOAT Size() const { return appSqrt(X * X + Y * Y + Z * Z); } // 0x40750
    UBOOL Normalize();                                      // 0x4f7a0
    FVector SafeNormal() const;                             // 0x50d30
    FVector TransformPointBy(const FCoords &Coords) const;  // 0x40b20
    FVector TransformVectorBy(const FCoords &Coords) const;
};

struct FRotator {
    INT Pitch, Yaw, Roll;

    FRotator() {}
    FRotator(INT InPitch, INT InYaw, INT InRoll) : Pitch(InPitch), Yaw(InYaw), Roll(InRoll) {}
    FRotator operator*(FLOAT Scale) const
    {
        return FRotator((INT)(Pitch * Scale), (INT)(Yaw * Scale), (INT)(Roll * Scale));
    }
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

    FQuat() {}
    FQuat(const FCoords &Coords);                           // 0xc3030
    UBOOL Normalize();                                      // 0x4f940
};

struct FMatrix {
    FLOAT M[4][4];
};

struct FCoords {
    FVector Origin, XAxis, YAxis, ZAxis;

    FCoords() {}
    FCoords(const FVector &InOrigin, const FVector &InX, const FVector &InY, const FVector &InZ)
        : Origin(InOrigin), XAxis(InX), YAxis(InY), ZAxis(InZ) {}

    FCoords(const FCoords &Other)                           // 0x40890
        : Origin(Other.Origin), XAxis(Other.XAxis), YAxis(Other.YAxis), ZAxis(Other.ZAxis) {}
    FCoords &operator*=(const FCoords &Coords);             // 0x40ca0
    FCoords &operator*=(const FVector &Point) { Origin -= Point; return *this; }
    FCoords &operator*=(const FRotator &Rot);               // 0x40d90
    FCoords &operator/=(const FRotator &Rot);               // 0x40ff0
    FCoords &operator*=(const FScale &Scale);               // 0x86410
    FCoords operator*(const FCoords &Coords) const;         // 0x92d00
    FCoords operator*(const FVector &Point) const;          // 0x862a0
    FCoords operator*(const FRotator &Rot) const;           // 0x40f40
    FCoords operator*(const FScale &Scale) const;           // 0x86360
    FCoords operator/(const FRotator &Rot) const;           // 0x411a0
    FCoords Transpose() const;                              // 0x92c40
    FCoords ApplyPivot(const FCoords &CoordsB) const;       // 0x503c0
    FCoords Inverse() const;                                // 0x50220
    FLOAT Determinant() const;
    FCoords GetInverse() const;                             // 0x50580
    FCoords PivotInverse(const FCoords &Other) const;       // 0x50480
    FMatrix Matrix() const;                                 // 0x50830
    FRotator OrthoRotation() const;                         // 0x50770
};

// FAKEMATCH: the original is the constructor FCoords(const FQuat &) at 0xc31a0. A type of its own
// keeps its result apart from the FCoords it is copied into.
struct FQuatCoords : public FCoords {
    FQuatCoords(const FQuat &Quat);                         // 0xc31a0
};

// Hand-written x87 blocks in the original: ASMTransformVector (0x40ab0) is called here, and
// ASMTransformPoint (0x40a30) is expanded, as versus_coords_transform.h describes.
void ASMTransformVector(const FCoords &Coords, const FVector &InVector, FVector &OutVector);

__forceinline void ASMTransformPoint(const FCoords &Coords, const FVector &InVector,
                                      FVector &OutVector)
{
    __asm {
        mov esi, InVector
        mov edx, Coords
        mov edi, OutVector
        fld dword ptr [esi]
        fld dword ptr [esi + 4]
        fld dword ptr [esi + 8]
        fxch st(2)
        fsub dword ptr [edx]
        fxch
        fsub dword ptr [edx + 4]
        fxch st(2)
        fsub dword ptr [edx + 8]
        fxch
        fld st(0)
        fmul dword ptr [edx + 12]
        fld st(1)
        fmul dword ptr [edx + 24]
        fxch st(2)
        fmul dword ptr [edx + 36]
        fxch st(4)
        fld st(0)
        fmul dword ptr [edx + 16]
        fld st(1)
        fmul dword ptr [edx + 28]
        fxch st(2)
        fmul dword ptr [edx + 40]
        fxch
        faddp st(3), st(0)
        faddp st(5), st(0)
        faddp st(2), st(0)
        fxch st(2)
        fld st(0)
        fmul dword ptr [edx + 20]
        fld st(1)
        fmul dword ptr [edx + 32]
        fxch st(2)
        fmul dword ptr [edx + 44]
        fxch
        faddp st(4), st(0)
        faddp st(4), st(0)
        faddp st(1), st(0)
        fxch
        fstp dword ptr [edi]
        fstp dword ptr [edi + 4]
        fstp dword ptr [edi + 8]
    }
}

__forceinline FVector FVector::TransformPointBy(const FCoords &Coords) const
{
    FVector Temp;
    ASMTransformPoint(Coords, *this, Temp);
    return Temp;
}

inline FVector FVector::TransformVectorBy(const FCoords &Coords) const
{
    FVector Temp;
    ASMTransformVector(Coords, *this, Temp);
    return Temp;
}

// The coordinate system of a quaternion (0xc31a0): an inline function that stays out of line. The
// body follows the recorded unit in versus_vd5_item_0144.cpp.
inline FQuatCoords::FQuatCoords(const FQuat &Quat)
{
    FLOAT wx, wy, wz, xx, yy, yz, xy, xz, zz, x2, y2, z2;
    x2 = Quat.X + Quat.X; y2 = Quat.Y + Quat.Y; z2 = Quat.Z + Quat.Z;
    xx = Quat.X * x2; xy = Quat.X * y2; xz = Quat.X * z2;
    yy = Quat.Y * y2; yz = Quat.Y * z2; zz = Quat.Z * z2;
    wx = Quat.W * x2; wy = Quat.W * y2; wz = Quat.W * z2;
    Origin.X = 0.0f;
    Origin.Y = 0.0f;
    Origin.Z = 0.0f;
    XAxis.X = 1.0f - (yy + zz);
    XAxis.Y = xy - wz;
    XAxis.Z = xz + wy;
    YAxis.X = xy + wz;
    YAxis.Y = 1.0f - (xx + zz);
    YAxis.Z = yz - wx;
    ZAxis.X = xz - wy;
    ZAxis.Y = yz + wx;
    ZAxis.Z = 1.0f - (xx + yy);
}

// A vector given by its components along the axes of Coords.
inline FVector AlongAxes(const FVector &V, const FCoords &Coords)
{
    return FVector(V.X * Coords.XAxis.X + V.Y * Coords.YAxis.X + V.Z * Coords.ZAxis.X,
                   V.X * Coords.XAxis.Y + V.Y * Coords.YAxis.Y + V.Z * Coords.ZAxis.Y,
                   V.X * Coords.XAxis.Z + V.Y * Coords.YAxis.Z + V.Z * Coords.ZAxis.Z);
}

// A bone in the frame of its parent.
__forceinline FCoords LocalBone(const FCoords &Bone, const FCoords &Parent)
{
    FCoords Turned = Bone.Transpose();
    FVector XAxis = AlongAxes(Turned.XAxis, Parent);
    FVector YAxis = AlongAxes(Turned.YAxis, Parent);
    FVector ZAxis = AlongAxes(Turned.ZAxis, Parent);
    FVector Offset = Bone.Origin - Parent.Origin;
    FCoords Local(AlongAxes(Offset, Parent), XAxis, YAxis, ZAxis);
    return Local;
}

struct FGlobalMath {
    FCoords UnitCoords;
    BYTE unk_30[0xb4 - 0x30];
    const FVector &UnitX;
    const FVector &UnitY;
    const FVector &UnitZ;
    const FVector &Zero;
    void SinCos(INT Angle, FLOAT *OutSin, FLOAT *OutCos);
};
extern FGlobalMath GMath;

template <class T> inline T Min(const T A, const T B) { return A <= B ? A : B; }
template <class T> inline T Max(const T A, const T B) { return A >= B ? A : B; }

class FMalloc {
public:
    virtual void *Malloc(DWORD Count, const TCHAR *Tag);
    virtual void *Realloc(void *Original, DWORD Count, const TCHAR *Tag);
    virtual void Free(void *Original);
};
extern FMalloc *GMalloc;

inline void *appMalloc(DWORD Count, const TCHAR *Tag) { return GMalloc->Malloc(Count, Tag); }
inline void *appRealloc(void *Original, DWORD Count, const TCHAR *Tag)
{
    return GMalloc->Realloc(Original, Count, Tag);
}
inline void appFree(void *Original) { GMalloc->Free(Original); }

#include "versus_app_memzero.h"

class FArray {
public:
    void *Data;
    INT ArrayNum;
    INT ArrayMax;

    INT Num() const { return ArrayNum; }
    FArray() : Data(0), ArrayNum(0), ArrayMax(0) {}
    ~FArray()
    {
        if (Data) {
            appFree(Data);
            Data = 0;
        }
        ArrayNum = ArrayMax = 0;
    }
    void Realloc(INT ElementSize)
    {
        Data = appRealloc(Data, ArrayMax * ElementSize, L"FArray");
    }
    INT Add(INT Count, INT ElementSize)                    // 0x44e0
    {
        INT Index = ArrayNum;
        if ((ArrayNum += Count) > ArrayMax) {
            ArrayMax = ArrayNum + 3 * ArrayNum / 8 + 32;
            if (!Data)
                Data = GMalloc->Malloc(ArrayMax * ElementSize, L"FArray::Add");
            else
                Realloc(ElementSize);
        }
        return Index;
    }
    INT AddZeroed(INT ElementSize, INT Count)              // 0x15400
    {
        INT Index = Add(Count, ElementSize);
        appMemzero((BYTE *)Data + Index * ElementSize, Count * ElementSize);
        return Index;
    }
    void Empty(INT ElementSize, INT Slack)                 // 0x4550
    {
        ArrayNum = 0;
        if (Slack) {
            if (ArrayMax != Slack) {
                ArrayMax = Slack;
                if (!Data)
                    Data = GMalloc->Malloc(ElementSize * Slack, L"FArray::Empty");
                else
                    Realloc(ElementSize);
            }
        } else if (Data) {
            appFree(Data);
            Data = 0;
            ArrayMax = 0;
        }
    }
    void Remove(INT Index, INT Count, INT ElementSize);     // 0x119c0
};

// FAKEMATCH: the original is a check that the shipped editor's copy performs. How this build
// compiled it out is not established; the dead call stands for it, and the bytes need it.
void FailCheck(const char *Expression, const char *File, INT Line);
#define check(Expression) \
    { if (0) { if (!(Expression)) FailCheck(#Expression, __FILE__, __LINE__); } }

template <class T> class TArray : public FArray {
public:
    TArray() {}
    ~TArray() { Remove(0, Num()); }
    T &operator()(INT i) { return ((T *)Data)[i]; }
    const T &operator()(INT i) const { return ((const T *)Data)[i]; }
    // FAKEMATCH: the original is the call operator above at every site; this spelling only adds
    // one use of the index, which GetFrame needs for its register order.
    T &Item(INT i)
    {
        T *Items = (T *)Data;
        return Items[i];
    }
    INT Num() const { return FArray::Num(); }
    INT Add(INT Count = 1) { return FArray::Add(Count, sizeof(T)); }
    INT AddZeroed(INT Count = 1) { return FArray::AddZeroed(sizeof(T), Count); }
    void Shrink();
    void Empty(INT Slack = 0)
    {
        for (INT i = 0; i < ArrayNum; i++)
            (&(*this)(i))->~T();
        FArray::Empty(sizeof(T), Slack);
    }
    void Remove(INT Index, INT Count = 1)
    {
        check(Index >= 0);
        check(Index <= ArrayNum);
        check(Index + Count <= ArrayNum);
        FArray::Remove(Index, Count, sizeof(T));
    }
};

template <class T> void TArray<T>::Shrink()
{
    if (ArrayMax != ArrayNum) {
        ArrayMax = ArrayNum;
        Realloc(sizeof(T));
    }
}

template <class T> inline void *operator new(unsigned int, TArray<T> &Array)
{
    INT Index = Array.FArray::Add(1, sizeof(T));
    return &Array(Index);
}

// An array without slack: 8 bytes. The name is the one in its allocation tags.
class FSArray {
public:
    void *Data;
    INT ArrayNum;
    INT Num() const { return ArrayNum; }
    void Realloc(INT ElementSize)
    {
        Data = GMalloc->Realloc(Data, ArrayNum * ElementSize, L"FSArray");
    }
    INT Add(INT Count, INT ElementSize)
    {
        INT Index = ArrayNum;
        ArrayNum += Count;
        if (Data == 0) {
            INT Size = ArrayNum * ElementSize;
            Data = Size > 0 ? appMalloc(Size, L"FSArray::Add") : 0;
        } else
            Realloc(ElementSize);
        return Index;
    }
};
template <class T> class TSimpleArray : public FSArray {
public:
    T &operator()(INT i) { return ((T *)Data)[i]; }
    INT Num() const { return FSArray::Num(); }
    INT Add(INT Count = 1) { return FSArray::Add(Count, sizeof(T)); }
};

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
    UBOOL IsA(UClass *SomeBase) const;                      // UObject's, out of line (0x4bc0)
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
    TSimpleArray<FCoords> InverseReferencePose;             // +0x2b8
};

struct MotionChunk {
    virtual ~MotionChunk();
    virtual void SampleTrack(INT TrackIndex, FLOAT Time, FQuat &Orientation, FVector &Position,
                             USkeletalMeshInstance *Instance, INT SampleFlags,
                             UBOOL bBackwards, UBOOL bLoop);
    virtual void SampleRootTrack(FLOAT Time, FQuat &Orientation, FVector &Position,
                                 USkeletalMeshInstance *Instance, INT SampleFlags,
                                 UBOOL bBackwards, UBOOL bLoop);
    virtual UBOOL IsReady();
    virtual void GetOrientationKey(INT TrackIndex, INT Key, FQuat &Orientation);
    virtual void GetPositionKey(INT TrackIndex, INT Key, FVector &Position);

    BYTE unk_04[0x10 - 0x04];
    FLOAT TrackTime;
    BYTE unk_14[0x48 - 0x14];
    INT NumRootKeys;
};

struct FMeshAnimSeq {
    BYTE unk_00[0x14];
    INT NumFrames;
};

class UMeshAnimation : public UObject {
public:
    virtual struct FMeshAnimSeq *GetAnimSeq(FName Sequence); // slot 22
    virtual void VirtualSlot23();
    virtual MotionChunk *GetMovement(FName Sequence);       // slot 24

    INT InternalVersion;
    TArray<FNamedBone> RefBones;
};

struct MeshAnimLinkup {
    UMeshAnimation *Anim;
    USkeletalMesh *RefMesh;
    BYTE unk_08[4];
    TArray<INT> BoneLinks;

    // Name invented.
    INT __cdecl Build(USkeletalMesh *Mesh, USkeletalMesh *RefMesh); // 0xb6240
};

struct MeshAnimChannel {
    FName unk_00;
    INT MeshAnimIndex;
    FName AnimSequence;
    FLOAT AnimRate, AnimFrame, LastFrame, TweenRate;
    FLOAT RateAfterTween;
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
    FRotator Turn;
    FVector Trans;
    INT Space;
    FLOAT RotationAlpha, TranslationAlpha;
    FLOAT RotationFadeIn, TranslationFadeIn, RotationFadeOut, TranslationFadeOut;
    UBOOL bTranslationFading, bRotationFading;
};

// The task slot 66 performs, in its last argument.
enum EGetFrameTask {
    GetFrame_Render, GetFrame_Positions, GetFrame_Bones, GetFrame_RootMotion
};

class UAnimNotify : public UObject {
public:
    virtual void Notify(UMeshInstance *Instance, AActor *Owner); // slot 22
    UBOOL IsA(UClass *SomeBase) const;                      // UObject's, out of line (0x4bc0)
};

class UAnimNotify_Script : public UAnimNotify {
public:
    static UClass PrivateStaticClass;
};

class UMeshInstance : public UPrimitive {
public:
    virtual AActor *GetActor();                             // slot 30
    virtual void VirtualSlot31();
    virtual UMesh *GetMesh();                               // slot 32
    virtual void VirtualSlot33();
    virtual void SetStatus(INT Status);                     // slot 34
    virtual INT GetStatus();                                // slot 35
    virtual UBOOL UpdateAnimation(FLOAT DeltaSeconds);      // slot 36
    virtual UBOOL PlayAnim(INT Channel, FName Sequence, FLOAT Rate, FLOAT TweenTime,
                           UBOOL bLoop, UBOOL bBackwards, UBOOL bKeepFrame, INT Mirror); // slot 37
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
    FLOAT LastFrameTime;                // +0x64
    BYTE unk_68[0x74 - 0x68];
    INT unk_74;
};

class USkeletalMeshInstance : public ULodMeshInstance {
public:
    virtual void VirtualSlot63();
    virtual void SetActor(AActor *Owner);
    virtual void GetFrame(AActor *Owner, FLevelSceneNode *SceneNode, void *Vertices, INT Stride,
                          INT &VertexCount, EGetFrameTask Task); // 0xba4f0
    virtual void LinkupsChanged();      // slot 72
    virtual UMeshAnimation *FindAnimForSequence(FName Sequence); // slot 73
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
    INT ScriptNotifyChannel;            // +0x130, the channel whose notify runs
    INT NotifyChannel;                  // +0x134
    TArray<FQuat> CachedOrientations;   // +0x138
    TArray<FVector> CachedPositions;    // +0x144
    TArray<FName> unk_150;              // +0x150
    BYTE unk_15c[0x16c - 0x15c];
    INT unk_16c;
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
    FCoords unk_2b0;
    BYTE unk_2e0[0x308 - 0x2e0];
    FLOAT LastDeltaSeconds;             // +0x308
    BYTE unk_30c[0x32c - 0x30c];
    FVector unk_32c, unk_338, unk_344;
    BYTE unk_350[0x358 - 0x350];
    SQWORD CollisionFrame;              // +0x358
    TArray<FVector> CollisionPoints;    // +0x360

    UBOOL ValidateAnimChannel(INT Channel);                 // 0xb5910
    FCoords GetBoneCoords(DWORD BoneIndex, UBOOL bForce);   // 0xb7b50
    UBOOL EnableChannelNotify(INT Channel, UBOOL bEnable);  // 0xb8500
    virtual UBOOL UpdateAnimation(FLOAT DeltaSeconds);      // 0xb7420
    virtual UBOOL PlayAnim(INT Channel, FName Sequence, FLOAT Rate, FLOAT TweenTime,
                           UBOOL bLoop, UBOOL bBackwards, UBOOL bKeepFrame, INT Mirror); // 0xb6320
    void __stdcall UpdateAimAngles();                       // 0xbe8a0
    UBOOL ApplyBlendParams(INT Stage, FLOAT Alpha, FLOAT InTime, FLOAT OutTime, FName Bone,
                           UBOOL bGlobal);                  // 0xb6de0
    void BlendToAlpha(INT Channel, FLOAT Target, FLOAT Seconds); // 0xc03c0
    UBOOL __stdcall LockRootMotion(UBOOL bLock);            // 0xb82b0
    void __stdcall UpdateRootMotion(AActor *Owner, BYTE bLocked); // 0xb9c40
    void ApplyBoneRotations(INT Bone);                      // 0xbe620
    INT GetBoneLines(AActor *Owner, INT Unused, TArray<FVector> &Out); // 0xb8100
};
#pragma pack(pop)

typedef char MotionChunk_size[sizeof(MotionChunk) == 0x4c ? 1 : -1];
typedef char FMeshBone_size[sizeof(FMeshBone) == 0x40 ? 1 : -1];
typedef char MeshAnimChannel_size[sizeof(MeshAnimChannel) == 0x90 ? 1 : -1];
typedef char ULodMesh_size[sizeof(ULodMesh) == 0xf4 ? 1 : -1];
typedef char USkeletalMesh_size[sizeof(USkeletalMesh) == 0x2c0 ? 1 : -1];
typedef char USkeletalMeshInstance_size[sizeof(USkeletalMeshInstance) == 0x36c ? 1 : -1];

// The frame counter that dates cached bones and collision points.
extern SQWORD GFrameCounter;

struct FAnimRep {
    FName AnimSequence;
    BYTE bAnimLoop, AnimRate, AnimFrame, TweenRate;
};

enum EPhysics {
    PHYS_None, PHYS_Walking, PHYS_Falling, PHYS_Rotating, PHYS_Projectile, PHYS_RootMotion
};
enum EDrawType { DT_None, DT_Sprite, DT_Mesh };

class AActor : public UObject {
public:
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void AnimEnd(INT Channel);  // slot 48
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void VirtualSlot73();
    virtual void VirtualSlot74();
    virtual void VirtualSlot75();
    virtual void VirtualSlot76();

    BYTE unk_28[0x80 - 0x28];
    FVector Location;                   // +0x80
    FVector Velocity;                   // +0x8c
    BYTE unk_98[0xb0 - 0x98];
    FVector DrawScale3D;                // +0xb0
    FVector PrePivot;                   // +0xbc
    BYTE unk_c8[0xe0 - 0xc8];
    FRotator Rotation;                  // +0xe0
    BYTE unk_ec[0x104 - 0xec];
    AActor *Owner;                      // +0x104
    BYTE unk_108[0x1bc - 0x108];
    UMesh *Mesh;                        // +0x1bc
    BYTE unk_1c0[0x1d4 - 0x1c0];
    UMeshInstance *MeshInstance;        // +0x1d4
    BYTE unk_1d8[0x23c - 0x1d8];
    FLOAT DrawScale;                    // +0x23c
    BYTE unk_240[0x2a8 - 0x240];
    FAnimRep SimAnim;                   // +0x2a8
    BYTE unk_2b0[0x2d8 - 0x2b0];
    BYTE Physics;                       // +0x2d8
    BYTE DrawType;                      // +0x2d9
    BYTE unk_2da[0x2e8 - 0x2da];
    DWORD Flags_2e8;
    DWORD bNetTemporary : 1;            // +0x2ec
    DWORD bOnlyRelevantToOwner : 1;
    DWORD bNetDirty : 1;
    DWORD unk_2ec_3 : 7;
    DWORD bReplicateAnimations : 1;
    DWORD unk_2ec_11 : 21;
    DWORD bGameRelevant : 1;            // +0x2f0
    DWORD bCollideWhenPlacing : 1;
    DWORD bTravel : 1;
    DWORD bMovable : 1;
    DWORD unk_2f0_4 : 3;
    DWORD bAnimByOwner : 1;
    DWORD bOwnerNoSee : 1;
    DWORD unk_2f0_9 : 23;
    DWORD Flags_2f4;

    inline UBOOL IsAnimating(INT Channel); // 0x8ef00
    void ReplicateAnim(INT Channel, FName Sequence, FLOAT Rate, FLOAT Frame, FLOAT TweenRate,
                       FLOAT Last, UBOOL bLooping);         // 0x8ecc0
};

inline UBOOL AActor::IsAnimating(INT Channel)
{
    if (DrawType == DT_Mesh && Mesh) {
        Mesh->MeshGetInstance(this);
        return MeshInstance->IsAnimating(Channel);
    }
    return 0;
}

class APawn : public AActor {
public:
    static UClass PrivateStaticClass;

    BYTE unk_2f8[0x37c - 0x2f8];
    FVector vLocationBeforeRM;          // +0x37c
    INT rRotBeforeRM;                   // +0x388
    BYTE unk_38c[0x448 - 0x38c];
    TArray<INT> MirrorBones;            // +0x448
};

#endif
