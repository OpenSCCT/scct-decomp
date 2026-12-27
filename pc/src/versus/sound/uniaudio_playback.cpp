// uniaudio_playback.cpp -- choosing, stopping and releasing the sounds of the UNIAudio subsystem
#include "uniaudio_subsystem.h"
#include "sound_device_source_levels.inl"
#include "sound_globals.h"
#include "sound_packages.h"
#include "sound_radius.h"
#include "../core/app_memzero.h"
#include "../core/array_destroy.h"
#include "../core/name.h"
#include "../core/name_table.h"
#include "../engine/engine_globals.h"
#include "../math/core_math_functions.h"

extern "C" {
double sqrt(double X);
__declspec(dllimport) INT __cdecl _wcsicmp(const TCHAR *A, const TCHAR *B);
__declspec(dllimport) int __cdecl rand();
__declspec(dllimport) void __stdcall Sleep(DWORD Milliseconds);
__declspec(dllimport) int __cdecl wcscmp(const TCHAR *A, const TCHAR *B);
}

FLOAT FDistSquared(const FVector &V1, const FVector &V2);

template<class T> inline T Square(const T A) { return A * A; }

// Walks over every loaded sound. Its members stay calls in the executable.
class FSoundIterator {
public:
    FSoundIterator();
    ~FSoundIterator();
    FSoundIterator &operator++();
    USound *operator*();
    operator UBOOL() { return Index < Sounds->Num(); }

    TArray<USound *> *Sounds;
    INT               Index;
};

inline const TCHAR *GetObjectName(const UObject *Object)
{
    FNameEntry *Entry = FName::Names(Object->Name.Index);
    return Entry->Name;
}

// TArray::Empty without a slack argument.
template<class T> inline void EmptyArray(TArray<T> *Array)
{
    Array->ArrayNum = 0;
    if (Array->Data) {
        GMalloc->Free(Array->Data);
        Array->Data = 0;
        Array->ArrayMax = 0;
    }
}

// UUNIAudioSubsystem::VirtualSlot15, called when the program stops on an error
void UUNIAudioSubsystem::ShutdownAfterError()
{
    if (GVoiceEngine) {
        GVoiceEngine = 0;
        Device.Shutdown();
    }
}

// UUNIAudioSubsystem::FadeOutAndStop
void UUNIAudioSubsystem::CleanUp()
{
    FLOAT StartSoundVolume = SoundVolume;
    FLOAT StartMusicVolume = MusicVolume;
    while (SoundVolume > MIN_VOLUME || MusicVolume > MIN_VOLUME) {
        SoundVolume = (SoundVolume / StartSoundVolume - 0.02) * StartSoundVolume;
        SoundVolume = Clamp(SoundVolume, MIN_VOLUME, MAX_VOLUME);
        MusicVolume = (MusicVolume / StartMusicVolume - 0.02) * StartMusicVolume;
        MusicVolume = Clamp(MusicVolume, MIN_VOLUME, MAX_VOLUME);
        for (INT i = 0; i < Device.Sources.Num(); i++) {
            if (Device.Sources(i).SlotId) {
                if (Device.Sources(i).Flags & SOURCE_Music)
                    Device.SetVolume(&Device.Sources(i), MusicVolume);
                else
                    Device.SetVolume(&Device.Sources(i),
                                     Clamp(Device.Sources(i).Volume * SoundVolume
                                           / StartSoundVolume, MIN_VOLUME, MAX_VOLUME));
            }
        }
        Sleep(10);
    }
    SoundVolume = TargetSoundVolume;
    MusicVolume = TargetMusicVolume;
    appMemzero(&ListenerRegion, sizeof(ListenerRegion));
    for (INT i = 0; i < Device.Sources.Num(); i++) {
        if (Device.Sources(i).unk_5c)
            StopSource(i);
    }
    MusicSource = 0;
    while (Device.HasBusyStreams()) {
        Device.CloseUnusedStreams();
        Sleep(10);
    }
    GSoundPackageFiles.UnloadPackages();
}

// UUNIAudioSubsystem::UnregisterSound
void UUNIAudioSubsystem::UnregisterSound(USound *Sound)
{
    if ((Sound->Flags & SOUND_AtRandom) || (Sound->Flags & SOUND_BySurface)
        || (Sound->Flags & SOUND_Sequence)) {
        Sound->Handle = 0;
    } else {
        for (INT i = 0; i < Device.Sources.Num(); i++) {
            if (Device.Sources(i).Sound == Sound)
                StopSource(i);
        }
        if (Sound->Handle)
            Device.UnloadSound(Sound);
    }
}

