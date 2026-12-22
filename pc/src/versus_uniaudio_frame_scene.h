// versus_uniaudio_frame_scene.h -- the Versus UNIAudio subsystem as its per-frame update uses it
//
// The classes of versus_uniaudio_playback.h with the members the update reads. Class, base and size
// come from the class registration, the named members from the properties it registers and from the
// script classes. The DirectSound device object at 0x100 is not named by anything in the
// executable: its name and its members' names are invented, and what is not understood is named
// by offset.
#ifndef VERSUS_UNIAUDIO_FRAME_SCENE_H
#define VERSUS_UNIAUDIO_FRAME_SCENE_H

#include "versus_build.h"
#include "unreal_object.h"
#include "versus_static_mesh_arrays.h"

extern "C" double sqrt(double X);

inline FLOAT SquareRoot(FLOAT Value) { return (FLOAT)sqrt(Value); }

// A time in seconds. guess: the update compares, subtracts and copies its times the way a class
// with these members does; no plain DOUBLE gives the same code. The names are invented.
struct FTimeValue {
    DOUBLE Seconds;
    DOUBLE operator-(const FTimeValue &T) const { return Seconds - T.Seconds; }
    UBOOL operator<(const FTimeValue &T) const { return Seconds < T.Seconds; }
};

struct FVector {
    FLOAT X, Y, Z;

    FVector() {}
    FVector(FLOAT InX, FLOAT InY, FLOAT InZ) : X(InX), Y(InY), Z(InZ) {}
    FVector(const FVector &V) : X(V.X), Y(V.Y), Z(V.Z) {}
    // cross product
    FVector operator^(const FVector &V) const
    {
        return FVector(Y * V.Z - Z * V.Y, Z * V.X - X * V.Z, X * V.Y - Y * V.X);
    }
    FVector operator-(const FVector &V) const { return FVector(X - V.X, Y - V.Y, Z - V.Z); }
    FVector operator*(FLOAT Scale) const { return FVector(X * Scale, Y * Scale, Z * Scale); }
    FVector operator/(FLOAT Scale) const
    {
        FLOAT RScale = 1.f / Scale;
        return FVector(X * RScale, Y * RScale, Z * RScale);
    }
    FLOAT Size() const { return SquareRoot(X * X + Y * Y + Z * Z); }
    FLOAT SizeSquared() const { return X * X + Y * Y + Z * Z; }
    UBOOL Normalize();                  // RVA 0x4f7a0
};

struct FPlane : public FVector {
    FLOAT W;

    FPlane() {}
    FPlane(const FVector &V, FLOAT InW) : FVector(V), W(InW) {}
};

struct FMatrix {
    FLOAT M[4][4];

    FPlane TransformFPlane(const FPlane &Plane) const;      // RVA 0x4fe60
    FPlane TransformAxis(const FVector &Normal) const
    {
        return TransformFPlane(FPlane(Normal, 0.f));
    }
};

struct FRotator {
    INT Pitch, Yaw, Roll;
};

struct FCoords {
    FVector Origin;
    FVector XAxis;
    FVector YAxis;
    FVector ZAxis;
};

template<class T> inline T Clamp(const T X, const T Min, const T Max)
{
    return X < Min ? Min : X < Max ? X : Max;
}

template<class T> inline T Square(const T A)
{
    return A * A;
}

// The square of the distance between two points; the order of the terms is the executable's.
inline FLOAT DistanceSquared(const FVector &A, const FVector &B)
{
    FLOAT X = A.X - B.X;
    FLOAT Y = A.Y - B.Y;
    FLOAT Z = A.Z - B.Z;
    return (X * X + Z * Z) + Y * Y;
}

typedef long HRESULT;
typedef long LONG;
struct GUID {
    DWORD Data1;
    _WORD Data2;
    _WORD Data3;
    BYTE  Data4[8];
};

class USound;
class AActor;
class AZoneInfo;
class ALevelInfo;
class UModel;
class ULevel;
class FOutputDevice;
class FArchive;
class UI3DL2Listener;
class FSceneNode;
struct FListenerProperties;

extern const TCHAR FSArray_Tag[];                           // L"FSArray"
extern const TCHAR FSArrayAddTag[];                         // L"FSArray::Add"
extern "C" __declspec(dllimport) void *__cdecl memmove(void *Dest, const void *Src, size_t Count);

inline void MoveMemory(void *Dest, const void *Src, INT Count) { memmove(Dest, Src, Count); }

