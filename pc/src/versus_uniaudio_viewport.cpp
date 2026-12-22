// versus_uniaudio_viewport.cpp -- opening and closing the UNIAudio subsystem for a viewport
#include "versus_uniaudio_playback.h"
#include "versus_app_memzero.h"

// FAKEMATCH: these are methods of FSoundDevice itself; Device is a plain FSoundDevice and is cast
// to this class to reach them. The class and the names of all its methods are invented.
class FSoundDeviceVoice : public FSoundDevice {
public:
    UBOOL CreateVoice();                                // RVA 0x20d480
    void SetDistance(FLOAT Factor) { Listener->SetDistanceFactor(Factor, DS3D_DEFERRED); }
    void SetRolloff(FLOAT Factor) { Listener->SetRolloffFactor(Factor, DS3D_DEFERRED); }
    void SetDoppler(FLOAT Factor) { Listener->SetDopplerFactor(Factor, DS3D_DEFERRED); }
};

// Walks over every loaded sound. Its members stay calls in the executable.
class FSoundIterator {
public:
    FSoundIterator();                                   // RVA 0xe5a10
    ~FSoundIterator();                                  // RVA 0xe51f0
    FSoundIterator &operator++();                       // RVA 0xe5a40
    USound *operator*();                                // RVA 0xe5ad0
    operator UBOOL() { return Index < Sounds->Num(); }

    TArray<USound *> *Sounds;
    INT               Index;
};

enum { RF_Unreachable = 0x4, RF_TagGarbage = 0x8 };

// The level, as far as this file reads it.
class ULevel : public UObject {
public:
    BYTE             unk_28[0x4];
    TArray<AActor *> Actors;            // +0x2c
    BYTE             unk_38[0x3a24];
    INT              NumFixedActors;    // +0x3a5c, guess: the actors that are never destroyed
};

// TArray::Empty without a slack argument, and TArray::AddItem.
template<class T> inline void EmptyArray(TArray<T> &Array)
{
    Array.ArrayNum = 0;
    if (Array.Data) {
        GMalloc->Free(Array.Data);
        Array.Data = 0;
        Array.ArrayMax = 0;
    }
}
template<class T> inline INT AddItem(TArray<T> &Array, const T &Item)
{
    INT Index = Array.FArray::Add(1, sizeof(T));
    Array(Index) = Item;
    return Index;
}

// UUNIAudioSubsystem::Destroy
void UUNIAudioSubsystem::Destroy()
{
    if (GVoiceEngine) {
        GVoiceEngine = 0;
        if (Viewport) {
            StopSound(0, 0);
            for (FSoundIterator It; It; ++It)
                UnregisterSound(*It);
        }
        Device.Shutdown();
        SetViewport(0);
        GVoiceEngine = 0;
    }
    UObject::Destroy();
}

// UUNIAudioSubsystem::SetViewport
void UUNIAudioSubsystem::SetViewport(UViewport *InViewport)
{
    if (InViewport && Viewport != InViewport) {
        Device.Init(UseHardwareMixing, InViewport->GetWindow(), Channels, &UseEAX);
        static_cast<FSoundDeviceVoice &>(Device).CreateVoice();
        static_cast<FSoundDeviceVoice &>(Device).SetDistance(0.0127f);
        static_cast<FSoundDeviceVoice &>(Device).SetRolloff(RollOff);
        static_cast<FSoundDeviceVoice &>(Device).SetDoppler(DopplerFactor);
    }
    if (Viewport != InViewport) {
        for (INT i = 0; i < Device.Sources.Num(); i++) {
            if (Device.Sources(i).unk_5c && !(Device.Sources(i).Flags & SOURCE_Music))
                StopSource(i);
        }
    }
    EmptyArray(unk_68);
    if (InViewport && InViewport->Actor && InViewport->Actor->GetViewTarget()) {
        ULevel *Level = InViewport->Actor->GetViewTarget()->XLevel;
        if (Level) {
            for (INT i = 0; i < Level->NumFixedActors; i++) {
                if (Level->Actors(i) && Level->Actors(i)->AmbientSound)
                    AddItem(unk_68, Level->Actors(i));
            }
        }
    }
    if (Viewport != InViewport) {
        Viewport = InViewport;
        appMemzero(&ListenerRegion, sizeof(ListenerRegion));
        if (Viewport && UsePrecache) {
            for (FSoundIterator It; It; ++It) {
                if (!((*It)->ObjectFlags & RF_TagGarbage) && !((*It)->ObjectFlags & RF_Unreachable))
                    RegisterSound(*It);
            }
        }
    }
}

// Scaffolding for the link, not part of the unit.
void Escape(FMalloc **Allocator);
void Driver_Viewport(UUNIAudioSubsystem *Audio, UViewport *Viewport)
{
    Escape(&GMalloc);
    Audio->UUNIAudioSubsystem::SetViewport(Viewport);
    Audio->UUNIAudioSubsystem::SetViewport(0);
    Audio->UUNIAudioSubsystem::Destroy();
    Audio->UUNIAudioSubsystem::Destroy();
}