// UUNIAudioSubsystem::StopSound
UBOOL UUNIAudioSubsystem::StopSound(AActor *Actor, USound *Sound)
{
    UBOOL bStopped = 0;
    if (!Actor && !Sound) {
        for (INT i = 0; i < Device.Sources.Num(); i++) {
            if (!(Device.Sources(i).Flags & SOURCE_Music))
                StopSource(i);
        }
        Device.CloseUnusedStreams();
        return 1;
    }
    for (INT i = 0; i < Device.Sources.Num(); i++) {
        if (Sound) {
            if (Actor) {
                if (Actor == Device.Sources(i).Actor && Sound == Device.Sources(i).Sound) {
                    StopSource(i);
                    bStopped = 1;
                }
            } else if (Sound == Device.Sources(i).Sound) {
                StopSource(i);
                bStopped = 1;
            }
        } else if (Actor && Actor == Device.Sources(i).Actor) {
            StopSource(i);
            bStopped = 1;
        }
    }
    return bStopped;
}

// UUNIAudioSubsystem::NoteDestroy
void UUNIAudioSubsystem::NoteDestroy(AActor *Actor)
{
    for (INT i = 0; i < Device.Sources.Num(); i++) {
        if (Device.Sources(i).Actor == Actor) {
            if ((Device.Sources(i).SlotId & 0xe) == 8)
                StopSource(i);
            else
                Device.Sources(i).Actor = 0;
        }
        if (Device.Sources(i).Sequence)
            Device.Sources(i).Sequence->Actor = 0;
    }
}

// UUNIAudioSubsystem::PlayMusic
INT UUNIAudioSubsystem::PlayMusic(USound *Song, FLOAT FadeInTime)
{
    if (MusicSource && Device.Sources(MusicSource - 1).Sound == Song
        && Device.Sources(MusicSource - 1).State != SOURCEFADE_Out)
        return MusicSource;
    INT NewSource = 0;
    if (Song) {
        if ((Song->Flags & SOUND_AtRandom) || (Song->Flags & SOUND_BySurface)
            || (Song->Flags & SOUND_Sequence))
            return 0;
        FLOAT Volume = MusicVolume;
        if (Volume <= MIN_VOLUME) {
            CurrentMusic = Song;
            return 0;
        }
        if (MusicSource && Device.Sources(MusicSource - 1).Sound && !(Song->Flags & SOURCE_Loop)
            && (Device.Sources(MusicSource - 1).Sound->Flags & SOURCE_Loop))
            CurrentMusic = Device.Sources(MusicSource - 1).Sound;
        else
            CurrentMusic = 0;
        PlaySound(0, 1, Song, GMath_Zero, Volume, 1000.f, 1.f,
                  SOURCE_Music | SOURCE_Unpositioned, FadeInTime, 0.f, -1);
        for (INT i = 0; i < Device.Sources.Num(); i++) {
            if (Device.Sources(i).Sound == Song) {
                NewSource = i + 1;
                break;
            }
        }
    } else {
        CurrentMusic = 0;
    }
    if (MusicSource)
        StopMusic(0, MusicSource, FadeInTime >= 2.f ? FadeInTime : 2.f);
    MusicSource = NewSource;
    return MusicSource;
}

// UUNIAudioSubsystem::StopMusic
UBOOL UUNIAudioSubsystem::StopMusic(USound *Song, INT SongHandle, FLOAT FadeOutTime)
{
    if (Song && MusicSource && Song == Device.Sources(MusicSource - 1).Sound)
        SongHandle = MusicSource;
    SongHandle--;
    if (SongHandle < Device.Sources.Num() && SongHandle >= 0 && Device.Sources(SongHandle).Sound) {
        if (FadeOutTime > 0.f) {
            Device.Sources(SongHandle).FadeElapsed = 0.f;
            Device.Sources(SongHandle).FadeTime = FadeOutTime;
            Device.Sources(SongHandle).State = SOURCEFADE_Out;
        } else {
            StopSource(SongHandle);
        }
        if (MusicSource == SongHandle + 1)
            MusicSource = 0;
        return 1;
    }
    return 0;
}

// UUNIAudioSubsystem::StopAllMusic
INT UUNIAudioSubsystem::StopAllMusic(FLOAT FadeOutTime)
{
    for (INT i = 0; i < Device.Sources.Num(); i++) {
        if (Device.Sources(i).Flags & SOURCE_Music)
            StopMusic(0, i + 1, FadeOutTime);
    }
    MusicSource = 0;
    return 0;
}

// UUNIAudioSubsystem::SetZoom
void UUNIAudioSubsystem::SetZoom(FLOAT InZoom)
{
    Zoom = InZoom;
    UpdateRadius(0);
}