// An array without a capacity field; FSArray is the name its allocation tag gives.
class FSArray {
public:
    void *Data;
    INT ArrayNum;
    FSArray() : Data(0), ArrayNum(0) {}
    ~FSArray()
    {
        if (Data) {
            GMalloc->Free(Data);
            Data = 0;
        }
        ArrayNum = 0;
    }
    void Remove(INT Index, INT Count, INT ElementSize)      // RVA 0x11aa0
    {
        if (Count) {
            MoveMemory((BYTE *)Data + Index * ElementSize,
                    (BYTE *)Data + (Index + Count) * ElementSize,
                    (ArrayNum - Index - Count) * ElementSize);
            ArrayNum -= Count;
            if (ArrayNum == 0) {
                GMalloc->Free(Data);
                Data = 0;
            } else {
                Data = GMalloc->Realloc(Data, ArrayNum * ElementSize, FSArray_Tag);
            }
        }
    }
    INT Add(INT Count, INT ElementSize)
    {
        INT Index = ArrayNum;
        ArrayNum += Count;
        if (!Data)
            Data = ArrayNum * ElementSize > 0
                ? GMalloc->Malloc(ArrayNum * ElementSize, FSArrayAddTag) : 0;
        else
            Data = GMalloc->Realloc(Data, ArrayNum * ElementSize, FSArray_Tag);
        return Index;
    }
    INT __stdcall AddZeroed(INT ElementSize, INT Count);    // RVA 0x53e20
    void Empty()
    {
        ArrayNum = 0;
        if (Data) {
            GMalloc->Free(Data);
            Data = 0;
        }
    }
};


template<class T> class TSArray : public FSArray {
public:
    // FAKEMATCH: the original is a plain inline destructor. The link expands it in
    // UUNIAudioSubsystem::Update (0x205260) only with this keyword.
    __forceinline ~TSArray() { FSArray::Remove(0, ArrayNum, sizeof(T)); }
    T &operator()(INT i) { return *(T *)((BYTE *)Data + i * sizeof(T)); }
    INT Num() const { return ArrayNum; }
    // FAKEMATCH: the original is FSArray::Add(Count, sizeof(T)), which the link expands here.
    INT Add(INT Count = 1)
    {
        return FSArray::Add(Count, sizeof(T));
    }
    // FAKEMATCH: the original is a plain inline member. FSoundDevice::AllocateStream (0x20d110)
    // matches only with this keyword.
    __forceinline INT AddZeroed(INT Count = 1) { return FSArray::AddZeroed(sizeof(T), Count); }
    void Remove(INT Index)
    {
        memmove(&(*this)(Index), &(*this)(Index + 1), (ArrayNum - Index - 1) * sizeof(T));
        if (--ArrayNum == 0) {
            GMalloc->Free(Data);
            Data = 0;
        } else {
            Data = GMalloc->Realloc(Data, ArrayNum * sizeof(T), FSArray_Tag);
        }
    }
};

// A class: the test for a base class divides the product of the bases' prime numbers.
class UClass : public UObject {
public:
    BYTE  unk_28[0xe4];
    DWORD Prime;                        // +0x10c, invented name
    DWORD PrimeProduct;                 // +0x110, invented name
};

inline UBOOL UObject::IsA(UClass *SomeBase) const
{
    if (!SomeBase || Class == SomeBase)
        return 1;
    return Class->PrimeProduct % SomeBase->Prime == 0;
}

class USkeletalMeshInstance : public UObject {
public:
    INT FindAnimIndex(FName BoneName);                    // RVA 0xb57b0
    FCoords GetBoneCoords(DWORD BoneIndex, DWORD Space);    // RVA 0xb7b50
};

// The actor, as far as the subsystem reads it.
class AActor : public UObject {
public:
    INT GetIndex() const { return Index; }
    virtual ~AActor();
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
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual FLOAT GetAmbientVolume(FLOAT Volume);      // slot 58, invented name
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
    virtual void VirtualSlot77();

    BYTE      unk_28[0x58];
    FVector   Location;                 // +0x80
    FVector   Velocity;                 // +0x8c
    BYTE      unk_98[0x48];
    FRotator  Rotation;                 // +0xe0
    BYTE      unk_ec[0xc];
    FLOAT     LightBrightness;          // +0xf8
    BYTE      unk_fc[0x9c];
    USound   *AmbientSound;             // +0x198
    BYTE      unk_19c[0x4];
    ALevelInfo *Level;                  // +0x1a0, the level's LevelInfo
    ULevel   *XLevel;                   // +0x1a4
    BYTE      unk_1a8[0x14];
    UObject  *Mesh;                     // +0x1bc
    BYTE      unk_1c0[0x14];
    USkeletalMeshInstance *MeshInstance; // +0x1d4
    BYTE      unk_1d8[0x98];
    FLOAT     SoundRadius;              // +0x270
    BYTE      unk_274[0x40];
    FName     SoundBone;                // +0x2b4
    BYTE      unk_2b8[0x19];
    BYTE      LightType;                // +0x2d1
    BYTE      unk_2d2[0x12];
    BYTE      SoundPitch;               // +0x2e4, 64 is the sound's own pitch
    BYTE      SoundOcclusion;           // +0x2e5
    BYTE      unk_2e6[0x2];
    DWORD     unk_2e8;                  // flag word
    BYTE      unk_2ec[0xc];
};

// The EAX settings of a zone.
class UI3DL2Listener : public UObject {
public:
    BYTE unk_28[0x70];
    INT  Updated;                       // +0x98
};

