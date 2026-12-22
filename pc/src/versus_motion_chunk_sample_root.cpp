// versus_motion_chunk_sample_root.cpp -- reading the root motion pose between two animation keys
#include "versus_build.h"
#include "unreal_types.h"

struct FVector {
    FLOAT X;
    FLOAT Y;
    FLOAT Z;

    FVector() {}
    FVector(FLOAT InX, FLOAT InY, FLOAT InZ) : X(InX), Y(InY), Z(InZ) {}
    FVector operator+(const FVector &V) const { return FVector(X + V.X, Y + V.Y, Z + V.Z); }
    FVector operator-(const FVector &V) const { return FVector(X - V.X, Y - V.Y, Z - V.Z); }
    FVector operator*(FLOAT Scale) const { return FVector(X * Scale, Y * Scale, Z * Scale); }
};

struct FQuat {
    FLOAT X;
    FLOAT Y;
    FLOAT Z;
    FLOAT W;

    FQuat() {}
    FQuat(FLOAT InX, FLOAT InY, FLOAT InZ, FLOAT InW) : X(InX), Y(InY), Z(InZ), W(InW) {}
};

void AlignFQuatWith(FQuat &Quat, const FQuat &Other);       // RVA 0x4f9c0
void SlerpQuat(const FQuat &Quat1, const FQuat &Quat2, FQuat &Result, FLOAT Slerp);  // RVA 0xb2ab0

inline INT Abs(INT Value) { return Value >= 0 ? Value : -Value; }

// Orders two floats that are not negative by their bits.
inline UBOOL IsLess(FLOAT A, FLOAT B) { return *(DWORD *)&A < *(DWORD *)&B; }
inline UBOOL IsGreater(FLOAT A, FLOAT B) { return *(DWORD *)&A > *(DWORD *)&B; }

template<class T> class TArray {
public:
    T *Data;
    INT ArrayNum;
    INT ArrayMax;

    INT Num() const { return ArrayNum; }
    T &operator()(INT Index) { return Data[Index]; }
};

// A rotation in four 16-bit fractions.
struct FPackedQuat {
    short X;
    short Y;
    short Z;
    short W;

    FQuat Unpack() const;                                   // RVA 0xc41e0
    __forceinline FQuat UnpackHere() const
    {
        return FQuat(X * (1.0f / 32767.0f), Y * (1.0f / 32767.0f), Z * (1.0f / 32767.0f),
                     W * (1.0f / 32767.0f));
    }
};

// Turns a stored position component, in steps of 1/32, into units.
inline FLOAT UnpackPosition(short Packed)
{
    FLOAT Value = Packed;
    Value *= 1.0f / 32.0f;
    return Value;
}

// A position in 16-bit steps of 1/32.
struct FPackedVector {
    short X;
    short Y;
    short Z;

    __forceinline FVector Unpack() const
    {
        return FVector(UnpackPosition(X), UnpackPosition(Y), UnpackPosition(Z));
    }
};

// The keys of one bone.
struct AnalogTrack {
    DWORD Flags;
    TArray<FPackedQuat> KeyQuat;
    TArray<FPackedVector> KeyPos;
    TArray<short> KeyTime;

    INT FindKey(FLOAT Time, INT Last);
};

// The last key at or before a time.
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
                        Key += Step;
                        if (Key > Last)
                            Key = Last;
                    }
                } while (Tries < 32);
            }
        }
    } else {
        Key = -1;
        for (INT i = 1; i < KeyTime.Num(); i++) {
            if (IsLess(Time, KeyTime(i))) {
                Key = i - 1;
                break;
            }
        }
        if (Key == -1)
            Key = Last;
    }
    return Key;
}

class USkeletalMeshInstance;

// The keys of every bone for one sequence.
struct MotionChunk {
    virtual ~MotionChunk();
    virtual void SampleTrack(INT TrackIndex, FLOAT Time, FQuat &Orientation, FVector &Position,
                             USkeletalMeshInstance *Instance, INT SampleFlags,
                             UBOOL bBackwards, UBOOL bLoop);
    virtual void SampleRootTrack(FLOAT Time, FQuat &Orientation, FVector &Position,
                                 USkeletalMeshInstance *Instance, INT SampleFlags,
                                 UBOOL bBackwards, UBOOL bLoop);

    FVector RootSpeed3D;
    FLOAT TrackTime;
    INT StartBone;
    DWORD Flags;
    TArray<INT> BoneIndices;
    TArray<AnalogTrack> AnimTracks;
    AnalogTrack RootTrack;
    TArray<AnalogTrack> unk_5c;
};

__declspec(noinline) FQuat FPackedQuat::Unpack() const
{
    return FQuat(X * (1.0f / 32767.0f), Y * (1.0f / 32767.0f), Z * (1.0f / 32767.0f),
                 W * (1.0f / 32767.0f));
}

inline FLOAT Square(FLOAT A) { return A * A; }

// AlignFQuatWith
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

// MotionChunk::SampleRootTrack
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
                Position = Track.KeyPos(0).Unpack();
            } else {
                FVector Start = Track.KeyPos(Key).Unpack();
                FVector End = Track.KeyPos(Next).Unpack();
                Position = Start + (End - Start) * Alpha;
            }
            return;
        }
    }
    if (Track.KeyQuat.Num() <= 1)
        Orientation = Track.KeyQuat(0).UnpackHere();
    else
        Orientation = Track.KeyQuat(Key).UnpackHere();
    if (Track.KeyPos.Num() <= 1)
        Position = Track.KeyPos(0).Unpack();
    else
        Position = Track.KeyPos(Key).Unpack();
}