// UUNIAudioSubsystem::StopSource
void UUNIAudioSubsystem::StopSource(INT Index)
{
    if (Device.Sources(Index).SlotId) {
        Device.StopSource(&Device.Sources(Index));
        if (Device.Sources(Index).Flags & SOURCE_Stream)
            UnregisterSound(Device.Sources(Index).Sound);
        if (Device.Sources(Index).Sequence)
            GMalloc->Free(Device.Sources(Index).Sequence);
        Device.Sources(Index).Sound = 0;
        Device.Sources(Index).Actor = 0;
        Device.Sources(Index).Flags = 0;
        Device.Sources(Index).Priority = 0;
        Device.Sources(Index).SlotId = 0;
        Device.Sources(Index).unk_5c = 0;
        Device.Sources(Index).bPaused = 0;
        Device.Sources(Index).Sequence = 0;
    }
}

// UUNIAudioSubsystem::GetPriority
FLOAT UUNIAudioSubsystem::GetPriority(UViewport *Listener, FVector Location, FLOAT Volume,
                                      FLOAT Radius, DWORD Flags)
{
    FLOAT Priority;
    if (Radius != 0.f) {
        AActor *Target = Listener->Actor->GetViewTarget();
        FVector Delta = Target->Location - Location;
        Priority = Clamp(1.f - (Delta | Delta) / Square(GSoundRadiusScale * Radius), 0.01f, 1.f);
    } else {
        Priority = 1.f;
    }
    FLOAT Bonus = (FLOAT)((Flags & 16) ? 1 : 0) + (FLOAT)((Flags & SOURCE_Music) ? 2 : 0)
        + (FLOAT)((Flags & SOURCE_Stream) ? 1 : 0);
    return Priority * Volume + Bonus;
}

// UUNIAudioSubsystem::ChooseAtRandom
USound *UUNIAudioSubsystem::ChooseAtRandom(USound *Sound)
{
    INT Roll = rand() % 10000;
    INT Total = 0;
    INT i;
    for (i = 0; i < Sound->Choices.Num(); i++) {
        Total += Sound->Choices(i);
        if (Total > Roll)
            break;
    }
    if (i == Sound->Choices.Num())
        return 0;
    return Sound->Sounds(i);
}

DOUBLE appSeconds();

// The original calls FSoundDevice::IsFinished here, which the link inlined. That function is linked
// in from sound/uniaudio_device.cpp under its own name, so its body has another name here.
inline UBOOL IsSourceFinished(FSoundDevice &Device, FSoundSource *Source)
{
    if (Source->Flags & SOURCE_Stream)
        return Device.Streams(Source->Sound->Handle - 1).Stage == STREAM_Stopped;
    DWORD Status;
    Source->Buffer->GetStatus(&Status);
    return !(Status & DSBSTATUS_PLAYING);
}

// UUNIAudioSubsystem::UpdateSequence
UBOOL UUNIAudioSubsystem::UpdateSequence(INT Index)
{
    FSoundSequence *Sequence = Device.Sources(Index).Sequence;
    if (IsSourceFinished(Device, &Device.Sources(Index))
        || (Sequence->EndTime != 0.0 && appSeconds() >= Sequence->EndTime)) {
        FVector Location = Device.Sources(Index).Location;
        Device.Sources(Index).Sequence = 0;
        StopSource(Index);
        PlaySequence(Sequence, Location);
    }
    return 1;
}

// UUNIAudioSubsystem::GetAllPlayingSounds
void UUNIAudioSubsystem::GetAllPlayingSounds(TArray<FVector> *SoundLocation,
                                             TArray<INT> *SoundIntensity)
{
    EmptyArray(SoundLocation);
    if (SoundIntensity)
        EmptyArray(SoundIntensity);
    for (INT i = 0; i < Device.Sources.Num(); i++) {
        if (Device.Sources(i).SlotId && Device.Sources(i).Sound
            && !(Device.Sources(i).Sound->Flags & 0x10) && Device.Sources(i).Actor
            && !(Device.Sources(i).Actor->unk_2e8 & 0x800)
            && wcscmp(GetObjectName((UObject *)Device.Sources(i).Actor->GetClass()),
                      L"SAnimatedMesh")
            && wcscmp(GetObjectName((UObject *)Device.Sources(i).Actor->GetClass()), L"Mover")) {
            INT Index = SoundLocation->FArray::Add(1, sizeof(FVector));
            (*SoundLocation)(Index) = Device.Sources(i).Location;
            if (SoundIntensity) {
                SoundIntensity->FArray::Add(1, sizeof(INT));
                INT Intensity = (INT)((2.0 - sqrt(FDistSquared(Device.Sources(i).Location,
                                                               ListenerLocation)) * (1.0 / 1500.0))
                                      * (FLOAT)(INT)Device.Sources(i).NewRadius);
                Intensity = Clamp(Intensity, 0, 1000);
                FLOAT Volume = Max(Device.Sources(i).Volume / SoundVolume, MIN_VOLUME);
                Intensity = (INT)((1.0 + 0.0868589f * log(Volume)) * Intensity);
                (*SoundIntensity)(Index) = Intensity;
            }
        }
    }
}

