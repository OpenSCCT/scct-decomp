// versus_uniaudio_map_sounds.cpp -- finding the streamed sounds of a map in the package files
#include "versus_core_class.h"

extern "C" __declspec(dllimport) INT __cdecl _wcsicmp(const TCHAR *A, const TCHAR *B);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void *Object);
#define INVALID_HANDLE_VALUE ((void *)-1)

// The original wrote L"". The literal has an address of its own in the executable and no name the
// link tool could use, so it is declared by address here.
extern TCHAR EmptyMap[];                                // RVA 0x391d28

// The sound object, as far as this function reads it.
class USound : public UObject {
public:
    BYTE  unk_28[0x38];
    DWORD Flags;                                        // +0x60, SOUND_ values
};

class UUNIAudioSubsystem {
public:
    virtual void LoadMapSounds(FString Map);
};

// The files that hold the streamed sounds of each package.
class FSoundPackageFiles {
public:
    FString Path;
    void   *SoundFile;
    void   *HeaderFile;

    UBOOL SetPath(FString InPath);                      // RVA 0x20dd30
    // FAKEMATCH: the original is an ordinary member; __stdcall imitates the convention the link
    // gives it, with `this` on the stack.
    UBOOL __stdcall LoadPackage(const FString &Name);   // RVA 0x20de30
    void Close()
    {
        if (HeaderFile != INVALID_HANDLE_VALUE)
            CloseHandle(HeaderFile);
        HeaderFile = INVALID_HANDLE_VALUE;
        if (SoundFile != INVALID_HANDLE_VALUE)
            CloseHandle(SoundFile);
        SoundFile = INVALID_HANDLE_VALUE;
    }
};
extern FSoundPackageFiles GSoundPackageFiles;           // RVA 0x397bf0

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
    if (_wcsicmp(*Map, EmptyMap) == 0) {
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
