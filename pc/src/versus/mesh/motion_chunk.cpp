// motion_chunk.cpp -- the movement of one animation: the tracks of its bones, reading and copying them
#include "mesh_animation_data.h"
#include "../core/memory_allocator.h"
#include "../core/memory_operators.h"
#include "../math/app_floor.h"
#include "../math/core_math_functions.h"
#include "../math/min_max.h"
#include "../core/array_construct.h"
#include "../core/array_free.h"
#include "../core/array_destroy.h"
#include "../core/array_remove.h"

void *appMemcpy(void *Dest, const void *Src, INT Count);
void AlignFQuatWith(FQuat &Quat, const FQuat &Other);
void SlerpQuat(const FQuat &Quat1, const FQuat &Quat2, FQuat &Result, FLOAT Slerp);

#include "../core/array_assign_plain.h"
#include "../core/array_clear.h"
#include "../core/array_copy_plain.h"
#include "../core/array_empty_all.h"
#include "../core/array_new.h"

template<> TArray<AnalogTrack>::~TArray()
{
    Remove(0, ArrayNum);
}

template<> void TArray<AnalogTrack>::Remove(INT Index, INT Count)
{
    for (INT i = Index; i < Index + Count; i++)
        (*this)(i).~AnalogTrack();
    FArray::Remove(Index, Count, sizeof(AnalogTrack));
}

template<> void TArray<AnalogTrack>::Empty(INT Slack)
{
    for (INT i = 0; i < ArrayNum; i++)
        (*this)(i).~AnalogTrack();
    FArray::Empty(sizeof(AnalogTrack), Slack);
}

// Tracks own arrays, therefore a list of them is copied one by one.
template<> TArray<AnalogTrack> &TArray<AnalogTrack>::operator=(const TArray &Other)
{
    if (this != &Other) {
        Empty(Other.ArrayNum);
        for (INT i = 0; i < Other.ArrayNum; i++)
            new (*this) AnalogTrack(Other(i));
    }
    return *this;
}

// Orders two floats that are not negative by their bits.
inline UBOOL IsLess(FLOAT A, FLOAT B)
{
    return *(DWORD *)&A < *(DWORD *)&B;
}

inline UBOOL IsGreater(FLOAT A, FLOAT B)
{
    return *(DWORD *)&A > *(DWORD *)&B;
}

__forceinline FQuat UnpackOrientation(const FCompressedQuatKey &Key)
{
    return FQuat(Key.X * (1.0f / 32767.0f), Key.Y * (1.0f / 32767.0f), Key.Z * (1.0f / 32767.0f),
        Key.W * (1.0f / 32767.0f));
}

// Turns a stored position component, in steps of 1/32, into units.
inline FLOAT UnpackComponent(short Packed)
{
    FLOAT Value = Packed;
    Value *= 1.0f / 32.0f;
    return Value;
}

__forceinline FVector UnpackPosition(const FCompressedVectorKey &Key)
{
    return FVector(UnpackComponent(Key.X), UnpackComponent(Key.Y), UnpackComponent(Key.Z));
}

// AnalogTrack::FindKey -- the last key at or before a time
__forceinline INT AnalogTrack::FindKey(FLOAT Time, INT Last)
{
    INT Key;
    if (KeyTime.Num() <= 1) {
        Key = 0;
    } else if (KeyTime.Num() > 30) {
        if (IsLess(Time, KeyTime(1))) {
            Key = 0;
        } else {
            Key = Last;
            if (IsGreater(KeyTime(Last), Time)) {
                Key >>= 1;
                INT Step = Key;
                INT Tries = 0;
                do {
                    Tries++;
                    if (Step > 1)
                        Step >>= 1;
                    if (Key >= Last) {
                        Key = Last;
                        break;
                    }
                    if (IsLess(Time, KeyTime(Key))) {
                        Key -= Step;
                        if (Key < 0)
                            Key = 0;
                    } else {
                        if (IsGreater(KeyTime(Key + 1), Time))
                            break;
                        Key = Min(Key + Step, Last);
                    }
                } while (Tries < 32);
            }
        }
    } else {
        for (INT i = 1; i < KeyTime.Num(); i++) {
            if (IsLess(Time, KeyTime(i))) {
                Key = i - 1;
                if (Key == -1)
                    Key = Last;
                return Key;
            }
        }
        Key = Last;
    }
    return Key;
}