class AZoneInfo : public AActor {
public:
    BYTE            unk_2f8[0x34];
    UI3DL2Listener *ZoneEffect;         // +0x32c
    BYTE            unk_330[0x10];
    static UClass PrivateStaticClass;
};

class ALevelInfo : public AZoneInfo {
};

// Where a point is in the level's tree.
struct FPointRegion {
    AZoneInfo *Zone;
    INT        iLeaf;
    BYTE       ZoneNumber;              // +0x8
};

class UModel {
public:
    FPointRegion PointRegion(AZoneInfo *Zone, const FVector &Location) const;   // RVA 0x143370
};

extern "C" double pow(double X, double Y);

class ULevel {
public:
    UBOOL IsPaused();                   // RVA 0x130c80
    // The link expands this one; its own copy is at RVA 0xf82a0.
    FLOAT GetAttenuation(INT From, INT To, FLOAT Base)
    {
        INT Distance = ZoneDistance[From][To];
        return ((FLOAT)pow(Base, Distance * Distance));
    }

    BYTE             unk_0[0x2c];
    TArray<AActor *> Actors;            // +0x2c
    BYTE             unk_38[0x104];
    UModel          *Model;             // +0x13c
    BYTE             unk_140[0x3928];
    BYTE             ZoneDistance[64][64];  // +0x3a68, guess: the zones between two zones
};

// The view the sounds are heard from.
class FSceneNode {
public:
    virtual ~FSceneNode();
    void   *unk_4[4];
    FMatrix WorldToCamera;              // +0x14
    FMatrix CameraToWorld;              // +0x54
};

// The actor a local player controls.
class APlayerController : public AActor {
public:
    virtual void VirtualSlot78();
    virtual AActor *GetViewTarget();    // slot 79, invented name
    void eventServerGetVoiceChatters(APlayerController *Player);
    void eventServerChangeVoiceChatter(APlayerController *Player, UBOOL bEnabled);
};

class UViewport : public UObject {
public:
    virtual ~UViewport();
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
    virtual void *GetWindow();          // slot 45, invented name

    BYTE               unk_28[0x8];
    APlayerController *Actor;           // +0x30
    BYTE               unk_34[0xfc];
    FTimeValue         CurrentTime;     // +0x130
};

struct FSoundSequence;

// The sounds a sound object chooses from. The accessor stays a call in the executable.
// FAKEMATCH: the original is the plain TArray<USound *>. The specialization keeps operator() out
// of line.
template<> class TArray<USound *> : public FArray {
public:
    USound *&operator()(INT Index);     // RVA 0xe59f0
    INT Num() const { return ArrayNum; }
};

// The sound object, as far as the subsystem reads it.
class FLazyLoader {
public:
    virtual void Load() = 0;
    FArchive *SavedAr;
    INT       SavedPos;
};

// An array that is read from its package when it is needed.
template<class T> class TLazyArray : public FLazyLoader, public TArray<T> {
public:
    void Load();
    void Unload();                      // RVA 0xf4860
};

class USound : public UObject {
public:
    virtual ~USound();
    virtual FLOAT GetDuration();        // slot 22

    TLazyArray<BYTE> Data;              // +0x28, the wave file
    BYTE  unk_40[0x18];
    FLOAT Duration;                     // +0x58, seconds
    INT   Handle;                       // +0x5c, 1 + the sample or stream index
    DWORD Flags;                        // +0x60, SOUND_ values
    FLOAT Volume;                       // +0x64
    FLOAT Radius;                       // +0x68
    TArray<USound *> Sounds;            // +0x6c, what a multiple sound chooses from
    TArray<INT>      Choices;           // +0x78, a rate, surface type or repeat count for each
};

// A list of sounds played one after the other: 0x34 bytes.
#pragma pack(push, 4)
struct FSoundSequence {
    USound *Sound;
    INT     Index;
    INT     Repeats;
    AActor *Actor;                      // +0xc
    INT     unk_10;
    INT     Id;                         // +0x14
    FLOAT   Volume;
    FLOAT   Radius;
    FLOAT   Pitch;                      // +0x20
    DWORD   Flags;
    FLOAT   unk_28;
    DOUBLE  EndTime;                    // +0x2c
};
#pragma pack(pop)

// COM interfaces, the methods used here only.
struct IUnknown {
    virtual HRESULT __stdcall QueryInterface(const GUID &Id, void **Object) = 0;
    virtual DWORD __stdcall AddRef() = 0;
    virtual DWORD __stdcall Release() = 0;
};

