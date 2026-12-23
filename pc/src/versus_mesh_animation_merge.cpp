// versus_mesh_animation_merge.cpp -- fitting an animation set to the skeleton of another one
#include "versus_build.h"
#include "unreal_object.h"
#include "versus_app_memzero.h"

class FMalloc {
public:
    virtual void *Malloc(DWORD Count, const TCHAR *Tag);
    virtual void *Realloc(void *Original, DWORD Count, const TCHAR *Tag);
    virtual void Free(void *Original);
};
extern FMalloc *GMalloc;

class FOutputDevice;
extern FOutputDevice *GError;

inline void *operator new(unsigned int, void *Memory) { return Memory; }
inline void operator delete(void *, void *) {}

class FVector {
public:
    FLOAT X;
    FLOAT Y;
    FLOAT Z;

    FVector() {}
};

// Set once at start-up.
extern const FVector &GMath_Zero;

struct FQuat {
    FLOAT X;
    FLOAT Y;
    FLOAT Z;
    FLOAT W;

    FQuat() {}
    FQuat(FLOAT InX, FLOAT InY, FLOAT InZ, FLOAT InW) : X(InX), Y(InY), Z(InZ), W(InW) {}
};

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
    void Realloc(INT ElementSize)
    {
        if (Data == 0)
            Data = GMalloc->Malloc(ArrayMax * ElementSize, L"FArray::Add");
        else
            Data = GMalloc->Realloc(Data, ArrayMax * ElementSize, L"FArray");
    }
    INT Add(INT Count, INT ElementSize)
    {
        INT Index = ArrayNum;
        if ((ArrayNum += Count) > ArrayMax) {
            ArrayMax = ArrayNum + 3 * ArrayNum / 8 + 32;
            Realloc(ElementSize);
        }
        return Index;
    }
    // FAKEMATCH: the original is FArray::Add. This second name stands where the link calls it.
    INT AddCalled(INT Count, INT ElementSize);              // RVA 0x44e0
    INT AddZeroed(INT ElementSize, INT Count);              // RVA 0x15400
    void Empty(INT ElementSize, INT Slack);                 // RVA 0x4550
    void Remove(INT Index, INT Count, INT ElementSize);     // RVA 0x119c0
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

template<class T> class TArray : public FArray {
public:
    ~TArray() { Remove(0, ArrayNum); }
    INT Num() const { return ArrayNum; }
    T &operator()(INT Index) { return ((T *)Data)[Index]; }
    const T &operator()(INT Index) const { return ((T *)Data)[Index]; }
    INT Add(INT Count = 1) { return FArray::Add(Count, sizeof(T)); }
    INT AddZeroed(INT Count = 1) { return FArray::AddZeroed(sizeof(T), Count); }
    // FAKEMATCH: the original is AddZeroed, which the link expands at two sites and calls at two.
    __forceinline INT AddCleared(INT Count)
    {
        INT Index = Add(Count);
        appMemzero(&(*this)(Index), Count * sizeof(T));
        return Index;
    }
    INT AddItem(const T &Item)
    {
        INT Index = Add(1);
        (*this)(Index) = Item;
        return Index;
    }
    void Remove(INT Index, INT Count = 1)
    {
        for (INT i = Index; i < Index + Count; i++)
            (&(*this)(i))->~T();
        FArray::Remove(Index, Count, sizeof(T));
    }
    void Empty() { FArray::Empty(); }
};

struct FNamedBone {
    FName Name;
    DWORD Flags;
    INT ParentIndex;
};

// A rotation in four 16-bit fractions.
struct FPackedQuat {
    short X;
    short Y;
    short Z;
    short W;

    FPackedQuat() {}
    FPackedQuat(const FQuat &Q)
    {
        X = (short)(Q.X * 32767.0f);
        Y = (short)(Q.Y * 32767.0f);
        Z = (short)(Q.Z * 32767.0f);
        W = (short)(Q.W * 32767.0f);
    }
};

// A position in 16-bit steps of 1/32.
struct FPackedVector_c3910 {
    short X;
    short Y;
    short Z;

    FPackedVector_c3910() {}
    FPackedVector_c3910(const FVector &V) { Set(V); }
    void Set(const FVector &V);                             // RVA 0xc3910
};

// The keys of one bone.
struct AnalogTrack {
    DWORD Flags;
    TArray<FPackedQuat> KeyQuat;
    TArray<FPackedVector_c3910> KeyPos;
    TArray<_WORD> KeyTime;

    AnalogTrack() {}
    AnalogTrack(const AnalogTrack &Other);                  // RVA 0xc3c90
    ~AnalogTrack();                                         // RVA 0xc39d0
    AnalogTrack &operator=(const AnalogTrack &Other);       // RVA 0xc3b80
};

// The keys of every bone for one sequence.
struct MotionChunk {
    virtual ~MotionChunk();

    FVector RootSpeed3D;
    FLOAT TrackTime;
    INT StartBone;
    DWORD Flags;
    TArray<INT> BoneIndices;
    TArray<AnalogTrack> AnimTracks;
    AnalogTrack RootTrack;
    TArray<AnalogTrack> unk_5c;

    void EmptyAll();                                        // RVA 0xc3e70
    MotionChunk &operator=(const MotionChunk &Other);       // RVA 0xc3b00
};

class AActor;
class UMesh;

class UClass : public UObject {
public:
    BYTE unk_28[0xac - 0x28];
    UObject *DefaultObject;
    BYTE unk_b0[0x104 - 0xb0];
    void (*ClassConstructor)(void *);
};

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

inline UObject *StaticConstructObject(UClass *Class, UObject *Outer, FName Name, DWORD Flags,
                                      UObject *Template, FOutputDevice *Error)
{
    UObject *Object = StaticAllocateObject(Class, Outer, Name, Flags, Template, Error, 0, 0);
    if (Object)
        Class->ClassConstructor(Object);
    return Object;
}

