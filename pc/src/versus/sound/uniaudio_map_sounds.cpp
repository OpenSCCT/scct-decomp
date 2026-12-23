// uniaudio_map_sounds.cpp -- finding the streamed sounds of a map in the package files
#include "../object/class_core.h"
#include "../engine/engine_globals.h"

extern "C" __declspec(dllimport) INT __cdecl _wcsicmp(const TCHAR *A, const TCHAR *B);

// The original wrote L"". The literal has an address of its own in the executable and no name the
// link tool could use, so it is declared by address here.

// The sound object, as far as this function reads it.
class USound : public UObject {
public:
    virtual void Virtual22();
    virtual void Virtual23();
    virtual void Virtual24();
BYTE  unk_28[0x38];
    DWORD Flags;                                        // +0x60, SOUND_ values
};

class UUNIAudioSubsystem {
public:
    virtual void LoadMapSounds(FString Map);
};

#include "sound_packages.h"
#include "../core/array_destroy.h"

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

enum { SOUND_Streamed = 4 };

// UUNIAudioSubsystem::LoadMapSounds
void UUNIAudioSubsystem::LoadMapSounds(FString Map)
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

// Scaffolding for the link, not part of the unit.
void Driver_MapSounds(UUNIAudioSubsystem *Audio, FString *Map)
{
    Audio->UUNIAudioSubsystem::LoadMapSounds(*Map);
    Audio->UUNIAudioSubsystem::LoadMapSounds(*Map);
}