struct IDirectSoundBuffer : public IUnknown {
    virtual HRESULT __stdcall GetCaps(void *Caps) = 0;
    virtual HRESULT __stdcall GetCurrentPosition(DWORD *Play, DWORD *Write) = 0;
    virtual HRESULT __stdcall GetFormat(void *Format, DWORD Size, DWORD *Written) = 0;
    virtual HRESULT __stdcall GetVolume(LONG *Volume) = 0;
    virtual HRESULT __stdcall GetPan(LONG *Pan) = 0;
    virtual HRESULT __stdcall GetFrequency(DWORD *Frequency) = 0;
    virtual HRESULT __stdcall GetStatus(DWORD *Status) = 0;
    virtual HRESULT __stdcall Initialize(void *DirectSound, const void *Description) = 0;
    virtual HRESULT __stdcall Lock(DWORD Offset, DWORD Bytes, void **First, DWORD *FirstBytes,
                                   void **Second, DWORD *SecondBytes, DWORD Flags) = 0;
    virtual HRESULT __stdcall Play(DWORD Reserved, DWORD Priority, DWORD Flags) = 0;
    virtual HRESULT __stdcall SetCurrentPosition(DWORD Position) = 0;
    virtual HRESULT __stdcall SetFormat(const void *Format) = 0;
    virtual HRESULT __stdcall SetVolume(LONG Volume) = 0;
    virtual HRESULT __stdcall SetPan(LONG Pan) = 0;
    virtual HRESULT __stdcall SetFrequency(DWORD Frequency) = 0;
    virtual HRESULT __stdcall Stop() = 0;
    virtual HRESULT __stdcall Unlock(void *First, DWORD FirstBytes, void *Second,
                                     DWORD SecondBytes) = 0;
    virtual HRESULT __stdcall Restore() = 0;
};

struct IDirectSound : public IUnknown {
    virtual HRESULT __stdcall CreateSoundBuffer(const void *Description,
                                                IDirectSoundBuffer **Buffer, IUnknown *Outer) = 0;
    virtual HRESULT __stdcall GetCaps(void *Caps) = 0;
    virtual HRESULT __stdcall DuplicateSoundBuffer(IDirectSoundBuffer *Original,
                                                   IDirectSoundBuffer **Duplicate) = 0;
    virtual HRESULT __stdcall SetCooperativeLevel(void *Window, DWORD Level) = 0;
};

struct IDirectSound3DBuffer : public IUnknown {
    virtual HRESULT __stdcall GetAllParameters(void *Parameters) = 0;
    virtual HRESULT __stdcall GetConeAngles(DWORD *Inside, DWORD *Outside) = 0;
    virtual HRESULT __stdcall GetConeOrientation(FVector *Orientation) = 0;
    virtual HRESULT __stdcall GetConeOutsideVolume(LONG *Volume) = 0;
    virtual HRESULT __stdcall GetMaxDistance(FLOAT *Distance) = 0;
    virtual HRESULT __stdcall GetMinDistance(FLOAT *Distance) = 0;
    virtual HRESULT __stdcall GetMode(DWORD *Mode) = 0;
    virtual HRESULT __stdcall GetPosition(FVector *Position) = 0;
    virtual HRESULT __stdcall GetVelocity(FVector *Velocity) = 0;
    virtual HRESULT __stdcall SetAllParameters(const void *Parameters, DWORD Apply) = 0;
    virtual HRESULT __stdcall SetConeAngles(DWORD Inside, DWORD Outside, DWORD Apply) = 0;
    virtual HRESULT __stdcall SetConeOrientation(FLOAT X, FLOAT Y, FLOAT Z, DWORD Apply) = 0;
    virtual HRESULT __stdcall SetConeOutsideVolume(LONG Volume, DWORD Apply) = 0;
    virtual HRESULT __stdcall SetMaxDistance(FLOAT Distance, DWORD Apply) = 0;
    virtual HRESULT __stdcall SetMinDistance(FLOAT Distance, DWORD Apply) = 0;
    virtual HRESULT __stdcall SetMode(DWORD Mode, DWORD Apply) = 0;
    virtual HRESULT __stdcall SetPosition(FLOAT X, FLOAT Y, FLOAT Z, DWORD Apply) = 0;
    virtual HRESULT __stdcall SetVelocity(FLOAT X, FLOAT Y, FLOAT Z, DWORD Apply) = 0;
};

struct IDirectSound3DListener : public IUnknown {
    virtual HRESULT __stdcall GetAllParameters(void *Parameters) = 0;
    virtual HRESULT __stdcall GetDistanceFactor(FLOAT *Factor) = 0;
    virtual HRESULT __stdcall GetDopplerFactor(FLOAT *Factor) = 0;
    virtual HRESULT __stdcall GetOrientation(FVector *Front, FVector *Top) = 0;
    virtual HRESULT __stdcall GetPosition(FVector *Position) = 0;
    virtual HRESULT __stdcall GetRolloffFactor(FLOAT *Factor) = 0;
    virtual HRESULT __stdcall GetVelocity(FVector *Velocity) = 0;
    virtual HRESULT __stdcall SetAllParameters(const void *Parameters, DWORD Apply) = 0;
    virtual HRESULT __stdcall SetDistanceFactor(FLOAT Factor, DWORD Apply) = 0;
    virtual HRESULT __stdcall SetDopplerFactor(FLOAT Factor, DWORD Apply) = 0;
    virtual HRESULT __stdcall SetOrientation(FLOAT FrontX, FLOAT FrontY, FLOAT FrontZ, FLOAT TopX,
                                             FLOAT TopY, FLOAT TopZ, DWORD Apply) = 0;
    virtual HRESULT __stdcall SetPosition(FLOAT X, FLOAT Y, FLOAT Z, DWORD Apply) = 0;
    virtual HRESULT __stdcall SetRolloffFactor(FLOAT Factor, DWORD Apply) = 0;
    virtual HRESULT __stdcall SetVelocity(FLOAT X, FLOAT Y, FLOAT Z, DWORD Apply) = 0;
    virtual HRESULT __stdcall CommitDeferredSettings() = 0;
};

