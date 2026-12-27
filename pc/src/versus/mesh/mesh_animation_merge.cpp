// mesh_animation_merge.cpp -- fitting an animation set to the skeleton of another one
#include "../core/array_empty_all_plain.h"
#include "../core/array_copy_plain.h"
#include "../build.h"
#include "../object/object_unmerged.h"
#include "../core/app_memzero.h"
#include "../core/memory_allocator.h"
#include "../math/core_math.h"
#include "../core/output_device.h"
#include "../core/containers.h"
#include "../core/array_free.h"
#include "../core/array_realloc.h"
#include "../core/array_construct.h"
#include "../core/array_add.h"
#include "../core/array_empty_all.h"
#include "../core/array_new.h"
#include "../core/array_copy.h"
#include "../core/array_destroy.h"
#include "../core/array_remove.h"
#include "mesh_animation_data.h"
#include "../object/uclass.h"

template<class T> inline INT TArray<T>::AddItem(const T &Item)
{
    INT Index = FArray::Add(1, sizeof(T));
    (*this)(Index) = Item;
    return Index;
}

class FOutputDevice;

inline void *operator new(unsigned int, void *Memory) { return Memory; }
inline void operator delete(void *, void *) {}

// FAKEMATCH: the original is FArray::Add. This second name stands where the link calls it (0x44e0).
class FArrayCalled : public FArray {
public:
    INT AddCalled(INT Count, INT ElementSize);
};

// FAKEMATCH: the original is AddZeroed, which the link expands at two sites and calls at two.
template<class T> __forceinline INT AddCleared(TArray<T> &Array, INT Count)
{
    INT Index = Array.Add(Count);
    appMemzero(&Array(Index), Count * sizeof(T));
    return Index;
}

class AActor;
class UMesh;

UObject *StaticAllocateObject(UClass *Class, UObject *Outer, FName Name, DWORD Flags,
                              UObject *Template, FOutputDevice *Error, UObject *Root,
                              UObject *Unknown);            // RVA 0x1d380

class UMeshInstance : public UObject {
public:
    static UClass PrivateStaticClass;

    virtual void PointCheck();
    virtual void LineCheck();
    virtual void VirtualSlot24();
    virtual void GetRenderBoundingSphere();
    virtual void GetCollisionBoundingBox();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void SetActor(AActor *Actor);                   // slot 31
    virtual UMesh *GetMesh();
    virtual void SetMesh(UMesh *Mesh);                      // slot 33
};

inline UObject *UObject::StaticConstructObject(UClass *Class, UObject *Outer, FName Name, DWORD Flags,
    UObject *Template, FOutputDevice *Error, UObject *SubobjectRoot)
{
    UObject *Object = StaticAllocateObject(Class, Outer, Name, Flags, Template, Error, 0, SubobjectRoot);
    if (Object)
        Class->ClassConstructor(Object);
    return Object;
}

class USkeletalMeshInstance : public UMeshInstance {
public:
    INT FindAnimIndex(FName Name);                          // RVA 0xb57b0
};

class UMesh : public UObject {
public:
    virtual void PointCheck();
    virtual void LineCheck();
    virtual void GetRenderBoundingBox();
    virtual void GetRenderBoundingSphere();
    virtual void GetCollisionBoundingBox();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual UClass *MeshGetInstanceClass();                 // slot 30

    BYTE unk_28[0x50 - 0x28];
    UMeshInstance *DefaultInstance;
    BYTE unk_54[0x19c - 0x54];
    TArray<FMeshBone> RefSkeleton;

    // The instance every actor shares.
    UMeshInstance *MeshGetDefaultInstance()
    {
        if (DefaultInstance)
            return DefaultInstance;
        UMeshInstance **Instance = &DefaultInstance;
        UClass *Class = MeshGetInstanceClass();
        if (!Class)
            Class = &UMeshInstance::PrivateStaticClass;
        // FAKEMATCH: the original passes *(UObject **)&Class->Defaults. Only this load of the pointer gives the
        // operand order of one instruction at 0xb3d3f.
        *Instance = (UMeshInstance *)UObject::StaticConstructObject(Class, GetOuter(),
            NAME_None, 0x84004, *(UObject **)&Class->Defaults, GError);
        (*Instance)->SetMesh(this);
        (*Instance)->SetActor(0);
        return *Instance;
    }
};

inline AnalogTrack::AnalogTrack() {}

// The two elements here with a destructor of their own.
template<> inline void TArray<MotionChunk>::Empty()
{
    for (INT i = 0; i < ArrayNum; i++)
        (&(*this)(i))->~MotionChunk();
    FArray::Empty();
}
template<> inline void TArray<AnalogTrack>::Empty()
{
    for (INT i = 0; i < ArrayNum; i++)
        (&(*this)(i))->~AnalogTrack();
    FArray::Empty();
}