// MotionChunk::SampleRootTrack -- the pose of the root at a time, blended between two keys
void MotionChunk::SampleRootTrack(FLOAT Time, FQuat &Orientation, FVector &Position,
                                  USkeletalMeshInstance *Instance, INT SampleFlags,
                                  UBOOL bBackwards, UBOOL bLoop)
{
    AnalogTrack &Track = RootTrack;
    UBOOL bWrapped = 0;
    INT Last = Track.KeyTime.Num() - 1;
    if (SampleFlags && Time < 0.0f)
        Time = 0.0f;
    INT Key = Track.FindKey(Time, Last);
    INT Next = Key + 1;
    if (Next >= Track.KeyTime.Num()) {
        Next = 0;
        bWrapped = 1;
    }
    if (Key != Next) {
        FLOAT Span;
        if (bWrapped)
            Span = TrackTime - Track.KeyTime(Key);
        else
            Span = Abs(Track.KeyTime(Next) - Track.KeyTime(Key));
        FLOAT Alpha;
        if (Span > 0.0001f)
            Alpha = (Time - Track.KeyTime(Key)) / Span;
        else
            Alpha = 1.0f;
        if (Alpha != 0.0f) {
            if (Track.KeyQuat.Num() <= 1) {
                Orientation = Track.KeyQuat(0).Unpack();
            } else {
                FQuat From = Track.KeyQuat(Key).Unpack();
                FQuat To = Track.KeyQuat(Next).Unpack();
                if (bWrapped)
                    AlignFQuatWith(To, From);
                SlerpQuat(From, To, Orientation, Alpha);
            }
            if (Track.KeyPos.Num() <= 1) {
                Position = UnpackPosition(Track.KeyPos(0));
            } else {
                FVector Start = UnpackPosition(Track.KeyPos(Key));
                FVector End = UnpackPosition(Track.KeyPos(Next));
                Position = Start + (End - Start) * Alpha;
            }
            return;
        }
    }
    if (Track.KeyQuat.Num() <= 1)
        Orientation = UnpackOrientation(Track.KeyQuat(0));
    else
        Orientation = UnpackOrientation(Track.KeyQuat(Key));
    if (Track.KeyPos.Num() <= 1)
        Position = UnpackPosition(Track.KeyPos(0));
    else
        Position = UnpackPosition(Track.KeyPos(Key));
}

// MotionChunk::SampleTrack -- the pose of a bone at a time, blended between two keys
void MotionChunk::SampleTrack(INT TrackIndex, FLOAT Time, FQuat &Orientation, FVector &Position,
                              USkeletalMeshInstance *Instance, INT SampleFlags,
                              UBOOL bBackwards, UBOOL bLoop)
{
    AnalogTrack &Track = AnimTracks(TrackIndex);
    UBOOL bWrapped = 0;
    INT Last = Track.KeyTime.Num() - 1;
    if (SampleFlags && Time < 0.0f)
        Time = 0.0f;
    INT Key = Track.FindKey(Time, Last);
    INT Next = Key + 1;
    if (Next >= Track.KeyTime.Num()) {
        Next = 0;
        bWrapped = 1;
    }
    if (Key != Next) {
        FLOAT Span;
        if (bWrapped)
            Span = TrackTime - Track.KeyTime(Key);
        else
            Span = Abs(Track.KeyTime(Next) - Track.KeyTime(Key));
        FLOAT Alpha;
        if (Span > 0.0001f)
            Alpha = (Time - Track.KeyTime(Key)) / Span;
        else
            Alpha = 1.0f;
        if (Alpha != 0.0f) {
            FQuat From = Track.KeyQuat(Key).Unpack();
            FQuat To = Track.KeyQuat(Next).Unpack();
            if (bWrapped)
                AlignFQuatWith(To, From);
            SlerpQuat(From, To, Orientation, Alpha);
            if (Track.KeyPos.Num() <= 1) {
                Position = UnpackPosition(Track.KeyPos(0));
            } else {
                FVector Start = UnpackPosition(Track.KeyPos(Key));
                FVector End = UnpackPosition(Track.KeyPos(Next));
                Position = Start + (End - Start) * Alpha;
            }
            return;
        }
    }
    Orientation = UnpackOrientation(Track.KeyQuat(Key));
    if (Track.KeyPos.Num() <= 1)
        Position = UnpackPosition(Track.KeyPos(0));
    else
        Position = UnpackPosition(Track.KeyPos(Key));
}

// MotionChunk::GetOrientationKey -- one key of a bone; a negative number asks for the last one
void MotionChunk::GetOrientationKey(INT TrackIndex, INT Key, FQuat &Orientation)
{
    const AnalogTrack &Track = AnimTracks(TrackIndex);
    if (Key < 0)
        Key = Track.KeyQuat.Num() - 1;

    const FCompressedQuatKey &Packed = Track.KeyQuat(Key);
    const FLOAT Scale = 1.f / 32767.f;
    FLOAT X = Packed.X * Scale;
    FLOAT Y = Packed.Y * Scale;
    FLOAT Z = Packed.Z * Scale;
    FLOAT W = Packed.W * Scale;
    FQuat Result(X, Y, Z, W);
    Orientation = Result;
}