struct IKsPropertySet : public IUnknown {
    virtual HRESULT __stdcall Get(const GUID &Set, DWORD Id, void *Instance, DWORD InstanceBytes,
                                  void *Data, DWORD DataBytes, DWORD *Returned) = 0;
    virtual HRESULT __stdcall Set(const GUID &Set, DWORD Id, void *Instance, DWORD InstanceBytes,
                                  void *Data, DWORD DataBytes) = 0;
    virtual HRESULT __stdcall QuerySupport(const GUID &Set, DWORD Id, DWORD *Support) = 0;
};

#define DS3D_IMMEDIATE 0
#define DS3D_DEFERRED 1
#define DSBPLAY_LOOPING 1
#define DSBSTATUS_PLAYING 1

// DirectSound volumes are hundredths of a decibel below full volume.
#define DSBVOLUME_MIN -10000
#define DSBVOLUME_MAX 0

// The range every volume setting is held to.
#define MIN_VOLUME 0.00001f
#define MAX_VOLUME 1.f

// One playing sound: 0x68 bytes.
#pragma pack(push, 4)
struct FSoundSource {
    USound              *Sound;
    IDirectSoundBuffer  *Buffer;        // +0x4
    IDirectSound3DBuffer *Buffer3D;
    IKsPropertySet      *EAX;           // +0xc
    AActor              *Actor;         // +0x10
    INT                  BoneIndex;     // +0x14, -1 for the actor itself
    FVector              Location;      // +0x18
    FLOAT                Priority;      // +0x24
    FLOAT                unk_28;
    FLOAT                Radius;        // +0x2c
    FLOAT                AudibleRadius; // +0x30, how far it carries through the level
    FLOAT                OldRadius;     // +0x34, the occluded radius it changes from
    FLOAT                NewRadius;     // +0x38, the occluded radius it changes to
    FTimeValue           RadiusTime;    // +0x3c, when OldRadius was reached
    FLOAT                Volume;        // +0x44
    FLOAT                FadeTime;      // +0x48, guess
    FLOAT                FadeElapsed;   // +0x4c, guess
    INT                  State;         // +0x50, 1 fading in, 2 fading out
    DWORD                Flags;         // +0x54, SOURCE_ values
    INT                  SlotId;        // +0x58, 0 when the source is free
    INT                  unk_5c;
    INT                  bPaused;       // +0x60
    FSoundSequence      *Sequence;      // +0x64
};
#pragma pack(pop)

enum ESourceState {
    SOURCESTATE_Stopped = 0,
    SOURCESTATE_Playing = 2,
    SOURCESTATE_Paused = 3
};

enum ESourceFlags {
    SOURCE_Loop = 2,
    SOURCE_Stream = 4,                  // played through a stream, not through Buffer
    SOURCE_Music = 8,                   // follows the music volume
    SOURCE_Unpositioned = 0x10          // has no place in the level
};

// A sound whose samples are in memory: 0x28 bytes. Its first members describe a wave file.
struct FSoundSample {
    USound *Sound;
    _WORD   FormatTag;                  // +0x4
    _WORD   ChannelCount;
    DWORD   SamplesPerSec;              // +0x8
    DWORD   AvgBytesPerSec;
    _WORD   BlockAlign;                 // +0x10
    _WORD   BitsPerSample;
    _WORD   ExtraBytes;
    INT     Frequency;                  // +0x18
    DWORD   Flags;                      // +0x1c, SOURCE_ values
    DWORD   DataBytes;                  // +0x20
    BYTE   *Data;                       // +0x24
};

// A sound that is read from its file while it plays: 0x28 bytes.
struct FSoundStream {
    IDirectSoundBuffer *Buffer;
    INT                 FileIndex;      // +0x4
    DWORD               Flags;          // +0x8, SOURCE_ values
    INT                 bPlaying;       // +0xc
    INT                 State;          // +0x10, ESourceState
    INT                 unk_14;
    BYTE                unk_18[0x4];
    INT                 bReserved;      // +0x1c
    void               *unk_20;
    INT                 Frequency;      // +0x24
};


// Whether one remote player's voice is wanted and has a channel.
struct FChatterState {
    BYTE  ChatterId;
    INT   bOpen : 1;            // +0x4
    INT   bWanted : 1;
    INT   unk_8;
};

