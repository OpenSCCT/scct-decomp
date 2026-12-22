// versus_sound_package_load.cpp -- reading where the sounds of one package lie
#include "versus_sound_package_files.h"

// FSoundPackageFiles::LoadPackage: reads the table of the package with this name, once.
UBOOL FSoundPackageFiles::LoadPackage(const FString &Name)
{
    for (INT i = 0; i < Packages.Num(); i++) {
        if (Packages(i).bLoaded || strcmp(Packages(i).Name, TCHAR_TO_ANSI(*Name)) != 0)
            continue;
        EnterCriticalSection(&Section);
        HANDLE *File = Packages(i).bHeaderFile ? &HeaderFile : &SoundFile;
        if (*File == INVALID_HANDLE_VALUE)
            continue;
        SetFilePointer(*File, Packages(i).Offset, 0, FILE_BEGIN);
        INT SoundCount;
        DWORD BytesRead;
        if (!ReadFile(*File, &SoundCount, sizeof(SoundCount), &BytesRead, 0)
            || BytesRead != sizeof(SoundCount))
            continue;
        for (INT j = 0; j < SoundCount; j++) {
            ANSICHAR SoundName[0x40];
            if (!ReadFile(*File, SoundName, sizeof(SoundName), &BytesRead, 0)
                || BytesRead != sizeof(SoundName))
                break;
            INT Known;
            for (Known = 0; Known < Sounds.Num(); Known++) {
                if (strcmp(SoundName, TCHAR_TO_ANSI(Sounds(Known).Sound->GetName())) == 0)
                    break;
            }
            INT Index;
            if (Known == Sounds.Num())
                Index = Sounds.Add();
            else
                Index = Known;
            Sounds(Index).Sound = (USound *)UObject::StaticFindObject(USound::StaticClass(),
                ANY_PACKAGE, ANSI_TO_TCHAR(SoundName), 0);
            UBOOL bRead = ReadFile(*File, &Sounds(Index).Start, sizeof(DWORD), &BytesRead, 0)
                && BytesRead == sizeof(DWORD)
                && ReadFile(*File, &Sounds(Index).DataStart, sizeof(DWORD), &BytesRead, 0)
                && BytesRead == sizeof(DWORD)
                && ReadFile(*File, &Sounds(Index).DataEnd, sizeof(DWORD), &BytesRead, 0)
                && BytesRead == sizeof(DWORD)
                && ReadFile(*File, &Sounds(Index).Format, sizeof(INT), &BytesRead, 0)
                && BytesRead == sizeof(INT);
            if (!Sounds(Index).Sound || !bRead)
                Sounds.Remove(Index);
        }
        LeaveCriticalSection(&Section);
        Packages(i).bLoaded = 1;
    }
    return 1;
}

// Scaffolding for the link, not part of the unit.
void Escape(FMalloc **Allocator);
void Driver_Load(FSoundPackageFiles *Files, FString *A, FString *B)
{
    Escape(&GMalloc);
    Files->LoadPackage(*A);
    Files->LoadPackage(*B);
}