struct FMeshBone {
    FName Name;
    DWORD Flags;
    FQuat Orientation;
    FVector Position;
    BYTE unk_24[0x40 - 0x24];
};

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

    UObject *GetOuter() const { return *(UObject **)&unk_10[8]; }

    // The instance every actor shares.
    UMeshInstance *MeshGetDefaultInstance()
    {
        if (DefaultInstance)
            return DefaultInstance;
        UMeshInstance **Instance = &DefaultInstance;
        UClass *Class = MeshGetInstanceClass();
        if (!Class)
            Class = &UMeshInstance::PrivateStaticClass;
        *Instance = (UMeshInstance *)StaticConstructObject(Class, GetOuter(),
            NAME_None, 0x84004, Class->DefaultObject, GError);
        (*Instance)->SetMesh(this);
        (*Instance)->SetActor(0);
        return *Instance;
    }
};

class UMeshAnimation : public UObject {
public:
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void MergeBones(UMeshAnimation *Other, UMesh *Mesh);        // slot 26

    INT InternalVersion;
    TArray<FNamedBone> RefBones;
    TArray<MotionChunk> Moves;
};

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
        Move.AnimTracks.AddCleared(BoneMap.Num());
        Move.RootSpeed3D = Moves(MoveIndex).RootSpeed3D;
        Move.StartBone = Moves(MoveIndex).StartBone;
        Move.TrackTime = Moves(MoveIndex).TrackTime;
        Move.Flags = Moves(MoveIndex).Flags;
        for (INT Track = 0; Track < Move.AnimTracks.Num(); Track++) {
            INT Old = BoneMap(Track);
            if (Old < 0) {
                FVector Position;
                FQuat Orientation(0.0f, 0.0f, 0.0f, 0.0f);
                Position.X = GMath_Zero.X;
                Position.Y = GMath_Zero.Y;
                Position.Z = GMath_Zero.Z;
                if (Mesh) {
                    USkeletalMeshInstance *Instance =
                        (USkeletalMeshInstance *)Mesh->MeshGetDefaultInstance();
                    INT Bone = Instance->FindAnimIndex(Other->RefBones(Track).Name);
                    if (Bone > 0) {
                        Orientation = Mesh->RefSkeleton(Bone).Orientation;
                        Position = Mesh->RefSkeleton(Bone).Position;
                    }
                }
                Move.AnimTracks(Track).KeyQuat.AddItem(FPackedQuat(Orientation));
                Move.AnimTracks(Track).KeyPos.AddItem(FPackedVector_c3910(Position));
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
        Moves.AddCleared(NewMoves.Num());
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
        ((FArray &)To).Empty(sizeof(T), From.ArrayNum);
        appMemcpy(To.Data, From.Data, From.ArrayNum * sizeof(T));
        To.ArrayNum = From.ArrayNum;
    }
}

// FAKEMATCH: the original is the copy constructor of TArray<T>.
template<class T> __declspec(noinline) void ConstructArray(TArray<T> *To, const TArray<T> &From)
{
    new(To) TArray<T>;
    To->ArrayNum = To->ArrayMax = From.ArrayNum;
    if (To->ArrayMax)
        To->Data = GMalloc->Malloc(To->ArrayMax * sizeof(T), L"Farray::protectedcstor");
    appMemcpy(To->Data, From.Data, To->ArrayNum * sizeof(T));
}

__declspec(noinline) AnalogTrack::AnalogTrack(const AnalogTrack &Other)
    : Flags(Other.Flags)
{
    ConstructArray(&KeyQuat, Other.KeyQuat);
    ConstructArray(&KeyPos, Other.KeyPos);
    ConstructArray(&KeyTime, Other.KeyTime);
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
    INT Index = Array.AddCalled(1, sizeof(AnalogTrack));
    return &Array(Index);
}

// FAKEMATCH: the original is TArray<AnalogTrack>::Empty(Slack).
__declspec(noinline) void EmptyTracks(TArray<AnalogTrack> &Array, INT Slack)
{
    for (INT i = 0; i < Array.ArrayNum; i++)
        (&Array(i))->~AnalogTrack();
    ((FArray &)Array).Empty(sizeof(AnalogTrack), Slack);
}

// FAKEMATCH: the original is TArray<AnalogTrack>::operator=.
__declspec(noinline) TArray<AnalogTrack> &CopyTracks(TArray<AnalogTrack> &To,
    const TArray<AnalogTrack> &From)
{
    if (&To != &From) {
        EmptyTracks(To, From.ArrayNum);
        for (INT i = 0; i < From.ArrayNum; i++)
            new(To) AnalogTrack(From(i));
    }
    return To;
}

__declspec(noinline) MotionChunk &MotionChunk::operator=(const MotionChunk &Other)
{
    RootSpeed3D = Other.RootSpeed3D;
    TrackTime = Other.TrackTime;
    StartBone = Other.StartBone;
    Flags = Other.Flags;
    RootTrack = Other.RootTrack;
    CopyArray(BoneIndices, Other.BoneIndices);
    CopyTracks(AnimTracks, Other.AnimTracks);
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
__declspec(noinline) void FPackedVector_c3910::Set(const FVector &V)
{
    X = Clamp(appFloor(V.X * 32.f), -32767, 32767);
    Y = Clamp(appFloor(V.Y * 32.f), -32767, 32767);
    Z = Clamp(appFloor(V.Z * 32.f), -32767, 32767);
}

void (FArray::*GRemoveLink)(INT, INT, INT) = &FArray::Remove;
void Driver_Escape() { Escape(&GMalloc); }