template<class T> inline T Max(const T A, const T B)
{
    return A >= B ? A : B;
}

// How much of a sound walls let through.
struct FSoundOcclusion {
    INT   unk_0;
    FLOAT LFRatio;
    FLOAT RoomRatio;
};

// What one kind of surface does to a sound behind it.
struct FSurfaceSound {
    FLOAT Volume;
    FLOAT unk_4;
    FLOAT unk_8;
};

// The DirectSound device object of the subsystem.
class FVoiceChat {
public:
    INT Tick();                         // RVA 0x209e10
};

class FSoundDevice {
public:
    UBOOL Init(UBOOL bInHardware, void *InWindow, INT Channels, UBOOL *bUseEAX);
    UBOOL Reset(UBOOL bInHardware, void *InWindow, INT Channels, UBOOL *bUseEAX);
    void Shutdown();
    UBOOL EnableEAX(UBOOL bEnable);
    void SetRolloffFactor(FLOAT Factor);
    void SetEffect(UI3DL2Listener *Effect);
    bool InterpolateListener(const FListenerProperties &Start, const FListenerProperties &Finish,
                             FLOAT Ratio, FListenerProperties &Result);
    UBOOL HasBusyStreams()
    {
        for (INT i = 0; i < Streams.Num(); i++) {
            if (Streams(i).bReserved)
                return 1;
        }
        return 0;
    }
    UBOOL LoadSound(USound *Sound);
    void UnloadSound(USound *Sound);
    void SetVolume(FSoundSource *Source, FLOAT Volume);
    void SetPitch(FSoundSource *Source, FLOAT Pitch);
    void SetOcclusion(FSoundSource *Source, FLOAT Volume, const FSoundOcclusion *Occlusion);
    UBOOL CreateSource(FSoundSource *Source);
    void PlaySource(FSoundSource *Source);
    void StopSource(FSoundSource *Source);
    UBOOL IsFinished(FSoundSource *Source);
    void ResumeSource(FSoundSource *Source);
    INT OpenStream(USound *Sound);
    INT AllocateStream();
    void CloseUnusedStreams();
    // The two that follow are inline members the link expanded, with invented names.
    void SetListenerPosition(const FVector &Position)
    {
        Listener->SetPosition(Position.X, Position.Y, Position.Z, DS3D_DEFERRED);
    }
    void SetListenerOrientation(const FVector &Front, const FVector &Top)
    {
        Listener->SetOrientation(Front.X, Front.Y, Front.Z, Top.X, Top.Y, Top.Z, DS3D_DEFERRED);
    }
    void SetListenerVelocity(const FVector &Velocity)
    {
        Listener->SetVelocity(Velocity.X, Velocity.Y, Velocity.Z, DS3D_DEFERRED);
    }
    void SetPosition(FSoundSource *Source, const FVector &Position, UBOOL bNow)
    {
        if (Source->Buffer3D)
            Source->Buffer3D->SetPosition(Position.X, Position.Y, Position.Z,
                                          bNow ? DS3D_IMMEDIATE : DS3D_DEFERRED);
    }
    void SetVelocity(FSoundSource *Source, const FVector &Velocity, UBOOL bNow)
    {
        if (Source->Buffer3D)
            Source->Buffer3D->SetVelocity(Velocity.X, Velocity.Y, Velocity.Z,
                                          bNow ? DS3D_IMMEDIATE : DS3D_DEFERRED);
    }
    void TickVoice()
    {
        if (Voice)
            Voice->Tick();
    }
    void PauseSource(FSoundSource *Source)
    {
        if (Source->Flags & SOURCE_Stream)
            Streams(Source->Sound->Handle - 1).State = SOURCESTATE_Paused;
        else
            Source->Buffer->Stop();
    }
    void ChangeVoiceChatter(BYTE Id, UBOOL bAdd);
    void EnterVoiceChat(UViewport *Viewport);
    void MuteVoiceChatter(BYTE Id, UBOOL bMute);
    void UpdateVoiceChannels();
    void OpenOwnVoice(UBOOL bOpen)
    {
        if (ChatterId) {
            ChangeVoiceChatter(ChatterId, bOpen);
            MuteVoiceChatter(ChatterId, bOpen == 0);
        }
    }

    INT                      bInitialized;
    UBOOL                    bHardware;     // +0x4, guess
    TSArray<FSoundSource>    Sources;       // +0x8
    TSArray<FSoundSample>    Samples;       // +0x10
    TSArray<FSoundStream>    Streams;       // +0x18
    void                    *Window;        // +0x20
    IDirectSound            *DirectSound;   // +0x24
    IDirectSoundBuffer      *Primary;       // +0x28, the primary buffer while it is set up
    IDirectSound3DListener  *Listener;      // +0x2c
    IDirectSoundBuffer      *unk_30;        // +0x30, a short buffer to reach EAX through
    IDirectSound3DBuffer    *unk_34;
    void                    *StreamThread;  // +0x38
    IKsPropertySet          *EAX;           // +0x3c, the listener's EAX properties
    TSArray<IUnknown *>      unk_40;
    TSArray<FChatterState>   Chatters;      // +0x48
    FVoiceChat              *Voice;         // +0x50
    BYTE                     ChatterId;
    FLOAT                    VoiceVolume;   // +0x58

