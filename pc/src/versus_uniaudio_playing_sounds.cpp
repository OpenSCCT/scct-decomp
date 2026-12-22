// versus_uniaudio_playing_sounds.cpp -- listing the sounds that are playing for the script
#include "versus_uniaudio_subsystem.h"

extern "C" __declspec(dllimport) int __cdecl wcscmp(const TCHAR *A, const TCHAR *B);
extern "C" double log(double X);
extern "C" double sqrt(double X);
FLOAT FDistSquared(const FVector &V1, const FVector &V2);

// An entry of the name table, with the text the shared header leaves out for this executable.
struct FNameEntryText : public FNameEntry {
    INT   unk_8;
    TCHAR Name[1];                      // +0xc
};

extern TArray<FNameEntry *> FName_Names;

// UObject::GetName. The name is the unnamed member at +0x20 of the shared header.
inline const TCHAR *UObject::GetName() const
{
    const FName &Name = *(const FName *)unk_20;
    FNameEntryText *Entry = (FNameEntryText *)FName_Names(Name.Index);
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
            && wcscmp(((UObject *)Device.Sources(i).Actor->GetClass())->GetName(),
                      L"SAnimatedMesh")
            && wcscmp(((UObject *)Device.Sources(i).Actor->GetClass())->GetName(), L"Mover")) {
            INT Index = SoundLocation->FArray::Add(1, sizeof(FVector));
            (*SoundLocation)(Index) = Device.Sources(i).Location;
            if (SoundIntensity) {
                SoundIntensity->FArray::Add(1, sizeof(INT));
                INT Intensity = (INT)((2.0 - sqrt(FDistSquared(Device.Sources(i).Location,
                                                               ListenerLocation)) * (1.0 / 1500.0))
                                      * (FLOAT)(INT)Device.Sources(i).unk_38);
                Intensity = Clamp(Intensity, 0, 1000);
                FLOAT Volume = Max(Device.Sources(i).Volume / SoundVolume, MIN_VOLUME);
                Intensity = (INT)((1.0 + 0.0868589f * log(Volume)) * Intensity);
                (*SoundIntensity)(Index) = Intensity;
            }
        }
    }
}

// Scaffolding for the link, not part of the unit. FDistSquared is recorded at RVA 0x4f910.
FLOAT FDistSquared(const FVector &V1, const FVector &V2)
{
    return (V1.X - V2.X) * (V1.X - V2.X) + (V1.Y - V2.Y) * (V1.Y - V2.Y)
        + (V1.Z - V2.Z) * (V1.Z - V2.Z);
}
void Escape(FMalloc **Allocator);
void Driver_PlayingSounds(UUNIAudioSubsystem *Audio, TArray<FVector> *Locations, TArray<INT> *Levels)
{
    Escape(&GMalloc);
    Audio->UUNIAudioSubsystem::GetAllPlayingSounds(Locations, Levels);
    Audio->UUNIAudioSubsystem::GetAllPlayingSounds(Locations, 0);
    Audio->SoundVolume = FDistSquared((*Locations)(0), (*Locations)(1));
}