// UUNIAudioSubsystem::SetMap: loads the package files of a map's streamed sounds, or closes them.
void UUNIAudioSubsystem::SetMap(FString Map)
{
    if (_wcsicmp(*Map, L"") == 0) {
        GSoundPackageFiles.Close();
    } else {
        if (Map.InStr(L".") != -1)
            Map = Map.Left(Map.InStr(L"."));
        GSoundPackageFiles.SetPath(Map);
        for (FSoundIterator It; It; ++It) {
            if ((*It)->Flags & SOUND_Streamed) {
                FString Package((*It)->GetOuter()->GetOuter()->GetName());
                GSoundPackageFiles.LoadPackage(Package);
            }
        }
    }
}

// Scaffolding for the link, not part of the units; the program takes the allocator's address.
void Escape(FMalloc **Allocator);
void Driver_Playback(UUNIAudioSubsystem *Audio, USound *Sound, AActor *Actor)
{
    Escape(&GMalloc);
    Audio->UUNIAudioSubsystem::UnregisterSound(Sound);
    Audio->UUNIAudioSubsystem::StopSound(Actor, Sound);
    Audio->UUNIAudioSubsystem::NoteDestroy(Actor);
    Audio->UUNIAudioSubsystem::PlayMusic(Sound, 1.f);
    Audio->UUNIAudioSubsystem::StopMusic(Sound, 1, 1.f);
    Audio->UUNIAudioSubsystem::StopAllMusic(1.f);
    Audio->UUNIAudioSubsystem::SetZoom(1.f);
    Audio->UUNIAudioSubsystem::ShutdownAfterError();
}

USound *&(TArray<USound *>::*GSoundAt)(INT) = &TArray<USound *>::operator();
FLOAT Driver_Choice(UUNIAudioSubsystem *Audio, USound *Sound, AActor *Actor, FVector Location,
                    FLOAT Volume, FLOAT Radius, DWORD Flags)
{
    Sound = Audio->ChooseAtRandom(Sound);
    Actor->AmbientSound = Audio->ChooseAtRandom(Sound);
    return Audio->GetPriority(Audio->Viewport, Location, Volume, Radius, Flags)
        + Audio->GetPriority(Audio->Viewport, Actor->Location, Volume, Radius, 0x32);
}

void Escape(void *Object);
void Driver_FadeOut(UUNIAudioSubsystem *Audio)
{
    Escape(&GMalloc);
    Escape(&GSoundPackageFiles);
    Audio->UUNIAudioSubsystem::CleanUp();
    Audio->UUNIAudioSubsystem::CleanUp();
}

void Driver_MapSounds(UUNIAudioSubsystem *Audio, FString *Map)
{
    Audio->UUNIAudioSubsystem::SetMap(*Map);
    Audio->UUNIAudioSubsystem::SetMap(*Map);
}

FLOAT FDistSquared(const FVector &V1, const FVector &V2)
{
    return (V1.X - V2.X) * (V1.X - V2.X) + (V1.Y - V2.Y) * (V1.Y - V2.Y)
        + (V1.Z - V2.Z) * (V1.Z - V2.Z);
}
void Driver_PlayingSounds(UUNIAudioSubsystem *Audio, TArray<FVector> *Locations, TArray<INT> *Levels)
{
    Escape(&GMalloc);
    Audio->UUNIAudioSubsystem::GetAllPlayingSounds(Locations, Levels);
    Audio->UUNIAudioSubsystem::GetAllPlayingSounds(Locations, 0);
    Audio->SoundVolume = FDistSquared((*Locations)(0), (*Locations)(1));
}

void Driver_Sources(UUNIAudioSubsystem *Audio, INT Index)
{
    Escape(&GMalloc);
    Audio->StopSource(Index);
    Audio->StopSource(Index + 1);
}

INT Driver_UpdateSequence(UUNIAudioSubsystem *Audio, INT Index)
{
    return Audio->UpdateSequence(Index) + Audio->UpdateSequence(Index + 1);
}