    BYTE                     ForcedSurface; // +0x5c, 0xff for none
};

// USound::Flags: sounds that stand for a choice or a list of others.
enum ESoundFlags {
    SOUND_BySurface = 0x80,
    SOUND_AtRandom = 0x100,
    SOUND_Sequence = 0x800
};

// FSoundSource::State, invented names.
enum ESourceFade {
    SOURCEFADE_None = 0,
    SOURCEFADE_In = 1,
    SOURCEFADE_Out = 2
};

extern const FVector &GMath_Zero;           // the zero vector

class UUNIAudioSubsystem;
// The subsystem that plays the sounds, 0 while there is none.
extern UUNIAudioSubsystem *GVoiceEngine;    // RVA 0x386bd8

class USubsystem : public UObject {
public:
    virtual ~USubsystem();
    virtual void VirtualSlot22();
};

class FExec {
public:
    virtual UBOOL Exec(const TCHAR *Cmd, FOutputDevice &Ar) = 0;
};

// The slots named here are the ones the recorded script functions of the actor call through.
class UAudioSubsystem : public USubsystem, public FExec {
public:
    virtual ~UAudioSubsystem();
    virtual UBOOL Init();
    virtual void SetViewport(UViewport *Viewport);
    virtual void Update(FSceneNode *Scene);
    virtual void RegisterSound(USound *Sound);                      // slot 26, invented name
    virtual void UnregisterSound(USound *Sound);                    // slot 27, invented name
    virtual UBOOL PlaySound(AActor *Actor, INT Id, USound *Sound, const FVector &Location,
                            FLOAT Volume, FLOAT Radius, FLOAT Pitch, DWORD Flags,
                            FLOAT FadeInTime, FLOAT Priority, INT Bone);
    virtual UBOOL StopSound(AActor *Actor, USound *Sound);
    virtual void VirtualSlot30();
    virtual INT PlayMusic(USound *Song, FLOAT FadeInTime);          // slot 31, invented name
    virtual UBOOL StopMusic(USound *Song, INT SongHandle, FLOAT FadeOutTime);
    virtual INT StopAllMusic(FLOAT FadeOutTime);
    virtual USound *GetCurrentMusic();
    virtual void VirtualSlot35();
    virtual void ChangeVoiceChatter(BYTE Id, UBOOL bAdd);
    virtual void EnterVoiceChat();
    virtual void LeaveVoiceChat();
    virtual void MuteVoiceChatter(BYTE Id, UBOOL bMute);
    virtual UBOOL IsVoiceChatter(BYTE Id);                          // slot 40, invented name
    virtual void OpenOwnVoice(UBOOL bOpen);                         // slot 41, invented name
    virtual void SetVoiceMask(INT Mask);                            // slot 42, invented name
    virtual BYTE GetVoiceMask();
    virtual void VirtualSlot44();
    virtual UBOOL IsVoiceToSpeakers();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void NoteDestroy(AActor *Actor);
    virtual void VirtualSlot49();
    virtual void RenderAudioGeometry();                             // slot 50, invented name
    virtual void GetAllPlayingSounds(TArray<FVector> *SoundLocation, TArray<INT> *SoundIntensity);
    virtual FLOAT GetSoundVolume();
    virtual void SetSoundVolume(FLOAT Volume);
    virtual FLOAT GetMusicVolume();
    virtual void SetMusicVolume(FLOAT Volume);
    virtual FLOAT GetAmbientVolume();
    virtual void SetAmbientVolume(FLOAT Volume);
    virtual FLOAT GetVoiceVolume();
    virtual void SetVoiceVolume(FLOAT Volume);
    virtual UBOOL IsEAXEnabled();
    virtual void UpdateRadius(FSceneNode *SceneNode);              // slot 61, invented name
    virtual void SetZoom(FLOAT Zoom);                               // slot 62, invented name
    virtual void SetWeirdSounds(FLOAT Amount);                      // slot 63, invented name
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void Mute();                                            // slot 68, invented name
    virtual void FadeOut();                                         // slot 69, invented name
};

// One sound that asks for a source: 0x10 bytes.
struct FSoundRequest {
    AActor *Actor;
    FLOAT   Priority;                   // +0x4
    DWORD   Flags;                      // +0x8, SOURCE_ values
    INT     Id;                         // +0xc
};