// UMeshAnimation::MergeBones
void UMeshAnimation::MergeBones(UMeshAnimation *Other, UMesh *Mesh)
{
    UBOOL bDifferent = 0;
    if (!Other)
        return;
    if (Other->RefBones.Num() != RefBones.Num())
        bDifferent = 1;

    TArray<INT> BoneMap;
    BoneMap.AddZeroed(Other->RefBones.Num());
    INT NumMatched = 0;
    for (INT i = 0; i < BoneMap.Num(); i++) {
        BoneMap(i) = -1;
        for (INT j = 0; j < RefBones.Num(); j++) {
            if (Other->RefBones(i).Name == RefBones(j).Name) {
                BoneMap(i) = j;
                NumMatched++;
                if (i != j)
                    bDifferent = 1;
            }
        }
    }
    if (NumMatched == RefBones.Num() && !bDifferent)
        return;

    TArray<MotionChunk> NewMoves;
    NewMoves.AddZeroed(Moves.Num());
    for (INT MoveIndex = 0; MoveIndex < Moves.Num(); MoveIndex++) {
        MotionChunk &Move = NewMoves(MoveIndex);
        new(&Move) MotionChunk;
        AddCleared(Move.AnimTracks, BoneMap.Num());
        Move.RootSpeed3D = Moves(MoveIndex).RootSpeed3D;
        Move.StartBone = Moves(MoveIndex).StartBone;
        Move.TrackTime = Moves(MoveIndex).TrackTime;
        Move.Flags = Moves(MoveIndex).Flags;
        for (INT Track = 0; Track < Move.AnimTracks.Num(); Track++) {
            INT Old = BoneMap(Track);
            if (Old < 0) {
                FVector Position;
                FQuat Orientation(0.0f, 0.0f, 0.0f, 0.0f);
                Position.X = GMath_Zero.Vector->X;
                Position.Y = GMath_Zero.Vector->Y;
                Position.Z = GMath_Zero.Vector->Z;
                if (Mesh) {
                    USkeletalMeshInstance *Instance =
                        (USkeletalMeshInstance *)Mesh->MeshGetDefaultInstance();
                    INT Bone = Instance->FindAnimIndex(Other->RefBones(Track).Name);
                    if (Bone > 0) {
                        Orientation = Mesh->RefSkeleton(Bone).BonePos.Orientation;
                        Position = Mesh->RefSkeleton(Bone).BonePos.Position;
                    }
                }
                Move.AnimTracks(Track).KeyQuat.AddItem(FCompressedQuatKey(Orientation));
                Move.AnimTracks(Track).KeyPos.AddItem(FCompressedVectorKey(Position));
                Move.AnimTracks(Track).KeyTime.AddItem(0);
            } else {
                for (INT Key = 0; Key < Moves(MoveIndex).AnimTracks(Old).KeyQuat.Num(); Key++)
                    Move.AnimTracks(Track).KeyQuat.AddItem(
                        Moves(MoveIndex).AnimTracks(Old).KeyQuat(Key));
                for (INT PosKey = 0; PosKey < Moves(MoveIndex).AnimTracks(Old).KeyPos.Num();
                     PosKey++)
                    Move.AnimTracks(Track).KeyPos.AddItem(
                        Moves(MoveIndex).AnimTracks(Old).KeyPos(PosKey));
                for (INT Time = 0; Time < Moves(MoveIndex).AnimTracks(Old).KeyTime.Num(); Time++)
                    Move.AnimTracks(Track).KeyTime.AddItem(
                        Moves(MoveIndex).AnimTracks(Old).KeyTime(Time));
            }
            Move.RootTrack.KeyQuat.Empty();
            Move.RootTrack.KeyPos.Empty();
            Move.RootTrack.KeyTime.Empty();
            for (INT RootKey = 0; RootKey < Moves(MoveIndex).RootTrack.KeyQuat.Num(); RootKey++)
                Move.RootTrack.KeyQuat.AddItem(Moves(MoveIndex).RootTrack.KeyQuat(RootKey));
            for (INT RootPos = 0; RootPos < Moves(MoveIndex).RootTrack.KeyPos.Num(); RootPos++)
                Move.RootTrack.KeyPos.AddItem(Moves(MoveIndex).RootTrack.KeyPos(RootPos));
            for (INT RootTime = 0; RootTime < Moves(MoveIndex).RootTrack.KeyTime.Num(); RootTime++)
                Move.RootTrack.KeyTime.AddItem(Moves(MoveIndex).RootTrack.KeyTime(RootTime));
        }
    }

    RefBones.Empty();
    RefBones.Add(Other->RefBones.Num());
    for (INT BoneIndex = 0; BoneIndex < Other->RefBones.Num(); BoneIndex++)
        RefBones(BoneIndex) = Other->RefBones(BoneIndex);

    if (NewMoves.Num() > 0) {
        for (INT OldMove = 0; OldMove < Moves.Num(); OldMove++)
            Moves(OldMove).EmptyAll();
        Moves.Empty();
        AddCleared(Moves, NewMoves.Num());
        for (INT Made = 0; Made < NewMoves.Num(); Made++)
            new(&Moves(Made)) MotionChunk;
        for (INT Copied = 0; Copied < NewMoves.Num(); Copied++) {
            Moves(Copied) = NewMoves(Copied);
            NewMoves(Copied).EmptyAll();
            Moves(Copied).BoneIndices.Empty();
            Moves(Copied).BoneIndices.Add(RefBones.Num());
            for (INT Slot = 0; Slot < RefBones.Num(); Slot++)
                Moves(Copied).BoneIndices(Slot) = Slot;
        }
    }
}