// MotionChunk::GetPositionKey
void MotionChunk::GetPositionKey(INT TrackIndex, INT Key, FVector &Position)
{
    const AnalogTrack &Track = AnimTracks(TrackIndex);
    if (Key < 0)
        Key = Track.KeyPos.Num() - 1;

    const FCompressedVectorKey &Packed = Track.KeyPos(Key);
    const FLOAT Scale = 1.f / 32.f;
    Position = FVector(Packed.X * Scale, Packed.Y * Scale, Packed.Z * Scale);
}

// FCompressedVectorKey::Set
void FCompressedVectorKey::Set(const FVector &Position)
{
    X = Clamp(appFloor(Position.X * 32.f), -32767, 32767);
    Y = Clamp(appFloor(Position.Y * 32.f), -32767, 32767);
    Z = Clamp(appFloor(Position.Z * 32.f), -32767, 32767);
}

// AnalogTrack::~AnalogTrack
AnalogTrack::~AnalogTrack() {}

// MotionChunk::operator=
MotionChunk &MotionChunk::operator=(const MotionChunk &Other)
{
    RootSpeed3D = Other.RootSpeed3D;
    TrackTime = Other.TrackTime;
    StartBone = Other.StartBone;
    Flags = Other.Flags;
    RootTrack = Other.RootTrack;
    BoneIndices = Other.BoneIndices;
    AnimTracks = Other.AnimTracks;
    return *this;
}

// AnalogTrack::operator=
AnalogTrack &AnalogTrack::operator=(const AnalogTrack &Other)
{
    Flags = Other.Flags;
    KeyQuat = Other.KeyQuat;
    KeyPos = Other.KeyPos;
    KeyTime = Other.KeyTime;
    return *this;
}

// AnalogTrack::AnalogTrack
AnalogTrack::AnalogTrack() {}

AnalogTrack::AnalogTrack(const AnalogTrack &Other)
    : Flags(Other.Flags), KeyQuat(Other.KeyQuat), KeyPos(Other.KeyPos), KeyTime(Other.KeyTime)
{
}

// MotionChunk::EmptyAll
void MotionChunk::EmptyAll()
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

// FCompressedQuatKey::Unpack
__declspec(noinline) FQuat FCompressedQuatKey::Unpack() const
{
    return FQuat(X * (1.0f / 32767.0f), Y * (1.0f / 32767.0f), Z * (1.0f / 32767.0f),
        W * (1.0f / 32767.0f));
}

// Scaffolding for the link, not part of the units.
void Escape(void *);

__declspec(noinline) void AlignFQuatWith(FQuat &Quat, const FQuat &Other)
{
    FLOAT Minus = Square(Quat.X - Other.X) + Square(Quat.Y - Other.Y) + Square(Quat.Z - Other.Z) +
                  Square(Quat.W - Other.W);
    FLOAT Plus = Square(Quat.X + Other.X) + Square(Quat.Y + Other.Y) + Square(Quat.Z + Other.Z) +
                 Square(Quat.W + Other.W);
    if (Minus > Plus) {
        Quat.X = -Quat.X;
        Quat.Y = -Quat.Y;
        Quat.Z = -Quat.Z;
        Quat.W = -Quat.W;
    }
}

void Driver_MotionChunk(MotionChunk *Moves)
{
    Escape(&GMalloc);
    Moves[0] = Moves[1];
    Moves[0].EmptyAll();
    Moves[1].EmptyAll();
    AnalogTrack Track(Moves[0].RootTrack);
    Escape(&Track);
    Moves[0].AnimTracks.Remove(0, 1);
    Moves[1].AnimTracks.Remove(1, 1);
    Moves[0].MotionChunk::~MotionChunk();
    Moves[1].MotionChunk::~MotionChunk();
    Escape(new MotionChunk);
    Moves[0].AnimTracks(0).KeyPos(0).Set(Moves[0].RootSpeed3D);
    Moves[0].AnimTracks(0).KeyPos(1).Set(Moves[1].RootSpeed3D);
    TArray<AnalogTrack> Tracks;
    Escape(&Tracks);
    Tracks = Moves[1].AnimTracks;
    Tracks.Empty(8);
    Moves[1].AnimTracks.Empty(4);
}