#pragma pack(push, 4)
class UUNIAudioSubsystem : public UAudioSubsystem {
public:
    virtual ~UUNIAudioSubsystem();
    virtual void Destroy();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual UBOOL Exec(const TCHAR *Cmd, FOutputDevice &Ar);
    virtual UBOOL Init();
    virtual void SetViewport(UViewport *InViewport);
    virtual void Update(FSceneNode *Scene);
    virtual void RegisterSound(USound *Sound);
    virtual void UnregisterSound(USound *Sound);
    virtual UBOOL PlaySound(AActor *Actor, INT Id, USound *Sound, const FVector &Location,
                            FLOAT Volume, FLOAT Radius, FLOAT Pitch, DWORD Flags,
                            FLOAT FadeInTime, FLOAT Priority, INT Bone);
    virtual UBOOL StopSound(AActor *Actor, USound *Sound);
    virtual INT PlayMusic(USound *Song, FLOAT FadeInTime);
    virtual UBOOL StopMusic(USound *Song, INT SongHandle, FLOAT FadeOutTime);
    virtual INT StopAllMusic(FLOAT FadeOutTime);
    virtual void NoteDestroy(AActor *Actor);
    virtual void RenderAudioGeometry();
    virtual void UpdateRadius(FSceneNode *SceneNode);
    virtual void SetZoom(FLOAT Zoom);
    virtual void SetWeirdSounds(FLOAT Amount);
    virtual void ChangeVoiceChatter(BYTE Id, UBOOL bAdd);
    virtual void EnterVoiceChat();
    virtual void MuteVoiceChatter(BYTE Id, UBOOL bMute);
    virtual UBOOL IsVoiceChatter(BYTE Id);
    virtual void OpenOwnVoice(UBOOL bOpen);
    virtual void GetAllPlayingSounds(TArray<FVector> *SoundLocation, TArray<INT> *SoundIntensity);
    virtual void SetSoundVolume(FLOAT Volume);
    virtual void SetMusicVolume(FLOAT Volume);
    virtual void SetAmbientVolume(FLOAT Volume);
    virtual void Mute();
    FLOAT GetPriority(UViewport *Listener, FVector Location, FLOAT Volume, FLOAT Radius,
                      DWORD Flags);
    USound *ChooseAtRandom(USound *Sound);
    UBOOL GetOcclusion(FLOAT &Volume, BYTE &Surface, FVector Location,
                       FVector Listener, AActor *Actor);
    USound *ChooseBySurface(USound *Sound, AActor *Actor, FVector Location);
    UBOOL PlaySequence(FSoundSequence *Sequence, FVector Location);
    UBOOL UpdateSequence(INT Index);
    UBOOL StartSound(AActor *Actor, INT Id, USound *Sound, const FVector &Location, FLOAT Volume,
                     FLOAT Radius, FLOAT Pitch, DWORD Flags, FLOAT unk_20, FLOAT unk_24,
                     INT unk_28, FSoundSequence *Sequence);
    void SetEAX(UBOOL bEnable);
    void Restart(UBOOL bInUseEAX, UBOOL bInUseHardware);
    void UpdateMusicVolume();
    void StopSource(INT Index);
    void SetI3DL2Listener(UI3DL2Listener *InEffect)
    {
        if (Effect != InEffect || (InEffect && InEffect->Updated)) {
            Effect = InEffect;
            if (!InEffect) {
                Device.SetEffect(0);
            } else {
                Device.SetEffect(InEffect);
                InEffect->Updated = 0;
            }
        }
    }
    void RequestAmbientSound(TSArray<FSoundRequest> &Requests, AActor *Actor, ULevel *Level,
                             const FVector &Location);

    UViewport       *Viewport;          // +0x2c
    BYTE             unk_30[0x4];
    FTimeValue       LastTime;          // +0x34, of the last update
    FTimeValue       LastHWUpdateTime;  // +0x3c
    FVector          ListenerLocation;  // +0x44, guess
    UBOOL            bWasPlaying;       // +0x50
    USound          *CurrentMusic;      // +0x54
    UI3DL2Listener  *Effect;            // +0x58, guess
    FPointRegion     Region;            // +0x5c, where the listener is
    TArray<AActor *> unk_68;
    FSurfaceSound    Surfaces[11];      // +0x74, guess: one for each surface type
    FLOAT            Zoom;              // +0xf8
    FLOAT            WeirdSounds;       // +0xfc, guess
    FSoundDevice     Device;            // +0x100
    INT              MuteState;         // +0x160, 1 muted, 2 fading in
    FLOAT            TargetSoundVolume; // +0x164, what unmuting fades back to
    FLOAT            TargetMusicVolume; // +0x168
    FLOAT            DopplerFactor;
    FLOAT            MusicVolume;
    FLOAT            AmbientVolume;
    FLOAT            SoundVolume;
    FLOAT            VoiceVolume;
    FLOAT            TimeBetweenHWUpdates;
    FLOAT            RollOff;
    INT              Channels;
    UBOOL            ReverseStereo;
    UBOOL            UsePrecache;
    UBOOL            UseEAX;
    UBOOL            UseHardwareMixing;
    UBOOL            DisablePitch;
    UBOOL            LowQualitySound;
    INT              MusicSource;       // +0x1a4, 1 + the source that plays the music, or 0
    BYTE             unk_1a8[0x38];
};
#pragma pack(pop)

#endif