// Scaffolding for the link, not part of the unit. The link takes the registers these functions
// pass their arguments in, and what they change, from their bodies.
void Escape(void *);
void *appMemcpy(void *Dest, const void *Source, INT Count);
extern "C" void *__cdecl memmove(void *Dest, const void *Source, unsigned int Count);

INT FArray::AddZeroed(INT ElementSize, INT Count)
{
    INT Index = Add(Count, ElementSize);
    appMemzero((BYTE *)Data + Index * ElementSize, Count * ElementSize);
    return Index;
}

void FArray::Remove(INT Index, INT Count, INT ElementSize)
{
    if (Count) {
        memmove((BYTE *)Data + Index * ElementSize, (BYTE *)Data + (Index + Count) * ElementSize,
                (ArrayNum - Index - Count) * ElementSize);
        ArrayNum -= Count;
        if (3 * ArrayNum < 2 * ArrayMax && ArrayMax - ArrayNum > 63 || ArrayNum == 0) {
            ArrayMax = ArrayNum;
            if (ArrayNum) {
                Data = GMalloc->Realloc(Data, ArrayMax * ElementSize, L"FArray");
            } else {
                GMalloc->Free(Data);
                Data = 0;
            }
        }
    }
}

template<class T> inline void CopyArray(TArray<T> &To, const TArray<T> &From)
{
    if (&To != &From) {
        ((FArray &)To).FArray::Empty(sizeof(T), From.ArrayNum);
        appMemcpy(To.Data, From.Data, From.ArrayNum * sizeof(T));
        To.ArrayNum = From.ArrayNum;
    }
}

__declspec(noinline) AnalogTrack::AnalogTrack(const AnalogTrack &Other)
    : Flags(Other.Flags), KeyQuat(Other.KeyQuat), KeyPos(Other.KeyPos), KeyTime(Other.KeyTime)
{
}

__declspec(noinline) AnalogTrack::~AnalogTrack() {}

__declspec(noinline) AnalogTrack &AnalogTrack::operator=(const AnalogTrack &Other)
{
    Flags = Other.Flags;
    CopyArray(KeyQuat, Other.KeyQuat);
    CopyArray(KeyPos, Other.KeyPos);
    CopyArray(KeyTime, Other.KeyTime);
    return *this;
}

inline void *operator new(unsigned int Size, TArray<AnalogTrack> &Array)
{
    INT Index = ((FArrayCalled &)Array).AddCalled(1, sizeof(AnalogTrack));
    return &Array(Index);
}

// TArray<AnalogTrack>::Empty and operator=
template<> __declspec(noinline) void TArray<AnalogTrack>::Empty(INT Slack)
{
    for (INT i = 0; i < ArrayNum; i++)
        (&(*this)(i))->~AnalogTrack();
    FArray::Empty(sizeof(AnalogTrack), Slack);
}

template<> __declspec(noinline) TArray<AnalogTrack> &TArray<AnalogTrack>::operator=(
    const TArray<AnalogTrack> &Other)
{
    if (this != &Other) {
        Empty(Other.ArrayNum);
        for (INT i = 0; i < Other.ArrayNum; i++)
            new(*this) AnalogTrack(Other(i));
    }
    return *this;
}

__declspec(noinline) MotionChunk &MotionChunk::operator=(const MotionChunk &Other)
{
    RootSpeed3D = Other.RootSpeed3D;
    TrackTime = Other.TrackTime;
    StartBone = Other.StartBone;
    Flags = Other.Flags;
    RootTrack = Other.RootTrack;
    CopyArray(BoneIndices, Other.BoneIndices);
    AnimTracks = Other.AnimTracks;
    return *this;
}

__declspec(noinline) void MotionChunk::EmptyAll()
{
    BoneIndices.Empty();
    for (INT i = 0; i < AnimTracks.Num(); i++) {
        AnalogTrack &Track = AnimTracks(i);
        Track.KeyQuat.Empty();
        Track.KeyPos.Empty();
        Track.KeyTime.Empty();
    }
    AnimTracks.Empty();
}

extern "C" double __cdecl floor(double Value);
inline INT appFloor(FLOAT Value) { return (INT)floor(Value); }
template<class T> inline T Clamp(const T Value, const T Low, const T High)
{
    return Value < Low ? Low : Value < High ? Value : High;
}
__declspec(noinline) void FCompressedVectorKey::Set(const FVector &V)
{
    X = Clamp(appFloor(V.X * 32.f), -32767, 32767);
    Y = Clamp(appFloor(V.Y * 32.f), -32767, 32767);
    Z = Clamp(appFloor(V.Z * 32.f), -32767, 32767);
}

void (FArray::*GRemoveLink)(INT, INT, INT) = &FArray::Remove;
void Driver_Escape() { Escape(&GMalloc); }
